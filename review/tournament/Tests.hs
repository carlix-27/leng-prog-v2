module Main where

import Control.Monad (forM_, unless)
import Data.List (intercalate)
import System.Environment (getArgs)
import Domain
import Model.Matches
import Scoring.Rules
import Standings.Table
import Corrections.Reports
import Press.Bulletin

roster :: [Team]
roster = ["Norte","Sur","Rio","Faro"]

matchday :: [Match]
matchday = [Match 101 "Sur" "Norte" (Played (Score 2 0)), Match 102 "Rio" "Sur" (Played (Score 1 1)),
            Match 103 "Norte" "Rio" (Played (Score 3 2)), Match 104 "Faro" "Norte" Pending]

expect :: (Show a, Eq a) => String -> a -> a -> IO ()
expect name expected actual = unless (expected == actual) $
  fail (name ++ "\nExpected: " ++ show expected ++ "\nGot: " ++ show actual)

modelTests :: IO ()
modelTests = do
  let g = Match 105 "Sur" "Faro" Pending
      s = Score 0 0
  expect "Schedule" (Right g) (schedule roster matchday 105 "Sur" "Faro")
  expect "Close" (Right (g { status = Played s })) (close g s)
  expect "Second close" (Left AlreadyPlayed) (close (g { status = Played s }) (Score 1 0))
  forM_ [("X","X",SameTeam),("Sur","X",UnknownTeam),("Sur","Rio",DuplicateId)] $
    \(a,b,e) -> expect "Validation" (Left e) (schedule roster matchday 101 a b)

scoringTests :: IO ()
scoringTests = do
  forM_ [(3,2,(3,0),(4,1)),(0,2,(0,3),(0,4)),(2,2,(1,1),(2,2)),(0,0,(1,1),(1,1))] $
    \(a,b,c,d) -> do
      expect "Classic" c (points Classic (Score a b))
      expect "Bonus" d (points (WithBonus 2) (Score a b))
  expect "Configurable threshold" (1,1) (points (WithBonus 3) (Score 2 2))

standingsTests :: IO ()
standingsTests = do
  expectedLines <- lines <$> readFile "cases/classic.tsv"
  let line r = intercalate "\t" (team r : map show [played r, gf r, ga r, pts r])
  expect "Full matchday" expectedLines (map line (standings roster matchday Classic))
  expect "Empty roster" [] (standings [] [] Classic)
  expect "Bonus" [5,4,2,0] (map pts (standings roster matchday (WithBonus 2)))
  let names = map (:[]) "HGFEDCBA"
      games = [Match 1 "A" "D" (Played (Score 2 1)), Match 2 "B" "E" (Played (Score 1 0)),
               Match 3 "C" "F" (Played (Score 3 0))]
  expect "Tiebreakers" (map (:[]) "CABGHDEF") (map team (standings names games Classic))

correctionsTests :: IO ()
correctionsTests = do
  let s = Score 0 2
  expect "Empty batch" (Right matchday) (applyCorrections matchday [])
  expect "Pending match" (Left (1,NoResult)) (applyCorrections matchday [(101,s),(104,s),(999,s)])
  expect "Unknown id" (Left (0,UnknownId)) (applyCorrections matchday [(999,s)])
  let corrected = [if matchId g == 101 then g { status = Played s } else g | g <- matchday]
  expect "Last correction wins" (Right corrected) (applyCorrections matchday [(101,Score 1 0),(101,s)])

pressTests :: IO ()
pressTests = do
  expect "Present" (Just (matchday !! 3)) (findMatch matchday 104)
  expect "Missing" Nothing (findMatch matchday 999)
  let rows = [Row "Rio" 2 3 4 1]
  expect "Zero limit" [] (bulletin rows 0)
  expect "Limit above size" ["1. Rio | 1 pts | GD -1"] (bulletin rows 3)
  case applyCorrections matchday [(101,Score 0 2)] of
    Left err -> fail (show err)
    Right corrected -> expect "Corrected front page" ["1. Norte | 6 pts | GD 3","2. Rio | 1 pts | GD -1"]
                         (bulletin (standings roster corrected Classic) 2)

main :: IO ()
main = do
  args <- getArgs
  let groups = [("model",modelTests),("scoring",scoringTests),("standings",standingsTests),
                ("corrections",correctionsTests),("press",pressTests)]
  chosen <- case args of
    [] -> pure groups
    [name] | Just action <- lookup name groups -> pure [(name,action)]
    _ -> fail "Choose model, scoring, standings, corrections or press"
  forM_ chosen $ \(name,action) -> action >> putStrLn ("OK " ++ name)

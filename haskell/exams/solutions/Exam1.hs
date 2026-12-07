-- | Solución de referencia del examen 1.
module Exam1
  ( Grade (..)
  , Status (..)
  , parseGrade
  , validGrades
  , averageByStudent
  , longestPassingStreak
  , status
  , report
  ) where

import Data.Map (Map)
import qualified Data.Map as Map
import Text.Printf (printf)
import Text.Read (readMaybe)

data Grade = Grade {student :: String, course :: String, score :: Int}
  deriving (Show, Eq)

data Status = Promoted | Regular | Free
  deriving (Show, Eq)

splitOn :: Char -> String -> [String]
splitOn sep s = case break (== sep) s of
  (part, []) -> [part]
  (part, _ : rest) -> part : splitOn sep rest

parseGrade :: String -> Either String Grade
parseGrade line = case splitOn ';' line of
  [name, subject, raw] -> case readMaybe raw of
    Just n | n >= 1 && n <= 10 -> Right (Grade name subject n)
    _ -> Left ("nota invalida: " ++ raw)
  _ -> Left ("campos incorrectos: " ++ line)

validGrades :: [String] -> [Grade]
validGrades ls = [g | Right g <- map parseGrade ls]

averageByStudent :: [Grade] -> Map String Double
averageByStudent grades = Map.map (\(total, n) -> fromIntegral total / fromIntegral n) sums
  where
    sums = Map.fromListWith add [(student g, (score g, 1 :: Int)) | g <- grades]
    add (t1, n1) (t2, n2) = (t1 + t2, n1 + n2)

-- El fold lleva (racha actual, mejor racha).
longestPassingStreak :: [Int] -> Int
longestPassingStreak = snd . foldl step (0, 0)
  where
    step (current, best) n
      | n >= 4 = let c = current + 1 in (c, max best c)
      | otherwise = (0, best)

status :: [Int] -> Status
status [] = Free
status ns
  | all (>= 7) ns = Promoted
  | all (>= 4) ns = Regular
  | otherwise = Free

report :: [Grade] -> [String]
report grades = [line name ns | (name, ns) <- Map.toList byStudent]
  where
    byStudent = Map.fromListWith (flip (++)) [(student g, [score g]) | g <- grades]
    line name ns = printf "%s: %.2f (%s)" name (average ns) (show (status ns))
    average ns = fromIntegral (sum ns) / fromIntegral (length ns) :: Double

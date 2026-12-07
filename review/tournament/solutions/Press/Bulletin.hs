module Press.Bulletin where

import Data.List (find)
import Domain

findMatch :: [Match] -> Id -> Maybe Match
findMatch fixture ident = find ((== ident) . matchId) fixture

bulletin :: [Row] -> Int -> [String]
bulletin rows limit = zipWith line [1 :: Int ..] (take limit rows)
  where
    line i r = show i ++ ". " ++ team r ++ " | " ++ show (pts r)
            ++ " pts | GD " ++ show (gf r - ga r)

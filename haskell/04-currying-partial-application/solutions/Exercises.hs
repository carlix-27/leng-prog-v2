-- | Soluciones de referencia del tema 04.
module Exercises where

import Data.Char (toUpper)
import Data.List (sortBy)

double :: Int -> Int
double = (* 2)

increment :: Int -> Int
increment = (+ 1)

halve :: Double -> Double
halve = (/ 2)

isPositive :: Int -> Bool
isPositive = (> 0)

subtractFrom10 :: Int -> Int
subtractFrom10 = (10 -)

minus10 :: Int -> Int
minus10 = subtract 10

addThree :: Int -> Int -> Int -> Int
addThree x y z = x + y + z

add5 :: Int -> Int -> Int
add5 = addThree 5

add100ToAll :: [Int] -> [Int]
add100ToAll = map (addThree 50 50)

sumOfOddSquares :: [Int] -> Int
sumOfOddSquares = sum . map (^ (2 :: Int)) . filter odd

countWords :: String -> Int
countWords = length . words

shout :: String -> String
shout = unwords . map (map toUpper) . words

myFlip :: (a -> b -> c) -> b -> a -> c
myFlip f y x = f x y

myCurry :: ((a, b) -> c) -> a -> b -> c
myCurry f x y = f (x, y)

myUncurry :: (a -> b -> c) -> (a, b) -> c
myUncurry f (x, y) = f x y

suma :: Num a => [a] -> a
suma = foldl (+) 0

-- Parcial: con la lista vacía falla ("empty list").
suma1 :: Num a => [a] -> a
suma1 = foldl1 (+)

applyAll :: [a -> b] -> a -> [b]
applyAll fs x = map ($ x) fs

zipApply :: [a -> b] -> [a] -> [b]
zipApply = zipWith ($)

makeMultipliers :: [Int] -> [Int -> Int]
makeMultipliers = map (*)

tabulate :: (Int -> Int) -> Int -> Int -> [(Int, Int)]
tabulate f from to = [(x, f x) | x <- [from .. to]]

on :: (b -> b -> c) -> (a -> b) -> a -> a -> c
on op key x y = key x `op` key y

sortOnKey :: Ord b => (a -> b) -> [a] -> [a]
sortOnKey key = sortBy (compare `on` key)

countIf :: (a -> Bool) -> [a] -> Int
countIf p = length . filter p

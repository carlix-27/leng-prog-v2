-- | Soluciones de referencia del tema 02.
module Exercises where

myLength :: [a] -> Int
myLength [] = 0
myLength (_ : xs) = 1 + myLength xs

mySum :: [Int] -> Int
mySum [] = 0
mySum (x : xs) = x + mySum xs

myLast :: [a] -> Maybe a
myLast [] = Nothing
myLast [x] = Just x
myLast (_ : xs) = myLast xs

safeHead :: [a] -> Maybe a
safeHead [] = Nothing
safeHead (x : _) = Just x

-- Con `myReverse (x:xs) = myReverse xs ++ [x]` sería O(n²): cada (++)
-- recorre todo lo construido hasta ahí.
myReverse :: [a] -> [a]
myReverse = go []
  where
    go acc [] = acc
    go acc (x : xs) = go (x : acc) xs

union' :: Eq a => [a] -> [a] -> [a]
union' xs ys = xs ++ [y | y <- ys, y `notElem` xs]

intersection :: Eq a => [a] -> [a] -> [a]
intersection xs ys = [x | x <- xs, x `elem` ys]

difference :: Eq a => [a] -> [a] -> [a]
difference xs ys = [x | x <- xs, x `notElem` ys]

symmetricDifference :: Eq a => [a] -> [a] -> [a]
symmetricDifference xs ys = difference xs ys `union'` difference ys xs

-- Horner al revés: d0 + b * (d1 + b * (d2 + ...))
fromBase :: Int -> [Int] -> Int
fromBase _ [] = 0
fromBase b (d : ds) = d + b * fromBase b ds

octalToDecimal :: [Int] -> Int
octalToDecimal = fromBase 8

hexToDecimal :: [Int] -> Int
hexToDecimal = fromBase 16

insertSorted :: Ord a => a -> [a] -> [a]
insertSorted x [] = [x]
insertSorted x (y : ys)
  | x <= y = x : y : ys
  | otherwise = y : insertSorted x ys

insertionSort :: Ord a => [a] -> [a]
insertionSort [] = []
insertionSort (x : xs) = insertSorted x (insertionSort xs)

merge :: Ord a => [a] -> [a] -> [a]
merge [] ys = ys
merge xs [] = xs
merge (x : xs) (y : ys)
  | x <= y = x : merge xs (y : ys)
  | otherwise = y : merge (x : xs) ys

mergeSort :: Ord a => [a] -> [a]
mergeSort [] = []
mergeSort [x] = [x]
mergeSort xs = merge (mergeSort left) (mergeSort right)
  where
    (left, right) = splitAt (length xs `div` 2) xs

fibList :: Int -> [Integer]
fibList n = take (n + 1) (go 0 1)
  where
    go a b = a : go b (a + b) -- lista infinita; `take` corta (tema 08)

triples :: [[Int]]
triples = [[p, q, r] | p <- [1 .. 10], q <- [1 .. 10], r <- [1 .. 10]]

rightTriangles :: [[Int]]
rightTriangles = [[p, q, r] | [p, q, r] <- triples, p * p + q * q == r * r]

perimeter24 :: [[Int]]
perimeter24 = [t | t <- rightTriangles, sum t == 24]

rotate :: Int -> [a] -> [a]
rotate _ [] = []
rotate n xs = drop k xs ++ take k xs
  where
    k = n `mod` length xs

compress :: Eq a => [a] -> [(a, Int)]
compress [] = []
compress (x : xs) = (x, 1 + length same) : compress rest
  where
    (same, rest) = span (== x) xs

decompress :: [(a, Int)] -> [a]
decompress [] = []
decompress ((x, n) : rest) = replicate n x ++ decompress rest

subsets :: [a] -> [[a]]
subsets [] = [[]]
subsets (x : xs) = rest ++ map (x :) rest
  where
    rest = subsets xs

quicksort :: Ord a => [a] -> [a]
quicksort [] = []
quicksort (p : xs) = quicksort [x | x <- xs, x < p] ++ [p] ++ quicksort [x | x <- xs, x >= p]

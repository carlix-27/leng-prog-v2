-- | Soluciones de referencia del tema 03.
module Exercises where

applyTwice :: (a -> a) -> a -> a
applyTwice f x = f (f x)

applyN :: Int -> (a -> a) -> a -> a
applyN n f x
  | n <= 0 = x
  | otherwise = applyN (n - 1) f (f x)

myMap :: (a -> b) -> [a] -> [b]
myMap _ [] = []
myMap f (x : xs) = f x : myMap f xs

myFilter :: (a -> Bool) -> [a] -> [a]
myFilter _ [] = []
myFilter p (x : xs)
  | p x = x : myFilter p xs
  | otherwise = myFilter p xs

myFoldr :: (a -> b -> b) -> b -> [a] -> b
myFoldr _ z [] = z
myFoldr f z (x : xs) = f x (myFoldr f z xs)

myFoldl :: (b -> a -> b) -> b -> [a] -> b
myFoldl _ z [] = z
myFoldl f z (x : xs) = myFoldl f (f z x) xs

sumF :: [Int] -> Int
sumF = foldr (+) 0

lengthF :: [a] -> Int
lengthF = foldr (\_ n -> n + 1) 0

reverseF :: [a] -> [a]
reverseF = foldl (flip (:)) []

elemF :: Eq a => a -> [a] -> Bool
elemF y = foldr (\x found -> x == y || found) False

maximumF :: Ord a => [a] -> Maybe a
maximumF = foldr step Nothing
  where
    step x Nothing = Just x
    step x (Just m) = Just (max x m)

collatz :: Int -> [Int]
collatz 1 = [1]
collatz n
  | even n = n : collatz (n `div` 2)
  | otherwise = n : collatz (3 * n + 1)

longCollatz :: [Int]
longCollatz = filter (\n -> length (collatz n) > 10) [1 .. 100]

composeAll :: [a -> a] -> a -> a
composeAll = foldr (.) id

pipeline :: [a -> a] -> a -> a
pipeline fs x = foldl (\acc f -> f acc) x fs

myZipWith :: (a -> b -> c) -> [a] -> [b] -> [c]
myZipWith f (x : xs) (y : ys) = f x y : myZipWith f xs ys
myZipWith _ _ _ = []

myTakeWhile :: (a -> Bool) -> [a] -> [a]
myTakeWhile _ [] = []
myTakeWhile p (x : xs)
  | p x = x : myTakeWhile p xs
  | otherwise = []

myDropWhile :: (a -> Bool) -> [a] -> [a]
myDropWhile _ [] = []
myDropWhile p (x : xs)
  | p x = myDropWhile p xs
  | otherwise = x : xs

-- `(||)` no evalúa su segundo argumento si el primero es True, así que foldr
-- corta apenas encuentra un elemento. foldl, en cambio, necesita llegar al
-- final de la lista antes de devolver algo.
anyF :: (a -> Bool) -> [a] -> Bool
anyF p = foldr (\x rest -> p x || rest) False

findF :: (a -> Bool) -> [a] -> Maybe a
findF p = foldr (\x rest -> if p x then Just x else rest) Nothing

partitionF :: (a -> Bool) -> [a] -> ([a], [a])
partitionF p = foldr step ([], [])
  where
    step x (yes, no)
      | p x = (x : yes, no)
      | otherwise = (yes, x : no)

mapMaybeF :: (a -> Maybe b) -> [a] -> [b]
mapMaybeF f = foldr step []
  where
    step x acc = case f x of
      Just y -> y : acc
      Nothing -> acc

myScanl :: (b -> a -> b) -> b -> [a] -> [b]
myScanl _ z [] = [z]
myScanl f z (x : xs) = z : myScanl f (f z x) xs

runningMax :: [Int] -> [Int]
runningMax [] = []
runningMax (x : xs) = myScanl max x xs

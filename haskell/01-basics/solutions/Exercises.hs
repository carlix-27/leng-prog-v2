-- | Soluciones de referencia del tema 01.
module Exercises where

square :: Double -> Double
square x = x * x

average3 :: Double -> Double -> Double -> Double
average3 a b c = (a + b + c) / 3

absolute :: Int -> Int
absolute n = if n < 0 then negate n else n

sign :: Int -> Int
sign n
  | n < 0 = -1
  | n == 0 = 0
  | otherwise = 1

isLeapYear :: Int -> Bool
isLeapYear y = (y `mod` 4 == 0 && y `mod` 100 /= 0) || y `mod` 400 == 0

factorial :: Integer -> Integer
factorial 0 = 1
factorial n = n * factorial (n - 1)

fib :: Int -> Integer
fib 0 = 0
fib 1 = 1
fib n = fib (n - 1) + fib (n - 2)

roots :: Double -> Double -> Double -> Maybe (Double, Double)
roots a b c
  | delta < 0 = Nothing
  | otherwise = Just ((-b - r) / (2 * a), (-b + r) / (2 * a))
  where
    delta = b * b - 4 * a * c
    r = sqrt delta

bmiCategory :: Double -> Double -> String
bmiCategory weight height
  | bmi < 18.5 = "bajo peso"
  | bmi < 25 = "normal"
  | bmi < 30 = "sobrepeso"
  | otherwise = "obesidad"
  where
    bmi = weight / height ^ 2

swapPair :: (a, b) -> (b, a)
swapPair (x, y) = (y, x)

addVectors :: (Double, Double) -> (Double, Double) -> (Double, Double)
addVectors (x1, y1) (x2, y2) = (x1 + x2, y1 + y2)

first3 :: (a, b, c) -> a
first3 (x, _, _) = x

euclid :: Int -> Int -> Int
euclid a 0 = a
euclid a b = euclid b (a `mod` b)

-- `half` se calcula una vez; escribir `power x (n `div` 2) * power x (n `div` 2)`
-- duplicaría el trabajo en cada nivel (de O(log n) a O(n) llamadas).
power :: Integer -> Int -> Integer
power _ 0 = 1
power x n
  | even n = half * half
  | otherwise = x * power x (n - 1)
  where
    half = power x (n `div` 2)

collatzSteps :: Int -> Int
collatzSteps 1 = 0
collatzSteps n
  | even n = 1 + collatzSteps (n `div` 2)
  | otherwise = 1 + collatzSteps (3 * n + 1)

classifyTriangle :: Int -> Int -> Int -> String
classifyTriangle a b c
  | a <= 0 || b <= 0 || c <= 0 = "invalido"
  | a + b <= c || a + c <= b || b + c <= a = "invalido"
  | a == b && b == c = "equilatero"
  | a == b || b == c || a == c = "isosceles"
  | otherwise = "escaleno"

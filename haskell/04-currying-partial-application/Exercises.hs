-- | # 04 · Currificación y aplicación parcial
--
-- En Haskell toda función recibe **un** argumento. @a -> b -> c@ es
-- @a -> (b -> c)@: recibe un @a@ y devuelve una función.
module Exercises where

import Data.Char (toUpper)
import Data.List (sortBy)

-- ── Ejercicio 1 ★ ──────────────────────────────────────────────────────────
-- Definí cada función **sin nombrar el argumento** (estilo *point-free*),
-- con una sección o una aplicación parcial. Por ejemplo, @double = (* 2)@.

double :: Int -> Int
double = undefined

increment :: Int -> Int
increment = undefined

-- | @halve 5 == 2.5@
halve :: Double -> Double
halve = undefined

isPositive :: Int -> Bool
isPositive = undefined

-- | @10 - x@. Ojo: @(- 10)@ NO es una sección (es el número -10).
subtractFrom10 :: Int -> Int
subtractFrom10 = undefined

-- | @x - 10@. Pista: @subtract@.
minus10 :: Int -> Int
minus10 = undefined

-- ── Ejercicio 2 ★ ──────────────────────────────────────────────────────────
addThree :: Int -> Int -> Int -> Int
addThree x y z = x + y + z

-- | @addThree@ con el primer argumento fijo en 5 (aplicación parcial).
add5 :: Int -> Int -> Int
add5 = undefined

-- | Sumale 100 a cada elemento usando @map@ y una aplicación parcial de @addThree@.
add100ToAll :: [Int] -> [Int]
add100ToAll = undefined

-- ── Ejercicio 3 ★★ ─────────────────────────────────────────────────────────
-- Point-free con composición @(.)@.

-- | Suma de los cuadrados de los impares.
sumOfOddSquares :: [Int] -> Int
sumOfOddSquares = undefined

-- | Cantidad de palabras.
countWords :: String -> Int
countWords = undefined

-- | Las palabras en mayúsculas, separadas por un espacio: @shout "hola  mundo" == "HOLA MUNDO"@.
shout :: String -> String
shout = undefined

-- ── Ejercicio 4 ★★ ─────────────────────────────────────────────────────────
-- Reimplementá estas funciones del Prelude.

-- | @myFlip (-) 1 10 == 9@
myFlip :: (a -> b -> c) -> b -> a -> c
myFlip = undefined

-- | De una función sobre pares a una currificada.
myCurry :: ((a, b) -> c) -> a -> b -> c
myCurry = undefined

-- | De una currificada a una sobre pares: @myUncurry (+) (3, 4) == 7@.
myUncurry :: (a -> b -> c) -> (a, b) -> c
myUncurry = undefined

-- ── Ejercicio 5 ★★ ─────────────────────────────────────────────────────────
-- | Suma con @foldl@ en estilo point-free (Guía 9, ej. 12).
suma :: Num a => [a] -> a
suma = undefined

-- | La misma suma con @foldl1@. ¿Qué pasa con la lista vacía?
suma1 :: Num a => [a] -> a
suma1 = undefined

-- ── Ejercicio 6 ★★ ─────────────────────────────────────────────────────────
-- | Aplicá cada función al mismo valor: @applyAll [(+1), (*2)] 5 == [6, 10]@.
-- Pista: la sección @($ x)@.
applyAll :: [a -> b] -> a -> [b]
applyAll = undefined

-- | Aplicá la i-ésima función al i-ésimo valor.
zipApply :: [a -> b] -> [a] -> [b]
zipApply = undefined

-- ── Ejercicio 7 ★★★ ────────────────────────────────────────────────────────
-- | Una función "multiplicar por n" para cada @n@:
-- @map ($ 10) (makeMultipliers [1,2,3]) == [10,20,30]@.
makeMultipliers :: [Int] -> [Int -> Int]
makeMultipliers = undefined

-- | Tabla de valores de @f@ en el rango cerrado @[from, to]@.
tabulate :: (Int -> Int) -> Int -> Int -> [(Int, Int)]
tabulate = undefined

-- ── Ejercicio 8 ★★★ ────────────────────────────────────────────────────────
-- | @on op key@ compara a través de una clave:
-- @(on (==) length) "ab" "xy" == True@.
on :: (b -> b -> c) -> (a -> b) -> a -> a -> c
on = undefined

-- | Ordená con una clave usando @sortBy@, @compare@ y tu @on@.
-- Es estable: ante empate, se conserva el orden original.
sortOnKey :: Ord b => (a -> b) -> [a] -> [a]
sortOnKey = undefined

-- ── Ejercicio 9 ★★★ ────────────────────────────────────────────────────────
-- | Un "contador de ocurrencias" configurable: dado un predicado, devuelve una
-- función que cuenta los elementos que lo cumplen.
-- @countIf even [1..10] == 5@; @map (countIf (> 2)) [[1,5],[3,4,1]] == [1,2]@.
countIf :: (a -> Bool) -> [a] -> Int
countIf = undefined

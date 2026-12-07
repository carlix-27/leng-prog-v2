-- | # 03 · Funciones de orden superior
--
-- Funciones que reciben o devuelven funciones: @map@, @filter@, folds, @($)@
-- y composición @(.)@.
module Exercises where

-- ── Ejercicio 1 ★ ──────────────────────────────────────────────────────────
-- | Aplicá @f@ dos veces: @applyTwice (+3) 10 == 16@.
applyTwice :: (a -> a) -> a -> a
applyTwice = undefined

-- | Aplicá @f@ @n@ veces (con @n <= 0@, ninguna).
applyN :: Int -> (a -> a) -> a -> a
applyN = undefined

-- ── Ejercicio 2 ★ ──────────────────────────────────────────────────────────
-- | @map@ sin usar @map@ (Guía 9, ej. 8).
myMap :: (a -> b) -> [a] -> [b]
myMap = undefined

myFilter :: (a -> Bool) -> [a] -> [a]
myFilter = undefined

-- ── Ejercicio 3 ★ ──────────────────────────────────────────────────────────
-- | @myFoldr f z [x1, x2, x3] == f x1 (f x2 (f x3 z))@
myFoldr :: (a -> b -> b) -> b -> [a] -> b
myFoldr = undefined

-- | @myFoldl f z [x1, x2, x3] == f (f (f z x1) x2) x3@
myFoldl :: (b -> a -> b) -> b -> [a] -> b
myFoldl = undefined

-- ── Ejercicio 4 ★★ ─────────────────────────────────────────────────────────
-- Definí cada una con un **fold**, sin recursión explícita.

sumF :: [Int] -> Int
sumF = undefined

lengthF :: [a] -> Int
lengthF = undefined

-- | Con @foldl@ y un acumulador.
reverseF :: [a] -> [a]
reverseF = undefined

-- | @elem@ con un fold (Guía 9, ej. 11).
elemF :: Eq a => a -> [a] -> Bool
elemF = undefined

-- | El máximo, o 'Nothing' con la lista vacía.
maximumF :: Ord a => [a] -> Maybe a
maximumF = undefined

-- ── Ejercicio 5 ★★ ─────────────────────────────────────────────────────────
-- | **Secuencia de Collatz** (Guía 9, ej. 9): @collatz 6 == [6,3,10,5,16,8,4,2,1]@.
collatz :: Int -> [Int]
collatz = undefined

-- | Los números del 1 al 100 cuya secuencia tiene **más de 10** elementos.
-- Con @filter@ y una lambda o una sección.
longCollatz :: [Int]
longCollatz = undefined

-- ── Ejercicio 6 ★★ ─────────────────────────────────────────────────────────
-- | Componé una lista de funciones: la **primera** de la lista se aplica
-- **última**, como @(.)@. @composeAll [(+1), (*2)] 5 == 11@.
-- Pista: @foldr (.) id@.
composeAll :: [a -> a] -> a -> a
composeAll = undefined

-- | Aplicá las funciones **en el orden de la lista**:
-- @pipeline [(+1), (*2)] 5 == 12@.
pipeline :: [a -> a] -> a -> a
pipeline = undefined

-- ── Ejercicio 7 ★★ ─────────────────────────────────────────────────────────
myZipWith :: (a -> b -> c) -> [a] -> [b] -> [c]
myZipWith = undefined

myTakeWhile :: (a -> Bool) -> [a] -> [a]
myTakeWhile = undefined

myDropWhile :: (a -> Bool) -> [a] -> [a]
myDropWhile = undefined

-- ── Ejercicio 8 ★★★ ────────────────────────────────────────────────────────
-- | @any@ con @foldr@. Tiene que **terminar con listas infinitas** cuando
-- encuentra un elemento: @anyF even [1..] == True@. ¿Por qué con @foldl@ no
-- terminaría?
anyF :: (a -> Bool) -> [a] -> Bool
anyF = undefined

-- | El primer elemento que cumple @p@, con @foldr@ (también perezoso).
findF :: (a -> Bool) -> [a] -> Maybe a
findF = undefined

-- ── Ejercicio 9 ★★★ ────────────────────────────────────────────────────────
-- | Separá en (los que cumplen, los que no), en **una sola pasada** con @foldr@.
partitionF :: (a -> Bool) -> [a] -> ([a], [a])
partitionF = undefined

-- | Aplicá @f@ y quedate con los @Just@:
-- @mapMaybeF (\x -> if x > 0 then Just (x * 10) else Nothing) [1,-2,3] == [10,30]@.
mapMaybeF :: (a -> Maybe b) -> [a] -> [b]
mapMaybeF = undefined

-- ── Ejercicio 10 ★★★ ───────────────────────────────────────────────────────
-- | Como @foldl@, pero devolviendo **todos** los acumulados intermedios:
-- @myScanl (+) 0 [1,2,3] == [0,1,3,6]@.
myScanl :: (b -> a -> b) -> b -> [a] -> [b]
myScanl = undefined

-- | El máximo visto hasta cada posición: @runningMax [3,1,4,1,5] == [3,3,4,4,5]@.
runningMax :: [Int] -> [Int]
runningMax = undefined

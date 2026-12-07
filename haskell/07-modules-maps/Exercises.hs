-- | # 07 · Módulos y @Data.Map@
--
-- Este archivo tiene los ejercicios sueltos. Los ejercicios 3, 4 y 9 son
-- **módulos propios**, en sus archivos: 'Caesar.hs', 'Distances.hs' e
-- 'Inventory.hs'.
module Exercises where

import Data.List (group, isPrefixOf, sort, sortBy, tails)
import Data.Map (Map)
import qualified Data.Map as Map

-- ── Ejercicio 1 ★ ──────────────────────────────────────────────────────────
-- | Frecuencia de palabras con @words@, @sort@ y @group@ de "Data.List"
-- (Guía 10, ej. 1), ordenada alfabéticamente:
-- @wordFrequencies "ab aa bb aa cc ab aa" == [("aa",3),("ab",2),("bb",1),("cc",1)]@
wordFrequencies :: String -> [(String, Int)]
wordFrequencies = undefined

-- ── Ejercicio 2 ★ ──────────────────────────────────────────────────────────
-- | ¿@xs@ aparece **contigua** dentro de @ys@? Con @tails@ e @isPrefixOf@
-- (Guía 10, ej. 2): @isSublist [2,3] [1,2,3,4,5]@ sí, @isSublist [1,3] [1,2,3,4,5]@ no.
isSublist :: Eq a => [a] -> [a] -> Bool
isSublist = undefined

-- Ejercicio 3 → Caesar.hs     Ejercicio 4 → Distances.hs

-- ── Ejercicio 5 ★★ ─────────────────────────────────────────────────────────
-- | Conteo de palabras en un 'Map' con @Map.insertWith@ (clase Haskell-05).
wordCount :: String -> Map String Int
wordCount = undefined

-- | Las @n@ palabras más frecuentes: por cantidad descendente y, ante
-- empate, alfabéticamente.
mostFrequent :: Int -> String -> [(String, Int)]
mostFrequent = undefined

-- ── Ejercicio 6 ★★ ─────────────────────────────────────────────────────────
-- | Promedio por estudiante. Acumulá (suma, cantidad) con
-- @Map.fromListWith@ y dividí al final con @Map.map@.
averages :: [(String, Double)] -> Map String Double
averages = undefined

-- ── Ejercicio 7 ★★★ ────────────────────────────────────────────────────────
-- | Invertí un mapa: de cada valor, las claves que lo tienen (en orden ascendente).
-- @invertMap (Map.fromList [("ana",7),("leo",9),("bea",7)]) == Map.fromList [(7,["ana","bea"]),(9,["leo"])]@
invertMap :: (Ord k, Ord v) => Map k v -> Map v [k]
invertMap = undefined

-- ── Ejercicio 8 ★★★ ────────────────────────────────────────────────────────
-- | Agrupá por una clave calculada, conservando el orden original dentro de
-- cada grupo: @groupByKey length ["aa","b","cc"] == Map.fromList [(1,["b"]),(2,["aa","cc"])]@
groupByKey :: Ord k => (a -> k) -> [a] -> Map k [a]
groupByKey = undefined

-- Ejercicio 9 → Inventory.hs

-- ── Ejercicio 10 ★★★ ───────────────────────────────────────────────────────
-- | Uní los stocks de dos sucursales sumando las cantidades (@Map.unionWith@).
mergeStocks :: Map String Int -> Map String Int -> Map String Int
mergeStocks = undefined

-- | Los productos con stock **menor** que el umbral, en orden alfabético.
lowStock :: Int -> Map String Int -> [String]
lowStock = undefined

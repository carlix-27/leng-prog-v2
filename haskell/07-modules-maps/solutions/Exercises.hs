-- | Soluciones de referencia del tema 07 (ejercicios sueltos).
module Exercises where

import Data.List (group, isPrefixOf, sort, sortBy, tails)
import Data.Map (Map)
import qualified Data.Map as Map

wordFrequencies :: String -> [(String, Int)]
wordFrequencies = map (\ws -> (head' ws, length ws)) . group . sort . words
  where
    -- `group` nunca devuelve grupos vacíos, pero así evitamos el `head` parcial.
    head' (w : _) = w
    head' [] = ""

isSublist :: Eq a => [a] -> [a] -> Bool
isSublist xs ys = any (xs `isPrefixOf`) (tails ys)

wordCount :: String -> Map String Int
wordCount = foldr (\w m -> Map.insertWith (+) w 1 m) Map.empty . words

mostFrequent :: Int -> String -> [(String, Int)]
mostFrequent n = take n . sortBy byCount . Map.toList . wordCount
  where
    byCount (w1, c1) (w2, c2) = compare c2 c1 <> compare w1 w2

averages :: [(String, Double)] -> Map String Double
averages grades = Map.map (\(total, count) -> total / count) sums
  where
    sums = Map.fromListWith add [(name, (g, 1)) | (name, g) <- grades]
    add (t1, c1) (t2, c2) = (t1 + t2, c1 + c2)

invertMap :: (Ord k, Ord v) => Map k v -> Map v [k]
invertMap m = Map.map sort (Map.fromListWith (++) [(v, [k]) | (k, v) <- Map.toList m])

-- fromListWith combina como `f nuevo viejo`: con (flip (++)) los elementos
-- quedan en el orden original.
groupByKey :: Ord k => (a -> k) -> [a] -> Map k [a]
groupByKey key xs = Map.fromListWith (flip (++)) [(key x, [x]) | x <- xs]

mergeStocks :: Map String Int -> Map String Int -> Map String Int
mergeStocks = Map.unionWith (+)

lowStock :: Int -> Map String Int -> [String]
lowStock threshold = Map.keys . Map.filter (< threshold)

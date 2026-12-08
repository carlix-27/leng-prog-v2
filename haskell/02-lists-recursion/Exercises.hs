-- | # 02 · Listas y recursión
--
-- Pattern matching sobre listas (@[]@ y @x:xs@), recursión y listas por
-- comprensión. Salvo que se indique, resolvé con recursión explícita, sin
-- @length@, @sum@, @reverse@, @last@, etc.
module Exercises where

-- ── Ejercicio 1 ★ ──────────────────────────────────────────────────────────
myLength :: [a] -> Int
myLength [] = 0
myLength _:xs = 1 + myLength xs 

mySum :: [Int] -> Int
mySum [] = 0

-- | El último elemento, o 'Nothing' si la lista está vacía.
myLast :: [a] -> Maybe a
myLast = undefined

-- ── Ejercicio 2 ★ ──────────────────────────────────────────────────────────
safeHead :: [a] -> Maybe a
safeHead = undefined

-- | Invertí con un **acumulador** (función auxiliar), en O(n).
myReverse :: [a] -> [a]
myReverse = undefined

-- ── Ejercicio 3 ★ ──────────────────────────────────────────────────────────
-- Conjuntos como listas sin repetidos (Guía 8, ejercicios 1 a 4). Respetá el
-- orden: primero los elementos de la primera lista, en su orden.

-- | @union' [1,2,3] [3,4] == [1,2,3,4]@
union' :: Eq a => [a] -> [a] -> [a]
union' = undefined

-- | @intersection [1,2,3] [3,1,5] == [1,3]@
intersection :: Eq a => [a] -> [a] -> [a]
intersection = undefined

-- | A - B: los de A que no están en B.
difference :: Eq a => [a] -> [a] -> [a]
difference = undefined

-- | (A - B) ∪ (B - A)
symmetricDifference :: Eq a => [a] -> [a] -> [a]
symmetricDifference = undefined

-- ── Ejercicio 4 ★★ ─────────────────────────────────────────────────────────
-- | **Número en base @b@** con los dígitos menos significativos primero
-- (Guía 8, ejercicios 5 a 7): @fromBase 8 [7,2,1] == 87@.
--
-- Ojo: la guía dice 79, pero es un error de cuenta. 7·8⁰ + 2·8¹ + 1·8² es
-- 7 + 16 + 64 = 87.
fromBase :: Int -> [Int] -> Int
fromBase = undefined

octalToDecimal :: [Int] -> Int
octalToDecimal = undefined

-- | Los dígitos hexadecimales van de 0 a 15: @hexToDecimal [15, 15] == 255@.
hexToDecimal :: [Int] -> Int
hexToDecimal = undefined

-- ── Ejercicio 5 ★★ ─────────────────────────────────────────────────────────
-- | Insertá en una lista ordenada (Guía 8, ej. 9):
-- @insertSorted 3 [1,2,5,7] == [1,2,3,5,7]@.
insertSorted :: Ord a => a -> [a] -> [a]
insertSorted = undefined

-- | Ordenamiento por inserción usando @insertSorted@ (Guía 8, ej. 10).
insertionSort :: Ord a => [a] -> [a]
insertionSort = undefined

-- ── Ejercicio 6 ★★ ─────────────────────────────────────────────────────────
-- | Merge de dos listas ordenadas (Guía 8, ej. 11).
merge :: Ord a => [a] -> [a] -> [a]
merge = undefined

-- | Merge sort: partí la lista al medio (@splitAt@), ordená cada mitad y combiná.
mergeSort :: Ord a => [a] -> [a]
mergeSort = undefined

-- ── Ejercicio 7 ★★ ─────────────────────────────────────────────────────────
-- | Fibonacci como lista hasta @f(n)@ inclusive (Guía 8, ej. 12):
-- @fibList 6 == [0,1,1,2,3,5,8]@. Para @n = 0@, @[0]@.
fibList :: Int -> [Integer]
fibList = undefined

-- ── Ejercicio 8 ★★ ─────────────────────────────────────────────────────────
-- Listas por comprensión (Guía 9, ejercicios 1 a 3). Generá @p@, @q@ y @r@
-- en ese orden, cada uno de 1 a 10.

-- | Todas las ternas @[p, q, r]@ con @p, q, r ≤ 10@.
triples :: [[Int]]
triples = undefined

-- | Las que forman un triángulo rectángulo: @p² + q² == r²@ (en enteros, sin @sqrt@).
rightTriangles :: [[Int]]
rightTriangles = undefined

-- | Las rectángulas con perímetro 24.
perimeter24 :: [[Int]]
perimeter24 = undefined

-- ── Ejercicio 9 ★★★ ────────────────────────────────────────────────────────
-- | **Rotar a la izquierda** (Guía 9, ej. 4):
-- @rotate 3 "abcdefghijklmnop" == "defghijklmnopabc"@. Si @n@ es mayor que
-- la longitud, rotá @n `mod` longitud@. La lista vacía queda igual.
rotate :: Int -> [a] -> [a]
rotate = undefined

-- ── Ejercicio 10 ★★★ ───────────────────────────────────────────────────────
-- | **Compresión por corridas**: @compress "aaabccaa" == [('a',3),('b',1),('c',2),('a',2)]@.
compress :: Eq a => [a] -> [(a, Int)]
compress = undefined

-- | La inversa: @decompress (compress xs) == xs@.
decompress :: [(a, Int)] -> [a]
decompress = undefined

-- ── Ejercicio 11 ★★★ ───────────────────────────────────────────────────────
-- | Todos los subconjuntos, en este orden: los que **no** usan la cabeza y
-- después los que sí. @subsets [1,2] == [[],[2],[1],[1,2]]@.
subsets :: [a] -> [[a]]
subsets = undefined

-- | Quicksort: el pivote es la cabeza; con listas por comprensión, los
-- menores a la izquierda y los mayores o iguales a la derecha.
quicksort :: Ord a => [a] -> [a]
quicksort = undefined

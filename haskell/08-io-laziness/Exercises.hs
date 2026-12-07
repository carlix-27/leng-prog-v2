-- | # 08 · Entrada/salida y evaluación perezosa
--
-- Acciones de @IO@, notación @do@, archivos y argumentos, @Either@ con @do@,
-- y listas infinitas. Patrón para todo el tema: **la lógica en funciones
-- puras, los efectos en una capa fina de IO**.
module Exercises where

import Data.Char (isSpace)
import System.IO (readFile')
import Text.Read (readMaybe)

-- ── Ejercicio 1 ★ ──────────────────────────────────────────────────────────
-- | El mensaje del ejercicio de la clase: @greeting "Ana" 25 == "Hi Ana, you are 25 years old!"@
greeting :: String -> Int -> String
greeting = undefined

-- | Preguntá el nombre y la edad (con @getLine@) e imprimí el saludo. Si la
-- edad no es un número, imprimí @"Edad invalida"@. Probala a mano en GHCi:
-- @stack exec -- ghci Exercises.hs@ y después @greetUser@.
greetUser :: IO ()
greetUser = undefined

-- ── Ejercicio 2 ★ ──────────────────────────────────────────────────────────
-- | Numerá las líneas desde @start@: @numberLines 1 ["a","b"] == ["1: a","2: b"]@.
numberLines :: Int -> [String] -> [String]
numberLines = undefined

-- ── Ejercicio 3 ★★ ─────────────────────────────────────────────────────────
-- | Leé el archivo y devolvé su contenido invertido. Como en el ejemplo
-- @readReversed@ de la clase, hace falta @return@ (o @pure@) para meter el
-- resultado puro en @IO@.
reverseFile :: FilePath -> IO String
reverseFile = undefined

countLinesIn :: FilePath -> IO Int
countLinesIn = undefined

-- ── Ejercicio 4 ★★ ─────────────────────────────────────────────────────────
-- | **wordcount** (ejercicio de la clase): la cantidad de palabras de cada
-- archivo, en orden. Pista: @mapM@ (o @forM@) recorre una lista ejecutando
-- una acción por elemento.
wordCounts :: [FilePath] -> IO [(FilePath, Int)]
wordCounts = undefined

-- | La parte pura: @formatCounts [("a.txt", 10)] == ["a.txt: 10"]@.
-- 'Main.hs' junta las dos con @getArgs@.
formatCounts :: [(FilePath, Int)] -> [String]
formatCounts = undefined

-- ── Ejercicio 5 ★★ ─────────────────────────────────────────────────────────
-- | Un número por línea (ignorá las líneas en blanco y los espacios de los
-- bordes). Error con el número de línea (desde 1, contando las vacías):
-- @Left "linea 2: 'abc' no es un numero"@.
parseNumbers :: String -> Either String [Int]
parseNumbers = undefined

-- | Leé el archivo y sumá sus números.
sumFile :: FilePath -> IO (Either String Int)
sumFile = undefined

-- ── Ejercicio 6 ★★ ─────────────────────────────────────────────────────────
-- Listas **infinitas**: existen porque nada se evalúa hasta que se necesita.

-- | Todos los primos (criba con listas por comprensión o @filter@).
primes :: [Int]
primes = undefined

-- | Los primeros @n@ primos mayores que @k@.
firstPrimesOver :: Int -> Int -> [Int]
firstPrimesOver = undefined

-- | Fibonacci definida **en términos de sí misma**: @fibs = 0 : 1 : zipWith (+) fibs (tail fibs)@
-- (o una variante sin @tail@).
fibs :: [Integer]
fibs = undefined

-- | @[1, 2, 4, 8, …]@ con @iterate@.
powersOf2 :: [Integer]
powersOf2 = undefined

-- | Los primeros @n@ elementos repitiendo @xs@ en ciclo:
-- @cycleTake 5 "ab" == "ababa"@. Con @xs@ vacía, @[]@ (@cycle []@ es un error).
cycleTake :: Int -> [a] -> [a]
cycleTake = undefined

-- ── Ejercicio 7 ★★★ ────────────────────────────────────────────────────────
-- | Numerá las líneas del archivo **sobrescribiéndolo**.
--
-- Trampa: @readFile@ es perezoso y deja el archivo abierto hasta terminar de
-- leerlo. Si escribís el mismo archivo antes, el resultado es
-- @resource busy (file is locked)@. Usá @readFile'@ (estricto).
numberFileInPlace :: FilePath -> IO ()
numberFileInPlace = undefined

-- ── Ejercicio 8 ★★★ ────────────────────────────────────────────────────────
-- | El núcleo puro de un programa para @main = interact runningTotals@. Cada
-- línea con un número produce @"10 (total 10)"@ y cada línea inválida
-- produce @"ignorado: x"@. La salida termina en salto de línea (@unlines@).
-- @runningTotals "10\n5\nx\n-3\n" == "10 (total 10)\n5 (total 15)\nignorado: x\n-3 (total 12)\n"@
runningTotals :: String -> String
runningTotals = undefined

-- ── Ejercicio 9 ★★★ ────────────────────────────────────────────────────────
-- | @Left "no es un numero: x"@ si no parsea.
parseInt :: String -> Either String Int
parseInt = undefined

-- | Usá notación @do@ **sobre 'Either'**: cada @<-@ corta en el primer @Left@.
-- Divisor 0 → @Left "division por cero"@.
parseAndDivide :: String -> String -> Either String Int
parseAndDivide = undefined

-- | Sumá todos o devolvé el primer error. Pista: @mapM parseInt@.
sumAll :: [String] -> Either String Int
sumAll = undefined

-- ── Ejercicio 10 ★★★ ───────────────────────────────────────────────────────
-- | Agregá una línea al final del archivo (@appendFile@), creándolo si no existe.
appendLog :: FilePath -> String -> IO ()
appendLog = undefined

-- | Las últimas @n@ líneas del archivo.
lastLines :: Int -> FilePath -> IO [String]
lastLines = undefined

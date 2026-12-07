-- | Soluciones de referencia del tema 08.
module Exercises where

import Data.Char (isSpace)
import System.IO (readFile')
import Text.Read (readMaybe)

greeting :: String -> Int -> String
greeting name age = "Hi " ++ name ++ ", you are " ++ show age ++ " years old!"

greetUser :: IO ()
greetUser = do
  putStrLn "Nombre?"
  name <- getLine
  putStrLn "Edad?"
  ageText <- getLine
  case readMaybe ageText of
    Just age -> putStrLn (greeting name age)
    Nothing -> putStrLn "Edad invalida"

numberLines :: Int -> [String] -> [String]
numberLines start = zipWith (\n line -> show n ++ ": " ++ line) [start ..]

reverseFile :: FilePath -> IO String
reverseFile path = do
  content <- readFile path
  return (reverse content)

countLinesIn :: FilePath -> IO Int
countLinesIn path = length . lines <$> readFile path

wordCounts :: [FilePath] -> IO [(FilePath, Int)]
wordCounts paths = mapM count paths
  where
    count path = do
      content <- readFile path
      return (path, length (words content))

formatCounts :: [(FilePath, Int)] -> [String]
formatCounts = map (\(path, n) -> path ++ ": " ++ show n)

trim :: String -> String
trim = dropWhileEnd' isSpace . dropWhile isSpace
  where
    dropWhileEnd' p = reverse . dropWhile p . reverse

parseNumbers :: String -> Either String [Int]
parseNumbers text = mapM parseLine [(i, trim l) | (i, l) <- zip [1 :: Int ..] (lines text), not (all isSpace l)]
  where
    parseLine (i, l) = case readMaybe l of
      Just n -> Right n
      Nothing -> Left ("linea " ++ show i ++ ": '" ++ l ++ "' no es un numero")

sumFile :: FilePath -> IO (Either String Int)
sumFile path = do
  content <- readFile path
  return (sum <$> parseNumbers content)

-- Cada candidato se prueba sólo contra los primos hasta su raíz.
primes :: [Int]
primes = 2 : filter isPrime [3, 5 ..]
  where
    isPrime n = all (\p -> n `mod` p /= 0) (takeWhile (\p -> p * p <= n) primes)

firstPrimesOver :: Int -> Int -> [Int]
firstPrimesOver k n = take n (dropWhile (<= k) primes)

fibs :: [Integer]
fibs = 0 : 1 : zipWith (+) fibs (drop 1 fibs)

powersOf2 :: [Integer]
powersOf2 = iterate (* 2) 1

cycleTake :: Int -> [a] -> [a]
cycleTake _ [] = []
cycleTake n xs = take n (cycle xs)

-- readFile' lee todo y cierra el archivo antes de seguir.
numberFileInPlace :: FilePath -> IO ()
numberFileInPlace path = do
  content <- readFile' path
  writeFile path (unlines (numberLines 1 (lines content)))

runningTotals :: String -> String
runningTotals = unlines . go 0 . lines
  where
    go _ [] = []
    go total (l : ls) = case readMaybe l :: Maybe Int of
      Just n -> (show n ++ " (total " ++ show (total + n) ++ ")") : go (total + n) ls
      Nothing -> ("ignorado: " ++ l) : go total ls

parseInt :: String -> Either String Int
parseInt s = maybe (Left ("no es un numero: " ++ s)) Right (readMaybe s)

parseAndDivide :: String -> String -> Either String Int
parseAndDivide a b = do
  x <- parseInt a
  y <- parseInt b
  if y == 0 then Left "division por cero" else Right (x `div` y)

sumAll :: [String] -> Either String Int
sumAll xs = sum <$> mapM parseInt xs

appendLog :: FilePath -> String -> IO ()
appendLog path line = appendFile path (line ++ "\n")

lastLines :: Int -> FilePath -> IO [String]
lastLines n path = do
  content <- readFile' path
  let ls = lines content
  return (drop (length ls - n) ls)

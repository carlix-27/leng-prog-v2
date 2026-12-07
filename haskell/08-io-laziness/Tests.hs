import Exercises
import System.Directory (createDirectoryIfMissing, doesFileExist, getTemporaryDirectory, removeFile)
import System.FilePath ((</>))
import System.IO (readFile')
import TestKit

main :: IO ()
main = do
  tmp <- getTemporaryDirectory
  let dir = tmp </> "leng-prog-haskell-08"
      one = dir </> "uno.txt"
      two = dir </> "dos.txt"
      numbers = dir </> "numeros.txt"
      bad = dir </> "malo.txt"
      inPlace = dir </> "numerar.txt"
      logFile = dir </> "log.txt"
  createDirectoryIfMissing True dir
  writeFile one "hola mundo\ncomo va\n"
  writeFile two "uno\n"
  writeFile numbers "10\n20\n\n  5 \n"
  writeFile bad "1\nabc\n"
  writeFile inPlace "a\nb\n"
  exists <- doesFileExist logFile
  if exists then removeFile logFile else pure ()
  runTests
    [ ( "ej1 greeting"
      , [ check "greeting" "Hi Ana, you are 25 years old!" (greeting "Ana" 25)
        ]
      )
    , ( "ej2 numberLines"
      , [ check "desde 1" ["1: a", "2: b"] (numberLines 1 ["a", "b"])
        , check "desde 0" ["0: x"] (numberLines 0 ["x"])
        , check "vacía" [] (numberLines 1 [])
        ]
      )
    , ( "ej3 reverseFile, countLinesIn"
      , [ checkIO "reverseFile" "\nonu" (reverseFile two)
        , checkIO "countLinesIn" 2 (countLinesIn one)
        ]
      )
    , ( "ej4 wordCounts, formatCounts"
      , [ checkIO "wordCounts" [(one, 4), (two, 1)] (wordCounts [one, two])
        , checkIO "wordCounts []" [] (wordCounts [])
        , check "formatCounts" ["file1.txt: 10", "file2.txt: 20"] (formatCounts [("file1.txt", 10), ("file2.txt", 20)])
        ]
      )
    , ( "ej5 parseNumbers, sumFile"
      , [ check "parseNumbers" (Right [1, 2, 3]) (parseNumbers "1\n 2\n\n3 \n")
        , check "parseNumbers error" (Left "linea 3: 'abc' no es un numero") (parseNumbers "1\n\nabc\n4")
        , checkIO "sumFile" (Right 35) (sumFile numbers)
        , checkIO "sumFile error" (Left "linea 2: 'abc' no es un numero") (sumFile bad)
        ]
      )
    , ( "ej6 listas infinitas"
      , [ check "take 10 primes" [2, 3, 5, 7, 11, 13, 17, 19, 23, 29] (take 10 primes)
        , check "primes !! 999" 7919 (primes !! 999)
        , check "firstPrimesOver 100 3" [101, 103, 107] (firstPrimesOver 100 3)
        , check "take 10 fibs" [0, 1, 1, 2, 3, 5, 8, 13, 21, 34] (take 10 fibs)
        , check "fibs !! 100" 354224848179261915075 (fibs !! 100)
        , check "powersOf2 < 1000" [1, 2, 4, 8, 16, 32, 64, 128, 256, 512] (takeWhile (< 1000) powersOf2)
        , check "cycleTake" "ababa" (cycleTake 5 "ab")
        , check "cycleTake []" "" (cycleTake 3 "")
        ]
      )
    , ( "ej7 numberFileInPlace"
      , [ checkIO "numera en el lugar" "1: a\n2: b\n" (numberFileInPlace inPlace >> readFile' inPlace)
        ]
      )
    , ( "ej8 runningTotals"
      , [ check "runningTotals" "10 (total 10)\n5 (total 15)\nignorado: x\n-3 (total 12)\n" (runningTotals "10\n5\nx\n-3\n")
        , check "vacío" "" (runningTotals "")
        ]
      )
    , ( "ej9 Either con do"
      , [ check "parseInt" (Right 42) (parseInt "42")
        , check "parseInt error" (Left "no es un numero: x") (parseInt "x")
        , check "parseAndDivide" (Right 3) (parseAndDivide "7" "2")
        , check "parseAndDivide primero" (Left "no es un numero: a") (parseAndDivide "a" "b")
        , check "parseAndDivide segundo" (Left "no es un numero: b") (parseAndDivide "1" "b")
        , check "parseAndDivide cero" (Left "division por cero") (parseAndDivide "1" "0")
        , check "sumAll" (Right 6) (sumAll ["1", "2", "3"])
        , check "sumAll error" (Left "no es un numero: dos") (sumAll ["1", "dos", "tres"])
        ]
      )
    , ( "ej10 appendLog, lastLines"
      , [ checkIO "appendLog crea y agrega" ["inicio", "medio", "fin"] (appendLog logFile "inicio" >> appendLog logFile "medio" >> appendLog logFile "fin" >> lines <$> readFile' logFile)
        , checkIO "lastLines 2" ["medio", "fin"] (lastLines 2 logFile)
        , checkIO "lastLines 10" ["inicio", "medio", "fin"] (lastLines 10 logFile)
        ]
      )
    ]

-- | **wordcount** (ejercicio de la clase Haskell-06-IO): la cantidad de
-- palabras de cada archivo pasado como argumento.
--
-- > stack exec -- runghc Main.hs README.md Exercises.hs
-- > stack exec -- runghc -i -isolutions Main.hs README.md Exercises.hs   -- con la referencia
module Main (main) where

import Exercises (formatCounts, wordCounts)
import System.Environment (getArgs)

main :: IO ()
main = do
  args <- getArgs
  if null args
    then putStrLn "Uso: runghc Main.hs archivo1.txt archivo2.txt ..."
    else do
      counts <- wordCounts args
      mapM_ putStrLn (formatCounts counts)

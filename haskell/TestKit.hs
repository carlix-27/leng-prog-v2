-- | Mini framework de pruebas, sin dependencias externas.
--
-- Cada carpeta de tema tiene un @Tests.hs@ que lo importa. Desde la carpeta
-- del tema:
--
-- > stack exec -- runghc -i.. Tests.hs          -- prueba tus soluciones
-- > stack exec -- runghc -i.. Tests.hs ej3      -- sólo el ejercicio 3
-- > stack exec -- runghc -i -i.. -isolutions Tests.hs   -- prueba la referencia
--
-- Una función que todavía vale @undefined@ aparece como "pendiente" y no
-- interrumpe al resto de las pruebas.
module TestKit
  ( Test
  , check
  , checkApprox
  , checkTrue
  , checkIO
  , runTests
  ) where

import Control.Exception (SomeException, evaluate, try)
import Control.Monad (forM)
import Data.List (isInfixOf)
import System.Environment (getArgs)
import System.Exit (exitFailure)
import System.IO (hSetEncoding, stdout, utf8)

data Test = Test String (IO (Maybe String))

-- | @check nombre esperado obtenido@
check :: (Eq a, Show a) => String -> a -> a -> Test
check name expected actual = Test name $ do
  result <- try (evaluate (expected == actual))
  case result of
    Left e -> pure (Just (describe e))
    Right True -> pure Nothing
    Right False -> do
      shown <- try (evaluate (force (show actual)))
      pure . Just $
        "esperado: " ++ show expected ++ "\n        obtenido: " ++ either describe id shown

-- | Compara números de punto flotante con tolerancia 1e-6.
checkApprox :: String -> Double -> Double -> Test
checkApprox name expected actual = Test name $ do
  result <- try (evaluate (abs (expected - actual) < 1e-6))
  pure $ case result of
    Left e -> Just (describe e)
    Right True -> Nothing
    Right False -> Just ("esperado: " ++ show expected ++ "\n        obtenido: " ++ show actual)

-- | La condición tiene que valer 'True'.
checkTrue :: String -> Bool -> Test
checkTrue name condition = check name True condition

-- | Ejecuta la acción y compara su resultado: @checkIO nombre esperado accion@.
checkIO :: (Eq a, Show a) => String -> a -> IO a -> Test
checkIO name expected action = Test name $ do
  result <- try (action >>= evaluate)
  case result of
    Left e -> pure (Just (describe e))
    Right actual -> let Test _ run = check name expected actual in run

describe :: SomeException -> String
describe e
  | "undefined" `isInfixOf` message = "pendiente (todavia vale undefined)"
  | otherwise = "excepcion: " ++ message
  where
    message = takeWhile (/= '\n') (show e)

force :: String -> String
force s = length s `seq` s

-- | Corre los grupos de pruebas. Con argumentos, corre sólo los grupos cuyo
-- nombre empieza con alguno de ellos (por ejemplo @ej3@).
runTests :: [(String, [Test])] -> IO ()
runTests groups = do
  hSetEncoding stdout utf8
  args <- getArgs
  let selected = [g | g@(name, _) <- groups, null args || takeWhile (/= ' ') name `elem` args]
  results <- forM selected $ \(name, tests) -> do
    outcomes <- forM tests $ \(Test testName action) -> do
      outcome <- action
      pure (testName, outcome)
    let failures = [(t, m) | (t, Just m) <- outcomes]
        passed = length outcomes - length failures
        mark = if null failures then "[OK]    " else "[FALLA] "
    putStrLn (mark ++ name ++ "  (" ++ show passed ++ "/" ++ show (length outcomes) ++ ")")
    mapM_ (\(t, m) -> putStrLn ("    - " ++ t ++ ": " ++ m)) failures
    pure (passed, length outcomes)
  let ok = sum (map fst results)
      total = sum (map snd results)
  putStrLn ""
  putStrLn (show ok ++ "/" ++ show total ++ " pruebas pasan.")
  if ok == total then pure () else exitFailure

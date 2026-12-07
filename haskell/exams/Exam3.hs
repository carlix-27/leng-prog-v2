-- | # Examen 3 · Cuentas bancarias (Either, Data.Map, clases, IO)
--
-- Enunciado completo y puntaje en @exams/README.md@.
module Exam3
  ( Tx (..)
  , Money (..)
  , parseTx
  , applyTx
  , runAll
  , processFile
  ) where

import Data.Map (Map)
import qualified Data.Map as Map
import System.IO (readFile')
import Text.Read (readMaybe)

data Tx
  = Deposit String Int
  | Withdraw String Int
  | Transfer String String Int -- desde, hacia, monto
  deriving (Show, Eq)

-- ── Ejercicio 1 (20 pts) ─────────────────────────────────────────────────
-- | Parseá @"dep ana 100"@, @"ret ana 50"@ o @"tra ana beto 30"@. Errores:
-- @"monto invalido: x"@ si el monto no es un entero positivo, y
-- @"transaccion invalida: <linea>"@ para cualquier otra forma.
parseTx :: String -> Either String Tx
parseTx = undefined

-- ── Ejercicio 2 (20 pts) ─────────────────────────────────────────────────
-- | Aplicá una transacción. Una cuenta que no está en el mapa tiene saldo 0.
-- Extraer o transferir más que el saldo da @Left "saldo insuficiente: ana"@.
applyTx :: Map String Int -> Tx -> Either String (Map String Int)
applyTx = undefined

-- ── Ejercicio 3 (20 pts) ─────────────────────────────────────────────────
-- | Aplicá todas en orden (con un fold). Las que fallan se saltean y su error
-- se anota, en orden. Devolvé los saldos finales y los errores.
runAll :: [Tx] -> (Map String Int, [String])
runAll = undefined

-- ── Ejercicio 4 (15 pts) ─────────────────────────────────────────────────
newtype Money = Money Int
  deriving (Eq)

-- | Con separador de miles: @show (Money 1234567) == "$1.234.567"@,
-- @show (Money (-1500)) == "-$1.500"@, @show (Money 0) == "$0"@.
instance Show Money where
  show = undefined

-- ── Ejercicio 5 (25 pts) ─────────────────────────────────────────────────
-- | Leé el archivo (con @readFile'@), una transacción por línea (ignorá las
-- líneas en blanco), y devolvé un informe:
--
-- 1. los errores de parseo como @"linea N: <error>"@ (N desde 1);
-- 2. los errores de aplicación, tal como los da 'runAll';
-- 3. una línea por cuenta, en orden alfabético: @"ana: $1.070"@.
processFile :: FilePath -> IO [String]
processFile = undefined

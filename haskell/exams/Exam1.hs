-- | # Examen 1 · Libreta universitaria (records, Either, folds, Data.Map)
--
-- Enunciado completo y puntaje en @exams/README.md@.
module Exam1
  ( Grade (..)
  , Status (..)
  , parseGrade
  , validGrades
  , averageByStudent
  , longestPassingStreak
  , status
  , report
  ) where

import Data.Map (Map)
import qualified Data.Map as Map
import Text.Printf (printf)
import Text.Read (readMaybe)

data Grade = Grade {student :: String, course :: String, score :: Int}
  deriving (Show, Eq)

data Status = Promoted | Regular | Free
  deriving (Show, Eq)

-- ── Ejercicio 1 (20 pts) ─────────────────────────────────────────────────
-- | Parseá @"ana;Haskell;8"@. Errores, con estos textos:
-- @"campos incorrectos: <linea>"@ si no hay exactamente 3 campos separados
-- por @;@, y @"nota invalida: <campo>"@ si la nota no es un entero de 1 a 10.
parseGrade :: String -> Either String Grade
parseGrade = undefined

-- | Parseá todas las líneas y quedate sólo con las válidas.
validGrades :: [String] -> [Grade]
validGrades = undefined

-- ── Ejercicio 2 (20 pts) ─────────────────────────────────────────────────
-- | Promedio de cada estudiante (en todas sus materias).
averageByStudent :: [Grade] -> Map String Double
averageByStudent = undefined

-- ── Ejercicio 3 (20 pts) ─────────────────────────────────────────────────
-- | La racha más larga de notas **consecutivas** aprobadas (≥ 4):
-- @longestPassingStreak [2,5,6,3,7,8,9,1] == 3@.
longestPassingStreak :: [Int] -> Int
longestPassingStreak = undefined

-- ── Ejercicio 4 (20 pts) ─────────────────────────────────────────────────
-- | 'Promoted' si todas son ≥ 7; 'Regular' si todas son ≥ 4; 'Free' si no.
-- Sin notas, 'Free'.
status :: [Int] -> Status
status = undefined

-- ── Ejercicio 5 (20 pts) ─────────────────────────────────────────────────
-- | Una línea por estudiante, en orden alfabético, con el promedio (dos
-- decimales) y la condición: @"ana: 7.50 (Regular)"@.
report :: [Grade] -> [String]
report = undefined

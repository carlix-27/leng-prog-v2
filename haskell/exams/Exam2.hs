-- | # Examen 2 · Calculadora con variables (ADT, clases, Data.Map, Either)
--
-- Enunciado completo y puntaje en @exams/README.md@.
module Exam2
  ( Expr (..)
  , eval
  , freeVars
  , simplify
  , substitute
  ) where

import Data.List (nub, sort)
import Data.Map (Map)
import qualified Data.Map as Map

data Expr
  = Num Int
  | Var String
  | Add Expr Expr
  | Mul Expr Expr
  | Let String Expr Expr -- let x = e1 in e2
  deriving (Eq)

-- ── Ejercicio 1 (15 pts) ─────────────────────────────────────────────────
-- | @"3"@, @"x"@, @"(a + b)"@, @"(a * b)"@ y @"let x = 1 in (x + 2)"@.
instance Show Expr where
  show = undefined

-- ── Ejercicio 2 (25 pts) ─────────────────────────────────────────────────
-- | Evaluá en un entorno de variables. Una variable sin valor da
-- @Left "variable no definida: x"@. @Let x e1 e2@ evalúa @e1@ y después @e2@
-- con @x@ ligada a ese valor (si @x@ ya existía, la tapa). Usá @do@ sobre 'Either'.
eval :: Map String Int -> Expr -> Either String Int
eval = undefined

-- ── Ejercicio 3 (20 pts) ─────────────────────────────────────────────────
-- | Las variables **libres** (sin valor dentro de la expresión), ordenadas y
-- sin repetidos. En @let x = e1 in e2@, la @x@ de @e2@ no es libre.
-- @freeVars (Let "x" (Var "y") (Add (Var "x") (Var "z"))) == ["y","z"]@
freeVars :: Expr -> [String]
freeVars = undefined

-- ── Ejercicio 4 (20 pts) ─────────────────────────────────────────────────
-- | Simplificá de abajo hacia arriba: sumá y multiplicá constantes
-- (@Add (Num 2) (Num 3)@ → @Num 5@), y aplicá @0+e = e+0 = e@,
-- @1*e = e*1 = e@ y @0*e = e*0 = 0@. En 'Let', simplificá las dos partes.
simplify :: Expr -> Expr
simplify = undefined

-- ── Ejercicio 5 (20 pts) ─────────────────────────────────────────────────
-- | Reemplazá las apariciones **libres** de la variable por la expresión.
-- En @let y = e1 in e2@: siempre se reemplaza en @e1@; en @e2@ sólo si @y@
-- no es la variable que se reemplaza (si lo es, la tapa).
substitute :: String -> Expr -> Expr -> Expr
substitute = undefined

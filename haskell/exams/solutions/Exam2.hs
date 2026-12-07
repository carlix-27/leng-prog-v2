-- | Solución de referencia del examen 2.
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
  | Let String Expr Expr
  deriving (Eq)

instance Show Expr where
  show (Num n) = show n
  show (Var x) = x
  show (Add a b) = "(" ++ show a ++ " + " ++ show b ++ ")"
  show (Mul a b) = "(" ++ show a ++ " * " ++ show b ++ ")"
  show (Let x e1 e2) = "let " ++ x ++ " = " ++ show e1 ++ " in " ++ show e2

eval :: Map String Int -> Expr -> Either String Int
eval _ (Num n) = Right n
eval env (Var x) = maybe (Left ("variable no definida: " ++ x)) Right (Map.lookup x env)
eval env (Add a b) = (+) <$> eval env a <*> eval env b
eval env (Mul a b) = do
  x <- eval env a
  y <- eval env b
  return (x * y)
eval env (Let x e1 e2) = do
  v <- eval env e1
  eval (Map.insert x v env) e2

freeVars :: Expr -> [String]
freeVars = sort . nub . go
  where
    go (Num _) = []
    go (Var x) = [x]
    go (Add a b) = go a ++ go b
    go (Mul a b) = go a ++ go b
    go (Let x e1 e2) = go e1 ++ filter (/= x) (go e2)

simplify :: Expr -> Expr
simplify (Add a b) = case (simplify a, simplify b) of
  (Num x, Num y) -> Num (x + y)
  (Num 0, e) -> e
  (e, Num 0) -> e
  (x, y) -> Add x y
simplify (Mul a b) = case (simplify a, simplify b) of
  (Num x, Num y) -> Num (x * y)
  (Num 0, _) -> Num 0
  (_, Num 0) -> Num 0
  (Num 1, e) -> e
  (e, Num 1) -> e
  (x, y) -> Mul x y
simplify (Let x e1 e2) = Let x (simplify e1) (simplify e2)
simplify e = e

-- Nota: no evita la "captura" de variables. Si `r` tiene una variable libre
-- con el mismo nombre que un `let` interno, cambiaría de significado (ver la
-- pregunta 3 del README).
substitute :: String -> Expr -> Expr -> Expr
substitute x r = go
  where
    go (Var y) | y == x = r
    go (Add a b) = Add (go a) (go b)
    go (Mul a b) = Mul (go a) (go b)
    go (Let y e1 e2)
      | y == x = Let y (go e1) e2
      | otherwise = Let y (go e1) (go e2)
    go e = e

module Prensa.Informe where

import Data.List (find)
import Dominio

buscar :: [Partido] -> Id -> Maybe Partido
buscar fixture ident = find ((== ident) . identificador) fixture

boletin :: [Fila] -> Int -> [String]
boletin filas limite = zipWith linea [1 :: Int ..] (take limite filas)
  where
    linea i f = show i ++ ". " ++ equipo f ++ " | " ++ show (pts f)
             ++ " pts | DG " ++ show (gf f - gc f)

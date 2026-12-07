module Puntaje.Reglas where

import Data.Word (Word8)
import Dominio

class ReglaPuntaje r where
  puntos :: r -> Marcador -> (Int, Int)

data Clasica = Clasica
newtype ConBonus = ConBonus Word8

instance ReglaPuntaje Clasica where
  puntos _ (Marcador a b) = case compare a b of
    GT -> (3, 0)
    EQ -> (1, 1)
    LT -> (0, 3)

instance ReglaPuntaje ConBonus where
  puntos (ConBonus umbral) marcador@(Marcador a b) =
    let (casa, fuera) = puntos Clasica marcador
        extra goles = if goles >= umbral then 1 else 0
    in (casa + extra a, fuera + extra b)

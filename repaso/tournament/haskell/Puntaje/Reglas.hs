module Puntaje.Reglas where

import Data.Word (Word8)
import Dominio

class ReglaPuntaje r where
  puntos :: r -> Marcador -> (Int, Int)

data Clasica = Clasica
newtype ConBonus = ConBonus Word8

instance ReglaPuntaje Clasica where
  puntos = error "P1"

instance ReglaPuntaje ConBonus where
  puntos = error "P2"

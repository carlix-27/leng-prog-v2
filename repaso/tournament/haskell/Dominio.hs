module Dominio where

import Data.Word (Word8)

type Equipo = String
type Id = Int

data Marcador = Marcador Word8 Word8 deriving (Eq, Show)
data Estado = Pendiente | Jugado Marcador deriving (Eq, Show)
data Partido = Partido { identificador :: Id, local :: Equipo, visita :: Equipo, estado :: Estado }
  deriving (Eq, Show)
data ErrorActa = MismoEquipo | EquipoDesconocido | IdDuplicado | YaJugado | IdDesconocido | SinResultado
  deriving (Eq, Show)
data Fila = Fila { equipo :: Equipo, pj :: Int, gf :: Int, gc :: Int, pts :: Int }
  deriving (Eq, Show)

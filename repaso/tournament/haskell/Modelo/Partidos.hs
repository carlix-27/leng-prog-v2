module Modelo.Partidos where

import Dominio

programar :: [Equipo] -> [Partido] -> Id -> Equipo -> Equipo -> Either ErrorActa Partido
programar = error "M1"

cerrar :: Partido -> Marcador -> Either ErrorActa Partido
cerrar = error "M2"

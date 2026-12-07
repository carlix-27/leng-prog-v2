module Modelo.Partidos where

import Dominio

programar :: [Equipo] -> [Partido] -> Id -> Equipo -> Equipo -> Either ErrorActa Partido
programar plantel fixture ident casa fuera
  | casa == fuera = Left MismoEquipo
  | any (`notElem` plantel) [casa, fuera] = Left EquipoDesconocido
  | any ((== ident) . identificador) fixture = Left IdDuplicado
  | otherwise = Right (Partido ident casa fuera Pendiente)

cerrar :: Partido -> Marcador -> Either ErrorActa Partido
cerrar partido marcador = case estado partido of
  Pendiente -> Right partido { estado = Jugado marcador }
  Jugado _  -> Left YaJugado

module Tabla.Posiciones where

import Data.List (foldl', sortOn)
import qualified Data.Map.Strict as M
import Data.Ord (Down(..))
import Dominio
import Puntaje.Reglas

tabla :: ReglaPuntaje r => [Equipo] -> [Partido] -> r -> [Fila]
tabla plantel fixture regla = sortOn criterio . M.elems $ foldl' sumar inicial fixture
  where
    inicial = M.fromList [(e, Fila e 0 0 0 0) | e <- plantel]
    criterio f = (Down (pts f), Down (gf f - gc f), Down (gf f), equipo f)
    anotar a b p f = f { pj = pj f + 1, gf = gf f + fromIntegral a,
                          gc = gc f + fromIntegral b, pts = pts f + p }
    sumar filas partido = case estado partido of
      Pendiente -> filas
      Jugado m@(Marcador a b) ->
        let (pl, pv) = puntos regla m
        in M.adjust (anotar b a pv) (visita partido)
         $ M.adjust (anotar a b pl) (local partido) filas

module Corrections.Reports where

import Control.Monad (foldM)
import Domain

rectificar :: [Partido] -> [(Id, Marcador)] -> Either (Int, ErrorActa) [Partido]
rectificar fixture cambios = foldM aplicar fixture (zip [0..] cambios)
  where
    aplicar partidos (i, (ident, nuevo)) =
      case break ((== ident) . identificador) partidos of
        (_, []) -> Left (i, IdDesconocido)
        (antes, p:despues) -> case estado p of
          Pendiente -> Left (i, SinResultado)
          Jugado _  -> Right (antes ++ (p { estado = Jugado nuevo } : despues))

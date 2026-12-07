module Corrections.Reports where

import Control.Monad (foldM)
import Domain

applyCorrections :: [Match] -> [(Id, Score)] -> Either (Int, MatchError) [Match]
applyCorrections fixture corrections = foldM apply fixture (zip [0..] corrections)
  where
    apply games (i, (ident, newScore)) =
      case break ((== ident) . matchId) games of
        (_, []) -> Left (i, UnknownId)
        (before, game:after) -> case status game of
          Pending  -> Left (i, NoResult)
          Played _ -> Right (before ++ (game { status = Played newScore } : after))

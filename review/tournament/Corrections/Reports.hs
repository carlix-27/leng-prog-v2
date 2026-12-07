module Corrections.Reports where

import Domain

applyCorrections :: [Match] -> [(Id, Score)] -> Either (Int, MatchError) [Match]
applyCorrections = error "C1"

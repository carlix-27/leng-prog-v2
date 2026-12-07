module Scoring.Rules where

import Data.Word (Word8)
import Domain

class ScoringRule r where
  points :: r -> Score -> (Int, Int)

data Classic = Classic
newtype WithBonus = WithBonus Word8

instance ScoringRule Classic where
  points = error "S1"

instance ScoringRule WithBonus where
  points = error "S2"

module Scoring.Rules where

import Data.Word (Word8)
import Domain

class ScoringRule r where
  points :: r -> Score -> (Int, Int)

data Classic = Classic
newtype WithBonus = WithBonus Word8

instance ScoringRule Classic where
  points _ (Score h a) = case compare h a of
    GT -> (3, 0)
    EQ -> (1, 1)
    LT -> (0, 3)

instance ScoringRule WithBonus where
  points (WithBonus threshold) score@(Score h a) =
    let (homePts, awayPts) = points Classic score
        bonus goals = if goals >= threshold then 1 else 0
    in (homePts + bonus h, awayPts + bonus a)

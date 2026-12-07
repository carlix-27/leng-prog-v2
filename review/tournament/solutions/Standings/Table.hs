module Standings.Table where

import Data.List (foldl', sortOn)
import qualified Data.Map.Strict as M
import Data.Ord (Down(..))
import Domain
import Scoring.Rules

standings :: ScoringRule r => [Team] -> [Match] -> r -> [Row]
standings roster fixture rule = sortOn rank . M.elems $ foldl' addMatch initial fixture
  where
    initial = M.fromList [(t, Row t 0 0 0 0) | t <- roster]
    rank r = (Down (pts r), Down (gf r - ga r), Down (gf r), team r)
    record scored conceded p r = r { played = played r + 1, gf = gf r + fromIntegral scored,
                                     ga = ga r + fromIntegral conceded, pts = pts r + p }
    addMatch rows game = case status game of
      Pending -> rows
      Played score@(Score h a) ->
        let (homePts, awayPts) = points rule score
        in M.adjust (record a h awayPts) (away game)
         $ M.adjust (record h a homePts) (home game) rows

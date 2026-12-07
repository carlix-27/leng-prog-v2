module Standings.Table where

import Domain
import Scoring.Rules

standings :: ScoringRule r => [Team] -> [Match] -> r -> [Row]
standings = error "T1 and T2"

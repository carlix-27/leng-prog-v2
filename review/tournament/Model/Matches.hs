module Model.Matches where

import Domain

schedule :: [Team] -> [Match] -> Id -> Team -> Team -> Either MatchError Match
schedule = error "M1"

close :: Match -> Score -> Either MatchError Match
close = error "M2"

module Model.Matches where

import Domain

schedule :: [Team] -> [Match] -> Id -> Team -> Team -> Either MatchError Match
schedule roster fixture ident homeTeam awayTeam
  | homeTeam == awayTeam = Left SameTeam
  | any (`notElem` roster) [homeTeam, awayTeam] = Left UnknownTeam
  | any ((== ident) . matchId) fixture = Left DuplicateId
  | otherwise = Right (Match ident homeTeam awayTeam Pending)

close :: Match -> Score -> Either MatchError Match
close game score = case status game of
  Pending  -> Right game { status = Played score }
  Played _ -> Left AlreadyPlayed

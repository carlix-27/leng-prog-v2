module Domain where

import Data.Word (Word8)

type Team = String
type Id = Int

data Score = Score Word8 Word8 deriving (Eq, Show)
data Status = Pending | Played Score deriving (Eq, Show)
data Match = Match { matchId :: Id, home :: Team, away :: Team, status :: Status }
  deriving (Eq, Show)
data MatchError = SameTeam | UnknownTeam | DuplicateId | AlreadyPlayed | UnknownId | NoResult
  deriving (Eq, Show)
data Row = Row { team :: Team, played :: Int, gf :: Int, ga :: Int, pts :: Int }
  deriving (Eq, Show)

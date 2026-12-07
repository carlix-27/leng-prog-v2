use crate::domain::*;

pub fn schedule(roster: &[String], fixture: &[Match], id: u32, home: &str, away: &str) -> Result<Match, MatchError> {
    if home == away {
        return Err(MatchError::SameTeam);
    }
    if ![home, away].iter().all(|team| roster.iter().any(|t| t == team)) {
        return Err(MatchError::UnknownTeam);
    }
    if fixture.iter().any(|m| m.id == id) {
        return Err(MatchError::DuplicateId);
    }
    Ok(Match { id, home: home.to_owned(), away: away.to_owned(), status: Status::Pending })
}

pub fn close(game: &mut Match, score: Score) -> Result<(), MatchError> {
    match game.status {
        Status::Played(_) => Err(MatchError::AlreadyPlayed),
        Status::Pending => {
            game.status = Status::Played(score);
            Ok(())
        }
    }
}

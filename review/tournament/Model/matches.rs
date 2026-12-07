use crate::domain::*;

pub fn schedule(_roster: &[String], _fixture: &[Match], _id: u32, _home: &str, _away: &str) -> Result<Match, MatchError> {
    todo!("M1: validate and build")
}

pub fn close(_game: &mut Match, _score: Score) -> Result<(), MatchError> {
    todo!("M2: record the result")
}

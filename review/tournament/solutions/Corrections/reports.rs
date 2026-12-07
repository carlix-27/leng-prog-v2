use crate::domain::*;

pub fn apply_corrections(fixture: &[Match], corrections: &[(u32, Score)]) -> Result<Vec<Match>, (usize, MatchError)> {
    let mut copy = fixture.to_vec();
    for (i, &(id, score)) in corrections.iter().enumerate() {
        let game = copy.iter_mut().find(|m| m.id == id).ok_or((i, MatchError::UnknownId))?;
        if game.status == Status::Pending {
            return Err((i, MatchError::NoResult));
        }
        game.status = Status::Played(score);
    }
    Ok(copy)
}

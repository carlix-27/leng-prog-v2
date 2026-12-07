use crate::domain::Score;

pub trait ScoringRule {
    fn points(&self, score: Score) -> (u32, u32);
}

pub struct Classic;
pub struct WithBonus { pub threshold: u8 }

impl ScoringRule for Classic {
    fn points(&self, _score: Score) -> (u32, u32) { todo!("S1") }
}

impl ScoringRule for WithBonus {
    fn points(&self, _score: Score) -> (u32, u32) { todo!("S2") }
}

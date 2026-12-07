use crate::domain::Score;
use std::cmp::Ordering;

pub trait ScoringRule {
    fn points(&self, score: Score) -> (u32, u32);
}

pub struct Classic;
pub struct WithBonus { pub threshold: u8 }

impl ScoringRule for Classic {
    fn points(&self, score: Score) -> (u32, u32) {
        match score.home.cmp(&score.away) {
            Ordering::Greater => (3, 0),
            Ordering::Equal => (1, 1),
            Ordering::Less => (0, 3),
        }
    }
}

impl ScoringRule for WithBonus {
    fn points(&self, score: Score) -> (u32, u32) {
        let (home, away) = Classic.points(score);
        (home + u32::from(score.home >= self.threshold),
         away + u32::from(score.away >= self.threshold))
    }
}

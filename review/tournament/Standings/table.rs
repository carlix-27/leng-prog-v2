use crate::{domain::*, rules::ScoringRule};

pub fn standings<R: ScoringRule + ?Sized>(_roster: &[String], _fixture: &[Match], _rule: &R) -> Vec<Row> {
    todo!("T1 and T2")
}

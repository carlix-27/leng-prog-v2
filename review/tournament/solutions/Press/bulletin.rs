use crate::domain::*;

pub fn find_match(fixture: &[Match], id: u32) -> Option<&Match> {
    fixture.iter().find(|m| m.id == id)
}

pub fn bulletin(rows: &[Row], limit: usize) -> Vec<String> {
    rows.iter().take(limit).enumerate().map(|(i, r)| {
        format!("{}. {} | {} pts | GD {}", i + 1, r.team, r.pts, r.gf - r.ga)
    }).collect()
}

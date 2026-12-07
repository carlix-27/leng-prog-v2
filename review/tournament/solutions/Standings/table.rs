use crate::{domain::*, rules::ScoringRule};
use std::{cmp::Reverse, collections::HashMap};

pub fn standings<R: ScoringRule + ?Sized>(roster: &[String], fixture: &[Match], rule: &R) -> Vec<Row> {
    let mut rows: HashMap<&str, Row> = roster.iter().map(|team| {
        (team.as_str(), Row { team: team.clone(), ..Row::default() })
    }).collect();
    for game in fixture {
        if let Status::Played(s) = game.status {
            let (home_pts, away_pts) = rule.points(s);
            for (team, scored, conceded, pts) in [(&game.home, s.home, s.away, home_pts),
                                                  (&game.away, s.away, s.home, away_pts)] {
                let row = rows.get_mut(team.as_str()).expect("validated fixture");
                row.played += 1;
                row.gf += i32::from(scored);
                row.ga += i32::from(conceded);
                row.pts += pts;
            }
        }
    }
    let mut sorted: Vec<_> = rows.into_values().collect();
    sorted.sort_by(|a, b| {
        let sporting = |r: &Row| (Reverse(r.pts), Reverse(r.gf - r.ga), Reverse(r.gf));
        sporting(a).cmp(&sporting(b)).then_with(|| a.team.cmp(&b.team))
    });
    sorted
}

use neighborhood_cup::{bulletin::*, domain::*, matches::*, reports::*, rules::*, table::*};

fn roster() -> Vec<String> {
    ["Norte", "Sur", "Rio", "Faro"].map(String::from).into()
}
fn s(home: u8, away: u8) -> Score { Score { home, away } }
fn game(id: u32, home: &str, away: &str, status: Status) -> Match {
    Match { id, home: home.into(), away: away.into(), status }
}
fn matchday() -> Vec<Match> {
    use Status::*;
    vec![game(101,"Sur","Norte",Played(s(2,0))), game(102,"Rio","Sur",Played(s(1,1))),
         game(103,"Norte","Rio",Played(s(3,2))), game(104,"Faro","Norte",Pending)]
}

#[test]
fn model_schedule_and_close() {
    let mut g = schedule(&roster(), &matchday(), 105, "Sur", "Faro").unwrap();
    assert_eq!(g, game(105, "Sur", "Faro", Status::Pending));
    close(&mut g, s(0,0)).unwrap();
    let before = g.clone();
    assert_eq!(close(&mut g, s(1,0)), Err(MatchError::AlreadyPlayed));
    assert_eq!(g.status, Status::Played(s(0,0)));
    assert_eq!(g, before);
}
#[test]
fn model_error_priority() {
    for (a,b,e) in [("X","X",MatchError::SameTeam), ("Sur","X",MatchError::UnknownTeam),
                    ("Sur","Rio",MatchError::DuplicateId)] {
        assert_eq!(schedule(&roster(), &matchday(), 101, a, b), Err(e));
    }
}
#[test]
fn scoring_two_rules() {
    let bonus = WithBonus { threshold: 2 };
    for (a,b,c,d) in [(3,2,(3,0),(4,1)), (0,2,(0,3),(0,4)), (2,2,(1,1),(2,2)), (0,0,(1,1),(1,1))] {
        assert_eq!(Classic.points(s(a,b)), c);
        assert_eq!(bonus.points(s(a,b)), d);
    }
    assert_eq!((WithBonus { threshold: 3 }).points(s(2,2)), (1,1));
}
#[test]
fn standings_full_matchday() {
    let rows = standings(&roster(), &matchday(), &Classic);
    let lines: Vec<_> = rows.iter().map(|r| format!("{}\t{}\t{}\t{}\t{}",r.team,r.played,r.gf,r.ga,r.pts)).collect();
    assert_eq!(lines, include_str!("../cases/classic.tsv").lines().collect::<Vec<_>>());
    assert!(standings(&[], &[], &Classic).is_empty());
    let rule: &dyn ScoringRule = &WithBonus { threshold: 2 };
    let bonus = standings(&roster(), &matchday(), rule);
    assert_eq!(bonus.iter().map(|r| r.pts).collect::<Vec<_>>(), [5,4,2,0]);
}
#[test]
fn standings_four_tiebreakers() {
    let names = ["H","G","F","E","D","C","B","A"].map(String::from);
    let games = [game(1,"A","D",Status::Played(s(2,1))), game(2,"B","E",Status::Played(s(1,0))),
                 game(3,"C","F",Status::Played(s(3,0)))];
    let rows = standings(&names,&games,&Classic);
    assert_eq!(rows.iter().map(|r| r.team.as_str()).collect::<Vec<_>>(), ["C","A","B","G","H","D","E","F"]);
}
#[test]
fn corrections_atomic_batch() {
    let fixture = matchday();
    assert_eq!(apply_corrections(&fixture,&[]),Ok(matchday()));
    assert_eq!(apply_corrections(&fixture,&[(101,s(0,2)),(104,s(1,1)),(999,s(0,0))]),Err((1,MatchError::NoResult)));
    assert_eq!(apply_corrections(&fixture,&[(999,s(0,0))]),Err((0,MatchError::UnknownId)));
    let corrected = apply_corrections(&fixture,&[(101,s(1,0)),(101,s(0,2))]).unwrap();
    let mut expected = matchday();
    expected[0].status = Status::Played(s(0,2));
    assert_eq!(corrected, expected);
    assert_eq!(fixture,matchday());
}
#[test]
fn press_lookup_and_bulletin() {
    let games = matchday();
    assert!(std::ptr::eq(find_match(&games, 104).unwrap(), &games[3]));
    assert!(find_match(&games,999).is_none());
    let rows = vec![Row { team:"Rio".into(), played:2, gf:3, ga:4, pts:1 }];
    assert!(bulletin(&rows,0).is_empty());
    assert_eq!(bulletin(&rows,3), ["1. Rio | 1 pts | GD -1"]);
}
#[test]
fn press_corrected_matchday() {
    let fixture = apply_corrections(&matchday(), &[(101,s(0,2))]).unwrap();
    let rows = standings(&roster(),&fixture,&Classic);
    assert_eq!(bulletin(&rows,2), ["1. Norte | 6 pts | GD 3","2. Rio | 1 pts | GD -1"]);
}

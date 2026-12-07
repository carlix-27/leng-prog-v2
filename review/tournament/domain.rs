#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Score {
    pub home: u8,
    pub away: u8,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Status {
    Pending,
    Played(Score),
}

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Match {
    pub id: u32,
    pub home: String,
    pub away: String,
    pub status: Status,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum MatchError {
    SameTeam,
    UnknownTeam,
    DuplicateId,
    AlreadyPlayed,
    UnknownId,
    NoResult,
}

#[derive(Clone, Debug, Default, PartialEq, Eq)]
pub struct Row {
    pub team: String,
    pub played: u32,
    pub gf: i32,
    pub ga: i32,
    pub pts: u32,
}

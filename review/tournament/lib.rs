pub mod domain;

#[cfg_attr(feature = "solutions", path = "solutions/Model/matches.rs")]
#[cfg_attr(not(feature = "solutions"), path = "Model/matches.rs")]
pub mod matches;

#[cfg_attr(feature = "solutions", path = "solutions/Scoring/rules.rs")]
#[cfg_attr(not(feature = "solutions"), path = "Scoring/rules.rs")]
pub mod rules;

#[cfg_attr(feature = "solutions", path = "solutions/Standings/table.rs")]
#[cfg_attr(not(feature = "solutions"), path = "Standings/table.rs")]
pub mod table;

#[cfg_attr(feature = "solutions", path = "solutions/Corrections/reports.rs")]
#[cfg_attr(not(feature = "solutions"), path = "Corrections/reports.rs")]
pub mod reports;

#[cfg_attr(feature = "solutions", path = "solutions/Press/bulletin.rs")]
#[cfg_attr(not(feature = "solutions"), path = "Press/bulletin.rs")]
pub mod bulletin;

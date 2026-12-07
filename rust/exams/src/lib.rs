//! Exámenes integradores de Rust. Enunciados en README.md; código en src/examN.rs.
//!
//! `cargo test -p exams exam1` prueba tu código; con `--features solutions`, la referencia.

#[cfg_attr(feature = "solutions", path = "solutions/exam1.rs")]
#[cfg_attr(not(feature = "solutions"), path = "exam1.rs")]
pub mod exam1;

#[cfg_attr(feature = "solutions", path = "solutions/exam2.rs")]
#[cfg_attr(not(feature = "solutions"), path = "exam2.rs")]
pub mod exam2;

#[cfg_attr(feature = "solutions", path = "solutions/exam3.rs")]
#[cfg_attr(not(feature = "solutions"), path = "exam3.rs")]
pub mod exam3;

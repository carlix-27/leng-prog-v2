//! Tema 10 · Polimorfismo dinámico. Teoría en README.md; consignas en src/exercises.rs.
//!
//! `cargo test -p dynamic-dispatch` prueba tu código; con `--features solutions`, la referencia.

#[cfg_attr(feature = "solutions", path = "solutions.rs")]
#[cfg_attr(not(feature = "solutions"), path = "exercises.rs")]
mod topic;

pub use topic::*;

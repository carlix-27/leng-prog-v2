//! Tema 07 · Colecciones e iteradores. Teoría en README.md; consignas en src/exercises.rs.
//!
//! `cargo test -p collections-iterators` prueba tu código; con `--features solutions`, la referencia.

#[cfg_attr(feature = "solutions", path = "solutions.rs")]
#[cfg_attr(not(feature = "solutions"), path = "exercises.rs")]
mod topic;

pub use topic::*;

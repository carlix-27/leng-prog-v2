//! Tema 06 · Generics y trait bounds. Teoría en README.md; consignas en src/exercises.rs.
//!
//! `cargo test -p generics-trait-bounds` prueba tu código; con `--features solutions`, la referencia.

#[cfg_attr(feature = "solutions", path = "solutions.rs")]
#[cfg_attr(not(feature = "solutions"), path = "exercises.rs")]
mod topic;

pub use topic::*;

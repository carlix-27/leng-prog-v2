//! # Examen 1 · Biblioteca (structs, enums, Result, HashMap, iteradores, traits)
//!
//! Enunciado completo y puntaje en `exams/README.md`. Los tipos vienen dados
//! para que las pruebas compilen. **Antes de leerlos, intentá diseñarlos vos.**
#![allow(unused_variables, dead_code, unused_imports)]

use std::collections::HashMap;
use std::fmt;

pub const MAX_LOANS: usize = 3;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum Genre {
    Novel,
    Poetry,
    Essay,
    Science,
}

#[derive(Debug, Clone, PartialEq)]
pub struct Book {
    pub isbn: String,
    pub title: String,
    pub author: String,
    pub year: u16,
    pub genre: Genre,
    pub copies: u32,
}

#[derive(Debug, Clone, PartialEq)]
pub struct Loan {
    pub isbn: String,
    pub member: String,
}

#[derive(Debug, PartialEq)]
pub enum LibraryError {
    DuplicateIsbn(String),
    NotFound(String),
    NoCopies(String),
    LimitReached(String),
    NotLent,
}

#[derive(Debug, Default)]
pub struct Library {
    books: HashMap<String, Book>,
    loans: Vec<Loan>,
}

impl Library {
    pub fn new() -> Library {
        todo!()
    }

    // ── Ejercicio 1 (20 pts) ─────────────────────────────────────────────
    /// Agregá el libro. Si el ISBN ya existe: `Err(DuplicateIsbn(isbn))`.
    pub fn add_book(&mut self, book: Book) -> Result<(), LibraryError> {
        todo!()
    }

    pub fn get(&self, isbn: &str) -> Option<&Book> {
        todo!()
    }

    // ── Ejercicio 2 (25 pts) ─────────────────────────────────────────────
    /// Prestá una copia. Verificá **en este orden**:
    /// 1. el libro existe (`NotFound(isbn)`);
    /// 2. quedan copias (`NoCopies(isbn)`);
    /// 3. el socio tiene menos de `MAX_LOANS` préstamos (`LimitReached(member)`).
    ///
    /// Si todo está bien, descontá una copia y registrá el préstamo.
    pub fn lend(&mut self, isbn: &str, member: &str) -> Result<(), LibraryError> {
        todo!()
    }

    /// Devolución: si no existe ese préstamo, `NotLent`. Si existe, borralo
    /// (uno solo, si hubiera repetidos) y reponé la copia.
    pub fn give_back(&mut self, isbn: &str, member: &str) -> Result<(), LibraryError> {
        todo!()
    }

    /// ISBNs prestados a `member`, en el orden en que se prestaron.
    pub fn loans_of(&self, member: &str) -> Vec<&str> {
        todo!()
    }

    // ── Ejercicio 3 (20 pts) ─────────────────────────────────────────────
    /// Libros del autor ordenados por año (y por título ante empate).
    pub fn books_by(&self, author: &str) -> Vec<&Book> {
        todo!()
    }

    /// Títulos con al menos una copia disponible, en orden alfabético.
    pub fn available_titles(&self) -> Vec<&str> {
        todo!()
    }

    /// Cantidad de **títulos** (no de copias) por género.
    pub fn count_by_genre(&self) -> HashMap<Genre, u32> {
        todo!()
    }
}

// ── Ejercicio 4 (15 pts) ─────────────────────────────────────────────────
/// `"Rayuela (Cortazar, 1963) [2 copias]"`, `"… [1 copia]"`, `"… [sin copias]"`.
impl fmt::Display for Book {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        todo!()
    }
}

/// - `DuplicateIsbn(i)` → `"ISBN duplicado: i"`
/// - `NotFound(i)` → `"no existe el libro i"`
/// - `NoCopies(i)` → `"no quedan copias de i"`
/// - `LimitReached(m)` → `"m ya tiene 3 prestamos"` (usá `MAX_LOANS`)
/// - `NotLent` → `"ese prestamo no existe"`
impl fmt::Display for LibraryError {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        todo!()
    }
}

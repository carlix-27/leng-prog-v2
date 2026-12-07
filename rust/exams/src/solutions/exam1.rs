//! Solución de referencia del examen 1.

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
        Library::default()
    }

    pub fn add_book(&mut self, book: Book) -> Result<(), LibraryError> {
        if self.books.contains_key(&book.isbn) {
            return Err(LibraryError::DuplicateIsbn(book.isbn));
        }
        self.books.insert(book.isbn.clone(), book);
        Ok(())
    }

    pub fn get(&self, isbn: &str) -> Option<&Book> {
        self.books.get(isbn)
    }

    pub fn lend(&mut self, isbn: &str, member: &str) -> Result<(), LibraryError> {
        // Calculamos el conteo antes del get_mut: con el &mut vivo no
        // podríamos volver a leer self.loans.
        let current = self.loans.iter().filter(|l| l.member == member).count();
        let book = self
            .books
            .get_mut(isbn)
            .ok_or_else(|| LibraryError::NotFound(isbn.to_string()))?;
        if book.copies == 0 {
            return Err(LibraryError::NoCopies(isbn.to_string()));
        }
        if current >= MAX_LOANS {
            return Err(LibraryError::LimitReached(member.to_string()));
        }
        book.copies -= 1;
        self.loans.push(Loan { isbn: isbn.to_string(), member: member.to_string() });
        Ok(())
    }

    pub fn give_back(&mut self, isbn: &str, member: &str) -> Result<(), LibraryError> {
        let pos = self
            .loans
            .iter()
            .position(|l| l.isbn == isbn && l.member == member)
            .ok_or(LibraryError::NotLent)?;
        self.loans.remove(pos);
        if let Some(book) = self.books.get_mut(isbn) {
            book.copies += 1;
        }
        Ok(())
    }

    pub fn loans_of(&self, member: &str) -> Vec<&str> {
        self.loans
            .iter()
            .filter(|l| l.member == member)
            .map(|l| l.isbn.as_str())
            .collect()
    }

    pub fn books_by(&self, author: &str) -> Vec<&Book> {
        let mut books: Vec<&Book> = self.books.values().filter(|b| b.author == author).collect();
        books.sort_by(|a, b| a.year.cmp(&b.year).then_with(|| a.title.cmp(&b.title)));
        books
    }

    pub fn available_titles(&self) -> Vec<&str> {
        let mut titles: Vec<&str> = self
            .books
            .values()
            .filter(|b| b.copies > 0)
            .map(|b| b.title.as_str())
            .collect();
        titles.sort();
        titles
    }

    pub fn count_by_genre(&self) -> HashMap<Genre, u32> {
        let mut counts = HashMap::new();
        for book in self.books.values() {
            *counts.entry(book.genre).or_insert(0) += 1;
        }
        counts
    }
}

impl fmt::Display for Book {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        let copies = match self.copies {
            0 => "sin copias".to_string(),
            1 => "1 copia".to_string(),
            n => format!("{n} copias"),
        };
        write!(f, "{} ({}, {}) [{}]", self.title, self.author, self.year, copies)
    }
}

impl fmt::Display for LibraryError {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        match self {
            LibraryError::DuplicateIsbn(i) => write!(f, "ISBN duplicado: {i}"),
            LibraryError::NotFound(i) => write!(f, "no existe el libro {i}"),
            LibraryError::NoCopies(i) => write!(f, "no quedan copias de {i}"),
            LibraryError::LimitReached(m) => write!(f, "{m} ya tiene {MAX_LOANS} prestamos"),
            LibraryError::NotLent => write!(f, "ese prestamo no existe"),
        }
    }
}

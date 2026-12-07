//! # Examen 3 · Sistema de archivos (recursión, dyn, Rc<RefCell>)
//!
//! Enunciado completo y puntaje en `exams/README.md`.
#![allow(unused_variables, dead_code, unused_imports)]

use std::cell::RefCell;
use std::rc::Rc;

#[derive(Debug, Clone, PartialEq)]
pub enum Node {
    File { name: String, size: u64 },
    Dir { name: String, children: Vec<Node> },
}

pub fn file(name: &str, size: u64) -> Node {
    Node::File { name: name.to_string(), size }
}

pub fn dir(name: &str, children: Vec<Node>) -> Node {
    Node::Dir { name: name.to_string(), children }
}

impl Node {
    // ── Ejercicio 1 (25 pts) ─────────────────────────────────────────────
    pub fn name(&self) -> &str {
        todo!()
    }

    /// Suma de los tamaños de todos los archivos (los directorios pesan 0).
    pub fn total_size(&self) -> u64 {
        todo!()
    }

    pub fn count_files(&self) -> usize {
        todo!()
    }

    /// Buscá por ruta **relativa** a `self`, con `/` como separador:
    /// `home.find("docs/notas.txt")`. La ruta `""` es `self`. Si algún tramo no
    /// existe, o si se intenta entrar en un archivo, `None`.
    pub fn find(&self, path: &str) -> Option<&Node> {
        todo!()
    }

    /// Las rutas de todos los archivos, relativas a `self` (sin incluir el
    /// nombre de `self`), en orden de recorrido en profundidad:
    /// `["docs/notas.txt", "docs/tp/main.rs", "foto.png"]`. Si `self` es un
    /// archivo, `[nombre]`.
    pub fn paths(&self) -> Vec<String> {
        todo!()
    }
}

// ── Ejercicio 2 (25 pts) ─────────────────────────────────────────────────
pub trait Filter {
    fn accepts(&self, name: &str, size: u64) -> bool;
}

/// Tamaño mayor o igual a `.0`.
pub struct MinSize(pub u64);
/// El nombre termina en `".{ext}"`: `Extension("rs".into())` acepta `"main.rs"`.
pub struct Extension(pub String);
pub struct And(pub Box<dyn Filter>, pub Box<dyn Filter>);
pub struct Not(pub Box<dyn Filter>);

impl Filter for MinSize {
    fn accepts(&self, name: &str, size: u64) -> bool {
        todo!()
    }
}

impl Filter for Extension {
    fn accepts(&self, name: &str, size: u64) -> bool {
        todo!()
    }
}

impl Filter for And {
    fn accepts(&self, name: &str, size: u64) -> bool {
        todo!()
    }
}

impl Filter for Not {
    fn accepts(&self, name: &str, size: u64) -> bool {
        todo!()
    }
}

/// Las rutas (como en `paths`) de los archivos que acepta `filter`.
pub fn search(root: &Node, filter: &dyn Filter) -> Vec<String> {
    todo!()
}

// ── Ejercicio 3 (30 pts) ─────────────────────────────────────────────────
/// Cuota de disco **compartida** por un equipo: todos los usuarios del equipo
/// descuentan de la misma.
#[derive(Debug)]
pub struct Quota {
    pub used: u64,
    pub limit: u64,
}

#[derive(Debug, PartialEq)]
pub enum QuotaError {
    Exceeded { requested: u64, available: u64 },
}

pub fn team_quota(limit: u64) -> Rc<RefCell<Quota>> {
    todo!()
}

pub struct User {
    pub name: String,
    quota: Rc<RefCell<Quota>>,
}

impl User {
    pub fn new(name: &str, quota: &Rc<RefCell<Quota>>) -> User {
        todo!()
    }

    /// Espacio libre de la cuota del equipo.
    pub fn available(&self) -> u64 {
        todo!()
    }

    /// Si entra, sumá `size` a `used` y devolvé el espacio que queda. Si no,
    /// `Exceeded { requested: size, available }` sin modificar nada.
    pub fn upload(&self, size: u64) -> Result<u64, QuotaError> {
        todo!()
    }

    /// Liberá hasta `size` bytes (`used` nunca baja de 0).
    pub fn delete(&self, size: u64) {
        todo!()
    }
}

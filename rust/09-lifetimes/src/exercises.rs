//! # 09 · Lifetimes
//!
//! Las firmas ya traen los lifetimes, porque sin ellos el archivo no compilaría.
//! Antes de resolver cada ejercicio, **tapá la firma** e intentá escribirla:
//! ¿de qué parámetro sale la referencia devuelta?
#![allow(unused_variables, dead_code)]

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **El más largo** (clases Rust-05 y Rust-06). Ante empate, el primero.
/// ¿Por qué hace falta `'a` acá y no en `fn first_word(s: &str) -> &str`?
pub fn longest<'a>(x: &'a str, y: &'a str) -> &'a str {
    todo!()
}

/// La misma idea con `&String` (Guía 5, ejercicio 15).
pub fn longer<'a>(s1: &'a String, s2: &'a String) -> &'a String {
    todo!()
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// El primer elemento que empieza con `prefix`. El resultado sale de `items`,
/// no de `prefix`: por eso `prefix` no lleva `'a`. ¿Qué perderías si lo
/// llevara?
pub fn find_by_prefix<'a>(items: &'a [String], prefix: &str) -> Option<&'a String> {
    todo!()
}

// ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
/// **`'static`**: nombre del día (1 = "lunes" … 7 = "domingo") o `None`.
/// Los literales viven todo el programa, así que el resultado es `&'static str`.
pub fn weekday_name(n: u32) -> Option<&'static str> {
    todo!()
}

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// **Struct con referencias** (clase Rust-06): `Name` no es dueña del texto,
/// apunta dentro de otro `String`. No puede vivir más que ese texto.
#[derive(Debug, PartialEq)]
pub struct Name<'a> {
    pub first: &'a str,
    pub last: &'a str,
}

/// Separá en el **primer** espacio: `"John Smith"` → `Name { first: "John",
/// last: "Smith" }`. Sin espacio, `None`. Sin copiar texto.
pub fn parse_name(full: &str) -> Option<Name<'_>> {
    todo!()
}

impl<'a> Name<'a> {
    /// `"J.S."`
    pub fn initials(&self) -> String {
        todo!()
    }

    /// Devuelve `&'a str`, no `&str` atado a `&self`: el apellido sigue siendo
    /// válido aunque el `Name` ya no exista.
    pub fn last_name(&self) -> &'a str {
        todo!()
    }
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// Partí en la **primera** aparición de `sep`, sin incluirlo:
/// `split_once_at("clave=valor", '=') == Some(("clave", "valor"))`.
/// Hacelo a mano con `find` y slices (sin `str::split_once`).
pub fn split_once_at(s: &str, sep: char) -> Option<(&str, &str)> {
    todo!()
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// Analizador sobre un texto prestado.
pub struct Highlighter<'a> {
    text: &'a str,
}

impl<'a> Highlighter<'a> {
    pub fn new(text: &'a str) -> Highlighter<'a> {
        todo!()
    }

    /// La palabra más larga (la primera ante empate), o `""` si no hay palabras.
    /// Devuelve `&'a str`: el resultado puede sobrevivir al `Highlighter`.
    pub fn longest_word(&self) -> &'a str {
        todo!()
    }

    /// Las palabras que contienen `c`, en orden.
    pub fn words_with(&self, c: char) -> Vec<&'a str> {
        todo!()
    }
}

// ── Ejercicio 7 ★★★ ───────────────────────────────────────────────────────
/// La palabra más corta y la más larga (las primeras ante empate).
///
/// Mirá la firma: hay **dos** lifetimes en juego, el del slice `words`
/// (anónimo) y el de cada `&'a str` que contiene. El resultado depende sólo de
/// `'a`, así que puede sobrevivir al `Vec` que pasaste.
pub fn shortest_and_longest<'a>(words: &[&'a str]) -> Option<(&'a str, &'a str)> {
    todo!()
}

// ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
/// **Tokenizador**: devuelve los tokens separados por espacios como slices del
/// texto original.
pub struct Tokenizer<'a> {
    input: &'a str,
    pos: usize,
}

impl<'a> Tokenizer<'a> {
    pub fn new(input: &'a str) -> Tokenizer<'a> {
        todo!()
    }

    /// El próximo token, o `None` al final. Recibe `&mut self` pero devuelve
    /// `&'a str`: el token no queda atado al préstamo mutable, así que podés
    /// pedir varios y guardarlos juntos.
    /// Pista: saltá los espacios desde `pos`, buscá el fin del token y avanzá `pos`.
    pub fn next_token(&mut self) -> Option<&'a str> {
        todo!()
    }
}

/// Con `next_token` hecho, esto convierte al tokenizador en un iterador.
impl<'a> Iterator for Tokenizer<'a> {
    type Item = &'a str;
    fn next(&mut self) -> Option<&'a str> {
        self.next_token()
    }
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// **Configuración `clave=valor`** sin copiar texto. Cada línea no vacía que no
/// empiece con `#` tiene la forma `clave=valor`. Recortá los espacios de ambos
/// lados (`trim`) e ignorá las líneas sin `=`.
#[derive(Debug)]
pub struct Config<'a> {
    entries: Vec<(&'a str, &'a str)>,
}

pub fn parse_config(text: &str) -> Config<'_> {
    todo!()
}

impl<'a> Config<'a> {
    /// El valor de la **última** aparición de `key`. Fijate: `key` no necesita `'a`.
    pub fn get(&self, key: &str) -> Option<&'a str> {
        todo!()
    }

    pub fn len(&self) -> usize {
        todo!()
    }
}

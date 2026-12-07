//! # Examen 2 · Registro de sensores (lifetimes, Result, generics, iteradores)
//!
//! Enunciado completo y puntaje en `exams/README.md`.
#![allow(unused_variables, dead_code, unused_imports)]

use std::collections::HashMap;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum Kind {
    Temperature,
    Humidity,
}

/// Una lectura **prestada** del texto del log: no copia `time` ni `room`.
#[derive(Debug, Clone, PartialEq)]
pub struct Reading<'a> {
    pub time: &'a str,
    pub kind: Kind,
    pub room: &'a str,
    pub value: f64,
}

#[derive(Debug, PartialEq)]
pub enum ParseError {
    /// El nombre del campo que falta: `"hora"`, `"tipo"`, `"ambiente"` o `"valor"`.
    MissingField(&'static str),
    UnknownKind(String),
    BadValue(String),
}

// ── Ejercicio 1 (20 pts) ─────────────────────────────────────────────────
/// Parseá `"10:00 temp cocina 21.5"`: hora, tipo (`temp` o `hum`), ambiente y
/// valor, separados por espacios (ignorá los campos de más).
/// Errores: `MissingField` con el **primer** campo que falte,
/// `UnknownKind("presion")` y `BadValue("abc")`.
pub fn parse_reading(line: &str) -> Result<Reading<'_>, ParseError> {
    todo!()
}

// ── Ejercicio 2 (15 pts) ─────────────────────────────────────────────────
/// Parseá todo el log. Ignorá las líneas vacías (o sólo con espacios) y las
/// que empiezan con `#`. Devolvé las lecturas válidas y los errores, cada uno
/// con su **número de línea** (contando desde 1 y contando todas las líneas).
pub fn parse_log(text: &str) -> (Vec<Reading<'_>>, Vec<(usize, ParseError)>) {
    todo!()
}

// ── Ejercicio 3 (20 pts) ─────────────────────────────────────────────────
#[derive(Debug, PartialEq)]
pub struct Summary {
    pub count: usize,
    pub min: f64,
    pub max: f64,
    pub mean: f64,
}

/// Resumen **genérico**: sirve para cualquier `T`, con `value` extrayendo el
/// número. Con `items` vacío, `None`.
pub fn summarize<T, F>(items: &[T], value: F) -> Option<Summary>
where
    F: Fn(&T) -> f64,
{
    todo!()
}

// ── Ejercicio 4 (15 pts) ─────────────────────────────────────────────────
/// El máximo de cada ambiente para un tipo de lectura. Las claves son `&'a str`
/// prestados del log original, no de `readings`.
pub fn max_by_room<'a>(readings: &[Reading<'a>], kind: Kind) -> HashMap<&'a str, f64> {
    todo!()
}

// ── Ejercicio 5 (15 pts) ─────────────────────────────────────────────────
/// Los `n` elementos con mayor `key`, de mayor a menor. Ante empate, conservá
/// el orden original (`sort_by` es estable). Falta un bound: ¿cuál?
pub fn top_by<T, K, F>(items: &[T], n: usize, key: F) -> Vec<&T>
where
    F: Fn(&T) -> K,
{
    todo!()
}

// ── Ejercicio 6 (15 pts) ─────────────────────────────────────────────────
/// Una alerta por cada **temperatura** que supere `limit`, en orden:
/// `"cocina: 31.5 a las 14:00"` (valor con 1 decimal).
pub fn alerts(readings: &[Reading], limit: f64) -> Vec<String> {
    todo!()
}

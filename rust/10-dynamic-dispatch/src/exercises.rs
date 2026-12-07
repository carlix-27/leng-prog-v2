//! # 10 · Polimorfismo dinámico (`dyn Trait`)
//!
//! Para usar polimorfismo dinámico hacen falta dos cosas: una **referencia** al
//! trait (`&dyn T`, o un smart pointer como `Box<dyn T>`) y marcar el trait
//! como dinámico con `dyn`.
#![allow(unused_variables, dead_code, unused_imports)]

use std::f64::consts::PI;

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
pub trait Shape {
    fn area(&self) -> f64;
    fn name(&self) -> String;
}

#[derive(Debug, Clone)]
pub struct Circle {
    pub radius: f64,
}

#[derive(Debug, Clone)]
pub struct Rectangle {
    pub width: f64,
    pub height: f64,
}

#[derive(Debug, Clone)]
pub struct Triangle {
    pub base: f64,
    pub height: f64,
}

/// Nombres: `"circulo"`, `"rectangulo"`, `"triangulo"`. Usá `PI` para el área.
impl Shape for Circle {
    fn area(&self) -> f64 {
        todo!()
    }
    fn name(&self) -> String {
        todo!()
    }
}

impl Shape for Rectangle {
    fn area(&self) -> f64 {
        todo!()
    }
    fn name(&self) -> String {
        todo!()
    }
}

impl Shape for Triangle {
    fn area(&self) -> f64 {
        todo!()
    }
    fn name(&self) -> String {
        todo!()
    }
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// Suma de áreas de una colección **heterogénea** (círculos, rectángulos y
/// triángulos en el mismo `Vec`). Con generics (`Vec<T>`) no se podría.
pub fn total_area(shapes: &[Box<dyn Shape>]) -> f64 {
    todo!()
}

pub fn names(shapes: &[Box<dyn Shape>]) -> Vec<String> {
    todo!()
}

// ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
/// `"circulo: 3.14"`, con dos decimales. Recibe `&dyn Shape`: no hace falta `Box`.
pub fn print_area(shape: &dyn Shape) -> String {
    todo!()
}

/// La versión **estática**: sólo acepta un slice homogéneo (todos del mismo
/// `T`). El compilador genera una copia de esta función por cada `T`
/// (monomorfización).
pub fn total_area_static<T: Shape>(shapes: &[T]) -> f64 {
    todo!()
}

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// La figura de mayor área (la primera ante empate), prestada desde el slice.
/// Pista: `b.as_ref()` convierte `&Box<dyn Shape>` en `&dyn Shape`.
pub fn largest(shapes: &[Box<dyn Shape>]) -> Option<&dyn Shape> {
    todo!()
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// `speak` tiene una **implementación por defecto** que usa los métodos
/// requeridos. Funciona igual a través de `dyn Animal`.
pub trait Animal {
    fn name(&self) -> String;
    fn sound(&self) -> String;
    /// `"Firulais dice guau"`
    fn speak(&self) -> String {
        todo!()
    }
}

pub struct Dog {
    pub name: String,
}
pub struct Cat {
    pub name: String,
}
pub struct Cow {
    pub name: String,
}

/// Sonidos: `"guau"`, `"miau"`, `"muu"`.
impl Animal for Dog {
    fn name(&self) -> String {
        todo!()
    }
    fn sound(&self) -> String {
        todo!()
    }
}

impl Animal for Cat {
    fn name(&self) -> String {
        todo!()
    }
    fn sound(&self) -> String {
        todo!()
    }
}

impl Animal for Cow {
    fn name(&self) -> String {
        todo!()
    }
    fn sound(&self) -> String {
        todo!()
    }
}

/// **Fábrica**: `kind` es `"perro"`, `"gato"` o `"vaca"`; cualquier otro, `None`.
/// El tipo concreto se decide **en ejecución**: ¿por qué no se podría
/// devolver `Option<impl Animal>`?
pub fn make_animal(kind: &str, name: &str) -> Option<Box<dyn Animal>> {
    todo!()
}

pub fn chorus(animals: &[Box<dyn Animal>]) -> Vec<String> {
    todo!()
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// **Closures como trait objects.** Cada closure tiene su propio tipo anónimo,
/// así que para guardar varias en un `Vec` hace falta `Box<dyn Fn>`.
pub type Op = Box<dyn Fn(i64) -> i64>;

/// Una función que suma `n`. Pista: `Box::new(move |x| x + n)`.
pub fn make_adder(n: i64) -> Op {
    todo!()
}

/// Primero `f` y después `g`.
pub fn compose(f: Op, g: Op) -> Op {
    todo!()
}

/// Aplicá todas las funciones en orden.
pub fn apply_all(ops: &[Op], x: i64) -> i64 {
    todo!()
}

// ── Ejercicio 7 ★★★ ───────────────────────────────────────────────────────
/// **Intérprete de comandos.** Cada comando es un tipo distinto detrás de
/// `dyn Command`.
pub trait Command {
    /// Como se escribe: `"add 3"`, `"mul -2"`, `"neg"`.
    fn name(&self) -> String;
    fn apply(&self, x: i64) -> i64;
}

pub struct AddCmd(pub i64);
pub struct MulCmd(pub i64);
pub struct NegCmd;

impl Command for AddCmd {
    fn name(&self) -> String {
        todo!()
    }
    fn apply(&self, x: i64) -> i64 {
        todo!()
    }
}

impl Command for MulCmd {
    fn name(&self) -> String {
        todo!()
    }
    fn apply(&self, x: i64) -> i64 {
        todo!()
    }
}

impl Command for NegCmd {
    fn name(&self) -> String {
        todo!()
    }
    fn apply(&self, x: i64) -> i64 {
        todo!()
    }
}

/// Parseá un comando (`trim` primero). Errores, con estos textos exactos:
/// - `"comando desconocido: foo"`
/// - `"falta argumento: add"` (para `add` o `mul` sin número)
/// - `"argumento invalido: x"` (si el número no parsea)
pub fn parse_command(s: &str) -> Result<Box<dyn Command>, String> {
    todo!()
}

/// Programa separado por `;` (ignorá los tramos vacíos). Ejecutalo desde
/// `start` y devolvé el primer error si lo hay.
/// `run_program("add 3; mul 2; neg", 1) == Ok(-8)`
pub fn run_program(src: &str, start: i64) -> Result<i64, String> {
    todo!()
}

// ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
/// **Árbol de expresiones con `dyn`.** Cada nodo es un struct distinto.
pub trait Expr {
    fn eval(&self) -> f64;
    /// `Num(2.0)` → `"2"`, `Num(2.5)` → `"2.5"` (formato `{}` de `f64`),
    /// `Sum` → `"(a + b)"`, `Product` → `"(a * b)"`, `Neg` → `"-a"`.
    fn show(&self) -> String;
}

pub struct Num(pub f64);
pub struct Sum(pub Box<dyn Expr>, pub Box<dyn Expr>);
pub struct Product(pub Box<dyn Expr>, pub Box<dyn Expr>);
pub struct Neg(pub Box<dyn Expr>);

impl Expr for Num {
    fn eval(&self) -> f64 {
        todo!()
    }
    fn show(&self) -> String {
        todo!()
    }
}

impl Expr for Sum {
    fn eval(&self) -> f64 {
        todo!()
    }
    fn show(&self) -> String {
        todo!()
    }
}

impl Expr for Product {
    fn eval(&self) -> f64 {
        todo!()
    }
    fn show(&self) -> String {
        todo!()
    }
}

impl Expr for Neg {
    fn eval(&self) -> f64 {
        todo!()
    }
    fn show(&self) -> String {
        todo!()
    }
}

/// Atajos para construir: `sum(num(1.0), product(num(2.0), num(3.0)))`.
pub fn num(x: f64) -> Box<dyn Expr> {
    todo!()
}
pub fn sum(a: Box<dyn Expr>, b: Box<dyn Expr>) -> Box<dyn Expr> {
    todo!()
}
pub fn product(a: Box<dyn Expr>, b: Box<dyn Expr>) -> Box<dyn Expr> {
    todo!()
}
pub fn neg(a: Box<dyn Expr>) -> Box<dyn Expr> {
    todo!()
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// **Clonar trait objects.** `Clone` no es *dyn compatible* (`clone` devuelve
/// `Self`, de tamaño desconocido), así que `Box<dyn Shape + Clone>` no existe.
/// El patrón usual es un método que devuelve una `Box` nueva.
pub trait CloneShape: Shape {
    fn clone_box(&self) -> Box<dyn CloneShape>;
}

impl CloneShape for Circle {
    fn clone_box(&self) -> Box<dyn CloneShape> {
        todo!()
    }
}

impl CloneShape for Rectangle {
    fn clone_box(&self) -> Box<dyn CloneShape> {
        todo!()
    }
}

pub fn clone_all(shapes: &[Box<dyn CloneShape>]) -> Vec<Box<dyn CloneShape>> {
    todo!()
}

// ── Ejercicio 10 ★★★ ──────────────────────────────────────────────────────
/// **Bus de eventos.** Cada suscriptor es una closure que puede responder
/// (`Some`) o ignorar (`None`) el evento.
pub struct EventBus {
    handlers: Vec<Box<dyn Fn(&str) -> Option<String>>>,
}

impl EventBus {
    pub fn new() -> EventBus {
        todo!()
    }

    /// ¿Por qué hace falta `'static`? (Pista: la `Box<dyn Fn>` guardada no
    /// tiene lifetime, así que es `Box<dyn Fn + 'static>`.)
    pub fn subscribe<F>(&mut self, handler: F)
    where
        F: Fn(&str) -> Option<String> + 'static,
    {
        todo!()
    }

    /// Las respuestas de los suscriptores, en orden de suscripción.
    pub fn publish(&self, event: &str) -> Vec<String> {
        todo!()
    }

    pub fn len(&self) -> usize {
        todo!()
    }
}

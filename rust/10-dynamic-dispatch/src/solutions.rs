//! Soluciones de referencia del tema 10.

use std::f64::consts::PI;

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

impl Shape for Circle {
    fn area(&self) -> f64 {
        PI * self.radius * self.radius
    }
    fn name(&self) -> String {
        "circulo".to_string()
    }
}

impl Shape for Rectangle {
    fn area(&self) -> f64 {
        self.width * self.height
    }
    fn name(&self) -> String {
        "rectangulo".to_string()
    }
}

impl Shape for Triangle {
    fn area(&self) -> f64 {
        self.base * self.height / 2.0
    }
    fn name(&self) -> String {
        "triangulo".to_string()
    }
}

// Cada `s.area()` es una llamada indirecta a través de la vtable.
pub fn total_area(shapes: &[Box<dyn Shape>]) -> f64 {
    shapes.iter().map(|s| s.area()).sum()
}

pub fn names(shapes: &[Box<dyn Shape>]) -> Vec<String> {
    shapes.iter().map(|s| s.name()).collect()
}

pub fn print_area(shape: &dyn Shape) -> String {
    format!("{}: {:.2}", shape.name(), shape.area())
}

pub fn total_area_static<T: Shape>(shapes: &[T]) -> f64 {
    shapes.iter().map(|s| s.area()).sum()
}

pub fn largest(shapes: &[Box<dyn Shape>]) -> Option<&dyn Shape> {
    let mut best: Option<&dyn Shape> = None;
    for s in shapes {
        match best {
            Some(b) if b.area() >= s.area() => {}
            _ => best = Some(s.as_ref()),
        }
    }
    best
}

pub trait Animal {
    fn name(&self) -> String;
    fn sound(&self) -> String;
    fn speak(&self) -> String {
        format!("{} dice {}", self.name(), self.sound())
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

impl Animal for Dog {
    fn name(&self) -> String {
        self.name.clone()
    }
    fn sound(&self) -> String {
        "guau".to_string()
    }
}

impl Animal for Cat {
    fn name(&self) -> String {
        self.name.clone()
    }
    fn sound(&self) -> String {
        "miau".to_string()
    }
}

impl Animal for Cow {
    fn name(&self) -> String {
        self.name.clone()
    }
    fn sound(&self) -> String {
        "muu".to_string()
    }
}

// `impl Animal` en el retorno exige UN solo tipo concreto, fijado en
// compilación; acá el tipo depende de `kind` (E0308 si se intenta).
pub fn make_animal(kind: &str, name: &str) -> Option<Box<dyn Animal>> {
    let name = name.to_string();
    match kind {
        "perro" => Some(Box::new(Dog { name })),
        "gato" => Some(Box::new(Cat { name })),
        "vaca" => Some(Box::new(Cow { name })),
        _ => None,
    }
}

pub fn chorus(animals: &[Box<dyn Animal>]) -> Vec<String> {
    animals.iter().map(|a| a.speak()).collect()
}

pub type Op = Box<dyn Fn(i64) -> i64>;

pub fn make_adder(n: i64) -> Op {
    Box::new(move |x| x + n)
}

pub fn compose(f: Op, g: Op) -> Op {
    Box::new(move |x| g(f(x)))
}

pub fn apply_all(ops: &[Op], x: i64) -> i64 {
    ops.iter().fold(x, |acc, op| op(acc))
}

pub trait Command {
    fn name(&self) -> String;
    fn apply(&self, x: i64) -> i64;
}

pub struct AddCmd(pub i64);
pub struct MulCmd(pub i64);
pub struct NegCmd;

impl Command for AddCmd {
    fn name(&self) -> String {
        format!("add {}", self.0)
    }
    fn apply(&self, x: i64) -> i64 {
        x + self.0
    }
}

impl Command for MulCmd {
    fn name(&self) -> String {
        format!("mul {}", self.0)
    }
    fn apply(&self, x: i64) -> i64 {
        x * self.0
    }
}

impl Command for NegCmd {
    fn name(&self) -> String {
        "neg".to_string()
    }
    fn apply(&self, x: i64) -> i64 {
        -x
    }
}

fn parse_arg(cmd: &str, arg: Option<&str>) -> Result<i64, String> {
    let arg = arg.ok_or_else(|| format!("falta argumento: {cmd}"))?;
    arg.parse().map_err(|_| format!("argumento invalido: {arg}"))
}

pub fn parse_command(s: &str) -> Result<Box<dyn Command>, String> {
    let mut parts = s.split_whitespace();
    let cmd = parts.next().unwrap_or("");
    match cmd {
        "add" => Ok(Box::new(AddCmd(parse_arg(cmd, parts.next())?))),
        "mul" => Ok(Box::new(MulCmd(parse_arg(cmd, parts.next())?))),
        "neg" => Ok(Box::new(NegCmd)),
        other => Err(format!("comando desconocido: {other}")),
    }
}

pub fn run_program(src: &str, start: i64) -> Result<i64, String> {
    let mut acc = start;
    for part in src.split(';').map(str::trim).filter(|p| !p.is_empty()) {
        acc = parse_command(part)?.apply(acc);
    }
    Ok(acc)
}

pub trait Expr {
    fn eval(&self) -> f64;
    fn show(&self) -> String;
}

pub struct Num(pub f64);
pub struct Sum(pub Box<dyn Expr>, pub Box<dyn Expr>);
pub struct Product(pub Box<dyn Expr>, pub Box<dyn Expr>);
pub struct Neg(pub Box<dyn Expr>);

impl Expr for Num {
    fn eval(&self) -> f64 {
        self.0
    }
    fn show(&self) -> String {
        format!("{}", self.0)
    }
}

impl Expr for Sum {
    fn eval(&self) -> f64 {
        self.0.eval() + self.1.eval()
    }
    fn show(&self) -> String {
        format!("({} + {})", self.0.show(), self.1.show())
    }
}

impl Expr for Product {
    fn eval(&self) -> f64 {
        self.0.eval() * self.1.eval()
    }
    fn show(&self) -> String {
        format!("({} * {})", self.0.show(), self.1.show())
    }
}

impl Expr for Neg {
    fn eval(&self) -> f64 {
        -self.0.eval()
    }
    fn show(&self) -> String {
        format!("-{}", self.0.show())
    }
}

pub fn num(x: f64) -> Box<dyn Expr> {
    Box::new(Num(x))
}
pub fn sum(a: Box<dyn Expr>, b: Box<dyn Expr>) -> Box<dyn Expr> {
    Box::new(Sum(a, b))
}
pub fn product(a: Box<dyn Expr>, b: Box<dyn Expr>) -> Box<dyn Expr> {
    Box::new(Product(a, b))
}
pub fn neg(a: Box<dyn Expr>) -> Box<dyn Expr> {
    Box::new(Neg(a))
}

pub trait CloneShape: Shape {
    fn clone_box(&self) -> Box<dyn CloneShape>;
}

impl CloneShape for Circle {
    fn clone_box(&self) -> Box<dyn CloneShape> {
        Box::new(self.clone())
    }
}

impl CloneShape for Rectangle {
    fn clone_box(&self) -> Box<dyn CloneShape> {
        Box::new(self.clone())
    }
}

pub fn clone_all(shapes: &[Box<dyn CloneShape>]) -> Vec<Box<dyn CloneShape>> {
    shapes.iter().map(|s| s.clone_box()).collect()
}

pub struct EventBus {
    handlers: Vec<Box<dyn Fn(&str) -> Option<String>>>,
}

impl EventBus {
    pub fn new() -> EventBus {
        EventBus { handlers: Vec::new() }
    }

    pub fn subscribe<F>(&mut self, handler: F)
    where
        F: Fn(&str) -> Option<String> + 'static,
    {
        self.handlers.push(Box::new(handler));
    }

    pub fn publish(&self, event: &str) -> Vec<String> {
        self.handlers.iter().filter_map(|h| h(event)).collect()
    }

    pub fn len(&self) -> usize {
        self.handlers.len()
    }
}

impl Default for EventBus {
    fn default() -> Self {
        EventBus::new()
    }
}

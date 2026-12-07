//! # 04 · Structs y métodos
//!
//! Prestá atención al receptor de cada método: `&self` (lee), `&mut self`
//! (modifica) o `self` (consume).
#![allow(unused_variables, dead_code)]

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **Punto en el plano** (Guía 6, ejercicio 1).
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Point {
    pub x: f64,
    pub y: f64,
}

impl Point {
    /// Constructor (función asociada: no recibe `self`).
    pub fn new(x: f64, y: f64) -> Point {
        todo!()
    }

    /// Distancia euclídea a `other`.
    pub fn distance(&self, other: &Point) -> f64 {
        todo!()
    }

    /// Desplazá el punto en el lugar.
    pub fn translate(&mut self, dx: f64, dy: f64) {
        todo!()
    }
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
/// **¿Tres puntos alineados?** (Guía 6, ejercicio 2), como función libre.
/// Pista: están alineados si el producto vectorial
/// `(b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x)` vale 0. Compará
/// con una tolerancia de `1e-9` en lugar de `== 0.0`.
pub fn are_collinear(a: &Point, b: &Point, c: &Point) -> bool {
    todo!()
}

impl Point {
    /// La misma idea como método (Guía 6, ejercicio 3): ¿`self` está sobre la
    /// recta que determinan `a` y `b`? Reutilizá `are_collinear`.
    pub fn is_on_line(&self, a: &Point, b: &Point) -> bool {
        todo!()
    }
}

// ── Ejercicio 3 ★ ─────────────────────────────────────────────────────────
/// **Rectángulo por dos esquinas** (Guía 6, ejercicio 6): `lower_left` e
/// `upper_right`, con coordenadas enteras.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Rectangle {
    pub lower_left: (i32, i32),
    pub upper_right: (i32, i32),
}

/// Superficie como función libre (Guía 6, ejercicio 7).
pub fn rectangle_area(r: &Rectangle) -> i32 {
    todo!()
}

impl Rectangle {
    /// La misma superficie como método (Guía 6, ejercicio 8).
    pub fn area(&self) -> i32 {
        todo!()
    }

    // ── Ejercicio 4 ★★ ────────────────────────────────────────────────────
    /// **Superficie de la intersección** (Guía 6, ejercicios 9 y 10). Si no se
    /// tocan, o sólo comparten un borde, es 0.
    /// Pista: la intersección es otro rectángulo, con
    /// `left = max(left1, left2)` y `right = min(right1, right2)`, y lo mismo
    /// en `y`. Si `right <= left`, no hay intersección.
    pub fn intersection_area(&self, other: &Rectangle) -> i32 {
        todo!()
    }
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// **Artículo con stock** (clase Rust-03).
#[derive(Debug, Clone, PartialEq)]
pub struct Item {
    pub id: u32,
    pub stock: u32,
}

impl Item {
    pub fn new(id: u32) -> Item {
        todo!() // stock inicial 0
    }

    pub fn add_stock(&mut self, q: u32) {
        todo!()
    }

    /// Si no alcanza el stock, devolvé `Err(format!("stock insuficiente: {}", self.id))`
    /// sin modificar nada.
    pub fn remove_stock(&mut self, q: u32) -> Result<(), String> {
        todo!()
    }
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// **Pila de enteros** encapsulada en un struct.
#[derive(Debug, Default)]
pub struct IntStack {
    items: Vec<i32>, // privado: sólo se accede por los métodos
}

impl IntStack {
    pub fn new() -> IntStack {
        todo!()
    }
    pub fn push(&mut self, value: i32) {
        todo!()
    }
    /// Saca y devuelve el tope; `None` si está vacía.
    pub fn pop(&mut self) -> Option<i32> {
        todo!()
    }
    /// Mira el tope sin sacarlo. ¿Por qué devuelve `Option<&i32>`?
    pub fn peek(&self) -> Option<&i32> {
        todo!()
    }
    pub fn len(&self) -> usize {
        todo!()
    }
    pub fn is_empty(&self) -> bool {
        todo!()
    }
}

// ── Ejercicio 7 ★★★ ───────────────────────────────────────────────────────
/// **Cuenta bancaria** (Guía 4).
#[derive(Debug, Clone, PartialEq)]
pub struct Account {
    pub number: u32,
    pub first_name: String,
    pub last_name: String,
    pub pesos: f64,
    pub dollars: f64,
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Operation {
    DepositPesos(f64),
    DepositDollars(f64),
    WithdrawPesos(f64),
    WithdrawDollars(f64),
}

#[derive(Debug, PartialEq)]
pub enum BankError {
    /// El monto no es positivo.
    InvalidAmount,
    /// La extracción supera el descubierto permitido.
    OverdraftExceeded,
    /// El código de operación no existe.
    UnknownOperation(u8),
}

/// Descubiertos permitidos: el saldo puede bajar hasta −10000 pesos y −8 dólares.
pub const PESOS_OVERDRAFT: f64 = 10_000.0;
pub const DOLLARS_OVERDRAFT: f64 = 8.0;

impl Account {
    /// Cuenta nueva con ambos saldos en 0. Recibe `&str` y guarda `String`.
    pub fn new(number: u32, first_name: &str, last_name: &str) -> Account {
        todo!()
    }

    /// `"Apellido, Nombre"`.
    pub fn holder(&self) -> String {
        todo!()
    }

    /// Aplicá la operación. Si el monto no es positivo, `InvalidAmount`. Si una
    /// extracción deja el saldo por debajo del descubierto permitido,
    /// `OverdraftExceeded`. **Ante cualquier error la cuenta no cambia.**
    pub fn apply(&mut self, op: Operation) -> Result<(), BankError> {
        todo!()
    }
}

/// La interfaz que pide la guía: código 1 depósito en pesos, 2 depósito en
/// dólares, 3 extracción en pesos, 4 extracción en dólares. Traducí el código a
/// una `Operation` y delegá en `apply`.
pub fn apply_code(account: &mut Account, code: u8, amount: f64) -> Result<(), BankError> {
    todo!()
}

// ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
/// **Inventario**: los tres tipos de receptor en un mismo struct.
#[derive(Debug, Default)]
pub struct Inventory {
    items: Vec<Item>,
}

impl Inventory {
    pub fn new() -> Inventory {
        todo!()
    }

    /// Agregá el artículo si su id no existe. Devolvé si lo agregó.
    pub fn add(&mut self, item: Item) -> bool {
        todo!()
    }

    /// Referencia al artículo con ese id.
    pub fn find(&self, id: u32) -> Option<&Item> {
        todo!()
    }

    /// Referencia **mutable** al artículo con ese id.
    pub fn find_mut(&mut self, id: u32) -> Option<&mut Item> {
        todo!()
    }

    /// Sumá stock al artículo (usá `find_mut`). Devolvé si existía.
    pub fn restock(&mut self, id: u32, q: u32) -> bool {
        todo!()
    }

    pub fn total_stock(&self) -> u32 {
        todo!()
    }

    /// Consumí el inventario y devolvé los ids en orden de alta.
    /// Después de llamarlo, ¿se puede seguir usando el inventario?
    pub fn into_ids(self) -> Vec<u32> {
        todo!()
    }
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// **Fracción normalizada**: denominador positivo y sin factores comunes.
/// Gracias a esa invariante, `#[derive(PartialEq)]` compara bien: 2/4 se guarda
/// como 1/2.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Fraction {
    num: i64,
    den: i64,
}

impl Fraction {
    /// `None` si `den == 0`. Si no, la fracción normalizada:
    /// `new(2, -4) == new(-1, 2)`, `new(0, 5)` se guarda como 0/1.
    pub fn new(num: i64, den: i64) -> Option<Fraction> {
        todo!()
    }

    pub fn numerator(&self) -> i64 {
        todo!()
    }

    pub fn denominator(&self) -> i64 {
        todo!()
    }

    /// a/b + c/d = (ad + cb) / bd, normalizado.
    pub fn add(&self, other: &Fraction) -> Fraction {
        todo!()
    }

    pub fn mul(&self, other: &Fraction) -> Fraction {
        todo!()
    }

    pub fn to_f64(&self) -> f64 {
        todo!()
    }
}

//! # 08 · Smart pointers
//!
//! `Box` (un dueño, en el heap), `Rc` (varios dueños, sólo lectura) y `RefCell`
//! (mutabilidad interior, verificada en ejecución).
#![allow(unused_variables, dead_code, unused_imports)]

use std::cell::RefCell;
use std::rc::Rc;

// ── Ejercicio 1 ★ ─────────────────────────────────────────────────────────
/// **Lista recursiva con `Box`** (clase Rust-05, Guía 6 ejercicio 12).
/// Sin el `Box`, `List` tendría tamaño infinito (E0072).
#[derive(Debug, PartialEq)]
pub enum List {
    Cons(i32, Box<List>),
    Nil,
}

/// Ayuda para construir: `cons(1, cons(2, List::Nil))`.
pub fn cons(value: i32, tail: List) -> List {
    todo!()
}

/// Suma de los elementos, recursiva.
pub fn sum(list: &List) -> i32 {
    todo!()
}

pub fn len(list: &List) -> usize {
    todo!()
}

// ── Ejercicio 2 ★ ─────────────────────────────────────────────────────────
pub fn to_vec(list: &List) -> Vec<i32> {
    todo!()
}

/// `from_slice(&[1, 2, 3]) == cons(1, cons(2, cons(3, Nil)))`.
/// Pista: recorré el slice al revés y andá envolviendo.
pub fn from_slice(values: &[i32]) -> List {
    todo!()
}

// ── Ejercicio 3 ★★ ────────────────────────────────────────────────────────
/// **Árbol binario de búsqueda con `Box`**. Es el mismo árbol del ejercicio de
/// Haskell (`data BT a = Nil | BT a (BT a) (BT a)`).
#[derive(Debug, PartialEq)]
pub enum Tree {
    Leaf,
    Node(Box<Tree>, i32, Box<Tree>),
}

impl Tree {
    pub fn new() -> Tree {
        Tree::Leaf
    }

    /// Insertá en el lugar; los valores repetidos se ignoran.
    /// Pista: `match self { Tree::Leaf => *self = …, Tree::Node(left, v, right) => … }`.
    /// `left` es `&mut Box<Tree>` y podés llamar `left.insert(x)` gracias a `Deref`.
    pub fn insert(&mut self, value: i32) {
        todo!()
    }

    pub fn contains(&self, value: i32) -> bool {
        todo!()
    }

    /// Recorrido in-order: los valores quedan ordenados.
    pub fn in_order(&self) -> Vec<i32> {
        todo!()
    }

    /// Altura: `Leaf` mide 0 y un nodo mide 1 más la mayor altura de sus hijos.
    pub fn height(&self) -> usize {
        todo!()
    }
}

/// Insertá los valores en orden.
pub fn tree_from(values: &[i32]) -> Tree {
    todo!()
}

// ── Ejercicio 4 ★★ ────────────────────────────────────────────────────────
/// **Listas que comparten la cola** (clase Rust-05 y Guía 6, ejercicio 13):
/// a = [5, 10], b = [3, 5, 10], c = [4, 5, 10], y `b` y `c` comparten `a`.
#[derive(Debug)]
pub enum RcList {
    Cons(i32, Rc<RcList>),
    Nil,
}

/// Nuevo nodo que **comparte** `tail` (clonar un `Rc` sólo incrementa el contador).
pub fn rc_cons(value: i32, tail: &Rc<RcList>) -> Rc<RcList> {
    todo!()
}

pub fn rc_to_vec(list: &RcList) -> Vec<i32> {
    todo!()
}

/// Construí y devolvé `(a, b, c)`.
pub fn shared_lists() -> (Rc<RcList>, Rc<RcList>, Rc<RcList>) {
    todo!()
}

// ── Ejercicio 5 ★★ ────────────────────────────────────────────────────────
/// **Cuentas con un titular compartido** (clase Rust-05).
#[derive(Debug)]
pub struct Person {
    pub name: String,
}

#[derive(Debug)]
pub struct Account {
    pub number: u32,
    pub owner: Rc<Person>,
}

/// Abrí una cuenta por número, todas del mismo titular.
pub fn open_accounts(owner: &Rc<Person>, numbers: &[u32]) -> Vec<Account> {
    todo!()
}

// ── Ejercicio 6 ★★ ────────────────────────────────────────────────────────
/// **Mutabilidad interior.** `hit` recibe `&self` (no `&mut self`) y aun así
/// incrementa el contador.
#[derive(Debug, Default)]
pub struct HitCounter {
    hits: RefCell<u32>,
}

impl HitCounter {
    pub fn new() -> HitCounter {
        todo!()
    }
    pub fn hit(&self) {
        todo!()
    }
    pub fn hits(&self) -> u32 {
        todo!()
    }
}

/// **Préstamos en tiempo de ejecución.** Tomá un `borrow()` de `cell`, mantenelo
/// vivo, e intentá un `try_borrow_mut()`. Devolvé si el segundo préstamo
/// **falló**, como era de esperar. (Con `borrow_mut()` en lugar de
/// `try_borrow_mut()`, el programa haría *panic*.)
pub fn mut_borrow_fails_while_reading(cell: &RefCell<i32>) -> bool {
    todo!()
}

// ── Ejercicio 7 ★★★ ───────────────────────────────────────────────────────
/// **Log compartido**: varios loggers escriben en el mismo vector.
pub type SharedLog = Rc<RefCell<Vec<String>>>;

pub fn new_shared_log() -> SharedLog {
    todo!()
}

pub struct Logger {
    prefix: String,
    log: SharedLog,
}

impl Logger {
    pub fn new(log: &SharedLog, prefix: &str) -> Logger {
        todo!()
    }

    /// Agregá `"[prefix] msg"` al log compartido. Recibe `&self`.
    pub fn log(&self, msg: &str) {
        todo!()
    }
}

// ── Ejercicio 8 ★★★ ───────────────────────────────────────────────────────
/// **Cuenta conjunta**: dos clientes comparten una cuenta y los depósitos de
/// uno los ve el otro.
#[derive(Debug)]
pub struct BankAccount {
    pub balance: i64,
}

pub type SharedAccount = Rc<RefCell<BankAccount>>;

pub fn new_account(balance: i64) -> SharedAccount {
    todo!()
}

pub struct Customer {
    pub name: String,
    pub accounts: Vec<SharedAccount>,
}

impl Customer {
    pub fn new(name: &str) -> Customer {
        todo!()
    }

    /// El cliente pasa a ser co-titular de `account`.
    pub fn join(&mut self, account: &SharedAccount) {
        todo!()
    }

    /// Depositá en la cuenta `index` del cliente. Devolvé `false` si no existe.
    pub fn deposit(&self, index: usize, amount: i64) -> bool {
        todo!()
    }

    pub fn total_balance(&self) -> i64 {
        todo!()
    }
}

// ── Ejercicio 9 ★★★ ───────────────────────────────────────────────────────
/// **Pila enlazada genérica** con `Option<Box<Node<T>>>`.
struct Node<T> {
    value: T,
    next: Option<Box<Node<T>>>,
}

pub struct LinkedStack<T> {
    head: Option<Box<Node<T>>>,
    len: usize,
}

impl<T> LinkedStack<T> {
    pub fn new() -> LinkedStack<T> {
        todo!()
    }

    /// El nodo nuevo apunta al head anterior. Pista: `self.head.take()` saca el
    /// valor del `Option` y deja `None` en su lugar (sin eso, E0507: no se
    /// puede mover desde `&mut self`).
    pub fn push(&mut self, value: T) {
        todo!()
    }

    pub fn pop(&mut self) -> Option<T> {
        todo!()
    }

    /// Pista: `self.head.as_ref().map(|node| &node.value)`.
    pub fn peek(&self) -> Option<&T> {
        todo!()
    }

    pub fn len(&self) -> usize {
        todo!()
    }

    pub fn is_empty(&self) -> bool {
        todo!()
    }

    /// Consumí la pila y devolvé sus elementos del tope a la base.
    pub fn into_vec(self) -> Vec<T> {
        todo!()
    }
}

// ── Ejercicio 10 ★★ ───────────────────────────────────────────────────────
/// **`Drop` y RAII**: al liberarse, cada `Noisy` deja registrado su nombre.
pub struct Noisy {
    pub name: String,
    pub log: SharedLog,
}

impl Drop for Noisy {
    /// Agregá `"drop <name>"` al log.
    fn drop(&mut self) {
        todo!()
    }
}

/// Creá `Noisy` "a" y después "b" en el mismo bloque, y dejá que se liberen al
/// salir. Al final, el log muestra **en qué orden** las liberó Rust.
pub fn drop_order_demo(log: &SharedLog) {
    todo!()
}

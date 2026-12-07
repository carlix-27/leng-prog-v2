//! Soluciones de referencia del tema 04.

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Point {
    pub x: f64,
    pub y: f64,
}

impl Point {
    pub fn new(x: f64, y: f64) -> Point {
        Point { x, y } // field init shorthand
    }

    pub fn distance(&self, other: &Point) -> f64 {
        ((self.x - other.x).powi(2) + (self.y - other.y).powi(2)).sqrt()
    }

    pub fn translate(&mut self, dx: f64, dy: f64) {
        self.x += dx;
        self.y += dy;
    }
}

pub fn are_collinear(a: &Point, b: &Point, c: &Point) -> bool {
    let cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    cross.abs() < 1e-9
}

impl Point {
    pub fn is_on_line(&self, a: &Point, b: &Point) -> bool {
        are_collinear(a, b, self) // self ya es &Point
    }
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Rectangle {
    pub lower_left: (i32, i32),
    pub upper_right: (i32, i32),
}

pub fn rectangle_area(r: &Rectangle) -> i32 {
    (r.upper_right.0 - r.lower_left.0) * (r.upper_right.1 - r.lower_left.1)
}

impl Rectangle {
    pub fn area(&self) -> i32 {
        rectangle_area(self)
    }

    pub fn intersection_area(&self, other: &Rectangle) -> i32 {
        let left = self.lower_left.0.max(other.lower_left.0);
        let right = self.upper_right.0.min(other.upper_right.0);
        let bottom = self.lower_left.1.max(other.lower_left.1);
        let top = self.upper_right.1.min(other.upper_right.1);
        if right <= left || top <= bottom {
            0
        } else {
            (right - left) * (top - bottom)
        }
    }
}

#[derive(Debug, Clone, PartialEq)]
pub struct Item {
    pub id: u32,
    pub stock: u32,
}

impl Item {
    pub fn new(id: u32) -> Item {
        Item { id, stock: 0 }
    }

    pub fn add_stock(&mut self, q: u32) {
        self.stock += q;
    }

    pub fn remove_stock(&mut self, q: u32) -> Result<(), String> {
        if q > self.stock {
            return Err(format!("stock insuficiente: {}", self.id));
        }
        self.stock -= q;
        Ok(())
    }
}

#[derive(Debug, Default)]
pub struct IntStack {
    items: Vec<i32>,
}

impl IntStack {
    pub fn new() -> IntStack {
        IntStack { items: Vec::new() }
    }
    pub fn push(&mut self, value: i32) {
        self.items.push(value);
    }
    pub fn pop(&mut self) -> Option<i32> {
        self.items.pop()
    }
    // Devuelve una referencia para no sacar el valor de la pila. Para i32 daría
    // igual devolver una copia, pero con elementos grandes evita clonar.
    pub fn peek(&self) -> Option<&i32> {
        self.items.last()
    }
    pub fn len(&self) -> usize {
        self.items.len()
    }
    pub fn is_empty(&self) -> bool {
        self.items.is_empty()
    }
}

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
    InvalidAmount,
    OverdraftExceeded,
    UnknownOperation(u8),
}

pub const PESOS_OVERDRAFT: f64 = 10_000.0;
pub const DOLLARS_OVERDRAFT: f64 = 8.0;

impl Account {
    pub fn new(number: u32, first_name: &str, last_name: &str) -> Account {
        Account {
            number,
            first_name: first_name.to_string(),
            last_name: last_name.to_string(),
            pesos: 0.0,
            dollars: 0.0,
        }
    }

    pub fn holder(&self) -> String {
        format!("{}, {}", self.last_name, self.first_name)
    }

    pub fn apply(&mut self, op: Operation) -> Result<(), BankError> {
        use Operation::*;
        let amount = match op {
            DepositPesos(a) | DepositDollars(a) | WithdrawPesos(a) | WithdrawDollars(a) => a,
        };
        if amount <= 0.0 {
            return Err(BankError::InvalidAmount);
        }
        // Calculamos el saldo nuevo *antes* de escribir: si hay error, nada cambió.
        match op {
            DepositPesos(a) => self.pesos += a,
            DepositDollars(a) => self.dollars += a,
            WithdrawPesos(a) => {
                let new_balance = self.pesos - a;
                if new_balance < -PESOS_OVERDRAFT {
                    return Err(BankError::OverdraftExceeded);
                }
                self.pesos = new_balance;
            }
            WithdrawDollars(a) => {
                let new_balance = self.dollars - a;
                if new_balance < -DOLLARS_OVERDRAFT {
                    return Err(BankError::OverdraftExceeded);
                }
                self.dollars = new_balance;
            }
        }
        Ok(())
    }
}

pub fn apply_code(account: &mut Account, code: u8, amount: f64) -> Result<(), BankError> {
    let op = match code {
        1 => Operation::DepositPesos(amount),
        2 => Operation::DepositDollars(amount),
        3 => Operation::WithdrawPesos(amount),
        4 => Operation::WithdrawDollars(amount),
        other => return Err(BankError::UnknownOperation(other)),
    };
    account.apply(op)
}

#[derive(Debug, Default)]
pub struct Inventory {
    items: Vec<Item>,
}

impl Inventory {
    pub fn new() -> Inventory {
        Inventory { items: Vec::new() }
    }

    pub fn add(&mut self, item: Item) -> bool {
        if self.find(item.id).is_some() {
            return false; // `item` se descarta acá
        }
        self.items.push(item);
        true
    }

    pub fn find(&self, id: u32) -> Option<&Item> {
        self.items.iter().find(|item| item.id == id)
    }

    pub fn find_mut(&mut self, id: u32) -> Option<&mut Item> {
        self.items.iter_mut().find(|item| item.id == id)
    }

    pub fn restock(&mut self, id: u32, q: u32) -> bool {
        match self.find_mut(id) {
            Some(item) => {
                item.add_stock(q);
                true
            }
            None => false,
        }
    }

    pub fn total_stock(&self) -> u32 {
        self.items.iter().map(|item| item.stock).sum()
    }

    // Recibe `self` por valor: el inventario se mueve dentro del método y deja
    // de existir para quien llamó.
    pub fn into_ids(self) -> Vec<u32> {
        self.items.into_iter().map(|item| item.id).collect()
    }
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Fraction {
    num: i64,
    den: i64,
}

fn gcd(a: i64, b: i64) -> i64 {
    if b == 0 {
        a.abs()
    } else {
        gcd(b, a % b)
    }
}

impl Fraction {
    pub fn new(num: i64, den: i64) -> Option<Fraction> {
        if den == 0 {
            return None;
        }
        let sign = if den < 0 { -1 } else { 1 };
        let g = gcd(num, den); // > 0 porque den != 0
        Some(Fraction {
            num: sign * num / g,
            den: sign * den / g,
        })
    }

    pub fn numerator(&self) -> i64 {
        self.num
    }

    pub fn denominator(&self) -> i64 {
        self.den
    }

    pub fn add(&self, other: &Fraction) -> Fraction {
        // Los denominadores son positivos, así que el producto nunca es 0.
        Fraction::new(self.num * other.den + other.num * self.den, self.den * other.den)
            .expect("denominador no nulo")
    }

    pub fn mul(&self, other: &Fraction) -> Fraction {
        Fraction::new(self.num * other.num, self.den * other.den).expect("denominador no nulo")
    }

    pub fn to_f64(&self) -> f64 {
        self.num as f64 / self.den as f64
    }
}

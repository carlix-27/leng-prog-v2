//! Soluciones de referencia del tema 05.

use std::cmp::Ordering;
use std::fmt;
use std::ops::{Add, Mul, Sub};

pub const PI: f32 = 3.1416;

pub trait Surface {
    fn surface(&self) -> f32;
}

pub struct Rectangle { pub base: f32, pub height: f32 }
pub struct Square { pub side: f32 }
pub struct Circle { pub radius: f32 }
pub struct Ellipse { pub major: f32, pub minor: f32 }
pub struct Triangle { pub base: f32, pub height: f32 }
pub struct Rhombus { pub major: f32, pub minor: f32 }

impl Surface for Rectangle {
    fn surface(&self) -> f32 { self.base * self.height }
}
impl Surface for Square {
    fn surface(&self) -> f32 { self.side * self.side }
}
impl Surface for Circle {
    fn surface(&self) -> f32 { PI * self.radius * self.radius }
}
impl Surface for Ellipse {
    fn surface(&self) -> f32 { PI * self.major * self.minor }
}
impl Surface for Triangle {
    fn surface(&self) -> f32 { self.base * self.height / 2.0 }
}
impl Surface for Rhombus {
    fn surface(&self) -> f32 { self.major * self.minor / 2.0 }
}

pub trait Named {
    fn first_name(&self) -> &str;
    fn last_name(&self) -> &str;
    // El método por defecto sólo puede usar lo que el trait garantiza.
    fn full_name(&self) -> String {
        format!("{} {}", self.first_name(), self.last_name())
    }
}

pub struct Person(pub String, pub String);

pub struct Student {
    pub name: String,
    pub last_name: String,
    pub university: String,
}

impl Named for Person {
    fn first_name(&self) -> &str { &self.0 }
    fn last_name(&self) -> &str { &self.1 }
}
impl Named for Student {
    fn first_name(&self) -> &str { &self.name }
    fn last_name(&self) -> &str { &self.last_name }
}

pub trait HasName {
    fn name(&self) -> String;
}
pub trait Enrolled: HasName {
    fn university(&self) -> String;
}
pub trait Programmer {
    fn fav_language(&self) -> String;
}
pub trait CsStudent: Programmer + Enrolled {
    fn git_username(&self) -> String;
}

pub fn greeting<T: CsStudent>(student: &T) -> String {
    format!(
        "Soy {}, estudio en {}, programo en {} y mi usuario es {}",
        student.name(),
        student.university(),
        student.fav_language(),
        student.git_username()
    )
}

pub struct Ada;

impl HasName for Ada {
    fn name(&self) -> String { "Ada".to_string() }
}
impl Enrolled for Ada {
    fn university(&self) -> String { "Austral".to_string() }
}
// Sin este impl: E0277 "the trait bound `Ada: Programmer` is not satisfied",
// señalando que `CsStudent` lo requiere.
impl Programmer for Ada {
    fn fav_language(&self) -> String { "Rust".to_string() }
}
impl CsStudent for Ada {
    fn git_username(&self) -> String { "ada99".to_string() }
}

#[derive(Debug, Clone, Copy)]
pub struct Fraction {
    pub num: i64,
    pub den: i64,
}

impl fmt::Display for Fraction {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        if self.den == 1 {
            write!(f, "{}", self.num)
        } else {
            write!(f, "{}/{}", self.num, self.den)
        }
    }
}

impl PartialEq for Fraction {
    fn eq(&self, other: &Fraction) -> bool {
        self.num * other.den == other.num * self.den
    }
}

impl PartialOrd for Fraction {
    fn partial_cmp(&self, other: &Fraction) -> Option<Ordering> {
        (self.num * other.den).partial_cmp(&(other.num * self.den))
    }
}

pub trait Describe {
    fn describe(&self) -> String;
}

impl Describe for i32 {
    fn describe(&self) -> String {
        match *self {
            n if n < 0 => "negativo".to_string(),
            0 => "cero".to_string(),
            _ => "positivo".to_string(),
        }
    }
}
impl Describe for bool {
    fn describe(&self) -> String {
        if *self { "verdadero" } else { "falso" }.to_string()
    }
}
impl Describe for Vec<i32> {
    fn describe(&self) -> String {
        if self.is_empty() {
            "lista vacia".to_string()
        } else {
            format!("lista de {} elementos", self.len())
        }
    }
}
impl Describe for Option<i32> {
    fn describe(&self) -> String {
        match self {
            None => "nada".to_string(),
            Some(n) => format!("algo: {}", n.describe()),
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Celsius(pub f64);

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Fahrenheit(pub f64);

impl From<Celsius> for Fahrenheit {
    fn from(c: Celsius) -> Fahrenheit {
        Fahrenheit(c.0 * 9.0 / 5.0 + 32.0)
    }
}
impl From<Fahrenheit> for Celsius {
    fn from(f: Fahrenheit) -> Celsius {
        Celsius((f.0 - 32.0) * 5.0 / 9.0)
    }
}

pub fn is_fever(t: Fahrenheit) -> bool {
    let c: Celsius = t.into();
    c.0 >= 38.0
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Complex {
    pub re: f64,
    pub im: f64,
}

impl Add for Complex {
    type Output = Complex;
    fn add(self, other: Complex) -> Complex {
        Complex { re: self.re + other.re, im: self.im + other.im }
    }
}
impl Sub for Complex {
    type Output = Complex;
    fn sub(self, other: Complex) -> Complex {
        Complex { re: self.re - other.re, im: self.im - other.im }
    }
}
impl Mul for Complex {
    type Output = Complex;
    fn mul(self, other: Complex) -> Complex {
        Complex {
            re: self.re * other.re - self.im * other.im,
            im: self.re * other.im + self.im * other.re,
        }
    }
}
impl fmt::Display for Complex {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        if self.im < 0.0 {
            write!(f, "{}-{}i", self.re, -self.im)
        } else {
            write!(f, "{}+{}i", self.re, self.im)
        }
    }
}

pub struct Countdown {
    pub current: u32,
}

impl Iterator for Countdown {
    type Item = u32;
    fn next(&mut self) -> Option<u32> {
        if self.current == 0 {
            None
        } else {
            let value = self.current;
            self.current -= 1;
            Some(value)
        }
    }
}

pub struct Fibonacci {
    a: u64,
    b: u64,
}

pub fn fibonacci() -> Fibonacci {
    Fibonacci { a: 0, b: 1 }
}

impl Iterator for Fibonacci {
    type Item = u64;
    fn next(&mut self) -> Option<u64> {
        let value = self.a;
        self.a = self.b;
        self.b += value;
        Some(value)
    }
}

pub fn even_fib_sum(limit: u64) -> u64 {
    fibonacci().take_while(|&n| n < limit).filter(|n| n % 2 == 0).sum()
}

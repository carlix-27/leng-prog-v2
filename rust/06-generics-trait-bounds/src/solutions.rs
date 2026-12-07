//! Soluciones de referencia del tema 06.

use std::fmt::Display;
use std::ops::Add;

// Sólo recorre y cuenta: nunca mira el contenido de un T.
pub fn count<T>(list: &[T]) -> usize {
    let mut n = 0;
    for _ in list {
        n += 1;
    }
    n
}

pub fn first<T>(list: &[T]) -> Option<&T> {
    list.first()
}

// `PartialOrd` alcanza para `>`. Con `Ord`, la prueba con f64 no compila,
// porque f64 no tiene orden total (NaN).
pub fn largest<T: PartialOrd>(list: &[T]) -> Option<&T> {
    let mut max = list.first()?;
    for item in list {
        if item > max {
            max = item;
        }
    }
    Some(max)
}

// Para devolver un T a partir de &T hay que copiarlo: `Copy` (o `Clone` y llamar a .clone()).
pub fn largest_copy<T: PartialOrd + Copy>(list: &[T]) -> Option<T> {
    let mut max = *list.first()?;
    for &item in list {
        if item > max {
            max = item;
        }
    }
    Some(max)
}

pub fn contains<T: PartialEq>(list: &[T], x: &T) -> bool {
    for item in list {
        if item == x {
            return true;
        }
    }
    false
}

pub fn count_occurrences<T: PartialEq>(list: &[T], x: &T) -> usize {
    list.iter().filter(|item| *item == x).count()
}

pub fn dedup_consecutive<T: PartialEq + Clone>(list: &[T]) -> Vec<T> {
    let mut out: Vec<T> = Vec::new();
    for item in list {
        if out.last() != Some(item) {
            out.push(item.clone());
        }
    }
    out
}

#[derive(Debug, Clone, PartialEq)]
pub struct Pair<T> {
    pub first: T,
    pub second: T,
}

impl<T> Pair<T> {
    pub fn new(first: T, second: T) -> Pair<T> {
        Pair { first, second }
    }

    pub fn swap(self) -> Pair<T> {
        Pair { first: self.second, second: self.first }
    }
}

// Impl condicional: estos métodos sólo existen para Pair<T> con T: PartialOrd + Copy.
impl<T: PartialOrd + Copy> Pair<T> {
    pub fn largest(&self) -> T {
        if self.second > self.first {
            self.second
        } else {
            self.first
        }
    }
}

impl<T: Display> Pair<T> {
    pub fn render(&self) -> String {
        format!("({}, {})", self.first, self.second)
    }
}

pub fn join_display<T>(items: &[T], sep: &str) -> String
where
    T: Display,
{
    let mut out = String::new();
    for (i, item) in items.iter().enumerate() {
        if i > 0 {
            out.push_str(sep);
        }
        out.push_str(&item.to_string());
    }
    out
}

// `&impl Display` es azúcar para `fn shout<T: Display>(item: &T)`.
pub fn shout(item: &impl Display) -> String {
    format!("{item}!")
}

#[derive(Debug, Clone, Copy, Default, PartialEq)]
pub struct Money(pub u32);

impl Add for Money {
    type Output = Money;
    fn add(self, other: Money) -> Money {
        Money(self.0 + other.0)
    }
}

// `Add<Output = T>`: "sumar dos T da un T". Sin esa parte, el resultado de
// `acc + x` sería de un tipo desconocido `<T as Add>::Output`.
pub fn sum_all<T>(items: &[T]) -> T
where
    T: Copy + Default + Add<Output = T>,
{
    let mut acc = T::default();
    for &x in items {
        acc = acc + x;
    }
    acc
}

pub fn min_max<T: PartialOrd + Copy>(items: &[T]) -> Option<(T, T)> {
    let first = *items.first()?;
    let mut lo = first;
    let mut hi = first;
    for &x in &items[1..] {
        if x < lo {
            lo = x;
        }
        if x > hi {
            hi = x;
        }
    }
    Some((lo, hi))
}

#[derive(Debug, Default)]
pub struct Stack<T> {
    items: Vec<T>,
}

impl<T> Stack<T> {
    pub fn new() -> Stack<T> {
        Stack { items: Vec::new() }
    }
    pub fn push(&mut self, value: T) {
        self.items.push(value);
    }
    pub fn pop(&mut self) -> Option<T> {
        self.items.pop()
    }
    pub fn peek(&self) -> Option<&T> {
        self.items.last()
    }
    pub fn len(&self) -> usize {
        self.items.len()
    }
    pub fn is_empty(&self) -> bool {
        self.items.is_empty()
    }
}

impl<T: Display> Stack<T> {
    pub fn render(&self) -> String {
        format!("[{}]", join_display(&self.items, ", "))
    }
}

impl<T: PartialOrd> Stack<T> {
    pub fn max(&self) -> Option<&T> {
        largest(&self.items)
    }
}

pub fn top_n<T: Ord + Clone>(items: &[T], n: usize) -> Vec<T> {
    let mut sorted = items.to_vec();
    sorted.sort();
    sorted.reverse();
    sorted.truncate(n);
    sorted
}

pub trait Loud {
    fn loud(&self) -> String;
}

// Blanket impl: una sola implementación cubre a todos los T que son Display.
impl<T: Display> Loud for T {
    fn loud(&self) -> String {
        format!("{}!", self.to_string().to_uppercase())
    }
}

pub fn largest_by_key<T, K, F>(items: &[T], key: F) -> Option<&T>
where
    K: PartialOrd,
    F: Fn(&T) -> K,
{
    let mut best = items.first()?;
    let mut best_key = key(best);
    for item in &items[1..] {
        let k = key(item);
        if k > best_key {
            best = item;
            best_key = k;
        }
    }
    Some(best)
}

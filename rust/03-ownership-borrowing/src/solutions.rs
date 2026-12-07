//! Soluciones de referencia del tema 03.

// Con `fn swap(mut a: i32, mut b: i32)` se intercambian copias locales:
// i32 es Copy y quien llama no ve ningún cambio.
pub fn swap(a: &mut i32, b: &mut i32) {
    let tmp = *a;
    *a = *b;
    *b = tmp;
    // También: std::mem::swap(a, b);
}

pub fn inc10(n: &mut i32) {
    *n += 10;
}

pub fn count_vowels(s: &str) -> usize {
    let mut count = 0;
    for c in s.chars() {
        if "aeiouAEIOU".contains(c) {
            count += 1;
        }
    }
    count
}

pub fn add_suffix(s: &mut String, suffix: &str) {
    s.push_str(suffix);
}

pub fn with_suffix(s: &str, suffix: &str) -> String {
    let mut out = s.to_string(); // copia: el original es prestado e inmutable
    out.push_str(suffix);
    out
}

// Quien llama pierde su variable (se movió). Recupera el valor por el retorno.
pub fn shout(s: String) -> String {
    let mut out = s.to_uppercase();
    out.push('!');
    out
}

// Desestructurar mueve cada componente a su variable: la tupla se consume.
pub fn swap_pair(pair: (String, String)) -> (String, String) {
    let (a, b) = pair;
    (b, a)
}

pub fn double_all(v: &mut Vec<i32>) {
    for x in v.iter_mut() {
        *x *= 2;
    }
}

// `&[i32]` acepta tanto `&Vec<i32>` (por deref coercion) como arreglos y
// porciones: es la firma más general para leer una secuencia.
pub fn doubled(v: &[i32]) -> Vec<i32> {
    let mut out = Vec::with_capacity(v.len());
    for x in v {
        out.push(x * 2);
    }
    out
}

pub fn append_moved(dest: &mut Vec<String>, src: Vec<String>) {
    for s in src {
        dest.push(s); // cada String se mueve: no se copia el texto
    }
    // También: dest.extend(src);
}

pub fn append_cloned(dest: &mut Vec<String>, src: &[String]) {
    for s in src {
        dest.push(s.clone()); // `s` es &String: para tener un String propio hay que clonar
    }
}

pub fn dedup_owned(names: Vec<String>) -> Vec<String> {
    let mut out: Vec<String> = Vec::new();
    for name in names {
        if !out.contains(&name) {
            out.push(name);
        }
        // si estaba repetido, `name` se descarta (drop) al final de la iteración
    }
    out
}

#[derive(Debug, Clone, PartialEq)]
pub struct Wallet {
    pub owner: String,
    pub balance: u32,
}

// `transfer(&mut w, &mut w, 5)` no compila (E0499): dos préstamos mutables del
// mismo valor. La regla evita el aliasing: si `from` y `to` fueran el mismo,
// la resta y la suma se pisarían de formas difíciles de razonar.
pub fn transfer(from: &mut Wallet, to: &mut Wallet, amount: u32) -> Result<(), String> {
    if from.balance < amount {
        return Err(format!("saldo insuficiente: {}", from.owner));
    }
    from.balance -= amount;
    to.balance += amount;
    Ok(())
}

// Si guardáramos `let longest = &v[i];` y después `v.remove(i)`, tendríamos un
// préstamo inmutable vivo mientras pedimos uno mutable (E0502). Guardar el
// índice (un usize, Copy) evita el conflicto.
pub fn take_longest(v: &mut Vec<String>) -> Option<String> {
    if v.is_empty() {
        return None;
    }
    let mut best = 0;
    for i in 1..v.len() {
        if v[i].len() > v[best].len() {
            best = i;
        }
    }
    Some(v.remove(best))
}

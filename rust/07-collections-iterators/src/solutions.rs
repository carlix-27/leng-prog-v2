//! Soluciones de referencia del tema 07.

use std::collections::{BTreeMap, HashMap};

pub fn first_word(s: &str) -> &str {
    match s.find(' ') {
        Some(i) => &s[..i],
        None => s,
    }
}

pub fn sum_evens_loop(v: &[i32]) -> i32 {
    let mut sum = 0;
    for &x in v {
        if x % 2 == 0 {
            sum += x;
        }
    }
    sum
}

pub fn sum_evens_iter(v: &[i32]) -> i32 {
    v.iter().filter(|x| *x % 2 == 0).sum()
}

pub fn reverse_in_place(v: &mut [i32]) {
    if v.is_empty() {
        return;
    }
    let (mut i, mut j) = (0, v.len() - 1);
    while i < j {
        v.swap(i, j);
        i += 1;
        j -= 1;
    }
}

pub fn rotate_right(v: &mut Vec<i32>) {
    if let Some(last) = v.pop() {
        v.insert(0, last);
    }
    // También: v.rotate_right(1) (en el lugar, sin reubicar).
}

pub fn get_or(v: &[i32], i: usize, default: i32) -> i32 {
    v.get(i).copied().unwrap_or(default)
}

fn normalize(word: &str) -> String {
    word.trim_matches(|c: char| !c.is_alphanumeric()).to_lowercase()
}

pub fn word_count(text: &str) -> HashMap<String, usize> {
    let mut counts = HashMap::new();
    for word in text.split_whitespace() {
        let w = normalize(word);
        if !w.is_empty() {
            *counts.entry(w).or_insert(0) += 1;
        }
    }
    counts
}

// BTreeMap mantiene las claves ordenadas, así el resultado sale ordenado.
pub fn word_length_histogram(text: &str) -> Vec<(usize, usize)> {
    let mut by_length: BTreeMap<usize, usize> = BTreeMap::new();
    for word in text.split_whitespace() {
        let letters = word.chars().filter(|c| c.is_alphabetic()).count();
        if (1..=15).contains(&letters) {
            *by_length.entry(letters).or_default() += 1;
        }
    }
    by_length.into_iter().collect()
}

pub fn render_histogram(histogram: &[(usize, usize)]) -> String {
    histogram
        .iter()
        .map(|(len, n)| format!("{len} | {}", "#".repeat(*n)))
        .collect::<Vec<_>>()
        .join("\n")
}

pub fn merge_sorted(a: &[i32], b: &[i32]) -> Vec<i32> {
    let mut out = Vec::with_capacity(a.len() + b.len());
    let (mut i, mut j) = (0, 0);
    while i < a.len() && j < b.len() {
        if a[i] <= b[j] {
            out.push(a[i]);
            i += 1;
        } else {
            out.push(b[j]);
            j += 1;
        }
    }
    out.extend_from_slice(&a[i..]);
    out.extend_from_slice(&b[j..]);
    out
}

pub fn apply_sales(stock: &mut HashMap<String, u32>, sales: &[(&str, u32)]) -> Vec<String> {
    let mut rejected = Vec::new();
    for &(product, qty) in sales {
        match stock.get_mut(product) {
            Some(available) if *available >= qty => *available -= qty,
            _ => rejected.push(product.to_string()),
        }
    }
    rejected
}

// El HashMap no garantiza orden: itera según el hash, no según las claves.
pub fn keys_above_threshold(numbers: &HashMap<i32, i32>, threshold: i32) -> Vec<i32> {
    let mut keys: Vec<i32> = numbers
        .iter()
        .filter(|(_, &v)| v > threshold)
        .map(|(&k, _)| k)
        .collect();
    keys.sort();
    keys
}

// Los &str apuntan a las claves del mapa: el resultado es válido mientras el
// mapa siga vivo y no se modifique (la elisión ata el lifetime de salida al de
// `scores`).
pub fn names_above(scores: &HashMap<String, i32>, threshold: i32) -> Vec<&str> {
    let mut names: Vec<&str> = scores
        .iter()
        .filter(|(_, &score)| score > threshold)
        .map(|(name, _)| name.as_str())
        .collect();
    names.sort();
    names
}

pub fn group_by_initial(words: &[&str]) -> HashMap<char, Vec<String>> {
    let mut groups: HashMap<char, Vec<String>> = HashMap::new();
    for word in words {
        if let Some(c) = word.chars().next() {
            let key = c.to_lowercase().next().unwrap_or(c);
            groups.entry(key).or_default().push(word.to_string());
        }
    }
    groups
}

pub fn top_k_words(text: &str, k: usize) -> Vec<(String, usize)> {
    let mut entries: Vec<(String, usize)> = word_count(text).into_iter().collect();
    entries.sort_by(|a, b| b.1.cmp(&a.1).then(a.0.cmp(&b.0)));
    entries.truncate(k);
    entries
}

pub fn invert(grades: &HashMap<String, u32>) -> HashMap<u32, Vec<String>> {
    let mut by_grade: HashMap<u32, Vec<String>> = HashMap::new();
    for (name, &grade) in grades {
        by_grade.entry(grade).or_default().push(name.clone());
    }
    for names in by_grade.values_mut() {
        names.sort();
    }
    by_grade
}

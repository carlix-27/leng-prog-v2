//! Soluciones de referencia del tema 09.

// Hay dos referencias de entrada y la salida puede venir de cualquiera: sin
// `'a`, la elisión no puede decidir (E0106). `first_word` tiene una sola
// entrada, y la regla 2 de elisión le asigna ese lifetime a la salida.
pub fn longest<'a>(x: &'a str, y: &'a str) -> &'a str {
    if x.len() >= y.len() {
        x
    } else {
        y
    }
}

pub fn longer<'a>(s1: &'a String, s2: &'a String) -> &'a String {
    if s1.len() >= s2.len() {
        s1
    } else {
        s2
    }
}

// Si `prefix` llevara 'a, quien llama tendría que mantener vivo el prefijo
// mientras use el resultado, una restricción que no hace falta.
pub fn find_by_prefix<'a>(items: &'a [String], prefix: &str) -> Option<&'a String> {
    items.iter().find(|item| item.starts_with(prefix))
}

pub fn weekday_name(n: u32) -> Option<&'static str> {
    match n {
        1 => Some("lunes"),
        2 => Some("martes"),
        3 => Some("miercoles"),
        4 => Some("jueves"),
        5 => Some("viernes"),
        6 => Some("sabado"),
        7 => Some("domingo"),
        _ => None,
    }
}

#[derive(Debug, PartialEq)]
pub struct Name<'a> {
    pub first: &'a str,
    pub last: &'a str,
}

pub fn parse_name(full: &str) -> Option<Name<'_>> {
    let i = full.find(' ')?;
    Some(Name { first: &full[..i], last: &full[i + 1..] })
}

impl<'a> Name<'a> {
    pub fn initials(&self) -> String {
        let mut out = String::new();
        for part in [self.first, self.last] {
            if let Some(c) = part.chars().next() {
                out.push(c);
                out.push('.');
            }
        }
        out
    }

    pub fn last_name(&self) -> &'a str {
        self.last
    }
}

// Una sola referencia de entrada: la elisión ata ambas salidas a `s`.
pub fn split_once_at(s: &str, sep: char) -> Option<(&str, &str)> {
    let i = s.find(sep)?;
    Some((&s[..i], &s[i + sep.len_utf8()..]))
}

pub struct Highlighter<'a> {
    text: &'a str,
}

impl<'a> Highlighter<'a> {
    pub fn new(text: &'a str) -> Highlighter<'a> {
        Highlighter { text }
    }

    pub fn longest_word(&self) -> &'a str {
        let mut best = "";
        for word in self.text.split_whitespace() {
            if word.len() > best.len() {
                best = word;
            }
        }
        best
    }

    pub fn words_with(&self, c: char) -> Vec<&'a str> {
        self.text.split_whitespace().filter(|w| w.contains(c)).collect()
    }
}

pub fn shortest_and_longest<'a>(words: &[&'a str]) -> Option<(&'a str, &'a str)> {
    let first = *words.first()?;
    let (mut shortest, mut longest) = (first, first);
    for &w in &words[1..] {
        if w.len() < shortest.len() {
            shortest = w;
        }
        if w.len() > longest.len() {
            longest = w;
        }
    }
    Some((shortest, longest))
}

pub struct Tokenizer<'a> {
    input: &'a str,
    pos: usize,
}

impl<'a> Tokenizer<'a> {
    pub fn new(input: &'a str) -> Tokenizer<'a> {
        Tokenizer { input, pos: 0 }
    }

    pub fn next_token(&mut self) -> Option<&'a str> {
        let rest = &self.input[self.pos..];
        let start = self.pos + (rest.len() - rest.trim_start().len());
        if start >= self.input.len() {
            self.pos = self.input.len();
            return None;
        }
        let after_start = &self.input[start..];
        let end = start + after_start.find(char::is_whitespace).unwrap_or(after_start.len());
        self.pos = end;
        Some(&self.input[start..end]) // slice de `input` ('a), no de `self`
    }
}

impl<'a> Iterator for Tokenizer<'a> {
    type Item = &'a str;
    fn next(&mut self) -> Option<&'a str> {
        self.next_token()
    }
}

#[derive(Debug)]
pub struct Config<'a> {
    entries: Vec<(&'a str, &'a str)>,
}

pub fn parse_config(text: &str) -> Config<'_> {
    let mut entries = Vec::new();
    for line in text.lines() {
        let line = line.trim();
        if line.is_empty() || line.starts_with('#') {
            continue;
        }
        if let Some((key, value)) = split_once_at(line, '=') {
            entries.push((key.trim(), value.trim()));
        }
    }
    Config { entries }
}

impl<'a> Config<'a> {
    pub fn get(&self, key: &str) -> Option<&'a str> {
        self.entries.iter().rev().find(|(k, _)| *k == key).map(|(_, v)| *v)
    }

    pub fn len(&self) -> usize {
        self.entries.len()
    }
}

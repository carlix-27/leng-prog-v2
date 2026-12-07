//! Solución de referencia del examen 2.

use std::collections::HashMap;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum Kind {
    Temperature,
    Humidity,
}

#[derive(Debug, Clone, PartialEq)]
pub struct Reading<'a> {
    pub time: &'a str,
    pub kind: Kind,
    pub room: &'a str,
    pub value: f64,
}

#[derive(Debug, PartialEq)]
pub enum ParseError {
    MissingField(&'static str),
    UnknownKind(String),
    BadValue(String),
}

pub fn parse_reading(line: &str) -> Result<Reading<'_>, ParseError> {
    let mut fields = line.split_whitespace();
    let mut next = |name: &'static str| fields.next().ok_or(ParseError::MissingField(name));
    let time = next("hora")?;
    let kind = next("tipo")?;
    let room = next("ambiente")?;
    let value = next("valor")?;
    let kind = match kind {
        "temp" => Kind::Temperature,
        "hum" => Kind::Humidity,
        other => return Err(ParseError::UnknownKind(other.to_string())),
    };
    let value = value.parse::<f64>().map_err(|_| ParseError::BadValue(value.to_string()))?;
    Ok(Reading { time, kind, room, value })
}

pub fn parse_log(text: &str) -> (Vec<Reading<'_>>, Vec<(usize, ParseError)>) {
    let mut readings = Vec::new();
    let mut errors = Vec::new();
    for (i, line) in text.lines().enumerate() {
        let trimmed = line.trim();
        if trimmed.is_empty() || trimmed.starts_with('#') {
            continue;
        }
        match parse_reading(line) {
            Ok(r) => readings.push(r),
            Err(e) => errors.push((i + 1, e)),
        }
    }
    (readings, errors)
}

#[derive(Debug, PartialEq)]
pub struct Summary {
    pub count: usize,
    pub min: f64,
    pub max: f64,
    pub mean: f64,
}

pub fn summarize<T, F>(items: &[T], value: F) -> Option<Summary>
where
    F: Fn(&T) -> f64,
{
    if items.is_empty() {
        return None;
    }
    let (mut min, mut max, mut total) = (f64::INFINITY, f64::NEG_INFINITY, 0.0);
    for item in items {
        let v = value(item);
        min = min.min(v);
        max = max.max(v);
        total += v;
    }
    Some(Summary { count: items.len(), min, max, mean: total / items.len() as f64 })
}

pub fn max_by_room<'a>(readings: &[Reading<'a>], kind: Kind) -> HashMap<&'a str, f64> {
    let mut maxes: HashMap<&'a str, f64> = HashMap::new();
    for r in readings.iter().filter(|r| r.kind == kind) {
        let entry = maxes.entry(r.room).or_insert(r.value);
        if r.value > *entry {
            *entry = r.value;
        }
    }
    maxes
}

// K: PartialOrd alcanza (permite f64); con Ord no se podría ordenar por f64.
pub fn top_by<T, K, F>(items: &[T], n: usize, key: F) -> Vec<&T>
where
    K: PartialOrd,
    F: Fn(&T) -> K,
{
    let mut refs: Vec<&T> = items.iter().collect();
    refs.sort_by(|a, b| key(b).partial_cmp(&key(a)).unwrap_or(std::cmp::Ordering::Equal));
    refs.truncate(n);
    refs
}

pub fn alerts(readings: &[Reading], limit: f64) -> Vec<String> {
    readings
        .iter()
        .filter(|r| r.kind == Kind::Temperature && r.value > limit)
        .map(|r| format!("{}: {:.1} a las {}", r.room, r.value, r.time))
        .collect()
}

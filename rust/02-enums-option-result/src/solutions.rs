//! Soluciones de referencia del tema 02.

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum TrafficLight {
    Red,
    Yellow,
    Green,
}

pub fn next_light(light: TrafficLight) -> TrafficLight {
    match light {
        TrafficLight::Red => TrafficLight::Green,
        TrafficLight::Green => TrafficLight::Yellow,
        TrafficLight::Yellow => TrafficLight::Red,
    }
}

// Sin un brazo, el compilador rechaza el match: E0004 "non-exhaustive patterns".
pub fn action(light: TrafficLight) -> &'static str {
    match light {
        TrafficLight::Red => "Stop",
        TrafficLight::Yellow => "Wait",
        TrafficLight::Green => "Go",
    }
}

pub fn safe_divide(a: f64, b: f64) -> Result<f64, String> {
    if b == 0.0 {
        Err("division por cero".to_string())
    } else {
        Ok(a / b)
    }
}

pub fn describe_option(o: Option<i32>) -> String {
    match o {
        Some(v) => format!("valor: {v}"),
        None => "sin valor".to_string(),
    }
}

pub fn double_or_zero(o: Option<i32>) -> i32 {
    o.map(|x| x * 2).unwrap_or(0)
}

pub fn add_options(a: Option<i32>, b: Option<i32>) -> Option<i32> {
    match (a, b) {
        (Some(x), Some(y)) => Some(x + y),
        _ => None,
    }
}

pub fn solve_quadratic_real(a: f64, b: f64, c: f64) -> Option<(f64, f64)> {
    let delta = b * b - 4.0 * a * c;
    if delta < 0.0 {
        None
    } else {
        let root = delta.sqrt();
        Some(((-b - root) / (2.0 * a), (-b + root) / (2.0 * a)))
    }
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Complex(pub f64, pub f64);

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum QuadraticResult {
    Reals(f64, f64),
    Single(f64),
    Complexes(Complex, Complex),
}

pub fn solve_quadratic(a: f64, b: f64, c: f64) -> QuadraticResult {
    let delta = b * b - 4.0 * a * c;
    let two_a = 2.0 * a;
    if delta > 0.0 {
        let root = delta.sqrt();
        QuadraticResult::Reals((-b - root) / two_a, (-b + root) / two_a)
    } else if delta == 0.0 {
        QuadraticResult::Single(-b / two_a)
    } else {
        let re = -b / two_a;
        let im = (-delta).sqrt() / two_a;
        QuadraticResult::Complexes(Complex(re, -im), Complex(re, im))
    }
}

#[derive(Debug, PartialEq)]
pub enum FactorialError {
    Negative,
    Overflow,
}

pub fn checked_factorial(n: i64) -> Result<u64, FactorialError> {
    if n < 0 {
        return Err(FactorialError::Negative);
    }
    let mut acc: u64 = 1;
    for i in 2..=n as u64 {
        acc = acc.checked_mul(i).ok_or(FactorialError::Overflow)?;
    }
    Ok(acc)
}

fn gcd(a: u64, b: u64) -> u64 {
    if b == 0 {
        a
    } else {
        gcd(b, a % b)
    }
}

pub fn mod_inverse(n: u64, z: u64) -> Option<u64> {
    if gcd(n, z) != 1 {
        return None;
    }
    // Con mcd = 1 el inverso existe y está en 1..z; `find` devuelve el primero.
    (1..z).find(|q| (n * q) % z == 1)
}

pub fn binary_search(sorted: &[i32], target: i32) -> Option<usize> {
    // Intervalo semiabierto [lo, hi): nunca hace falta restar 1 a un usize.
    let (mut lo, mut hi) = (0, sorted.len());
    while lo < hi {
        let mid = lo + (hi - lo) / 2;
        if sorted[mid] < target {
            lo = mid + 1;
        } else {
            hi = mid; // sorted[mid] >= target: la primera aparición está en [lo, mid]
        }
    }
    if lo < sorted.len() && sorted[lo] == target {
        Some(lo)
    } else {
        None
    }
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Evaluation {
    pub grade: u8,
    pub retake: Option<u8>,
}

#[derive(Debug, PartialEq)]
pub enum CourseStatus {
    Promoted(u8),
    FinalExam,
    RetakeCourse,
}

const PASS: u8 = 4;
const PROMOTION: u8 = 8;

fn ceil_div(sum: u32, n: u32) -> u8 {
    ((sum + n - 1) / n) as u8
}

/// Nota con la que quedó aprobada cada instancia, o `None` si no la aprobó.
fn passing_grade(e: Evaluation) -> Option<u8> {
    if e.grade >= PASS {
        Some(e.grade)
    } else {
        e.retake.filter(|r| *r >= PASS)
    }
}

pub fn course_status(evals: [Evaluation; 3]) -> CourseStatus {
    let failed_first = evals.iter().filter(|e| e.grade < PASS).count();
    if failed_first >= 2 {
        return CourseStatus::RetakeCourse;
    }
    if evals.iter().any(|e| passing_grade(*e).is_none()) {
        return CourseStatus::RetakeCourse;
    }
    if failed_first == 0 && evals.iter().all(|e| e.grade >= PROMOTION) {
        let sum: u32 = evals.iter().map(|e| e.grade as u32).sum();
        CourseStatus::Promoted(ceil_div(sum, 3))
    } else {
        CourseStatus::FinalExam
    }
}

pub fn final_grade(evals: [Evaluation; 3], exam: Option<u8>) -> Option<u8> {
    match course_status(evals) {
        CourseStatus::Promoted(g) => Some(g),
        CourseStatus::RetakeCourse => None,
        CourseStatus::FinalExam => {
            let exam = exam?; // ausente: None
            if exam < PASS {
                return Some(exam);
            }
            let mut sum = exam as u32;
            for e in evals {
                // En FinalExam todas las instancias están aprobadas.
                sum += passing_grade(e).unwrap_or(0) as u32;
            }
            Some(ceil_div(sum, 4))
        }
    }
}

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum Command {
    Push(i32),
    Pop,
    Add,
    Mul,
}

#[derive(Debug, PartialEq)]
pub enum ParseError {
    Empty,
    UnknownCommand(String),
    MissingArgument,
    InvalidNumber(String),
    TooManyArguments,
}

pub fn parse_command(line: &str) -> Result<Command, ParseError> {
    let mut words = line.split_whitespace();
    let name = words.next().ok_or(ParseError::Empty)?;
    let command = match name {
        "push" => {
            let arg = words.next().ok_or(ParseError::MissingArgument)?;
            let n = arg
                .parse::<i32>()
                .map_err(|_| ParseError::InvalidNumber(arg.to_string()))?;
            Command::Push(n)
        }
        "pop" => Command::Pop,
        "add" => Command::Add,
        "mul" => Command::Mul,
        other => return Err(ParseError::UnknownCommand(other.to_string())),
    };
    match words.next() {
        Some(_) => Err(ParseError::TooManyArguments),
        None => Ok(command),
    }
}

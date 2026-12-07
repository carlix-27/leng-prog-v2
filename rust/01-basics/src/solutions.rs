//! Soluciones de referencia del tema 01. Mirá primero tu intento.

pub fn is_leap_year(year: u32) -> bool {
    (year % 4 == 0 && year % 100 != 0) || year % 400 == 0
}

pub fn cube(x: f64) -> f64 {
    x * x * x
}

pub fn hypotenuse(a: f64, b: f64) -> f64 {
    (a * a + b * b).sqrt()
}

// `if` es una expresión: ambas ramas devuelven u64 y el valor sale de la función.
pub fn factorial(n: u64) -> u64 {
    if n == 0 {
        1
    } else {
        n * factorial(n - 1)
    }
}

// `2..=n` incluye a n. Con `2..n` faltaría el último factor.
pub fn factorial_iter(n: u64) -> u64 {
    let mut acc = 1;
    for i in 2..=n {
        acc *= i;
    }
    acc
}

pub fn is_prime(n: u64) -> bool {
    if n < 2 {
        return false;
    }
    let mut d = 2;
    while d * d <= n {
        if n % d == 0 {
            return false;
        }
        d += 1;
    }
    true
}

pub fn count_primes_up_to(limit: u64) -> u32 {
    let mut count = 0;
    for n in 0..=limit {
        if is_prime(n) {
            count += 1;
        }
    }
    count
}

pub fn digit_sum(n: u64) -> u64 {
    let mut n = n; // shadowing: un binding nuevo y mutable
    let mut sum = 0;
    while n > 0 {
        sum += n % 10;
        n /= 10;
    }
    sum
}

pub fn gcd(a: u64, b: u64) -> u64 {
    if a == b {
        a
    } else if a > b {
        gcd(a - b, b)
    } else {
        gcd(a, b - a)
    }
}

// Cada paso reemplaza al mayor por un resto, que es menor que el divisor:
// los valores bajan al menos a la mitad cada dos pasos.
pub fn gcd_fast(a: u64, b: u64) -> u64 {
    if b == 0 {
        a
    } else {
        gcd_fast(b, a % b)
    }
}

pub fn average(t: (i32, i32, i32, i32)) -> f64 {
    (t.0 as f64 + t.1 as f64 + t.2 as f64 + t.3 as f64) / 4.0
}

pub fn std_dev(t: (i32, i32, i32, i32)) -> f64 {
    let avg = average(t);
    let (a, b, c, d) = t;
    let mut sum = 0.0;
    for x in [a, b, c, d] {
        let diff = x as f64 - avg;
        sum += diff * diff;
    }
    (sum / 4.0).sqrt()
}

pub fn fibonacci(n: u32) -> u64 {
    let (mut a, mut b, mut i) = (0u64, 1u64, 0u32);
    loop {
        if i == n {
            break a; // el loop vale `a`, y es la última expresión de la función
        }
        let next = a + b;
        a = b;
        b = next;
        i += 1;
    }
}

pub fn merge_sorted(a: [i32; 4], b: [i32; 6]) -> [i32; 10] {
    let mut out = [0; 10];
    let (mut i, mut j) = (0, 0);
    for slot in out.iter_mut() {
        // Tomamos de `a` si todavía quedan elementos y (b se agotó o a[i] <= b[j]).
        if i < a.len() && (j >= b.len() || a[i] <= b[j]) {
            *slot = a[i];
            i += 1;
        } else {
            *slot = b[j];
            j += 1;
        }
    }
    out
}

pub fn collatz_steps(n: u64) -> u32 {
    let mut n = n;
    let mut steps = 0;
    while n != 1 {
        n = if n % 2 == 0 { n / 2 } else { 3 * n + 1 };
        steps += 1;
    }
    steps
}

pub fn longest_collatz_below(limit: u64) -> (u64, u32) {
    let mut best = (1, 0);
    for n in 1..limit {
        let steps = collatz_steps(n);
        if steps > best.1 {
            best = (n, steps); // `>` estricto: ante empate queda el menor n
        }
    }
    best
}

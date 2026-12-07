use basics::*;

fn assert_close(actual: f64, expected: f64) {
    assert!(
        (actual - expected).abs() < 1e-6,
        "esperado {expected}, obtenido {actual}"
    );
}

#[test]
fn ej1_leap_years() {
    for year in [2016, 2000, 1600, 1980, 2024] {
        assert!(is_leap_year(year), "{year} es bisiesto");
    }
    for year in [1900, 1700, 2023, 2100, 1] {
        assert!(!is_leap_year(year), "{year} no es bisiesto");
    }
}

#[test]
fn ej2_cube_and_hypotenuse() {
    assert_close(cube(3.0), 27.0);
    assert_close(cube(-2.0), -8.0);
    assert_close(cube(0.5), 0.125);
    assert_close(hypotenuse(3.0, 4.0), 5.0);
    assert_close(hypotenuse(5.0, 12.0), 13.0);
    assert_close(hypotenuse(0.0, 2.0), 2.0);
}

#[test]
fn ej3_factorial() {
    for (n, expected) in [(0, 1), (1, 1), (5, 120), (10, 3_628_800), (20, 2_432_902_008_176_640_000)] {
        assert_eq!(factorial(n), expected, "factorial({n})");
        assert_eq!(factorial_iter(n), expected, "factorial_iter({n})");
    }
}

#[test]
fn ej4_primes() {
    let primes = [2, 3, 5, 7, 11, 13, 97, 7919];
    let composites = [0, 1, 4, 9, 15, 49, 100, 7917];
    for p in primes {
        assert!(is_prime(p), "{p} es primo");
    }
    for c in composites {
        assert!(!is_prime(c), "{c} no es primo");
    }
    assert_eq!(count_primes_up_to(1), 0);
    assert_eq!(count_primes_up_to(2), 1);
    assert_eq!(count_primes_up_to(10), 4);
    assert_eq!(count_primes_up_to(100), 25);
}

#[test]
fn ej5_digit_sum() {
    assert_eq!(digit_sum(4122), 9);
    assert_eq!(digit_sum(0), 0);
    assert_eq!(digit_sum(7), 7);
    assert_eq!(digit_sum(9999), 36);
    assert_eq!(digit_sum(1_000_000), 1);
}

#[test]
fn ej6_gcd() {
    for (a, b, expected) in [(48, 18, 6), (18, 48, 6), (7, 7, 7), (17, 5, 1), (100, 75, 25)] {
        assert_eq!(gcd(a, b), expected, "gcd({a}, {b})");
        assert_eq!(gcd_fast(a, b), expected, "gcd_fast({a}, {b})");
    }
    assert_eq!(gcd_fast(0, 5), 5);
    assert_eq!(gcd_fast(5, 0), 5);
}

#[test]
fn ej7_average_and_std_dev() {
    assert_close(average((1, 3, 4, 6)), 3.5);
    assert_close(average((-2, 2, -4, 4)), 0.0);
    assert_close(average((1, 1, 1, 2)), 1.25);
    assert_close(std_dev((1, 3, 4, 6)), 3.25f64.sqrt());
    assert_close(std_dev((5, 5, 5, 5)), 0.0);
    assert_close(std_dev((2, 4, 4, 6)), 2.0f64.sqrt());
}

#[test]
fn ej8_fibonacci() {
    let first = [0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55];
    for (n, expected) in first.iter().enumerate() {
        assert_eq!(fibonacci(n as u32), *expected, "F({n})");
    }
    assert_eq!(fibonacci(50), 12_586_269_025);
    assert_eq!(fibonacci(92), 7_540_113_804_746_346_429);
}

#[test]
fn ej9_merge_sorted() {
    assert_eq!(
        merge_sorted([1, 3, 4, 7], [1, 2, 2, 8, 11, 14]),
        [1, 1, 2, 2, 3, 4, 7, 8, 11, 14]
    );
    assert_eq!(
        merge_sorted([20, 21, 22, 23], [1, 2, 3, 4, 5, 6]),
        [1, 2, 3, 4, 5, 6, 20, 21, 22, 23]
    );
    assert_eq!(
        merge_sorted([-5, 0, 0, 9], [-5, -1, 0, 9, 9, 10]),
        [-5, -5, -1, 0, 0, 0, 9, 9, 9, 10]
    );
}

#[test]
fn ej10_collatz() {
    assert_eq!(collatz_steps(1), 0);
    assert_eq!(collatz_steps(2), 1);
    assert_eq!(collatz_steps(6), 8);
    assert_eq!(collatz_steps(27), 111);
    assert_eq!(longest_collatz_below(2), (1, 0));
    assert_eq!(longest_collatz_below(10), (9, 19));
    assert_eq!(longest_collatz_below(100), (97, 118));
}

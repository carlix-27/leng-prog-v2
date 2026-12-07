use traits::*;

fn assert_close(actual: f64, expected: f64) {
    assert!((actual - expected).abs() < 1e-4, "esperado {expected}, obtenido {actual}");
}

#[test]
fn ej1_surfaces() {
    assert_close(Rectangle { base: 3.0, height: 2.0 }.surface() as f64, 6.0);
    assert_close(Square { side: 4.0 }.surface() as f64, 16.0);
    assert_close(Circle { radius: 2.0 }.surface() as f64, 12.5664);
    assert_close(Ellipse { major: 3.0, minor: 2.0 }.surface() as f64, 18.8496);
    assert_close(Triangle { base: 6.0, height: 3.0 }.surface() as f64, 9.0);
    assert_close(Rhombus { major: 8.0, minor: 5.0 }.surface() as f64, 20.0);
}

#[test]
fn ej2_named() {
    let p = Person("Grace".to_string(), "Hopper".to_string());
    assert_eq!(p.first_name(), "Grace");
    assert_eq!(p.full_name(), "Grace Hopper");
    let s = Student {
        name: "Alan".to_string(),
        last_name: "Turing".to_string(),
        university: "Cambridge".to_string(),
    };
    assert_eq!(s.last_name(), "Turing");
    assert_eq!(s.full_name(), "Alan Turing");
}

#[test]
fn ej3_supertraits() {
    assert_eq!(
        greeting(&Ada),
        "Soy Ada, estudio en Austral, programo en Rust y mi usuario es ada99"
    );
}

#[test]
fn ej4_display_fraction() {
    assert_eq!(Fraction { num: 3, den: 4 }.to_string(), "3/4");
    assert_eq!(Fraction { num: -1, den: 2 }.to_string(), "-1/2");
    assert_eq!(Fraction { num: 5, den: 1 }.to_string(), "5");
    assert_eq!(format!("[{}]", Fraction { num: 2, den: 4 }), "[2/4]");
}

#[test]
fn ej5_fraction_eq_and_ord() {
    let f = |num, den| Fraction { num, den };
    assert_eq!(f(1, 2), f(2, 4));
    assert_ne!(f(1, 2), f(2, 3));
    assert!(f(1, 2) > f(3, 8));
    assert!(f(1, 2) < f(2, 3));
    assert!(f(-1, 2) < f(0, 5));
    assert!(f(2, 4) <= f(1, 2));
    let mut v = vec![f(2, 3), f(1, 4), f(1, 2), f(-3, 4)];
    v.sort_by(|a, b| a.partial_cmp(b).unwrap());
    assert_eq!(v, vec![f(-3, 4), f(1, 4), f(1, 2), f(2, 3)]);
}

#[test]
fn ej6_describe_foreign_types() {
    assert_eq!((-5i32).describe(), "negativo");
    assert_eq!(0i32.describe(), "cero");
    assert_eq!(7i32.describe(), "positivo");
    assert_eq!(true.describe(), "verdadero");
    assert_eq!(false.describe(), "falso");
    assert_eq!(Vec::<i32>::new().describe(), "lista vacia");
    assert_eq!(vec![1i32, 2, 3].describe(), "lista de 3 elementos");
    assert_eq!(None::<i32>.describe(), "nada");
    assert_eq!(Some(-2i32).describe(), "algo: negativo");
}

#[test]
fn ej7_from_into() {
    assert_eq!(Fahrenheit::from(Celsius(100.0)), Fahrenheit(212.0));
    assert_eq!(Celsius::from(Fahrenheit(32.0)), Celsius(0.0));
    let f: Fahrenheit = Celsius(-40.0).into();
    assert_eq!(f, Fahrenheit(-40.0));
    assert!(is_fever(Fahrenheit(102.0)));
    assert!(is_fever(Fahrenheit(104.0)));
    assert!(!is_fever(Fahrenheit(98.6)));
    assert!(!is_fever(Fahrenheit(100.0)));
}

#[test]
fn ej8_complex_operators() {
    let a = Complex { re: 3.0, im: 4.0 };
    let b = Complex { re: 1.0, im: -2.0 };
    assert_eq!(a + b, Complex { re: 4.0, im: 2.0 });
    assert_eq!(a - b, Complex { re: 2.0, im: 6.0 });
    assert_eq!(a * b, Complex { re: 11.0, im: -2.0 });
    let i = Complex { re: 0.0, im: 1.0 };
    assert_eq!(i * i, Complex { re: -1.0, im: 0.0 });
    assert_eq!(a.to_string(), "3+4i");
    assert_eq!(b.to_string(), "1-2i");
    assert_eq!(i.to_string(), "0+1i");
}

#[test]
fn ej9_iterators() {
    assert_eq!(Countdown { current: 3 }.collect::<Vec<_>>(), vec![3, 2, 1]);
    assert_eq!(Countdown { current: 0 }.count(), 0);
    assert_eq!(Countdown { current: 100 }.sum::<u32>(), 5050);
    assert_eq!(fibonacci().take(10).collect::<Vec<_>>(), vec![0, 1, 1, 2, 3, 5, 8, 13, 21, 34]);
    assert_eq!(fibonacci().nth(50), Some(12_586_269_025));
    assert_eq!(even_fib_sum(100), 44);
    assert_eq!(even_fib_sum(4_000_000), 4_613_732);
}

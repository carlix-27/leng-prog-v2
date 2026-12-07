use dynamic_dispatch::*;
use std::f64::consts::PI;

fn close(a: f64, b: f64) -> bool {
    (a - b).abs() < 1e-9
}

fn zoo() -> Vec<Box<dyn Shape>> {
    vec![
        Box::new(Circle { radius: 1.0 }),
        Box::new(Rectangle { width: 2.0, height: 3.0 }),
        Box::new(Triangle { base: 4.0, height: 3.0 }),
    ]
}

#[test]
fn ej1_shapes() {
    assert!(close(Circle { radius: 2.0 }.area(), 4.0 * PI));
    assert!(close(Rectangle { width: 2.0, height: 3.0 }.area(), 6.0));
    assert!(close(Triangle { base: 4.0, height: 3.0 }.area(), 6.0));
    assert_eq!(Circle { radius: 1.0 }.name(), "circulo");
    assert_eq!(Rectangle { width: 1.0, height: 1.0 }.name(), "rectangulo");
    assert_eq!(Triangle { base: 1.0, height: 1.0 }.name(), "triangulo");
}

#[test]
fn ej2_heterogeneous_vec() {
    let shapes = zoo();
    assert!(close(total_area(&shapes), PI + 12.0));
    assert_eq!(names(&shapes), vec!["circulo", "rectangulo", "triangulo"]);
    assert!(close(total_area(&[]), 0.0));
}

#[test]
fn ej3_static_vs_dynamic() {
    let c = Circle { radius: 1.0 };
    assert_eq!(print_area(&c), "circulo: 3.14");
    assert_eq!(print_area(&Rectangle { width: 1.5, height: 2.0 }), "rectangulo: 3.00");
    let squares = [Rectangle { width: 1.0, height: 1.0 }, Rectangle { width: 2.0, height: 2.0 }];
    assert!(close(total_area_static(&squares), 5.0));
    assert_eq!(std::mem::size_of::<&dyn Shape>(), 2 * std::mem::size_of::<&Circle>(), "fat pointer");
}

#[test]
fn ej4_largest() {
    let shapes = zoo();
    let big = largest(&shapes).unwrap();
    assert_eq!(big.name(), "rectangulo", "empate 6.0 contra 6.0: el primero");
    let more: Vec<Box<dyn Shape>> =
        vec![Box::new(Triangle { base: 1.0, height: 1.0 }), Box::new(Circle { radius: 10.0 })];
    assert_eq!(largest(&more).unwrap().name(), "circulo");
    assert!(largest(&[]).is_none());
}

#[test]
fn ej5_animals() {
    let farm: Vec<Box<dyn Animal>> = ["perro", "gato", "vaca", "dragon"]
        .iter()
        .zip(["Firulais", "Michi", "Lola", "Smaug"])
        .filter_map(|(kind, name)| make_animal(kind, name))
        .collect();
    assert_eq!(farm.len(), 3);
    assert_eq!(chorus(&farm), vec!["Firulais dice guau", "Michi dice miau", "Lola dice muu"]);
    assert!(make_animal("dragon", "x").is_none());
    assert_eq!(Dog { name: "Rex".to_string() }.speak(), "Rex dice guau");
}

#[test]
fn ej6_closures() {
    let add5 = make_adder(5);
    assert_eq!(add5(10), 15);
    let double: Op = Box::new(|x| x * 2);
    let f = compose(make_adder(1), double);
    assert_eq!(f(3), 8, "primero +1, después *2");
    let factor = 3;
    let ops: Vec<Op> = vec![make_adder(2), Box::new(move |x| x * factor), Box::new(|x| x - 1)];
    assert_eq!(apply_all(&ops, 4), 17);
    assert_eq!(apply_all(&[], 9), 9);
}

#[test]
fn ej7_commands() {
    let c = parse_command("  add 3 ").unwrap();
    assert_eq!(c.name(), "add 3");
    assert_eq!(c.apply(4), 7);
    assert_eq!(parse_command("mul -2").unwrap().apply(5), -10);
    assert_eq!(parse_command("neg").unwrap().name(), "neg");
    assert_eq!(parse_command("foo 1").err(), Some("comando desconocido: foo".to_string()));
    assert_eq!(parse_command("add").err(), Some("falta argumento: add".to_string()));
    assert_eq!(parse_command("mul x").err(), Some("argumento invalido: x".to_string()));
    assert_eq!(run_program("add 3; mul 2; neg", 1), Ok(-8));
    assert_eq!(run_program(" ; add 1;; ", 0), Ok(1));
    assert_eq!(run_program("add 1; pow 2; add x", 0), Err("comando desconocido: pow".to_string()));
    assert_eq!(run_program("", 42), Ok(42));
}

#[test]
fn ej8_expression_tree() {
    let e = sum(num(1.0), product(num(2.0), num(3.0)));
    assert!(close(e.eval(), 7.0));
    assert_eq!(e.show(), "(1 + (2 * 3))");
    let n = neg(sum(num(2.5), num(0.5)));
    assert!(close(n.eval(), -3.0));
    assert_eq!(n.show(), "-(2.5 + 0.5)");
    let direct = Product(Box::new(Num(4.0)), Box::new(Neg(Box::new(Num(2.0)))));
    assert!(close(direct.eval(), -8.0));
    assert_eq!(direct.show(), "(4 * -2)");
}

#[test]
fn ej9_clone_box() {
    let shapes: Vec<Box<dyn CloneShape>> =
        vec![Box::new(Circle { radius: 1.0 }), Box::new(Rectangle { width: 2.0, height: 5.0 })];
    let copies = clone_all(&shapes);
    drop(shapes); // las copias son independientes
    assert_eq!(copies.len(), 2);
    assert_eq!(copies[0].name(), "circulo");
    assert!(close(copies[1].area(), 10.0));
}

#[test]
fn ej10_event_bus() {
    let mut bus = EventBus::new();
    let prefix = String::from("log");
    bus.subscribe(move |e| Some(format!("{prefix}: {e}"))); // `prefix` se mueve dentro
    bus.subscribe(|e| if e.starts_with("error") { Some("alerta!".to_string()) } else { None });
    assert_eq!(bus.len(), 2);
    assert_eq!(bus.publish("inicio"), vec!["log: inicio"]);
    assert_eq!(bus.publish("error: disco lleno"), vec!["log: error: disco lleno", "alerta!"]);
    assert!(EventBus::new().publish("x").is_empty());
}

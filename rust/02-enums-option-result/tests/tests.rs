use enums_option_result::*;

fn assert_close(actual: f64, expected: f64) {
    assert!((actual - expected).abs() < 1e-9, "esperado {expected}, obtenido {actual}");
}

#[test]
fn ej1_traffic_light() {
    use TrafficLight::*;
    assert_eq!(next_light(Red), Green);
    assert_eq!(next_light(Green), Yellow);
    assert_eq!(next_light(Yellow), Red);
    assert_eq!(action(Red), "Stop");
    assert_eq!(action(Yellow), "Wait");
    assert_eq!(action(Green), "Go");
}

#[test]
fn ej2_safe_divide() {
    assert_eq!(safe_divide(10.0, 4.0), Ok(2.5));
    assert_eq!(safe_divide(-3.0, 1.5), Ok(-2.0));
    assert_eq!(safe_divide(1.0, 0.0), Err("division por cero".to_string()));
}

#[test]
fn ej3_option_handling() {
    assert_eq!(describe_option(Some(5)), "valor: 5");
    assert_eq!(describe_option(Some(-1)), "valor: -1");
    assert_eq!(describe_option(None), "sin valor");
    assert_eq!(double_or_zero(Some(4)), 8);
    assert_eq!(double_or_zero(None), 0);
    assert_eq!(add_options(Some(2), Some(3)), Some(5));
    assert_eq!(add_options(Some(2), None), None);
    assert_eq!(add_options(None, Some(3)), None);
    assert_eq!(add_options(None, None), None);
}

#[test]
fn ej4_quadratic_real() {
    assert_eq!(solve_quadratic_real(1.0, -3.0, 2.0), Some((1.0, 2.0)));
    assert_eq!(solve_quadratic_real(1.0, 2.0, 1.0), Some((-1.0, -1.0)));
    assert_eq!(solve_quadratic_real(1.0, 2.0, 5.0), None);
    let (x1, x2) = solve_quadratic_real(2.0, 0.0, -8.0).unwrap();
    assert_close(x1, -2.0);
    assert_close(x2, 2.0);
}

#[test]
fn ej5_quadratic_complete() {
    use QuadraticResult::*;
    assert_eq!(solve_quadratic(1.0, -3.0, 2.0), Reals(1.0, 2.0));
    assert_eq!(solve_quadratic(1.0, 2.0, 1.0), Single(-1.0));
    assert_eq!(
        solve_quadratic(1.0, 2.0, 5.0),
        Complexes(Complex(-1.0, -2.0), Complex(-1.0, 2.0))
    );
    assert_eq!(
        solve_quadratic(1.0, 0.0, 1.0),
        Complexes(Complex(0.0, -1.0), Complex(0.0, 1.0))
    );
}

#[test]
fn ej6_checked_factorial() {
    assert_eq!(checked_factorial(0), Ok(1));
    assert_eq!(checked_factorial(5), Ok(120));
    assert_eq!(checked_factorial(20), Ok(2_432_902_008_176_640_000));
    assert_eq!(checked_factorial(21), Err(FactorialError::Overflow));
    assert_eq!(checked_factorial(-1), Err(FactorialError::Negative));
}

#[test]
fn ej7_mod_inverse() {
    assert_eq!(mod_inverse(5, 7), Some(3));
    assert_eq!(mod_inverse(3, 11), Some(4));
    assert_eq!(mod_inverse(2, 8), None);
    assert_eq!(mod_inverse(6, 9), None);
    assert_eq!(mod_inverse(1, 5), Some(1));
}

#[test]
fn ej8_binary_search() {
    let v = [1, 3, 3, 3, 9, 12];
    assert_eq!(binary_search(&v, 1), Some(0));
    assert_eq!(binary_search(&v, 3), Some(1));
    assert_eq!(binary_search(&v, 12), Some(5));
    assert_eq!(binary_search(&v, 0), None);
    assert_eq!(binary_search(&v, 4), None);
    assert_eq!(binary_search(&v, 13), None);
    assert_eq!(binary_search(&[], 3), None);
    assert_eq!(binary_search(&[7, 7, 7], 7), Some(0));
}

fn ev(grade: u8) -> Evaluation {
    Evaluation { grade, retake: None }
}

fn ev_retake(grade: u8, retake: u8) -> Evaluation {
    Evaluation { grade, retake: Some(retake) }
}

#[test]
fn ej9_course_status() {
    use CourseStatus::*;
    assert_eq!(course_status([ev(8), ev(10), ev(8)]), Promoted(9));
    assert_eq!(course_status([ev(10), ev(10), ev(10)]), Promoted(10));
    assert_eq!(course_status([ev(8), ev(7), ev(10)]), FinalExam);
    assert_eq!(course_status([ev_retake(2, 9), ev(9), ev(9)]), FinalExam);
    assert_eq!(course_status([ev_retake(2, 3), ev(9), ev(9)]), RetakeCourse);
    assert_eq!(course_status([ev(2), ev(9), ev(9)]), RetakeCourse);
    assert_eq!(course_status([ev_retake(2, 8), ev(3), ev(9)]), RetakeCourse);
}

#[test]
fn ej9_final_grade() {
    assert_eq!(final_grade([ev(4), ev(4), ev(4)], Some(9)), Some(6));
    assert_eq!(final_grade([ev(4), ev(4), ev(4)], None), None);
    assert_eq!(final_grade([ev(4), ev(4), ev(4)], Some(2)), Some(2));
    assert_eq!(final_grade([ev_retake(1, 6), ev(5), ev(7)], Some(8)), Some(7));
    assert_eq!(final_grade([ev(8), ev(10), ev(8)], None), Some(9));
    assert_eq!(final_grade([ev(1), ev(1), ev(9)], Some(10)), None);
}

#[test]
fn ej10_parse_command() {
    use Command::*;
    use ParseError::*;
    assert_eq!(parse_command("push 5"), Ok(Push(5)));
    assert_eq!(parse_command("  push   -3 "), Ok(Push(-3)));
    assert_eq!(parse_command("pop"), Ok(Pop));
    assert_eq!(parse_command("add"), Ok(Add));
    assert_eq!(parse_command("mul"), Ok(Mul));
    assert_eq!(parse_command(""), Err(Empty));
    assert_eq!(parse_command("   "), Err(Empty));
    assert_eq!(parse_command("jump"), Err(UnknownCommand("jump".to_string())));
    assert_eq!(parse_command("push"), Err(MissingArgument));
    assert_eq!(parse_command("push x"), Err(InvalidNumber("x".to_string())));
    assert_eq!(parse_command("push 1 2"), Err(TooManyArguments));
    assert_eq!(parse_command("pop 3"), Err(TooManyArguments));
}

use structs_methods::*;

fn assert_close(actual: f64, expected: f64) {
    assert!((actual - expected).abs() < 1e-9, "esperado {expected}, obtenido {actual}");
}

#[test]
fn ej1_point() {
    let p = Point::new(1.0, 2.0);
    assert_eq!(p, Point { x: 1.0, y: 2.0 });
    assert_close(p.distance(&Point::new(4.0, 6.0)), 5.0);
    assert_close(p.distance(&p), 0.0);
    let mut q = Point::new(0.0, 0.0);
    q.translate(2.5, -1.0);
    q.translate(0.5, 1.0);
    assert_eq!(q, Point::new(3.0, 0.0));
}

#[test]
fn ej2_collinear() {
    let (a, b) = (Point::new(0.0, 0.0), Point::new(1.0, 1.0));
    assert!(are_collinear(&a, &b, &Point::new(5.0, 5.0)));
    assert!(are_collinear(&a, &b, &Point::new(-2.0, -2.0)));
    assert!(!are_collinear(&a, &b, &Point::new(1.0, 2.0)));
    assert!(are_collinear(&Point::new(0.0, 3.0), &Point::new(4.0, 3.0), &Point::new(-7.0, 3.0)));
    assert!(Point::new(0.3, 0.6).is_on_line(&Point::new(0.1, 0.2), &Point::new(0.2, 0.4)));
    assert!(!Point::new(0.3, 0.7).is_on_line(&Point::new(0.1, 0.2), &Point::new(0.2, 0.4)));
}

fn rect(x1: i32, y1: i32, x2: i32, y2: i32) -> Rectangle {
    Rectangle { lower_left: (x1, y1), upper_right: (x2, y2) }
}

#[test]
fn ej3_rectangle_area() {
    let r = rect(1, 1, 4, 3);
    assert_eq!(rectangle_area(&r), 6);
    assert_eq!(r.area(), 6);
    assert_eq!(rect(-2, -2, 2, 2).area(), 16);
}

#[test]
fn ej4_intersection() {
    let a = rect(0, 0, 4, 4);
    assert_eq!(a.intersection_area(&rect(2, 2, 6, 6)), 4);
    assert_eq!(rect(2, 2, 6, 6).intersection_area(&a), 4);
    assert_eq!(a.intersection_area(&rect(1, 1, 2, 2)), 1, "contenido");
    assert_eq!(a.intersection_area(&rect(4, 0, 8, 4)), 0, "sólo comparten un borde");
    assert_eq!(a.intersection_area(&rect(5, 5, 6, 6)), 0, "disjuntos");
    assert_eq!(a.intersection_area(&rect(-1, 1, 5, 2)), 4, "lo atraviesa");
}

#[test]
fn ej5_item() {
    let mut item = Item::new(7);
    assert_eq!(item, Item { id: 7, stock: 0 });
    item.add_stock(10);
    assert_eq!(item.remove_stock(4), Ok(()));
    assert_eq!(item.stock, 6);
    assert_eq!(item.remove_stock(7), Err("stock insuficiente: 7".to_string()));
    assert_eq!(item.stock, 6);
}

#[test]
fn ej6_int_stack() {
    let mut s = IntStack::new();
    assert!(s.is_empty());
    assert_eq!(s.peek(), None);
    s.push(1);
    s.push(2);
    s.push(3);
    assert_eq!(s.len(), 3);
    assert_eq!(s.peek(), Some(&3));
    assert_eq!(s.pop(), Some(3));
    assert_eq!(s.pop(), Some(2));
    assert_eq!(s.len(), 1);
    assert_eq!(s.pop(), Some(1));
    assert_eq!(s.pop(), None);
    assert!(s.is_empty());
}

#[test]
fn ej7_account() {
    let mut acc = Account::new(1, "Ada", "Lovelace");
    assert_eq!(acc.holder(), "Lovelace, Ada");
    assert_eq!((acc.pesos, acc.dollars), (0.0, 0.0));
    assert_eq!(acc.apply(Operation::DepositPesos(500.0)), Ok(()));
    assert_eq!(acc.apply(Operation::WithdrawPesos(10_500.0)), Ok(()));
    assert_close(acc.pesos, -10_000.0);
    assert_eq!(acc.apply(Operation::WithdrawPesos(0.01)), Err(BankError::OverdraftExceeded));
    assert_close(acc.pesos, -10_000.0);
    assert_eq!(acc.apply(Operation::WithdrawDollars(8.0)), Ok(()));
    assert_eq!(acc.apply(Operation::WithdrawDollars(1.0)), Err(BankError::OverdraftExceeded));
    assert_eq!(acc.apply(Operation::DepositDollars(-3.0)), Err(BankError::InvalidAmount));
    assert_eq!(acc.apply(Operation::DepositDollars(0.0)), Err(BankError::InvalidAmount));
    assert_close(acc.dollars, -8.0);
}

#[test]
fn ej7_apply_code() {
    let mut acc = Account::new(2, "Alan", "Turing");
    assert_eq!(apply_code(&mut acc, 1, 100.0), Ok(()));
    assert_eq!(apply_code(&mut acc, 2, 20.0), Ok(()));
    assert_eq!(apply_code(&mut acc, 3, 50.0), Ok(()));
    assert_eq!(apply_code(&mut acc, 4, 25.0), Ok(()));
    assert_close(acc.pesos, 50.0);
    assert_close(acc.dollars, -5.0);
    assert_eq!(apply_code(&mut acc, 9, 1.0), Err(BankError::UnknownOperation(9)));
    assert_eq!(apply_code(&mut acc, 4, 4.0), Err(BankError::OverdraftExceeded));
    assert_close(acc.dollars, -5.0);
}

#[test]
fn ej8_inventory() {
    let mut inv = Inventory::new();
    assert!(inv.add(Item { id: 1, stock: 5 }));
    assert!(inv.add(Item { id: 2, stock: 0 }));
    assert!(!inv.add(Item { id: 1, stock: 99 }), "id repetido");
    assert_eq!(inv.find(1), Some(&Item { id: 1, stock: 5 }));
    assert_eq!(inv.find(3), None);
    if let Some(item) = inv.find_mut(2) {
        item.stock = 4;
    }
    assert!(inv.restock(1, 10));
    assert!(!inv.restock(42, 1));
    assert_eq!(inv.total_stock(), 19);
    assert!(inv.add(Item::new(9)));
    assert_eq!(inv.into_ids(), vec![1, 2, 9]);
}

#[test]
fn ej9_fraction() {
    let half = Fraction::new(1, 2).unwrap();
    assert_eq!(Fraction::new(2, 4), Some(half));
    assert_eq!(Fraction::new(2, -4), Fraction::new(-1, 2));
    assert_eq!(Fraction::new(3, 0), None);
    let zero = Fraction::new(0, 5).unwrap();
    assert_eq!((zero.numerator(), zero.denominator()), (0, 1));
    let neg = Fraction::new(-6, -8).unwrap();
    assert_eq!((neg.numerator(), neg.denominator()), (3, 4));
    let third = Fraction::new(1, 3).unwrap();
    assert_eq!(half.add(&third), Fraction::new(5, 6).unwrap());
    assert_eq!(half.add(&Fraction::new(-1, 2).unwrap()), zero);
    assert_eq!(half.mul(&Fraction::new(2, 3).unwrap()), third);
    assert_close(Fraction::new(3, 4).unwrap().to_f64(), 0.75);
}

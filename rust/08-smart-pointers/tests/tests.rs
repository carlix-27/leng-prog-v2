use smart_pointers::*;
use std::cell::RefCell;
use std::rc::Rc;

#[test]
fn ej1_box_list() {
    let list = cons(1, cons(2, cons(3, List::Nil)));
    assert_eq!(sum(&list), 6);
    assert_eq!(len(&list), 3);
    assert_eq!(sum(&List::Nil), 0);
    assert_eq!(len(&List::Nil), 0);
    assert_eq!(list, List::Cons(1, Box::new(List::Cons(2, Box::new(List::Cons(3, Box::new(List::Nil)))))));
}

#[test]
fn ej2_list_conversions() {
    let list = from_slice(&[4, 5, 6]);
    assert_eq!(list, cons(4, cons(5, cons(6, List::Nil))));
    assert_eq!(to_vec(&list), vec![4, 5, 6]);
    assert_eq!(from_slice(&[]), List::Nil);
    assert!(to_vec(&List::Nil).is_empty());
}

#[test]
fn ej3_box_tree() {
    let tree = tree_from(&[4, 2, 6, 1, 3, 5, 7, 4]);
    assert_eq!(tree.in_order(), vec![1, 2, 3, 4, 5, 6, 7]);
    assert_eq!(tree.height(), 3);
    assert!(tree.contains(5));
    assert!(!tree.contains(8));
    let skewed = tree_from(&[1, 2, 3, 4]);
    assert_eq!(skewed.height(), 4);
    assert_eq!(Tree::new().height(), 0);
    assert!(Tree::new().in_order().is_empty());
    let mut t = Tree::new();
    t.insert(2);
    t.insert(1);
    assert_eq!(
        t,
        Tree::Node(Box::new(Tree::Node(Box::new(Tree::Leaf), 1, Box::new(Tree::Leaf))), 2, Box::new(Tree::Leaf))
    );
}

#[test]
fn ej4_shared_rc_lists() {
    let (a, b, c) = shared_lists();
    assert_eq!(rc_to_vec(&a), vec![5, 10]);
    assert_eq!(rc_to_vec(&b), vec![3, 5, 10]);
    assert_eq!(rc_to_vec(&c), vec![4, 5, 10]);
    assert_eq!(Rc::strong_count(&a), 3, "a, la cola de b y la cola de c");
    drop(b);
    assert_eq!(Rc::strong_count(&a), 2);
    drop(c);
    assert_eq!(Rc::strong_count(&a), 1);
}

#[test]
fn ej5_shared_owner() {
    let john = Rc::new(Person { name: "John".to_string() });
    assert_eq!(Rc::strong_count(&john), 1);
    {
        let accounts = open_accounts(&john, &[10, 20, 30]);
        assert_eq!(accounts.len(), 3);
        assert_eq!(accounts[1].number, 20);
        assert_eq!(accounts[2].owner.name, "John");
        assert!(Rc::ptr_eq(&accounts[0].owner, &john), "comparten la misma Person");
        assert_eq!(Rc::strong_count(&john), 4);
    }
    assert_eq!(Rc::strong_count(&john), 1, "las cuentas se liberaron");
}

#[test]
fn ej6_interior_mutability() {
    let counter = HitCounter::new();
    let alias = &counter; // sólo referencias compartidas
    counter.hit();
    alias.hit();
    counter.hit();
    assert_eq!(alias.hits(), 3);
    let cell = RefCell::new(5);
    assert!(mut_borrow_fails_while_reading(&cell));
    *cell.borrow_mut() += 1; // ya no hay préstamos vivos
    assert_eq!(*cell.borrow(), 6);
}

#[test]
fn ej7_shared_log() {
    let log = new_shared_log();
    let db = Logger::new(&log, "db");
    let web = Logger::new(&log, "web");
    db.log("conectado");
    web.log("GET /");
    db.log("consulta ok");
    assert_eq!(
        *log.borrow(),
        vec!["[db] conectado".to_string(), "[web] GET /".to_string(), "[db] consulta ok".to_string()]
    );
    assert_eq!(Rc::strong_count(&log), 3);
}

#[test]
fn ej8_joint_account() {
    let joint = new_account(100);
    let mut ana = Customer::new("Ana");
    let mut beto = Customer::new("Beto");
    ana.join(&joint);
    beto.join(&joint);
    beto.join(&new_account(50));
    assert!(ana.deposit(0, 25));
    assert!(beto.deposit(1, 5));
    assert!(!ana.deposit(3, 1));
    assert_eq!(joint.borrow().balance, 125);
    assert_eq!(ana.total_balance(), 125);
    assert_eq!(beto.total_balance(), 180);
    assert_eq!(ana.name, "Ana");
}

#[test]
fn ej9_linked_stack() {
    let mut s = LinkedStack::new();
    assert!(s.is_empty());
    assert_eq!(s.pop(), None);
    s.push("a".to_string());
    s.push("b".to_string());
    s.push("c".to_string());
    assert_eq!(s.len(), 3);
    assert_eq!(s.peek(), Some(&"c".to_string()));
    assert_eq!(s.pop(), Some("c".to_string()));
    assert_eq!(s.len(), 2);
    s.push("d".to_string());
    assert_eq!(s.into_vec(), vec!["d".to_string(), "b".to_string(), "a".to_string()]);

    let mut numbers = LinkedStack::new();
    for i in 0..1_000 {
        numbers.push(i);
    }
    assert_eq!(numbers.len(), 1_000);
    assert_eq!(numbers.peek(), Some(&999));
}

#[test]
fn ej10_drop_order() {
    let log = new_shared_log();
    drop_order_demo(&log);
    assert_eq!(*log.borrow(), vec!["drop b".to_string(), "drop a".to_string()]);
    {
        let _x = Noisy { name: "x".to_string(), log: Rc::clone(&log) };
        log.borrow_mut().push("fin del bloque".to_string());
    }
    assert_eq!(log.borrow().last(), Some(&"drop x".to_string()));
    assert_eq!(Rc::strong_count(&log), 1, "los Noisy liberados soltaron su Rc");
}

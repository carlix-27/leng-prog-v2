use generics_trait_bounds::*;

#[test]
fn ej1_count_and_first() {
    assert_eq!(count(&[1, 2, 3]), 3);
    assert_eq!(count(&vec!["aa", "b"]), 2);
    assert_eq!(count::<String>(&[]), 0);
    assert_eq!(first(&['x', 'y']), Some(&'x'));
    assert_eq!(first::<i32>(&[]), None);
}

#[test]
fn ej2_largest_borrowed() {
    assert_eq!(largest(&[4, 1, 7, 3]), Some(&7));
    assert_eq!(largest(&[1.5, -2.0, 0.25]), Some(&1.5));
    assert_eq!(largest(&["pera", "zanahoria", "manzana"]), Some(&"zanahoria"));
    let words = vec!["b".to_string(), "c".to_string(), "a".to_string()];
    assert_eq!(largest(&words), Some(&"c".to_string()));
    assert_eq!(largest(&['a', 'Z', 'q']), Some(&'q'));
    // Guía 6, ej. 11: los pares se comparan por x y, si empatan, por y.
    assert_eq!(largest(&[(1, 2), (1, 5), (0, 9)]), Some(&(1, 5)));
    assert_eq!(largest::<i32>(&[]), None);
}

#[test]
fn ej3_largest_copy() {
    assert_eq!(largest_copy(&[4, 1, 7, 3]), Some(7));
    assert_eq!(largest_copy(&['a', 'z', 'm']), Some('z'));
    assert_eq!(largest_copy(&[0.5, 2.5]), Some(2.5));
    assert_eq!(largest_copy::<u8>(&[]), None);
}

#[test]
fn ej4_contains_and_dedup() {
    assert!(contains(&[1, 2, 3], &2));
    assert!(!contains(&["a", "b"], &"z"));
    assert!(contains(&[0.1, 0.2], &0.2));
    assert_eq!(count_occurrences(&[1, 2, 1, 1, 3], &1), 3);
    assert_eq!(count_occurrences(&["x"], &"y"), 0);
    assert_eq!(dedup_consecutive(&[1, 1, 2, 2, 2, 1]), vec![1, 2, 1]);
    let names = vec!["ana".to_string(), "ana".to_string(), "eva".to_string()];
    assert_eq!(dedup_consecutive(&names), vec!["ana".to_string(), "eva".to_string()]);
    assert!(dedup_consecutive::<i32>(&[]).is_empty());
}

#[test]
fn ej5_pair() {
    let p = Pair::new(3, 9);
    assert_eq!(p.largest(), 9);
    assert_eq!(Pair::new(2.5, -1.0).largest(), 2.5);
    assert_eq!(Pair::new('z', 'a').render(), "(z, a)");
    assert_eq!(p.clone().swap(), Pair::new(9, 3));
    // Pair<Vec<i32>> existe y se puede invertir, aunque no tenga largest ni render.
    let vectors = Pair::new(vec![1], vec![2, 3]);
    assert_eq!(vectors.swap(), Pair::new(vec![2, 3], vec![1]));
    assert_eq!(Pair::new("hola".to_string(), "chau".to_string()).render(), "(hola, chau)");
}

#[test]
fn ej6_display_bounds() {
    assert_eq!(join_display(&[1, 2, 3], " - "), "1 - 2 - 3");
    assert_eq!(join_display(&["a"], ", "), "a");
    assert_eq!(join_display::<i32>(&[], ", "), "");
    assert_eq!(join_display(&[1.5, 2.0], "|"), "1.5|2");
    assert_eq!(shout(&42), "42!");
    assert_eq!(shout(&"hola"), "hola!");
}

#[test]
fn ej7_sum_all() {
    assert_eq!(sum_all(&[1, 2, 3, 4]), 10);
    assert_eq!(sum_all(&[0.5, 0.25]), 0.75);
    assert_eq!(sum_all::<u8>(&[]), 0);
    assert_eq!(sum_all(&[Money(150), Money(275), Money(5)]), Money(430));
}

#[test]
fn ej8_min_max() {
    assert_eq!(min_max(&[3, 1, 4, 1, 5]), Some((1, 5)));
    assert_eq!(min_max(&[7]), Some((7, 7)));
    assert_eq!(min_max(&['m', 'a', 'z']), Some(('a', 'z')));
    assert_eq!(min_max(&[2.5, -1.0, 0.0]), Some((-1.0, 2.5)));
    assert_eq!(min_max::<i32>(&[]), None);
}

#[test]
fn ej9_generic_stack() {
    let mut s = Stack::new();
    assert!(s.is_empty());
    s.push(1);
    s.push(5);
    s.push(3);
    assert_eq!(s.render(), "[1, 5, 3]");
    assert_eq!(s.max(), Some(&5));
    assert_eq!(s.peek(), Some(&3));
    assert_eq!(s.pop(), Some(3));
    assert_eq!(s.len(), 2);

    let mut words: Stack<String> = Stack::new();
    words.push("hola".to_string());
    assert_eq!(words.render(), "[hola]");

    let empty: Stack<f64> = Stack::new();
    assert_eq!(empty.max(), None);
    assert_eq!(empty.render(), "[]");
}

#[test]
fn ej10_top_n() {
    assert_eq!(top_n(&[5, 1, 9, 3, 7], 3), vec![9, 7, 5]);
    assert_eq!(top_n(&[2, 1], 5), vec![2, 1]);
    assert_eq!(top_n(&["b", "a", "c"], 2), vec!["c", "b"]);
    assert!(top_n(&[1, 2, 3], 0).is_empty());
}

#[test]
fn ej11_blanket_impl() {
    assert_eq!("hola".loud(), "HOLA!");
    assert_eq!(42i32.loud(), "42!");
    assert_eq!('x'.loud(), "X!");
    assert_eq!(String::from("rust").loud(), "RUST!");
}

#[test]
fn ej12_largest_by_key() {
    assert_eq!(largest_by_key(&["sol", "estrella", "mar"], |s| s.len()), Some(&"estrella"));
    assert_eq!(largest_by_key(&["ab", "cd", "e"], |s| s.len()), Some(&"ab"), "empate: el primero");
    assert_eq!(largest_by_key(&[(1, 9.5), (2, 3.0)], |p| p.1), Some(&(1, 9.5)));
    assert_eq!(largest_by_key(&[-7, 3, 5], |n: &i32| n.abs()), Some(&-7));
    assert_eq!(largest_by_key(&[] as &[i32], |n| *n), None);
}

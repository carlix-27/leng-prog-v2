use collections_iterators::*;
use std::collections::HashMap;

fn map_of<V: Copy>(pairs: &[(&str, V)]) -> HashMap<String, V> {
    pairs.iter().map(|(k, v)| (k.to_string(), *v)).collect()
}

#[test]
fn ej1_first_word() {
    let s = String::from("hello world");
    assert_eq!(first_word(&s), "hello");
    assert_eq!(first_word("solo"), "solo");
    assert_eq!(first_word(""), "");
    assert_eq!(first_word(" espacio"), "");
}

#[test]
fn ej2_sum_evens() {
    let v = [1, 2, 3, 4, -6, 7];
    assert_eq!(sum_evens_loop(&v), 0);
    assert_eq!(sum_evens_iter(&v), 0);
    assert_eq!(sum_evens_loop(&[2, 4, 10]), 16);
    assert_eq!(sum_evens_iter(&[2, 4, 10]), 16);
    assert_eq!(sum_evens_iter(&[]), 0);
}

#[test]
fn ej3_reverse_and_rotate() {
    let mut a = [1, 2, 3, 4, 5];
    reverse_in_place(&mut a);
    assert_eq!(a, [5, 4, 3, 2, 1]);
    let mut b = vec![1, 2];
    reverse_in_place(&mut b);
    assert_eq!(b, vec![2, 1]);
    let mut empty: [i32; 0] = [];
    reverse_in_place(&mut empty);

    let mut v = vec![1, 2, 3, 4, 5];
    rotate_right(&mut v);
    assert_eq!(v, vec![5, 1, 2, 3, 4]);
    let mut e: Vec<i32> = vec![];
    rotate_right(&mut e);
    assert!(e.is_empty());
}

#[test]
fn ej4_get_or() {
    let v = [10, 20, 30];
    assert_eq!(get_or(&v, 1, -1), 20);
    assert_eq!(get_or(&v, 100, -1), -1);
    assert_eq!(get_or(&[], 0, 7), 7);
}

#[test]
fn ej5_word_count() {
    let counts = word_count("¡Hola, mundo! hola   HOLA... mundo de Rust");
    assert_eq!(counts.get("hola"), Some(&3));
    assert_eq!(counts.get("mundo"), Some(&2));
    assert_eq!(counts.get("rust"), Some(&1));
    assert_eq!(counts.len(), 4);
    assert!(word_count("  ... !! ").is_empty());
}

#[test]
fn ej6_histogram() {
    let h = word_length_histogram("el sol y la luna");
    assert_eq!(h, vec![(1, 1), (2, 2), (3, 1), (4, 1)]);
    assert_eq!(render_histogram(&h), "1 | #\n2 | ##\n3 | #\n4 | #");
    let h2 = word_length_histogram("hola, ¿qué tal? 123 supercalifragilistico");
    assert_eq!(h2, vec![(3, 2), (4, 1)]);
    assert_eq!(render_histogram(&[]), "");
}

#[test]
fn ej7_merge_sorted() {
    assert_eq!(
        merge_sorted(&[1, 3, 4, 7], &[1, 2, 2, 8, 11, 14]),
        vec![1, 1, 2, 2, 3, 4, 7, 8, 11, 14]
    );
    assert_eq!(merge_sorted(&[], &[1, 2]), vec![1, 2]);
    assert_eq!(merge_sorted(&[5], &[]), vec![5]);
}

#[test]
fn ej8_apply_sales() {
    let mut stock = map_of(&[("manzana", 10), ("pera", 2)]);
    let rejected = apply_sales(
        &mut stock,
        &[("manzana", 4), ("pera", 3), ("kiwi", 1), ("pera", 2), ("manzana", 6), ("manzana", 1)],
    );
    assert_eq!(rejected, vec!["pera".to_string(), "kiwi".to_string(), "manzana".to_string()]);
    assert_eq!(stock, map_of(&[("manzana", 0), ("pera", 0)]));
}

#[test]
fn ej9_keys_above_threshold() {
    let numbers: HashMap<i32, i32> = [(1, 3), (2, 10), (3, 5), (4, 8), (6, 15)].into_iter().collect();
    assert_eq!(keys_above_threshold(&numbers, 7), vec![2, 4, 6]);
    assert_eq!(keys_above_threshold(&numbers, 15), Vec::<i32>::new());
    assert_eq!(keys_above_threshold(&HashMap::new(), 0), Vec::<i32>::new());

    let scores = map_of(&[("oeste", 7), ("sur", 4), ("norte", 9), ("este", 8)]);
    assert_eq!(names_above(&scores, 6), vec!["este", "norte", "oeste"]);
    assert!(names_above(&scores, 9).is_empty());
}

#[test]
fn ej10_group_by_initial() {
    let groups = group_by_initial(&["Ana", "beto", "Bruno", "alba", "", "carla"]);
    assert_eq!(groups.get(&'a'), Some(&vec!["Ana".to_string(), "alba".to_string()]));
    assert_eq!(groups.get(&'b'), Some(&vec!["beto".to_string(), "Bruno".to_string()]));
    assert_eq!(groups.get(&'c'), Some(&vec!["carla".to_string()]));
    assert_eq!(groups.len(), 3);
}

#[test]
fn ej11_top_k_words() {
    let text = "b a c b a b d a c";
    assert_eq!(
        top_k_words(text, 3),
        vec![("a".to_string(), 3), ("b".to_string(), 3), ("c".to_string(), 2)]
    );
    assert!(top_k_words(text, 0).is_empty());
    assert_eq!(top_k_words("uno", 5), vec![("uno".to_string(), 1)]);
}

#[test]
fn ej12_invert() {
    let grades = map_of(&[("zoe", 9), ("ana", 7), ("leo", 9), ("bea", 7), ("max", 4)]);
    let inverted = invert(&grades);
    assert_eq!(inverted.get(&9), Some(&vec!["leo".to_string(), "zoe".to_string()]));
    assert_eq!(inverted.get(&7), Some(&vec!["ana".to_string(), "bea".to_string()]));
    assert_eq!(inverted.get(&4), Some(&vec!["max".to_string()]));
    assert_eq!(inverted.len(), 3);
}

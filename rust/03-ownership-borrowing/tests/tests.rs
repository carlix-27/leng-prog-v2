use ownership_borrowing::*;

fn strings(items: &[&str]) -> Vec<String> {
    items.iter().map(|s| s.to_string()).collect()
}

#[test]
fn ej1_swap() {
    let (mut x, mut y) = (10, 20);
    swap(&mut x, &mut y);
    assert_eq!((x, y), (20, 10));
    swap(&mut x, &mut y);
    assert_eq!((x, y), (10, 20));
}

#[test]
fn ej2_inc10_and_vowels() {
    let mut n = 1;
    inc10(&mut n);
    inc10(&mut n);
    assert_eq!(n, 21);
    let text = String::from("Murcielago AEIOU");
    assert_eq!(count_vowels(&text), 10);
    assert_eq!(count_vowels("rhythm"), 0);
    assert_eq!(text, "Murcielago AEIOU", "el texto sigue siendo usable");
}

#[test]
fn ej3_suffix() {
    let mut s = String::from("hello");
    add_suffix(&mut s, ", world");
    assert_eq!(s, "hello, world");
    let base = String::from("data");
    let out = with_suffix(&base, ".csv");
    assert_eq!(out, "data.csv");
    assert_eq!(base, "data");
}

#[test]
fn ej4_shout() {
    assert_eq!(shout("hola".to_string()), "HOLA!");
    assert_eq!(shout(String::new()), "!");
}

#[test]
fn ej5_swap_pair() {
    let t = (String::from("Alban"), String::from("Berg"));
    assert_eq!(swap_pair(t), (String::from("Berg"), String::from("Alban")));
}

#[test]
fn ej6_double() {
    let mut v = vec![1, -2, 3];
    double_all(&mut v);
    assert_eq!(v, vec![2, -4, 6]);
    let original = vec![5, 0, 7];
    assert_eq!(doubled(&original), vec![10, 0, 14]);
    assert_eq!(original, vec![5, 0, 7]);
    assert_eq!(doubled(&[1, 2]), vec![2, 4], "acepta un arreglo");
    assert!(doubled(&[]).is_empty());
}

#[test]
fn ej7_move_vs_clone() {
    let mut dest = strings(&["a"]);
    append_moved(&mut dest, strings(&["b", "c"]));
    assert_eq!(dest, strings(&["a", "b", "c"]));

    let src = strings(&["x", "y"]);
    append_cloned(&mut dest, &src);
    assert_eq!(dest, strings(&["a", "b", "c", "x", "y"]));
    assert_eq!(src, strings(&["x", "y"]), "src sigue disponible");
}

#[test]
fn ej8_dedup_owned() {
    let names = strings(&["ana", "luis", "ana", "eva", "luis", "ana"]);
    assert_eq!(dedup_owned(names), strings(&["ana", "luis", "eva"]));
    assert!(dedup_owned(Vec::new()).is_empty());
}

#[test]
fn ej9_transfer() {
    let mut a = Wallet { owner: "Ana".to_string(), balance: 100 };
    let mut b = Wallet { owner: "Beto".to_string(), balance: 5 };
    assert_eq!(transfer(&mut a, &mut b, 30), Ok(()));
    assert_eq!((a.balance, b.balance), (70, 35));
    assert_eq!(transfer(&mut a, &mut b, 70), Ok(()));
    assert_eq!((a.balance, b.balance), (0, 105));
    assert_eq!(
        transfer(&mut a, &mut b, 1),
        Err("saldo insuficiente: Ana".to_string())
    );
    assert_eq!((a.balance, b.balance), (0, 105), "un error no modifica nada");
}

#[test]
fn ej10_take_longest() {
    let mut v = strings(&["sol", "estrella", "luna", "cometas!"]);
    assert_eq!(take_longest(&mut v), Some("estrella".to_string()));
    assert_eq!(v, strings(&["sol", "luna", "cometas!"]));
    assert_eq!(take_longest(&mut v), Some("cometas!".to_string()));
    assert_eq!(take_longest(&mut v), Some("luna".to_string()));
    assert_eq!(take_longest(&mut v), Some("sol".to_string()));
    assert_eq!(take_longest(&mut v), None);
}

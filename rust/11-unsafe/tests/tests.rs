use unsafe_code::*;

#[test]
fn ej1_raw_pointers() {
    let x = 42;
    assert_eq!(read_through_raw(&x), 42);
    let mut y = 1;
    write_through_raw(&mut y, 99);
    assert_eq!(y, 99);
}

#[test]
fn ej2_swap_raw() {
    let (mut a, mut b) = (3, -7);
    swap_raw(&mut a, &mut b);
    assert_eq!((a, b), (-7, 3));
    let mut v = [1, 2];
    let (l, r) = v.split_at_mut(1);
    swap_raw(&mut l[0], &mut r[0]);
    assert_eq!(v, [2, 1]);
}

#[test]
fn ej3_unchecked_and_safe_wrapper() {
    let v = [10, 20, 30, 40];
    assert_eq!(unsafe { sum_unchecked(&v, &[0, 3, 3]) }, 90);
    assert_eq!(checked_sum(&v, &[1, 2]), Some(50));
    assert_eq!(checked_sum(&v, &[]), Some(0));
    assert_eq!(checked_sum(&v, &[0, 4]), None);
    assert_eq!(checked_sum(&[], &[0]), None);
}

#[test]
fn ej4_split_at_mut() {
    let mut v = [1, 2, 3, 4, 5];
    {
        let (left, right) = my_split_at_mut(&mut v, 2);
        assert_eq!(left, &mut [1, 2]);
        assert_eq!(right, &mut [3, 4, 5]);
        left[0] = 100; // los dos préstamos se usan a la vez
        right[2] = 500;
    }
    assert_eq!(v, [100, 2, 3, 4, 500]);
    let (a, b) = my_split_at_mut(&mut v, 0);
    assert!(a.is_empty());
    assert_eq!(b.len(), 5);
    let (a, b) = my_split_at_mut(&mut v, 5);
    assert_eq!((a.len(), b.len()), (5, 0));
}

#[test]
#[should_panic]
fn ej4_split_at_mut_out_of_range() {
    let mut v = [1, 2, 3];
    my_split_at_mut(&mut v, 4);
}

#[test]
fn ej5_ffi() {
    assert_eq!(c_abs(-5), 5);
    assert_eq!(c_abs(7), 7);
    assert_eq!(c_strlen("hola"), Some(4));
    assert_eq!(c_strlen(""), Some(0));
    assert_eq!(c_strlen("ñ"), Some(2), "strlen cuenta bytes");
    assert_eq!(c_strlen("a\0b"), None);
}

#[test]
fn ej6_tickets() {
    // Única prueba que toca NEXT_TICKET: con varios hilos habría data race.
    let first = next_ticket();
    assert_eq!(next_ticket(), first + 1);
    assert_eq!(next_ticket(), first + 2);
    let a = next_ticket_atomic();
    let b = next_ticket_atomic();
    assert!(b > a);
}

#[test]
fn ej7_zeroable() {
    assert_eq!(zeroed::<u8>(), 0);
    assert_eq!(zeroed::<i32>(), 0);
    assert_eq!(zeroed::<u64>(), 0);
    assert_eq!(zeroed::<f64>(), 0.0);
    assert_eq!(zeroed::<Point>(), Point { x: 0, y: 0 });
}

#[test]
fn ej8_reverse_raw() {
    let mut a = [1, 2, 3, 4, 5];
    reverse_raw(&mut a);
    assert_eq!(a, [5, 4, 3, 2, 1]);
    let mut b = [1, 2, 3, 4];
    reverse_raw(&mut b);
    assert_eq!(b, [4, 3, 2, 1]);
    let mut c = [9];
    reverse_raw(&mut c);
    assert_eq!(c, [9]);
    let mut d: [i32; 0] = [];
    reverse_raw(&mut d);
}

#[test]
fn ej9_transmute_char() {
    assert_eq!(unsafe { char_unchecked(65) }, 'A');
    assert_eq!(char_checked(65), Some('A'));
    assert_eq!(char_checked(0x00F1), Some('ñ'));
    assert_eq!(char_checked(0x1F980), Some('🦀'));
    assert_eq!(char_checked(0xD800), None, "surrogate");
    assert_eq!(char_checked(0x110000), None);
}

#[test]
fn ej10_std_mem() {
    let mut v = vec!["apple".to_string(), "banana".to_string()];
    assert_eq!(replace_at(&mut v, 1, "kiwi".to_string()), Some("banana".to_string()));
    assert_eq!(v, vec!["apple".to_string(), "kiwi".to_string()]);
    assert_eq!(replace_at(&mut v, 5, "x".to_string()), None);
    let mut buf = vec!["a".to_string(), "b".to_string()];
    let taken = drain_buffer(&mut buf);
    assert_eq!(taken, vec!["a".to_string(), "b".to_string()]);
    assert!(buf.is_empty());
}

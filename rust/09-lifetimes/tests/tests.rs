use lifetimes::*;

#[test]
fn ej1_longest() {
    let string1 = String::from("abcd");
    let result;
    {
        let string2 = "xyz"; // &'static str: vive más que `result`
        result = longest(&string1, string2);
    }
    assert_eq!(result, "abcd");
    assert_eq!(longest("ab", "cd"), "ab", "empate: el primero");
    assert_eq!(longest("", "x"), "x");
    let (a, b) = (String::from("corto"), String::from("larguisimo"));
    assert_eq!(longer(&a, &b), &b);
    assert_eq!(longer(&b, &a), &b);
}

#[test]
fn ej2_find_by_prefix() {
    let items = vec!["manzana".to_string(), "mango".to_string(), "pera".to_string()];
    let found;
    {
        let prefix = String::from("man"); // vive menos que `found`: válido porque prefix no lleva 'a
        found = find_by_prefix(&items, &prefix);
    }
    assert_eq!(found, Some(&"manzana".to_string()));
    assert_eq!(find_by_prefix(&items, "pe"), Some(&"pera".to_string()));
    assert_eq!(find_by_prefix(&items, "kiwi"), None);
}

#[test]
fn ej3_static() {
    assert_eq!(weekday_name(1), Some("lunes"));
    assert_eq!(weekday_name(7), Some("domingo"));
    assert_eq!(weekday_name(0), None);
    assert_eq!(weekday_name(8), None);
    let name: &'static str = weekday_name(3).unwrap();
    assert_eq!(name, "miercoles");
}

#[test]
fn ej4_name_struct() {
    let s = "John Smith".to_string();
    let name = parse_name(&s).unwrap();
    assert_eq!(name, Name { first: "John", last: "Smith" });
    assert_eq!(name.initials(), "J.S.");
    assert_eq!(parse_name("Ada"), None);
    let full = String::from("Juan Martin del Potro");
    let last;
    {
        let n = parse_name(&full).unwrap();
        assert_eq!(n.first, "Juan");
        last = n.last_name(); // sobrevive a `n`
    }
    assert_eq!(last, "Martin del Potro");
}

#[test]
fn ej5_split_once_at() {
    assert_eq!(split_once_at("clave=valor", '='), Some(("clave", "valor")));
    assert_eq!(split_once_at("a=b=c", '='), Some(("a", "b=c")));
    assert_eq!(split_once_at("=x", '='), Some(("", "x")));
    assert_eq!(split_once_at("sin separador", '='), None);
    assert_eq!(split_once_at("año→2025", '→'), Some(("año", "2025")));
}

#[test]
fn ej6_highlighter() {
    let text = String::from("el veloz murcielago hindu comia feliz cardillo y kiwi");
    let longest_word;
    let with_i;
    {
        let h = Highlighter::new(&text);
        longest_word = h.longest_word();
        with_i = h.words_with('i');
    }
    assert_eq!(longest_word, "murcielago");
    assert_eq!(with_i, vec!["murcielago", "hindu", "comia", "feliz", "cardillo", "kiwi"]);
    assert_eq!(Highlighter::new("   ").longest_word(), "");
    assert!(Highlighter::new("abc").words_with('z').is_empty());
}

#[test]
fn ej7_shortest_and_longest() {
    let text = String::from("uno tres cuatro dos cinco");
    let result;
    {
        let words: Vec<&str> = text.split(' ').collect(); // el Vec muere antes que result
        result = shortest_and_longest(&words);
    }
    assert_eq!(result, Some(("uno", "cuatro")));
    assert_eq!(shortest_and_longest(&["solo"]), Some(("solo", "solo")));
    assert_eq!(shortest_and_longest(&[]), None);
}

#[test]
fn ej8_tokenizer() {
    let input = String::from("  let x =   42 ;");
    let mut t = Tokenizer::new(&input);
    let first = t.next_token();
    let second = t.next_token(); // `first` sigue vivo: el token no está atado al &mut
    assert_eq!((first, second), (Some("let"), Some("x")));
    let rest: Vec<&str> = t.collect();
    assert_eq!(rest, vec!["=", "42", ";"]);
    assert_eq!(Tokenizer::new("").next_token(), None);
    assert_eq!(Tokenizer::new("   ").next_token(), None);
    let mut once = Tokenizer::new("fin");
    assert_eq!(once.next_token(), Some("fin"));
    assert_eq!(once.next_token(), None);
    assert_eq!(once.next_token(), None);
}

#[test]
fn ej9_config() {
    let text = String::from("# configuracion\nhost = localhost\n\nport=8080\nsin igual\n  user = ada  \nport = 9090\n");
    let port;
    {
        let config = parse_config(&text);
        assert_eq!(config.len(), 4);
        assert_eq!(config.get("host"), Some("localhost"));
        assert_eq!(config.get("user"), Some("ada"));
        assert_eq!(config.get("nada"), None);
        let key = String::from("port"); // la clave puede vivir poco
        port = config.get(&key);
    }
    assert_eq!(port, Some("9090"), "la última aparición, y sobrevive al Config");
}

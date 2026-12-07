mod exam1 {
    use exams::exam1::*;

    fn book(isbn: &str, title: &str, author: &str, year: u16, genre: Genre, copies: u32) -> Book {
        Book {
            isbn: isbn.to_string(),
            title: title.to_string(),
            author: author.to_string(),
            year,
            genre,
            copies,
        }
    }

    fn library() -> Library {
        let mut lib = Library::new();
        lib.add_book(book("1", "Rayuela", "Cortazar", 1963, Genre::Novel, 2)).unwrap();
        lib.add_book(book("2", "Bestiario", "Cortazar", 1951, Genre::Novel, 1)).unwrap();
        lib.add_book(book("3", "Ficciones", "Borges", 1944, Genre::Novel, 0)).unwrap();
        lib.add_book(book("4", "Fervor de Buenos Aires", "Borges", 1923, Genre::Poetry, 3)).unwrap();
        lib.add_book(book("5", "Cosmos", "Sagan", 1980, Genre::Science, 1)).unwrap();
        lib
    }

    #[test]
    fn ej1_add_and_get() {
        let mut lib = library();
        assert_eq!(lib.get("1").map(|b| b.title.as_str()), Some("Rayuela"));
        assert_eq!(lib.get("99"), None);
        let dup = lib.add_book(book("1", "Otro", "X", 2000, Genre::Essay, 1));
        assert_eq!(dup, Err(LibraryError::DuplicateIsbn("1".to_string())));
        assert_eq!(lib.get("1").unwrap().title, "Rayuela", "no se pisó");
    }

    #[test]
    fn ej2_lend_and_give_back() {
        let mut lib = library();
        assert_eq!(lib.lend("99", "ana"), Err(LibraryError::NotFound("99".to_string())));
        assert_eq!(lib.lend("3", "ana"), Err(LibraryError::NoCopies("3".to_string())));
        assert_eq!(lib.lend("1", "ana"), Ok(()));
        assert_eq!(lib.get("1").unwrap().copies, 1);
        lib.lend("1", "ana").unwrap();
        lib.lend("4", "ana").unwrap();
        assert_eq!(lib.lend("1", "ana"), Err(LibraryError::NoCopies("1".to_string())), "copias antes que límite");
        assert_eq!(lib.lend("5", "ana"), Err(LibraryError::LimitReached("ana".to_string())));
        assert_eq!(lib.loans_of("ana"), vec!["1", "1", "4"]);
        assert_eq!(lib.give_back("2", "ana"), Err(LibraryError::NotLent));
        assert_eq!(lib.give_back("1", "beto"), Err(LibraryError::NotLent));
        assert_eq!(lib.give_back("1", "ana"), Ok(()));
        assert_eq!(lib.get("1").unwrap().copies, 1);
        assert_eq!(lib.loans_of("ana"), vec!["1", "4"]);
        assert_eq!(lib.lend("5", "ana"), Ok(()));
        assert!(lib.loans_of("beto").is_empty());
    }

    #[test]
    fn ej3_queries() {
        let mut lib = library();
        let titles: Vec<&str> = lib.books_by("Borges").iter().map(|b| b.title.as_str()).collect();
        assert_eq!(titles, vec!["Fervor de Buenos Aires", "Ficciones"]);
        assert!(lib.books_by("Nadie").is_empty());
        assert_eq!(lib.available_titles(), vec!["Bestiario", "Cosmos", "Fervor de Buenos Aires", "Rayuela"]);
        lib.lend("5", "leo").unwrap();
        assert_eq!(lib.available_titles(), vec!["Bestiario", "Fervor de Buenos Aires", "Rayuela"]);
        let counts = lib.count_by_genre();
        assert_eq!(counts.get(&Genre::Novel), Some(&3));
        assert_eq!(counts.get(&Genre::Poetry), Some(&1));
        assert_eq!(counts.get(&Genre::Science), Some(&1));
        assert_eq!(counts.get(&Genre::Essay), None);
    }

    #[test]
    fn ej4_display() {
        let lib = library();
        assert_eq!(lib.get("1").unwrap().to_string(), "Rayuela (Cortazar, 1963) [2 copias]");
        assert_eq!(lib.get("2").unwrap().to_string(), "Bestiario (Cortazar, 1951) [1 copia]");
        assert_eq!(lib.get("3").unwrap().to_string(), "Ficciones (Borges, 1944) [sin copias]");
        assert_eq!(LibraryError::DuplicateIsbn("7".into()).to_string(), "ISBN duplicado: 7");
        assert_eq!(LibraryError::NotFound("7".into()).to_string(), "no existe el libro 7");
        assert_eq!(LibraryError::NoCopies("7".into()).to_string(), "no quedan copias de 7");
        assert_eq!(LibraryError::LimitReached("ana".into()).to_string(), "ana ya tiene 3 prestamos");
        assert_eq!(LibraryError::NotLent.to_string(), "ese prestamo no existe");
    }
}

mod exam2 {
    use exams::exam2::*;

    const LOG: &str = "# lecturas del lunes
10:00 temp cocina 21.5
10:00 hum cocina 40

10:05 temp living 19.0
10:10 presion living 1013
14:00 temp cocina 31.5
14:05 temp living
14:10 temp living abc
15:00 temp living 30.3
";

    #[test]
    fn ej1_parse_reading() {
        assert_eq!(
            parse_reading("10:00 temp cocina 21.5"),
            Ok(Reading { time: "10:00", kind: Kind::Temperature, room: "cocina", value: 21.5 })
        );
        assert_eq!(parse_reading("  08:00   hum  bano 70 extra").map(|r| r.kind), Ok(Kind::Humidity));
        assert_eq!(parse_reading(""), Err(ParseError::MissingField("hora")));
        assert_eq!(parse_reading("10:00"), Err(ParseError::MissingField("tipo")));
        assert_eq!(parse_reading("10:00 temp"), Err(ParseError::MissingField("ambiente")));
        assert_eq!(parse_reading("10:00 temp cocina"), Err(ParseError::MissingField("valor")));
        assert_eq!(parse_reading("10:00 presion x 1"), Err(ParseError::UnknownKind("presion".to_string())));
        assert_eq!(parse_reading("10:00 temp x abc"), Err(ParseError::BadValue("abc".to_string())));
        let owned = String::from("09:00 temp hall 18");
        let r = parse_reading(&owned).unwrap();
        assert!(std::ptr::eq(r.room.as_ptr(), owned[11..].as_ptr()), "room apunta dentro de la línea");
    }

    #[test]
    fn ej2_parse_log() {
        let (readings, errors) = parse_log(LOG);
        assert_eq!(readings.len(), 5);
        assert_eq!(readings[4].value, 30.3);
        assert_eq!(
            errors,
            vec![
                (6, ParseError::UnknownKind("presion".to_string())),
                (8, ParseError::MissingField("valor")),
                (9, ParseError::BadValue("abc".to_string())),
            ]
        );
        let (none, no_errors) = parse_log("\n# nada\n   \n");
        assert!(none.is_empty() && no_errors.is_empty());
    }

    #[test]
    fn ej3_summarize() {
        let (readings, _) = parse_log(LOG);
        let temps: Vec<&Reading> = readings.iter().filter(|r| r.kind == Kind::Temperature).collect();
        let s = summarize(&temps, |r| r.value).unwrap();
        assert_eq!(s.count, 4);
        assert_eq!((s.min, s.max), (19.0, 31.5));
        assert!((s.mean - 25.575).abs() < 1e-9);
        let words = ["a", "abc", "ab"];
        assert_eq!(
            summarize(&words, |w| w.len() as f64),
            Some(Summary { count: 3, min: 1.0, max: 3.0, mean: 2.0 })
        );
        assert_eq!(summarize(&[] as &[i32], |x| *x as f64), None);
    }

    #[test]
    fn ej4_max_by_room() {
        let log = String::from(LOG);
        let maxes;
        {
            let (readings, _) = parse_log(&log);
            maxes = max_by_room(&readings, Kind::Temperature); // sobrevive a `readings`
        }
        assert_eq!(maxes.len(), 2);
        assert_eq!(maxes.get("cocina"), Some(&31.5));
        assert_eq!(maxes.get("living"), Some(&30.3));
    }

    #[test]
    fn ej5_top_by() {
        let (readings, _) = parse_log(LOG);
        let top: Vec<f64> = top_by(&readings, 3, |r| r.value).iter().map(|r| r.value).collect();
        assert_eq!(top, vec![40.0, 31.5, 30.3]);
        let words = ["bb", "a", "cc", "ddd"];
        assert_eq!(top_by(&words, 3, |w| w.len()), vec![&"ddd", &"bb", &"cc"], "empate: orden original");
        assert!(top_by(&words, 0, |w| w.len()).is_empty());
        assert_eq!(top_by(&words, 10, |w| w.len()).len(), 4);
    }

    #[test]
    fn ej6_alerts() {
        let (readings, _) = parse_log(LOG);
        assert_eq!(alerts(&readings, 30.0), vec!["cocina: 31.5 a las 14:00", "living: 30.3 a las 15:00"]);
        assert!(alerts(&readings, 50.0).is_empty());
    }
}

mod exam3 {
    use exams::exam3::*;

    fn home() -> Node {
        dir(
            "home",
            vec![
                dir("docs", vec![file("notas.txt", 120), dir("tp", vec![file("main.rs", 800), file("lib.rs", 50)])]),
                file("foto.png", 4000),
                dir("vacio", vec![]),
            ],
        )
    }

    #[test]
    fn ej1_tree() {
        let h = home();
        assert_eq!(h.name(), "home");
        assert_eq!(h.total_size(), 4970);
        assert_eq!(h.count_files(), 4);
        assert_eq!(h.find("docs/tp/main.rs"), Some(&file("main.rs", 800)));
        assert_eq!(h.find("docs/tp").map(|n| n.total_size()), Some(850));
        assert_eq!(h.find(""), Some(&h));
        assert_eq!(h.find("docs/nada"), None);
        assert_eq!(h.find("foto.png/x"), None);
        assert_eq!(h.paths(), vec!["docs/notas.txt", "docs/tp/main.rs", "docs/tp/lib.rs", "foto.png"]);
        assert_eq!(file("a.txt", 1).paths(), vec!["a.txt"]);
        assert!(dir("vacio", vec![]).paths().is_empty());
    }

    #[test]
    fn ej2_filters() {
        let h = home();
        assert_eq!(search(&h, &Extension("rs".to_string())), vec!["docs/tp/main.rs", "docs/tp/lib.rs"]);
        assert_eq!(search(&h, &MinSize(500)), vec!["docs/tp/main.rs", "foto.png"]);
        let big_rust = And(Box::new(Extension("rs".to_string())), Box::new(MinSize(100)));
        assert_eq!(search(&h, &big_rust), vec!["docs/tp/main.rs"]);
        let not_rust = Not(Box::new(Extension("rs".to_string())));
        assert_eq!(search(&h, &not_rust), vec!["docs/notas.txt", "foto.png"]);
        assert!(!Extension("rs".to_string()).accepts("rs", 1), "hace falta el punto");
        let filters: Vec<Box<dyn Filter>> = vec![Box::new(MinSize(0)), Box::new(not_rust)];
        assert_eq!(filters.iter().filter(|f| f.accepts("x.rs", 5)).count(), 1);
    }

    #[test]
    fn ej3_shared_quota() {
        let team = team_quota(1000);
        let ana = User::new("ana", &team);
        let beto = User::new("beto", &team);
        assert_eq!(ana.upload(600), Ok(400));
        assert_eq!(beto.available(), 400, "beto ve lo que subió ana");
        assert_eq!(beto.upload(500), Err(QuotaError::Exceeded { requested: 500, available: 400 }));
        assert_eq!(team.borrow().used, 600, "un upload fallido no modifica nada");
        assert_eq!(beto.upload(400), Ok(0));
        ana.delete(250);
        assert_eq!(beto.available(), 250);
        beto.delete(5000);
        assert_eq!(team.borrow().used, 0);
        assert_eq!(std::rc::Rc::strong_count(&team), 3);
        assert_eq!(ana.name, "ana");
    }
}

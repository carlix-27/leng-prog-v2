use torneo_barrial::{actas::*, dominio::*, informe::*, partidos::*, posiciones::*, reglas::*};

fn plantel() -> Vec<String> {
    ["Norte", "Sur", "Rio", "Faro"].map(String::from).into()
}
fn m(local: u8, visita: u8) -> Marcador { Marcador { local, visita } }
fn partido(id: u32, local: &str, visita: &str, estado: Estado) -> Partido {
    Partido { id, local: local.into(), visita: visita.into(), estado }
}
fn fecha() -> Vec<Partido> {
    use Estado::*;
    vec![partido(101,"Sur","Norte",Jugado(m(2,0))), partido(102,"Rio","Sur",Jugado(m(1,1))),
         partido(103,"Norte","Rio",Jugado(m(3,2))), partido(104,"Faro","Norte",Pendiente)]
}

#[test]
fn modelo_alta_y_cierre() {
    let mut p = programar(&plantel(), &fecha(), 105, "Sur", "Faro").unwrap();
    assert_eq!(p, partido(105, "Sur", "Faro", Estado::Pendiente));
    cerrar(&mut p, m(0,0)).unwrap();
    let antes = p.clone();
    assert_eq!(cerrar(&mut p, m(1,0)), Err(ErrorActa::YaJugado));
    assert_eq!(p.estado, Estado::Jugado(m(0,0)));
    assert_eq!(p, antes);
}
#[test]
fn modelo_prioridad_de_errores() {
    for (a,b,e) in [("X","X",ErrorActa::MismoEquipo), ("Sur","X",ErrorActa::EquipoDesconocido),
                    ("Sur","Rio",ErrorActa::IdDuplicado)] {
        assert_eq!(programar(&plantel(), &fecha(), 101, a, b), Err(e));
    }
}
#[test]
fn puntaje_dos_reglamentos() {
    let bonus = ConBonus { umbral: 2 };
    for (a,b,c,d) in [(3,2,(3,0),(4,1)), (0,2,(0,3),(0,4)), (2,2,(1,1),(2,2)), (0,0,(1,1),(1,1))] {
        assert_eq!(Clasica.puntos(m(a,b)), c);
        assert_eq!(bonus.puntos(m(a,b)), d);
    }
    assert_eq!((ConBonus { umbral: 3 }).puntos(m(2,2)), (1,1));
}
#[test]
fn tabla_fecha_completa() {
    let filas = tabla(&plantel(), &fecha(), &Clasica);
    let lineas: Vec<_> = filas.iter().map(|f| format!("{}\t{}\t{}\t{}\t{}",f.equipo,f.pj,f.gf,f.gc,f.pts)).collect();
    assert_eq!(lineas, include_str!("../casos/clasica.tsv").lines().collect::<Vec<_>>());
    assert!(tabla(&[], &[], &Clasica).is_empty());
    let regla: &dyn ReglaPuntaje = &ConBonus { umbral: 2 };
    let bonus = tabla(&plantel(), &fecha(), regla);
    assert_eq!(bonus.iter().map(|f| f.pts).collect::<Vec<_>>(), [5,4,2,0]);
}
#[test]
fn tabla_cuatro_desempates() {
    let nombres = ["H","G","F","E","D","C","B","A"].map(String::from);
    let partidos = [partido(1,"A","D",Estado::Jugado(m(2,1))), partido(2,"B","E",Estado::Jugado(m(1,0))),
                    partido(3,"C","F",Estado::Jugado(m(3,0)))];
    let filas = tabla(&nombres,&partidos,&Clasica);
    assert_eq!(filas.iter().map(|f| f.equipo.as_str()).collect::<Vec<_>>(), ["C","A","B","G","H","D","E","F"]);
}
#[test]
fn revision_lote_atomico() {
    let fixture = fecha();
    assert_eq!(rectificar(&fixture,&[]),Ok(fecha()));
    assert_eq!(rectificar(&fixture,&[(101,m(0,2)),(104,m(1,1)),(999,m(0,0))]),Err((1,ErrorActa::SinResultado)));
    assert_eq!(rectificar(&fixture,&[(999,m(0,0))]),Err((0,ErrorActa::IdDesconocido)));
    let nueva = rectificar(&fixture,&[(101,m(1,0)),(101,m(0,2))]).unwrap();
    let mut esperada = fecha();
    esperada[0].estado = Estado::Jugado(m(0,2));
    assert_eq!(nueva, esperada);
    assert_eq!(fixture,fecha());
}
#[test]
fn prensa_busqueda_y_boletin() {
    let partidos = fecha();
    assert!(std::ptr::eq(buscar(&partidos, 104).unwrap(), &partidos[3]));
    assert!(buscar(&partidos,999).is_none());
    let filas = vec![Fila { equipo:"Rio".into(), pj:2, gf:3, gc:4, pts:1 }];
    assert!(boletin(&filas,0).is_empty());
    assert_eq!(boletin(&filas,3), ["1. Rio | 1 pts | DG -1"]);
}
#[test]
fn prensa_fecha_rectificada() {
    let fixture = rectificar(&fecha(), &[(101,m(0,2))]).unwrap();
    let filas = tabla(&plantel(),&fixture,&Clasica);
    assert_eq!(boletin(&filas,2), ["1. Norte | 6 pts | DG 3","2. Rio | 1 pts | DG -1"]);
}

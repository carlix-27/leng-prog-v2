use crate::{dominio::*, reglas::ReglaPuntaje};
use std::{cmp::Reverse, collections::HashMap};

pub fn tabla<R: ReglaPuntaje + ?Sized>(plantel: &[String], fixture: &[Partido], regla: &R) -> Vec<Fila> {
    let mut filas: HashMap<&str, Fila> = plantel.iter().map(|equipo| {
        (equipo.as_str(), Fila { equipo: equipo.clone(), ..Fila::default() })
    }).collect();
    for partido in fixture {
        if let Estado::Jugado(m) = partido.estado {
            let (a, b) = regla.puntos(m);
            for (nombre, gf, gc, pts) in [(&partido.local, m.local, m.visita, a),
                                         (&partido.visita, m.visita, m.local, b)] {
                let fila = filas.get_mut(nombre.as_str()).expect("fixture validado");
                fila.pj += 1;
                fila.gf += i32::from(gf);
                fila.gc += i32::from(gc);
                fila.pts += pts;
            }
        }
    }
    let mut ordenadas: Vec<_> = filas.into_values().collect();
    ordenadas.sort_by(|a, b| {
        let deportivos = |f: &Fila| (Reverse(f.pts), Reverse(f.gf - f.gc), Reverse(f.gf));
        deportivos(a).cmp(&deportivos(b)).then_with(|| a.equipo.cmp(&b.equipo))
    });
    ordenadas
}

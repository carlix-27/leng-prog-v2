use crate::dominio::*;

pub fn buscar(fixture: &[Partido], id: u32) -> Option<&Partido> {
    fixture.iter().find(|p| p.id == id)
}

pub fn boletin(filas: &[Fila], limite: usize) -> Vec<String> {
    filas.iter().take(limite).enumerate().map(|(i, f)| {
        format!("{}. {} | {} pts | DG {}", i + 1, f.equipo, f.pts, f.gf - f.gc)
    }).collect()
}

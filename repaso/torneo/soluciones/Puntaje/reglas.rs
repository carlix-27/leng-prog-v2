use crate::dominio::Marcador;
use std::cmp::Ordering;

pub trait ReglaPuntaje {
    fn puntos(&self, marcador: Marcador) -> (u32, u32);
}

pub struct Clasica;
pub struct ConBonus { pub umbral: u8 }

impl ReglaPuntaje for Clasica {
    fn puntos(&self, marcador: Marcador) -> (u32, u32) {
        match marcador.local.cmp(&marcador.visita) {
            Ordering::Greater => (3, 0),
            Ordering::Equal => (1, 1),
            Ordering::Less => (0, 3),
        }
    }
}

impl ReglaPuntaje for ConBonus {
    fn puntos(&self, marcador: Marcador) -> (u32, u32) {
        let (local, visita) = Clasica.puntos(marcador);
        (local + u32::from(marcador.local >= self.umbral),
         visita + u32::from(marcador.visita >= self.umbral))
    }
}

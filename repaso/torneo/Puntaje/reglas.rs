use crate::dominio::Marcador;

pub trait ReglaPuntaje {
    fn puntos(&self, marcador: Marcador) -> (u32, u32);
}

pub struct Clasica;
pub struct ConBonus { pub umbral: u8 }

impl ReglaPuntaje for Clasica {
    fn puntos(&self, _marcador: Marcador) -> (u32, u32) { todo!("P1") }
}

impl ReglaPuntaje for ConBonus {
    fn puntos(&self, _marcador: Marcador) -> (u32, u32) { todo!("P2") }
}

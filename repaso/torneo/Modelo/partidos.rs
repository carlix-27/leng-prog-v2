use crate::dominio::*;

pub fn programar(_plantel: &[String], _fixture: &[Partido], _id: u32, _local: &str, _visita: &str) -> Result<Partido, ErrorActa> {
    todo!("M1: validar y construir")
}

pub fn cerrar(_partido: &mut Partido, _marcador: Marcador) -> Result<(), ErrorActa> {
    todo!("M2: registrar el resultado")
}

use crate::{dominio::*, reglas::ReglaPuntaje};

pub fn tabla<R: ReglaPuntaje + ?Sized>(_plantel: &[String], _fixture: &[Partido], _regla: &R) -> Vec<Fila> {
    todo!("T1 y T2")
}

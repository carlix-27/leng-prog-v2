use crate::dominio::*;

pub fn rectificar(fixture: &[Partido], cambios: &[(u32, Marcador)]) -> Result<Vec<Partido>, (usize, ErrorActa)> {
    let mut copia = fixture.to_vec();
    for (i, &(id, m)) in cambios.iter().enumerate() {
        let partido = copia.iter_mut().find(|p| p.id == id).ok_or((i, ErrorActa::IdDesconocido))?;
        if partido.estado == Estado::Pendiente {
            return Err((i, ErrorActa::SinResultado));
        }
        partido.estado = Estado::Jugado(m);
    }
    Ok(copia)
}

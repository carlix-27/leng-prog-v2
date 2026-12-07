use crate::dominio::*;

pub fn programar(plantel: &[String], fixture: &[Partido], id: u32, local: &str, visita: &str) -> Result<Partido, ErrorActa> {
    if local == visita {
        return Err(ErrorActa::MismoEquipo);
    }
    if ![local, visita].iter().all(|equipo| plantel.iter().any(|e| e == equipo)) {
        return Err(ErrorActa::EquipoDesconocido);
    }
    if fixture.iter().any(|p| p.id == id) {
        return Err(ErrorActa::IdDuplicado);
    }
    Ok(Partido { id, local: local.to_owned(), visita: visita.to_owned(), estado: Estado::Pendiente })
}

pub fn cerrar(partido: &mut Partido, marcador: Marcador) -> Result<(), ErrorActa> {
    match partido.estado {
        Estado::Jugado(_) => Err(ErrorActa::YaJugado),
        Estado::Pendiente => {
            partido.estado = Estado::Jugado(marcador);
            Ok(())
        }
    }
}

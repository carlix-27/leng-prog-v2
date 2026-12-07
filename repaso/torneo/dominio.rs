#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Marcador {
    pub local: u8,
    pub visita: u8,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Estado {
    Pendiente,
    Jugado(Marcador),
}

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Partido {
    pub id: u32,
    pub local: String,
    pub visita: String,
    pub estado: Estado,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum ErrorActa {
    MismoEquipo,
    EquipoDesconocido,
    IdDuplicado,
    YaJugado,
    IdDesconocido,
    SinResultado,
}

#[derive(Clone, Debug, Default, PartialEq, Eq)]
pub struct Fila {
    pub equipo: String,
    pub pj: u32,
    pub gf: i32,
    pub gc: i32,
    pub pts: u32,
}

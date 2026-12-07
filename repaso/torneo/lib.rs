pub mod dominio;

#[cfg_attr(feature = "referencia", path = "soluciones/Modelo/partidos.rs")]
#[cfg_attr(not(feature = "referencia"), path = "Modelo/partidos.rs")]
pub mod partidos;

#[cfg_attr(feature = "referencia", path = "soluciones/Puntaje/reglas.rs")]
#[cfg_attr(not(feature = "referencia"), path = "Puntaje/reglas.rs")]
pub mod reglas;

#[cfg_attr(feature = "referencia", path = "soluciones/Tabla/posiciones.rs")]
#[cfg_attr(not(feature = "referencia"), path = "Tabla/posiciones.rs")]
pub mod posiciones;

#[cfg_attr(feature = "referencia", path = "soluciones/Revision/actas.rs")]
#[cfg_attr(not(feature = "referencia"), path = "Revision/actas.rs")]
pub mod actas;

#[cfg_attr(feature = "referencia", path = "soluciones/Prensa/informe.rs")]
#[cfg_attr(not(feature = "referencia"), path = "Prensa/informe.rs")]
pub mod informe;

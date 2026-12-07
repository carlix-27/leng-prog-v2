use std::collections::HashMap;

#[derive(Debug)]
pub enum Paso {
    Sumar(u32),
    Restar(u32),
}

pub fn etiqueta(_linea: &str) -> Option<&str> {
    todo!("R2")
}

pub fn aplicar(_inicial: u32, _pasos: &[Paso]) -> Result<u32, usize> {
    todo!("R3")
}

pub fn por_encima(_mapa: &HashMap<String, i32>, _umbral: i32) -> Vec<&str> {
    todo!("R4")
}

// Agregá los tipos y métodos de R5 y R6 acá.

#[cfg(test)]
mod pruebas {
    use super::*;

    #[test]
    #[ignore = "activar al resolver R2"]
    fn etiqueta_prestada() {
        assert_eq!(etiqueta("área=sur"), Some("área"));
        assert_eq!(etiqueta("=sur"), None);
    }
}

# 5 · Responder a la radio

A las 18:15 el periodista pide el acta 104 y los dos primeros de la fecha corregida. El sistema de prensa tiene acceso de lectura al fixture.

**P1 · Encontrar un acta (5 puntos).** Implementá `find_match` en Rust y `findMatch` en Haskell. Un ID presente devuelve el partido aunque esté pendiente. Un ID ausente devuelve `None` o `Nothing`. En Rust devolvé una referencia al partido que ya vive en el slice. En Haskell resolvé con `find` o con patrones. Probá 104 y 999.

**P2 · Preparar el boletín (7 puntos).** Implementá `bulletin` sobre filas ya ordenadas. Devolvé hasta el límite (`limit`) pedido, numeradas desde 1. Usá iteradores en Rust y composición de funciones sobre listas en Haskell. Un límite cero da lista vacía. Si supera la cantidad disponible, devolvé todas las filas. En Haskell podés asumir un límite no negativo. `GD` es la diferencia de gol (`gf - ga`). Para la única corrección válida 101 → 0–2, la salida con reglamento `Classic` y límite 2 debe ser exactamente:

```text
1. Norte | 6 pts | GD 3
2. Rio | 1 pts | GD -1
```

**Defensa (3 puntos).** Escribí la firma de `find_match` con lifetime explícito en Rust. ¿Qué tendría que pasar si intentaras modificar el fixture y después usar la referencia hallada? En Haskell mostrá cómo imprimirías las líneas con una acción de tipo `IO ()` y cómo probarías el formateo sin capturar la consola.

[Plantilla Rust](bulletin.rs) · [Plantilla Haskell](Bulletin.hs)

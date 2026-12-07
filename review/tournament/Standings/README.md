# 3 · Publicar la tabla de posiciones

La web debe mostrar a todos los inscriptos desde el inicio de temporada. El público necesita poder reproducir el orden, incluso cuando dos equipos tienen la misma cantidad de puntos.

**T1 · Acumular (15 puntos).** Implementá `standings` sobre un fixture válido. Inicializá una fila (`Row`) por equipo. Cada partido jugado suma un partido jugado (`played`) a cada lado, acredita goles a favor (`gf`) y en contra (`ga`) e invoca el reglamento recibido para obtener los puntos (`pts`). Los pendientes no aportan estadísticas. Resolvé con un mapa indexado por equipo. En Rust usá un `HashMap` y préstamos. En Haskell, un `Map` y un fold. Evitá recorrer todo el fixture una vez por equipo.

**T2 · Ordenar (10 puntos).** Devolvé las filas por puntos descendentes, diferencia de gol descendente, goles a favor descendentes y finalmente nombre ascendente. La diferencia puede ser negativa. Con reglamento `Classic`, la fecha inicial da estas filas:

| `team` | `played` | `gf` | `ga` | `pts` |
|---|---:|---:|---:|---:|
| Sur | 2 | 3 | 1 | 4 |
| Norte | 2 | 3 | 4 | 3 |
| Rio | 2 | 3 | 4 | 1 |
| Faro | 0 | 0 | 0 | 0 |

Probá la fecha vacía con plantel no vacío, un plantel vacío y un empate que llegue hasta el nombre. Probá también una victoria de A por 2–1 y otra de B por 1–0: ¿quién queda arriba si están igualados en puntos y diferencia?

**Defensa (5 puntos).** Justificá la firma genérica respecto del reglamento. En Rust, ¿por qué puede la prueba pasar `&dyn ScoringRule` a la función provista? En Haskell, ¿qué te permite hacer la restricción `ScoringRule r =>`? Estimá el costo de acumular y ordenar si hay E equipos y P partidos. Considerá que comparar nombres cuesta tiempo constante para esta estimación.

[Plantilla Rust](table.rs) · [Plantilla Haskell](Table.hs)

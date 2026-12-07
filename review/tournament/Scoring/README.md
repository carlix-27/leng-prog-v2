# 2 · Dos reglamentos para los mismos partidos

La liga mayor usa puntaje clásico. La liga juvenil premia el juego ofensivo. Ambas presentan el mismo tipo de acta arbitral. Implementá el cálculo una sola vez por reglamento para que la tabla pueda usar cualquiera.

**S1 · Reglamento clásico (7 puntos).** El trait Rust y la typeclass Haskell se llaman `ScoringRule`. Su operación `points` recibe un `Score` y devuelve el par (puntos del local, puntos del visitante). Implementá esa operación para `Classic` con victoria de 3 puntos, empate de 1 por lado y derrota de 0.

**S2 · Reglamento con bonus (9 puntos).** Implementá la misma operación para `WithBonus`. Cada instancia guarda su propio umbral (`threshold`). Partí del puntaje clásico y sumá un punto a **cada equipo** que alcance o supere el umbral, incluso si perdió. Dos torneos simultáneos pueden usar umbrales distintos. El umbral cero también es válido.

| Marcador | `Classic` | `WithBonus 2` | Qué pone a prueba |
|---|---|---|---|
| 3–2 | (3,0) | (4,1) | El perdedor también puede recibir el bonus. |
| 0–2 | (0,3) | (0,4) | Orden local/visitante. |
| 2–2 | (1,1) | (2,2) | Ambos alcanzan exactamente el umbral. |
| 0–0 | (1,1) | (1,1) | Un empate jugado otorga puntos. |

**Defensa (4 puntos).** En Rust, ¿qué información vive en el `struct WithBonus` y qué comportamiento promete el trait? Mostrá qué cambiaría al pasar de `WithBonus { threshold: 2 }` a umbral 3 para un empate 2–2. En Haskell ubicá esa misma separación entre el valor y la instancia. Explicá cómo agregarías un tercer reglamento que diera 2 puntos por victoria sin editar `standings`.

[Plantilla Rust](rules.rs) · [Plantilla Haskell](Rules.hs)

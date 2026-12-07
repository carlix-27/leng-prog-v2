# Copa del Barrio · Simulacro de Rust y Haskell

El domingo a las 18:00, la liga publica la tabla de la fecha. A las 18:10 llega un acta arbitral: el 2–0 cargado para Sur era un 0–2. La radio quiere saber quién quedó primero. La liga necesita reconstruir la tabla corregida y conservar la versión que ya publicó. Vas a implementar ese circuito en dos lenguajes.

**Modalidad de parcial.** Tenés 120 minutos y 100 puntos **por lenguaje**. Cada tema tiene su propia carpeta con el enunciado, una plantilla Rust y otra Haskell. Para simular el examen, resolvé una versión completa, corré sus pruebas y defendé tus decisiones. En la segunda vuelta, implementá el otro lenguaje a partir del enunciado. Para repasar sólo traits y structs podés empezar directamente por Puntaje (`Scoring`).

El enunciado está en español, pero **todo el código está en inglés**. La [consigna en PDF](copa-del-barrio.pdf) incluye un glosario y, para cada parte, la firma que se implementa y un ejemplo de uso en Rust y en Haskell.

| Orden | Carpeta | Qué implementás | Decisión que tenés que tomar | Tiempo | Puntos |
|---|---|---|---|---:|---:|
| 1 | [Modelo](Model/README.md) | `schedule`, `close` | ¿Cómo distinguir un partido pendiente de un empate 0–0? | 20 min | 15 |
| 2 | [Puntaje](Scoring/README.md) | `ScoringRule::points` | ¿Cómo cambiar de reglamento sin reescribir la tabla? | 20 min | 20 |
| 3 | [Tabla](Standings/README.md) | `standings` | ¿Cómo incorporar a quien todavía no jugó y ordenar los empates? | 35 min | 30 |
| 4 | [Revisión de actas](Corrections/README.md) | `apply_corrections` / `applyCorrections` | Si falla la segunda corrección, ¿qué versión se puede publicar? | 25 min | 20 |
| 5 | [Prensa](Press/README.md) | `find_match` / `findMatch`, `bulletin` | ¿Cómo consultar la fecha y armar un boletín reutilizando el cálculo? | 20 min | 15 |

### La fecha que usan ambos lenguajes

Los equipos inscriptos (el `roster`) son `Norte`, `Sur`, `Rio` y `Faro`. Escribí `Rio` así en el código. Los nombres son identificadores ASCII únicos y sensibles a mayúsculas. Podés asumir IDs positivos, planteles sin duplicados y acumulados representables en los tipos provistos. El `fixture` es la lista ordenada de partidos (`Match`).

| ID | Local (`home`) | Visitante (`away`) | Acta inicial (`status`) |
|---:|---|---|---|
| 101 | Sur | Norte | 2–0 |
| 102 | Rio | Sur | 1–1 |
| 103 | Norte | Rio | 3–2 |
| 104 | Faro | Norte | Pendiente (`Pending`) |

En las pruebas, esta fecha se llama `matchday` y el plantel `roster`.

Antes de programar, calculá en papel los puntos de Sur con ambos reglamentos y la posición de Rio después de la rectificación. Guardá esa predicción para contrastarla con las pruebas.

### Trabajar desde VS Code

En la terminal **PowerShell**, ubicáte en la carpeta del torneo. Si el prompt dice `ghci>`, escribí `:quit` primero.

```powershell
cd C:\Projects\leng-prog\review\tournament
cargo test scoring
stack exec -- runghc Tests.hs scoring
```

En esos dos comandos, reemplazá `scoring` por `model`, `standings`, `corrections` o `press` para corregir un tema. Para toda la fecha, usá `cargo test` y `stack exec -- runghc Tests.hs`. Las plantillas compilan y las pruebas de las funciones pendientes fallan hasta que las implementes. La prueba de prensa sobre la rectificación integra los temas anteriores.

Si preferís probar una expresión a mano, desde esa carpeta ejecutá `stack exec -- ghci Tests.hs`: quedan cargados todos los módulos y también `roster` y `matchday`. Una vez resuelto el tema Puntaje, evaluá `points (WithBonus 2) (Score 3 2)` en `ghci>`.

Las estructuras de datos compartidas están en [domain.rs](domain.rs) y [Domain.hs](Domain.hs). Las dos suites leen la misma [tabla esperada](cases/classic.tsv). Cuando termines, podés consultar las [dos implementaciones resueltas y la corrección teórica](solutions/README.md).

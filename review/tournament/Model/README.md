# 1 · Modelo del partido

La mesa de control agenda los partidos antes de conocer el resultado. Si cierra un partido 0–0, ambos equipos deben sumar un partido jugado. Si todavía está pendiente, ninguno jugó.

**M1 · Alta (7 puntos).** Implementá `schedule`. Recibe plantel (`roster`), fixture existente, ID, local (`home`) y visitante (`away`). Devuelve un partido `Pending` listo para insertar. Si hay errores, devolvé el primero en este orden: ambos nombres iguales → `SameTeam`; alguno no está inscripto → `UnknownTeam`; ID ya usado → `DuplicateId`. El mismo par de equipos puede volver a jugar con otro ID. Con el fixture del enunciado, (105, Sur, Faro) se acepta; (101, X, X) da `SameTeam`.

**M2 · Cierre (5 puntos).** Implementá `close`. Acepta un `Score` de 0 a 255 goles por lado, rango que ya expresa el tipo. Sólo se puede pasar de `Pending` a `Played`. Un segundo cierre da `AlreadyPlayed` y conserva el resultado inicial. En Rust escribí sobre el partido prestado con `&mut`. En Haskell devolvé el nuevo valor dentro de `Either`. Probá cerrar con 0–0 y después intentar volver a cerrar con 1–0.

**Defensa (3 puntos).** Dibujá los dos estados y la transición que corresponde al segundo cierre. ¿Qué combinación incoherente podrías construir con un booleano `played` y dos campos de goles independientes? Explicá por qué el `Match` de Rust es dueño de los nombres que guarda aunque `schedule` los reciba prestados.

[Plantilla Rust](matches.rs) · [Plantilla Haskell](Matches.hs)

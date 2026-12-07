# 1 · Modelo del partido

La mesa de control agenda los partidos antes de conocer el resultado. Si cierra un partido 0–0, ambos equipos deben sumar un partido jugado. Si todavía está pendiente, ninguno jugó.

**M1 · Alta (7 puntos).** Implementá `programar`. Recibe plantel, fixture existente, ID, local y visitante. Devuelve un partido pendiente listo para insertar. Si hay errores, devolvé el primero en este orden: ambos nombres iguales → `MismoEquipo`; alguno no está inscripto → `EquipoDesconocido`; ID ya usado → `IdDuplicado`. El mismo par de equipos puede volver a jugar con otro ID. Con el fixture del enunciado, (105, Sur, Faro) se acepta; (101, X, X) da `MismoEquipo`.

**M2 · Cierre (5 puntos).** Implementá `cerrar`. Acepta un marcador de goles de 0 a 255 por lado, rango que ya expresa el tipo. Sólo se puede pasar de pendiente a jugado. Un segundo cierre da `YaJugado` y conserva el resultado inicial. En Rust escribí sobre el partido prestado con `&mut`. En Haskell devolvé el nuevo valor dentro de `Either`. Probá cerrar con 0–0 y después intentar volver a cerrar con 1–0.

**Defensa (3 puntos).** Dibujá los dos estados y la transición que corresponde al segundo cierre. ¿Qué combinación incoherente podrías construir con un booleano `jugado` y dos campos de goles independientes? Explicá por qué el partido Rust es dueño de los nombres que guarda aunque `programar` los reciba prestados.

[Plantilla Rust](partidos.rs) · [Plantilla Haskell](Partidos.hs)

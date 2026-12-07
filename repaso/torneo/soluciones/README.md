# Corrección y soluciones ejecutables

Desde la carpeta del torneo, estos comandos ejecutan la misma batería sobre las implementaciones de referencia. Funcionan aunque tus plantillas sigan incompletas.

```powershell
cargo test --features referencia
stack exec -- runghc --ghc-arg=-i --ghc-arg=-isoluciones --ghc-arg=-i. Pruebas.hs
```

| Tema | Rust | Haskell |
|---|---|---|
| Modelo | [partidos.rs](Modelo/partidos.rs) | [Partidos.hs](Modelo/Partidos.hs) |
| Puntaje | [reglas.rs](Puntaje/reglas.rs) | [Reglas.hs](Puntaje/Reglas.hs) |
| Tabla | [posiciones.rs](Tabla/posiciones.rs) | [Posiciones.hs](Tabla/Posiciones.hs) |
| Revisión | [actas.rs](Revision/actas.rs) | [Actas.hs](Revision/Actas.hs) |
| Prensa | [informe.rs](Prensa/informe.rs) | [Informe.hs](Prensa/Informe.hs) |

### Qué defender en el parcial

1. **Modelo.** La transición válida es pendiente → jugado. Un segundo cierre devuelve un error. `Jugado (Marcador 0 0)` lleva información que `Pendiente` no contiene. Un booleano y campos separados permitirían declarar «pendiente, 3–1». En Rust copiamos los nombres al construir el acta para que ésta sobreviva a las referencias recibidas.
2. **Puntaje.** El struct conserva la configuración por torneo y el trait especifica cómo puntuar. Dos valores `ConBonus` comparten implementación y pueden dar resultados distintos. Con umbral 2, el 2–2 da (2,2); con umbral 3 da (1,1). En Haskell, `ConBonus 2` aporta el umbral y la instancia implementa la operación. Una nueva regla requiere un tipo y su implementación o instancia. La tabla ya recibe el reglamento como argumento.
3. **Tabla.** El mapa arranca desde el plantel, por eso incluye a Faro. Con E equipos y P partidos, Rust usa tiempo esperado O(E + P + E log E) con hashing; las actualizaciones en el mapa ordenado de Haskell cuestan O(log E) cada una, más la construcción y el ordenamiento final. Ambos acumulan O(E) filas. El desempate entre 2–1 y 1–0 favorece al primero por GF. En Rust, `?Sized` admite el tipo dinámico detrás de una referencia. En Haskell, la restricción da acceso a `puntos` para el valor del tipo elegido.
4. **Revisión.** Con 101 y luego 104, el resultado es error (1, SinResultado). La copia de trabajo se descarta en Rust. En Haskell, los pasos producen valores nuevos y el primer `Left` interrumpe el recorrido. Con sólo 101 corregido, Norte pasa a 6 puntos (DG +3), Rio queda con 1 (DG −1) y Sur con 1 (DG −2). Recalcular desde las actas reemplaza la contribución vieja. En la prueba propia de R2, por ejemplo, usá IDs 101, 103 y 999: esperá (2, IdDesconocido) y comprobá que la tabla original aún tiene a Sur primero con 4.
5. **Prensa.** La firma es `fn buscar<'a>(fixture: &'a [Partido], id: u32) -> Option<&'a Partido>`. Una mutación que requiere acceso exclusivo entra en conflicto con ese préstamo si después se usa la referencia. En Haskell, `mapM_ putStrLn (boletin filas 2)` realiza la impresión. Una comparación de listas de texto prueba el formato. La rectificación de 101 cambia la posición de Rio aunque Rio no jugó ese partido.

**Prueba de transferencia.** Incorporá `VictoriaDoble`, con 2 puntos por victoria, 1 por empate y 0 por derrota. En la fecha original Sur suma 3, Norte 2, Rio 1 y Faro 0. Para comprobar el diseño, incorporá ese reglamento en ambos lenguajes y pasalo a la misma función de tabla.

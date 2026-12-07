# 4 · Rectificar actas sin perder lo publicado

La secretaría guarda la fecha publicada a las 18:00. Diez minutos después recibe un lote ordenado de correcciones. Sólo puede publicar una nueva versión si **todo el lote** es válido.

**C1 · Aplicar el lote (12 puntos).** Implementá `apply_corrections` en Rust y `applyCorrections` en Haskell. Cada corrección contiene (ID, `Score` nuevo). El ID debe existir y el partido debe estar jugado. Detenete ante el primer error y devolvé (índice desde cero, `UnknownId` o `NoResult`). En caso de éxito, devolvé el fixture completo en su orden original. Cuando un ID aparece dos veces, vale la última corrección. Un lote vacío devuelve una fecha equivalente a la original.

**C2 · Demostrar la atomicidad (5 puntos).** Agregá una prueba propia que aplique dos cambios válidos a partidos distintos y luego un ID inexistente. Debe fallar en el índice 2. La tabla calculada sobre el fixture original debe coincidir con la de antes del intento. En Rust, elegí conscientemente dónde clonar y dónde tomar prestado. En Haskell, conservá ambos valores para poder compararlos.

**Defensa (3 puntos).** Para el lote [(101, 0–2), (104, 1–1)] predecí el resultado y explicá qué fecha se puede mostrar al público. Si sólo se corrige el 101, calculá a mano el nuevo podio. Explicá por qué sumar los puntos nuevos encima de la tabla anterior daría puntos de más.

[Plantilla Rust](reports.rs) · [Plantilla Haskell](Reports.hs)

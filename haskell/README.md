# Haskell · Temas, ejercicios y exámenes

Cada tema es una carpeta con:

- `README.md`: la teoría, comparaciones con Rust y preguntas de examen con respuesta desplegable.
- `Exercises.hs`: las consignas, con firmas y `undefined`. **Acá escribís vos.**
- `solutions/Exercises.hs`: una solución de referencia comentada.
- `Tests.hs`: las pruebas, agrupadas por ejercicio (`ej1 …`, `ej2 …`). Usan [`TestKit.hs`](TestKit.hs), un mini framework sin dependencias.

Los ejercicios van de ★ (aplicar la idea) a ★★★ (combinarla con otras o con casos borde).

## Temas

| # | Tema | Clase de la cátedra | Guías |
|---|---|---|---|
| 01 | [Fundamentos: funciones, guardas, `where`, pattern matching](01-basics/README.md) | Haskell-Introduction | 8 |
| 02 | [Listas y recursión](02-lists-recursion/README.md) | Haskell-Introduction | 8, 9 |
| 03 | [Funciones de orden superior y folds](03-higher-order-functions/README.md) | Haskell-02-HOFs | 9 |
| 04 | [Currificación y aplicación parcial](04-currying-partial-application/README.md) | Haskell-02-HOFs | 9 |
| 05 | [Tipos algebraicos, `Maybe`, `Either`, árboles](05-algebraic-data-types/README.md) | Haskell-03-UDT | 10 |
| 06 | [Clases de tipos](06-type-classes/README.md) | Haskell-04-TypeClasses | |
| 07 | [Módulos y `Data.Map`](07-modules-maps/README.md) | Haskell-05-Modules | 10 |
| 08 | [IO y evaluación perezosa](08-io-laziness/README.md) | Haskell-06-IO | |
| ✎ | [Exámenes integradores](exams/README.md) | Todas | |

Además, [`class-exercises`](class-exercises) tiene tu ejercicio de clase (`stack run class-example`).

## Cómo trabajar

```powershell
cd C:\Projects\leng-prog\haskell\03-higher-order-functions
stack exec -- runghc -i.. Tests.hs                    # todas las pruebas del tema
stack exec -- runghc -i.. Tests.hs ej4                # sólo el ejercicio 4
stack exec -- runghc -i -i.. -isolutions Tests.hs     # la solución de referencia
stack exec -- ghci Exercises.hs                       # para experimentar
```

- `-i..` le indica a GHC que busque `TestKit.hs` en la carpeta de arriba.
- `-i -i.. -isolutions` limpia la búsqueda (para no tomar tu `Exercises.hs`) y usa la carpeta `solutions`.
- Lo que todavía vale `undefined` aparece como `pendiente` y no frena al resto.

Un orden recomendado para cada tema:

1. Leé la teoría y tapá las respuestas de las preguntas.
2. Antes de escribir una función, **escribí su tipo** y pensá los casos (`[]` y `x:xs`, cada constructor).
3. Probá en GHCi con `:type` y ejemplos chicos. Después corré las pruebas.
4. Compará con la solución de referencia: muchas veces hay una versión más corta con funciones de orden superior.

## Errores de la guía detectados

- **Guía 8, ej. 5**: `[7, 2, 1]` en octal vale **87**, no 79 (2·8¹ = 16).
- **Guía 10, ej. 3**: "paz" con desplazamiento 3 es **"sdc"**. "rcb" corresponde a un desplazamiento de 2.
- **Clase Haskell-04, `Ord Fraction`**: `compare (n1*d2) (n2*d1)` sólo es correcto con denominadores positivos. Ver el [tema 06](06-type-classes/README.md).

# Exámenes integradores · Haskell

Tres parciales simulados que **combinan** los temas 01–08. Hacelos con reloj, en papel o en el editor sin GHCi, y después corré las pruebas.

```powershell
cd C:\Projects\leng-prog\haskell\exams
stack exec -- runghc -i.. Tests.hs exam1                     # tu código
stack exec -- runghc -i -i.. -isolutions Tests.hs exam1      # la referencia
```

| Examen | Tema | Tiempo | Temas que combina |
|---|---|---|---|
| [1](#examen-1--libreta-universitaria-2-h) | Libreta universitaria | 2 h | 02, 03, 05, 07 |
| [2](#examen-2--calculadora-con-variables-2-h) | Calculadora con variables | 2 h | 05, 06, 07, 08 (`Either`) |
| [3](#examen-3--cuentas-bancarias-2-h-30-min) | Cuentas bancarias | 2 h 30 min | 03, 05, 06, 07, 08 |

---

## Examen 1 · Libreta universitaria (2 h)

Código: [`Exam1.hs`](Exam1.hs). Cada línea de la libreta tiene la forma `estudiante;materia;nota`.

| Ej. | Pts | Consigna |
|---|---|---|
| 1 | 20 | `parseGrade` con errores (`Either`) y `validGrades`, que descarta las líneas inválidas. |
| 2 | 20 | `averageByStudent` con `Data.Map` (acumulá suma y cantidad). |
| 3 | 20 | `longestPassingStreak`: la racha más larga de aprobadas consecutivas, con un fold. |
| 4 | 20 | `status`: `Promoted`, `Regular` o `Free` con guardas. |
| 5 | 20 | `report`: el informe ordenado y formateado. |

**Teoría**

1. ¿Qué tipo tiene `[g | Right g <- map parseGrade ls]`? ¿Qué pasa con los `Left` y por qué no da error de patrón?
2. En `averageByStudent`, ¿por qué no conviene calcular el promedio de cada materia y después promediar los promedios?
3. `longestPassingStreak` con `foldl`: ¿qué guarda el acumulador? ¿Se podría hacer con `foldr`?

<details><summary>Respuestas</summary>

1. `[Grade]`. En una lista por comprensión, si el patrón del generador no coincide (un `Left`), ese elemento **se saltea**, sin error. Es una forma idiomática de filtrar y desarmar en un paso.
2. Porque cada promedio tiene un peso distinto según cuántas notas lo forman: promediar promedios sólo es correcto si todos tienen la misma cantidad. Hay que acumular suma total y cantidad total, y dividir al final.
3. El par (racha actual, mejor racha). Con `foldr` también se puede, recorriendo desde la derecha. La racha máxima es la misma porque la propiedad es simétrica, pero el acumulador queda menos natural.
</details>

---

## Examen 2 · Calculadora con variables (2 h)

Código: [`Exam2.hs`](Exam2.hs).

```haskell
data Expr = Num Int | Var String | Add Expr Expr | Mul Expr Expr | Let String Expr Expr
```

| Ej. | Pts | Consigna |
|---|---|---|
| 1 | 15 | `instance Show Expr`, totalmente parentizado. |
| 2 | 25 | `eval` con un entorno `Map String Int` y errores con `Either` (usá `do`). |
| 3 | 20 | `freeVars`: las variables libres, teniendo en cuenta el alcance de `let`. |
| 4 | 20 | `simplify`: plegado de constantes y neutros, de abajo hacia arriba. |
| 5 | 20 | `substitute`: reemplazar sólo las apariciones libres. |

**Teoría**

1. En `eval env (Let x e1 e2)`, ¿por qué insertar `x` en `env` no "modifica" el entorno de quien llamó?
2. ¿Por qué `instance Show Expr` y no `deriving Show`? ¿Qué mostraría `deriving`?
3. `substitute "y" (Var "x") (Let "x" (Num 1) (Add (Var "x") (Var "y")))` devuelve `let x = 1 in (x + x)`. ¿Es correcto? ¿Cómo se llama el problema?

<details><summary>Respuestas</summary>

1. `Map.insert` devuelve un mapa **nuevo**: el original sigue igual (inmutabilidad). El entorno nuevo sólo existe en la evaluación de `e2`. Así se implementa el alcance léxico sin código adicional.
2. `deriving Show` mostraría la sintaxis de Haskell (`Let "x" (Add (Num 2) (Num 3)) …`), que sirve para depurar pero no para leer. El enunciado pide la notación matemática.
3. No: la `x` que entra en lugar de `y` era **libre** y queda **ligada** por el `let`. Se llama **captura de variables**. La solución es renombrar la variable del `let` (*α-conversión*) antes de sustituir cuando el reemplazo tiene esa variable libre.
</details>

---

## Examen 3 · Cuentas bancarias (2 h 30 min)

Código: [`Exam3.hs`](Exam3.hs). Cada línea es `dep <cuenta> <monto>`, `ret <cuenta> <monto>` o `tra <desde> <hacia> <monto>`.

| Ej. | Pts | Consigna |
|---|---|---|
| 1 | 20 | `parseTx` con errores (`Either` y `<$>`). |
| 2 | 20 | `applyTx` sobre un `Map String Int`, con `do` sobre `Either` para la transferencia. |
| 3 | 20 | `runAll`: un fold que aplica, saltea las fallidas y junta los errores. |
| 4 | 15 | `instance Show Money` con separador de miles. |
| 5 | 25 | `processFile`: leer el archivo, numerar los errores de parseo y armar el informe final. |

**Teoría**

1. En `Transfer`, ¿por qué usar `do` sobre `Either` garantiza que no se deposite si la extracción falló?
2. ¿Por qué `processFile` tiene tipo `FilePath -> IO [String]` y no `FilePath -> [String]`? ¿Qué parte de su lógica podría ser pura?
3. ¿Qué ventaja tiene `newtype Money = Money Int` sobre usar `Int` directamente?

<details><summary>Respuestas</summary>

1. En un `do` sobre `Either`, si un paso da `Left`, los siguientes **no se ejecutan** y todo el bloque es ese `Left`. El depósito está después de la extracción, así que es imposible que ocurra si ésta falló. La transacción es atómica por construcción.
2. Porque leer un archivo es un efecto, y el tipo `IO` lo hace explícito. Todo lo demás (parsear, aplicar, formatear) es puro y podría ser una función `String -> [String]`, que `processFile` llamaría después de `readFile'`. Así se prueba sin archivos.
3. Permite una instancia de `Show` propia (formato de dinero) sin afectar a `Int`, y evita confundir montos con otros enteros, como números de línea. No tiene costo en ejecución.
</details>

# 03 · Funciones de orden superior

> Clase [Haskell-02-HOFs](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-02-HOFs.md) · [Guía 9](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-9.md) (ejercicios 6, 8, 9, 11 y 12)

## Qué tenés que dominar

- Funciones que reciben y devuelven funciones; lambdas y secciones.
- `map`, `filter`, `foldr`, `foldl` y cuándo conviene cada fold.
- Composición (`.`) y aplicación (`$`).
- Por qué `foldr` puede terminar con listas infinitas y `foldl` no.

## Teoría

### 1. Qué es una función de orden superior

Una función que **recibe** funciones como argumento o **devuelve** una función como resultado. Es posible porque en Haskell las funciones son valores como cualquier otro (*first-class*).

```haskell
applyTwice :: (a -> a) -> a -> a     -- los paréntesis indican "un argumento que es función"
applyTwice f x = f (f x)

applyTwice (+3) 10          -- 16      (+3) es una SECCIÓN: \x -> x + 3
applyTwice (\s -> s ++ "!") "hola"    -- lambda: función anónima
```

### 2. `map` y `filter`

```haskell
map    :: (a -> b) -> [a] -> [b]       -- transforma cada elemento
filter :: (a -> Bool) -> [a] -> [a]    -- se queda con los que cumplen

map (+1) [7, 3, 5, 1]                  -- [8,4,6,2]
filter even [1..10]                    -- [2,4,6,8,10]
```

### 3. Folds: reducir una lista a un valor

```haskell
foldr :: (a -> b -> b) -> b -> [a] -> b
foldr f z [x1, x2, x3] = f x1 (f x2 (f x3 z))      -- asocia a la derecha

foldl :: (b -> a -> b) -> b -> [a] -> b
foldl f z [x1, x2, x3] = f (f (f z x1) x2) x3      -- asocia a la izquierda
```

Desarrollo por sustitución (para un examen):

```
foldr (-) 0 [2,5,1] = 2 - (5 - (1 - 0)) = 2 - 4 = -2
foldl (-) 0 [2,5,1] = ((0 - 2) - 5) - 1        = -8
```

| | `foldr` | `foldl` |
|---|---|---|
| Orden | Desde la derecha | Desde la izquierda |
| Firma de `f` | `elemento -> acumulado -> acumulado` | `acumulado -> elemento -> acumulado` |
| Listas infinitas | Puede terminar, si `f` es perezosa en el 2º argumento | Nunca termina |
| Uso típico | Construir listas (`map`, `filter`), cortar temprano (`any`) | Acumular (sumas, invertir). En la práctica se usa `foldl'` de `Data.List` |

`foldr1` y `foldl1` usan el primer elemento como valor inicial y **fallan con la lista vacía**.

### 4. Por qué `foldr` termina con listas infinitas

```haskell
anyF p = foldr (\x rest -> p x || rest) False

anyF even [1..]
= even 1 || foldr … [2..]
= False  || (even 2 || foldr … [3..])
= True                                -- (||) no evalúa su segundo argumento
```

`rest` es la recursión **todavía no evaluada**: por la evaluación perezosa, sólo se calcula si `f` la usa. `foldl` tiene que recorrer **toda** la lista antes de devolver algo.

### 5. Composición y `$`

```haskell
(.) :: (b -> c) -> (a -> b) -> a -> c
(f . g) x = f (g x)

($) :: (a -> b) -> a -> b              -- aplicación, con la MENOR precedencia
f $ g $ h x  ==  f (g (h x))

sumOfOddSquares = sum . map (^2) . filter odd     -- se lee de derecha a izquierda
```

### 6. Comparación con Rust

| Haskell | Rust |
|---|---|
| `map f xs` | `xs.iter().map(f)` |
| `filter p xs` | `.filter(p)` |
| `foldl f z xs` | `.fold(z, f)` |
| `\x -> x + 1` | `\|x\| x + 1` |
| `(+3)` | No hay secciones: se escribe `\|x\| x + 3` |
| `(a -> b)` como tipo | `impl Fn(A) -> B`, o `F: Fn(A) -> B` |

## Preguntas de teoría

**1.** (Guía 9, ej. 6) ¿A qué llamamos "funciones de orden superior"?

<details><summary>Respuesta</summary>

A las funciones que reciben otras funciones como argumentos o devuelven funciones como resultado. Ejemplos: `map`, `filter`, `foldr` y `(.)`. Permiten abstraer **patrones de recursión**: en lugar de escribir el recorrido en cada función, se escribe una vez y se parametriza con la operación.
</details>

**2.** (Guía 9, ej. 10) ¿Por qué son equivalentes `map (+1) [7,3,5,1]` y `map (\x -> x + 1) [7,3,5,1]`? ¿Cuál preferís?

<details><summary>Respuesta</summary>

`(+1)` es una **sección**: aplicación parcial del operador `+`, equivalente a `\x -> x + 1`. Las dos son la misma función. La sección es más concisa e idiomática. La lambda conviene cuando la expresión no se puede escribir como una sección (`\x -> 2 * x + 1`).
</details>

**3.** (Guía 9, ej. 11) ¿Se puede definir `elem` con un fold?

<details><summary>Respuesta</summary>

Sí: `elem y = foldr (\x acc -> x == y || acc) False`. Con `foldr` además corta en cuanto encuentra el elemento (y termina con listas infinitas si el elemento está). Con `foldl (\acc x -> acc || x == y) False` también funciona, pero recorre toda la lista.
</details>

**4.** (Guía 9, ej. 12) Si `suma = foldl (+) 0`, ¿se puede redefinir con `foldl1`?

<details><summary>Respuesta</summary>

Sí: `suma = foldl1 (+)`. Usa el primer elemento como acumulador inicial, así que no hace falta el `0`. Pero cambia el comportamiento: `foldl1 (+) []` es un **error** en ejecución, mientras que `foldl (+) 0 []` da `0`. La versión con `foldl` es total y la de `foldl1` es parcial.
</details>

**5.** ¿Qué devuelven `foldr (-) 0 [2,5,1]` y `foldl (-) 0 [2,5,1]`? ¿Por qué son distintos?

<details><summary>Respuesta</summary>

`-2` y `-8`. La resta no es asociativa, así que el orden en que se agrupan los operandos cambia el resultado. Con operaciones asociativas y un neutro (`+` con `0`), los dos folds coinciden en listas finitas.
</details>

**6.** ¿Qué hace `composeAll [f, g, h]` con `foldr (.) id`?

<details><summary>Respuesta</summary>

Construye `f . (g . (h . id))`, que aplica primero `h`, después `g` y al final `f`. `id` es el neutro de la composición, como `0` lo es de la suma.
</details>

## Ejercicios

Consignas completas en [`Exercises.hs`](Exercises.hs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `applyTwice`, `applyN` | Funciones como argumento |
| 2 | ★ | `myMap`, `myFilter` | Guía 9, ej. 8 |
| 3 | ★ | `myFoldr`, `myFoldl` | Entender los folds implementándolos |
| 4 | ★★ | `sumF`, `lengthF`, `reverseF`, `elemF`, `maximumF` | Todo es un fold (Guía 9, ej. 11) |
| 5 | ★★ | `collatz`, `longCollatz` | Guía 9, ej. 9 |
| 6 | ★★ | `composeAll`, `pipeline` | `(.)`, `id` y orden de aplicación |
| 7 | ★★ | `myZipWith`, `myTakeWhile`, `myDropWhile` | Más funciones del Prelude |
| 8 | ★★★ | `anyF`, `findF` | `foldr` perezoso con listas infinitas |
| 9 | ★★★ | `partitionF`, `mapMaybeF` | Folds que construyen tuplas y filtran |
| 10 | ★★★ | `myScanl`, `runningMax` | Acumulados intermedios |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\haskell\03-higher-order-functions
stack exec -- runghc -i.. Tests.hs
stack exec -- runghc -i -i.. -isolutions Tests.hs
```

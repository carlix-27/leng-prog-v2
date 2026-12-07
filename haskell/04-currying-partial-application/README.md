# 04 · Currificación y aplicación parcial

> Clase [Haskell-02-HOFs](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-02-HOFs.md) (Partial Application, Currying, *Every Function Takes One Argument*) · [Guía 9](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-9.md) (ejercicios 5, 7, 10 y 12)

## Qué tenés que dominar

- Leer una firma con varias flechas como una cadena de funciones de un argumento.
- Aplicación parcial y secciones de operadores.
- Estilo *point-free*: definir funciones componiendo, sin nombrar los argumentos.
- `curry`, `uncurry` y `flip`.

## Teoría

### 1. Toda función recibe un solo argumento

```haskell
max :: Ord a => a -> a -> a
-- se lee:      a -> (a -> a)       la flecha asocia a la DERECHA

max 4 5  ==  (max 4) 5              -- la aplicación asocia a la IZQUIERDA
```

`max 4` es una función completa, de tipo `(Ord a, Num a) => a -> a`, que devuelve el mayor entre 4 y su argumento. A esto se le llama **currificación** (por Haskell Curry). Una función "de n argumentos" es en realidad una función de uno que devuelve una función de n − 1.

### 2. Aplicación parcial

```haskell
addThree :: Int -> Int -> Int -> Int
addThree x y z = x + y + z

add5 = addThree 5               -- :: Int -> Int -> Int
add5and1 = addThree 5 1         -- :: Int -> Int
map (addThree 50 50) [1, 2]     -- [101, 102]
```

Cada argumento que se aplica "consume" una flecha del tipo:

```
addThree           :: Int -> Int -> Int -> Int
addThree 5         ::        Int -> Int -> Int
addThree 5 1       ::               Int -> Int
addThree 5 1 2     ::                      Int
```

### 3. Secciones

Aplicación parcial de un operador infijo, de cualquiera de los dos lados:

| Sección | Equivale a | Ejemplo |
|---|---|---|
| `(* 2)` | `\x -> x * 2` | `map (* 2) [1, 2] == [2, 4]` |
| `(10 -)` | `\x -> 10 - x` | `(10 -) 3 == 7` |
| `(/ 2)` | `\x -> x / 2` | `(/ 2) 5 == 2.5` |
| `(2 /)` | `\x -> 2 / x` | `(2 /) 5 == 0.4` |
| `` (`div` 2) `` | `\x -> x \`div\` 2` | |
| `($ 10)` | `\f -> f 10` | `map ($ 10) [(+1), (*2)] == [11, 20]` |

**Trampa:** `(- 10)` **no** es una sección: es el número −10. Para restar 10 se usa `subtract 10`.

### 4. Point-free

Si `f x = g (h x)`, entonces `f = g . h`. Y si `f x = g a x`, entonces `f = g a` (*eta-reducción*):

```haskell
sumOfOddSquares xs = sum (map (^2) (filter odd xs))
sumOfOddSquares    = sum . map (^2) . filter odd       -- point-free

suma xs = foldl (+) 0 xs
suma    = foldl (+) 0                                  -- eta-reducción
```

Es elegante para *pipelines* cortos. Si hay que hacer malabares con `flip` y `(.)` anidados, la versión con nombres es más legible.

### 5. `curry`, `uncurry` y `flip`

```haskell
curry   :: ((a, b) -> c) -> a -> b -> c      -- de función sobre pares a currificada
uncurry :: (a -> b -> c) -> (a, b) -> c      -- al revés: map (uncurry (+)) [(1,2),(3,4)]
flip    :: (a -> b -> c) -> b -> a -> c      -- invierte los argumentos
```

### 6. Comparación con Rust

Rust no currifica: `fn add(x: i32, y: i32)` necesita los dos argumentos juntos. La aplicación parcial se emula con closures: `let add5 = |y| add(5, y);`. Las funciones que devuelven funciones necesitan `impl Fn` o `Box<dyn Fn>` (tema 10 de Rust).

## Preguntas de teoría

**1.** (Guía 9, ej. 5) ¿Por qué `max 4 5` y `(max 4) 5` son equivalentes?

<details><summary>Respuesta</summary>

Porque `max` recibe **un** argumento y devuelve una función. `max 4` es una función `a -> a`, y aplicarle `5` da el resultado. La aplicación asocia a la izquierda, así que `max 4 5` **es** `(max 4) 5`: los paréntesis sólo hacen explícito lo que ya pasa.
</details>

**2.** (Guía 9, ej. 7) ¿Verdadero o falso? "Una función que toma n parámetros (n > 1) en realidad está tomando un parámetro y devolviendo una función de n − 1 parámetros."

<details><summary>Respuesta</summary>

**Verdadero.** Es la currificación: `a -> b -> c` es `a -> (b -> c)`. Por eso cualquier función se puede aplicar parcialmente.
</details>

**3.** ¿Cuál es el tipo de `map (* 2)`? ¿Y el de `filter`?

<details><summary>Respuesta</summary>

`map (* 2) :: Num b => [b] -> [b]`, una función que espera la lista. `filter :: (a -> Bool) -> [a] -> [a]`, que recibe el predicado y devuelve una función de listas en listas.
</details>

**4.** ¿Por qué `(- 10)` no resta 10? ¿Cómo se escribe?

<details><summary>Respuesta</summary>

El `-` prefijo es la negación, así que `(- 10)` es el literal −10. Para la función "restar 10" se usa `subtract 10` o `\x -> x - 10`. `(10 -)` sí es una sección válida: es `\x -> 10 - x`.
</details>

**5.** Escribí `f xs = length (filter even xs)` en estilo point-free.

<details><summary>Respuesta</summary>

`f = length . filter even`.
</details>

**6.** ¿Qué tipo tiene `($ 3)`? ¿Para qué sirve?

<details><summary>Respuesta</summary>

`($ 3) :: Num a => (a -> b) -> b`: recibe una función y la aplica a 3. Sirve para aplicar una lista de funciones a un mismo valor: `map ($ 3) [(+1), (*2)] == [4, 6]`.
</details>

## Ejercicios

Consignas completas en [`Exercises.hs`](Exercises.hs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `double`, `increment`, `halve`, `isPositive`, `subtractFrom10`, `minus10` | Secciones y la trampa del `-` |
| 2 | ★ | `add5`, `add100ToAll` | Aplicación parcial |
| 3 | ★★ | `sumOfOddSquares`, `countWords`, `shout` | Point-free con `(.)` |
| 4 | ★★ | `myFlip`, `myCurry`, `myUncurry` | Funciones sobre funciones |
| 5 | ★★ | `suma`, `suma1` | Guía 9, ej. 12, y funciones parciales |
| 6 | ★★ | `applyAll`, `zipApply` | `($ x)` y `zipWith ($)` |
| 7 | ★★★ | `makeMultipliers`, `tabulate` | Listas de funciones |
| 8 | ★★★ | `on`, `sortOnKey` | Combinadores |
| 9 | ★★★ | `countIf` | Funciones que fabrican funciones |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\haskell\04-currying-partial-application
stack exec -- runghc -i.. Tests.hs
stack exec -- runghc -i -i.. -isolutions Tests.hs
```

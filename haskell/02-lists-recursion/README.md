# 02 · Listas y recursión

> Clase [Haskell-Introduction](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-Introduction.md) (Lists, Head and Tail, Pattern Matching over lists, List Comprehensions) · [Guía 8](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-8.md) · [Guía 9](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-9.md) (ejercicios 1 a 4)

## Qué tenés que dominar

- La estructura de una lista: `[]` o `x : xs`. Todo lo demás es azúcar sintáctica.
- Escribir funciones recursivas con un caso base y un caso recursivo.
- Recursión con acumulador y por qué a veces cambia la complejidad.
- Listas por comprensión: generadores, filtros y varios generadores.

## Teoría

### 1. Qué es una lista

```haskell
[1, 2, 3]  ==  1 : (2 : (3 : []))        -- (:) "cons" agrega adelante, en O(1)
"hola"     ==  ['h', 'o', 'l', 'a']       -- String = [Char]
```

Una lista es **homogénea** (todos del mismo tipo), **inmutable** y **enlazada**. Acceder a la cabeza es O(1). `xs !! n`, `length` y `++` recorren la lista (O(n) en el largo de la primera).

| Función | Tipo | Ejemplo |
|---|---|---|
| `head`, `tail` | `[a] -> a`, `[a] -> [a]` | Fallan con `[]`: preferí pattern matching |
| `null` | `[a] -> Bool` | `null [] == True` |
| `++` | `[a] -> [a] -> [a]` | `[1,2] ++ [3]` |
| `take`, `drop`, `splitAt` | `Int -> [a] -> …` | `splitAt 2 "hola" == ("ho","la")` |
| `elem`, `notElem` | `Eq a => a -> [a] -> Bool` | `3 \`elem\` [1,2,3]` |
| `span`, `break` | `(a -> Bool) -> [a] -> ([a],[a])` | `span even [2,4,5,6] == ([2,4],[5,6])` |
| `replicate`, `zip`, `concat` | | `zip [1,2] "ab" == [(1,'a'),(2,'b')]` |

### 2. Pattern matching sobre listas

```haskell
myLength :: [a] -> Int
myLength []       = 0                     -- caso base
myLength (_ : xs) = 1 + myLength xs       -- caso recursivo: la cola es más chica

myLast [x]      = Just x                  -- patrón de lista de un elemento
myLast (_ : xs) = myLast xs
```

Receta para una función recursiva sobre listas: (1) ¿qué devuelve con `[]`? (2) Suponiendo que la función ya anda para `xs`, ¿cómo uso ese resultado y `x` para resolver `x : xs`?

### 3. Recursión con acumulador

```haskell
myReverse (x : xs) = myReverse xs ++ [x]      -- O(n²): cada ++ recorre lo acumulado

myReverse = go []                             -- O(n)
  where go acc []       = acc
        go acc (x : xs) = go (x : acc) xs
```

El acumulador lleva el resultado parcial. La llamada recursiva queda **en posición de cola**: es lo último que hace la función, que es la forma funcional de un bucle.

### 4. Listas por comprensión

```haskell
[x * 2 | x <- [1..10], odd x]                           -- generador y filtro
[[p, q, r] | p <- [1..10], q <- [1..10], r <- [1..10]]   -- r varía más rápido
[(x, y) | x <- [1..3], y <- [x..3]]                       -- y depende de x
[c | c <- "Hola Mundo", c `elem` ['A'..'Z']]              -- "HM"
```

Es la notación de conjuntos de la matemática: { 2x | x ∈ [1..10], x impar }. Varios generadores funcionan como `for` anidados: el último es el más interno.

### 5. Comparación con Rust

| Haskell | Rust |
|---|---|
| `[a]`: lista enlazada inmutable | `Vec<T>`: arreglo contiguo y mutable |
| `x : xs` en O(1), y comparte la cola | `v.insert(0, x)` en O(n) |
| Recursión | `for` o iteradores |
| `[f x \| x <- xs, p x]` | `xs.iter().filter(p).map(f).collect()` |
| `head []` falla en ejecución | `v[0]` hace *panic*; `v.first()` devuelve `Option` |

## Preguntas de teoría

**1.** ¿Por qué conviene `safeHead :: [a] -> Maybe a` en lugar de `head`?

<details><summary>Respuesta</summary>

`head []` es un error en ejecución: la función es **parcial**. `safeHead` es **total**: el tipo `Maybe a` obliga a quien llama a manejar el caso vacío, y el compilador lo verifica. Es la misma idea que `v.first()` en Rust.
</details>

**2.** ¿Cuánto cuesta `xs ++ ys`? ¿Y `x : xs`?

<details><summary>Respuesta</summary>

`++` es O(length xs): tiene que copiar la primera lista para enganchar `ys` al final, y `ys` se comparte sin copiar. `:` es O(1). Por eso se construye agregando adelante y, si hace falta, se invierte al final.
</details>

**3.** ¿Qué devuelve `[(x, y) | x <- [1, 2], y <- "ab"]`? ¿Y con los generadores al revés?

<details><summary>Respuesta</summary>

`[(1,'a'),(1,'b'),(2,'a'),(2,'b')]`: el último generador varía más rápido. Al revés, `[(x, y) | y <- "ab", x <- [1, 2]]` da `[(1,'a'),(2,'a'),(1,'b'),(2,'b')]`.
</details>

**4.** ¿Por qué `union'`, `intersection` y `difference` piden `Eq a` y `insertSorted` pide `Ord a`?

<details><summary>Respuesta</summary>

Las operaciones de conjuntos sólo necesitan saber si dos elementos son iguales (`elem`, `notElem`). Insertar ordenado necesita **comparar** (`<=`). `Ord` incluye a `Eq` (es una subclase). Es la misma lógica que los trait bounds de Rust (`T: PartialEq` contra `T: PartialOrd`).
</details>

**5.** (Guía 8, ejercicio 5) La guía dice que `[7, 2, 1]` en octal vale 79. ¿Es correcto?

<details><summary>Respuesta</summary>

No: 7·8⁰ + 2·8¹ + 1·8² = 7 + **16** + 64 = **87**. La guía escribe 2·8¹ = 8, un error de cuenta. Se puede verificar en GHCi: `0o127 == 87`.
</details>

**6.** ¿Qué es la complejidad de `insertionSort`? ¿Y la de `mergeSort`?

<details><summary>Respuesta</summary>

`insertionSort` es O(n²) en el peor caso, porque cada inserción recorre hasta n elementos. `mergeSort` es O(n log n): log n niveles de división, y cada nivel hace merges que suman O(n).
</details>

## Ejercicios

Consignas completas en [`Exercises.hs`](Exercises.hs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `myLength`, `mySum`, `myLast` | Caso base y caso recursivo |
| 2 | ★ | `safeHead`, `myReverse` | `Maybe` y acumuladores |
| 3 | ★ | `union'`, `intersection`, `difference`, `symmetricDifference` | Conjuntos como listas (Guía 8, ej. 1–4) |
| 4 | ★★ | `fromBase`, `octalToDecimal`, `hexToDecimal` | Cambio de base (Guía 8, ej. 5–7) |
| 5 | ★★ | `insertSorted`, `insertionSort` | Guía 8, ej. 9–10 |
| 6 | ★★ | `merge`, `mergeSort` | Guía 8, ej. 11, y `splitAt` |
| 7 | ★★ | `fibList` | Guía 8, ej. 12 |
| 8 | ★★ | `triples`, `rightTriangles`, `perimeter24` | Comprensiones (Guía 9, ej. 1–3) |
| 9 | ★★★ | `rotate` | El "código de César" de la Guía 9, ej. 4 |
| 10 | ★★★ | `compress`, `decompress` | `span` y corridas |
| 11 | ★★★ | `subsets`, `quicksort` | Recursión que se ramifica |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\haskell\02-lists-recursion
stack exec -- runghc -i.. Tests.hs
stack exec -- runghc -i -i.. -isolutions Tests.hs
```

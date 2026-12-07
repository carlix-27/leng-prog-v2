# 05 · Tipos algebraicos

> Clase [Haskell-03-UDT](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-03-UDT.md) · Ejercicio de clase [binary-tree](https://github.com/FacultadDeIngenieria/leng-prog/tree/main/Lectures/haskell-exercises/binary-tree) · [Guía 10](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-10.md) (ejercicios 5 a 8)

## Qué tenés que dominar

- Definir tipos **suma** (variantes) y **producto** (campos) con `data`.
- Records: acceso a campos y sintaxis de actualización.
- Tipos paramétricos (`BT a`) y recursivos.
- `Maybe` y `Either` para funciones **totales**.
- `type` (alias), `newtype` (envoltorio sin costo) y `data`.

## Teoría

### 1. Sumas y productos

```haskell
data Weekday = Monday | Tuesday | … | Sunday          -- suma: una de varias variantes
data Point   = Point Double Double                    -- producto: varios campos juntos
data Shape   = Circle Double | Rectangle Double Double -- suma de productos
```

Se llaman *algebraicos* porque la cantidad de valores posibles se calcula como en álgebra. Un `Bool` tiene 2 valores y `(Bool, Bool)` tiene 2 × 2 = 4. `Either Bool Weekday` tiene 2 + 7 = 9.

Cada variante es un **constructor**, una función que construye el valor: `Circle :: Double -> Shape`. Para usarlos se hace pattern matching:

```haskell
area :: Shape -> Double
area (Circle r)      = pi * r * r
area (Rectangle w h) = w * h
```

### 2. Records

```haskell
data Book = Book { title :: String, author :: String, year :: Int }

title b                       -- cada campo es una función de acceso
b { author = "J. Cortazar" }  -- actualización: devuelve un Book NUEVO (inmutabilidad)
```

Los nombres de campo son funciones **del módulo**, así que dos records del mismo módulo no pueden tener un campo con el mismo nombre (por eso `Entry` usa `entryTitle`).

### 3. Tipos paramétricos y recursivos

```haskell
data Maybe a    = Nothing | Just a
data Either e a = Left e | Right a
data BT a       = Nil | BT a (BT a) (BT a)      -- se define en términos de sí mismo
```

`BT` es un **constructor de tipos**: `BT Int` y `BT String` son tipos distintos. A diferencia de Rust, no hace falta `Box`: en Haskell todos los valores compuestos se manejan por referencia y los administra el GC.

### 4. `Maybe` y `Either`: funciones totales

| | Para | Ejemplo |
|---|---|---|
| `Maybe a` | Resultado que puede faltar | `safeHead :: [a] -> Maybe a` |
| `Either e a` | Error **con explicación** | `safeDiv :: Int -> Int -> Either String Int` |

Por convención, en `Either` el error va en `Left` y el resultado correcto en `Right`. Son el `Option<T>` y el `Result<T, E>` de Rust, con los parámetros en el orden inverso en `Either`.

### 5. `type`, `newtype` y `data`

| | Qué crea | Ejemplo | Para qué |
|---|---|---|---|
| `type` | Un **alias**, el mismo tipo con otro nombre | `type Name = String` | Legibilidad |
| `newtype` | Un tipo **nuevo** con un único constructor de un campo | `newtype Stack a = Stack [a]` | Ocultar la representación, instancias propias, sin costo en ejecución |
| `data` | Un tipo nuevo, con cualquier forma | `data Shape = …` | El caso general |

Con `type Name = String` se puede pasar un `Name` donde va un `String`. Con `newtype Stack a = Stack [a]` el compilador **no** deja confundir una `Stack` con una lista.

### 6. Funciones puras sobre estructuras

En un lenguaje puro, "modificar" una estructura significa **devolver una nueva**:

```haskell
push :: a -> Stack a -> Stack a                -- devuelve la pila nueva
pop  :: Stack a -> Maybe (a, Stack a)          -- el tope Y la pila que queda
```

La pila vieja sigue existiendo sin cambios (*persistencia*). Lo que no cambia se comparte: `push x s` no copia `s`.

### 7. Comparación con Rust

| Haskell | Rust |
|---|---|
| `data Shape = Circle Double \| Rect Double Double` | `enum Shape { Circle(f64), Rect(f64, f64) }` |
| `data Book = Book { title :: String, … }` | `struct Book { title: String, … }` |
| `Maybe a` / `Either e a` | `Option<T>` / `Result<T, E>` |
| `newtype Meters = Meters Double` | `struct Meters(f64);` |
| `data BT a = Nil \| BT a (BT a) (BT a)` | Necesita `Box<BT<T>>` (tamaño finito) |
| Actualizar = construir uno nuevo | `&mut self` modifica en el lugar |

## Preguntas de teoría

**1.** ¿Cuántos valores tiene el tipo `data Pair = Pair Bool Weekday`? ¿Y `Either Bool Weekday`?

<details><summary>Respuesta</summary>

`Pair` es un producto: 2 × 7 = 14. `Either` es una suma: 2 + 7 = 9. De ahí el nombre "algebraicos".
</details>

**2.** ¿Qué diferencia hay entre `type Stack a = [a]` y `newtype Stack a = Stack [a]`?

<details><summary>Respuesta</summary>

Con `type`, `Stack a` **es** `[a]`: cualquier función de listas se le puede aplicar y no hay encapsulamiento. Con `newtype`, es un tipo distinto: hay que envolver y desenvolver con el constructor. Si además el módulo no exporta el constructor, nadie puede violar las invariantes. En ejecución, ambos cuestan lo mismo.
</details>

**3.** ¿Por qué `pop :: Stack a -> Maybe (a, Stack a)` y no `pop :: Stack a -> a`?

<details><summary>Respuesta</summary>

`Maybe` porque la pila puede estar vacía (función total, sin error en ejecución). La tupla porque, sin estado mutable, "sacar" un elemento tiene que devolver también la pila que queda. No hay una pila que se modifique en el lugar.
</details>

**4.** ¿Por qué en Haskell `data BT a = Nil | BT a (BT a) (BT a)` compila sin nada parecido a `Box`?

<details><summary>Respuesta</summary>

Porque en Haskell los campos de tipos compuestos son referencias a valores en el heap que administra el GC (y además pueden ser *thunks* sin evaluar). El tamaño de un nodo no depende del tamaño del subárbol. En Rust, un enum guarda sus campos en línea, así que hace falta `Box` para cortar la recursión.
</details>

**5.** ¿Por qué `insert` del BST pide `Ord a` pero `toList` y `size` no?

<details><summary>Respuesta</summary>

`insert` y `member` comparan elementos para decidir hacia qué lado ir. `toList`, `size` y `height` sólo recorren la estructura sin mirar los valores. Las restricciones se piden por función, según lo que hace cada una.
</details>

**6.** ¿Qué ventaja tiene `Either String Int` sobre `Maybe Int` en `parseAge`?

<details><summary>Respuesta</summary>

`Either` dice **por qué** falló ("no es un numero" contra "fuera de rango"). `Maybe` sólo dice que falló. Para un usuario o un log, el mensaje importa.
</details>

## Ejercicios

Consignas completas en [`Exercises.hs`](Exercises.hs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `Shape`: `area`, `perimeter` | Sumas de productos |
| 2 | ★ | `Weekday`: `isWeekend`, `nextDay` | `deriving (Enum, Bounded)` |
| 3 | ★ | `Book`: `titlesBy`, `publishedBefore`, `renameAuthor` | Records y su actualización |
| 4 | ★★ | `safeDiv`, `lookupAge`, `parseAge` | `Maybe`, `Either`, `readMaybe` |
| 5 | ★★ | `BT`: `left`, `right`, `insert`, `fromList`, `toList`, `size`, `height`, `member` | El ejercicio *binary-tree* de la clase |
| 6 | ★★ | `Stack` | Guía 10, ej. 5 |
| 7 | ★★ | `Set` | Guía 10, ej. 6 |
| 8 | ★★★ | `Bag` | Guía 10, ej. 7 |
| 9 | ★★★ | `Books` | Guía 10, ej. 8 |
| 10 | ★★★ | `Expr`: `eval`, `render`, `simplify` | Recursión sobre un ADT y propagación de errores |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\haskell\05-algebraic-data-types
stack exec -- runghc -i.. Tests.hs
stack exec -- runghc -i -i.. -isolutions Tests.hs
```

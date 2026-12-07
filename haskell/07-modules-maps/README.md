# 07 · Módulos y `Data.Map`

> Clase [Haskell-05-Modules](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-05-Modules.md) · [Guía 10](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-10.md) (ejercicios 1 a 4)

## Qué tenés que dominar

- Declarar un módulo y su **lista de exportación**.
- Las formas de `import`: completa, selectiva, `qualified`, `as` y `hiding`.
- Usar `Data.List` y `Data.Map` (construir, consultar, combinar claves repetidas).
- **Tipos abstractos**: exportar el tipo sin su constructor para proteger invariantes.

## Teoría

### 1. Módulos

```haskell
module Caesar (encrypt, decrypt) where     -- sólo esto es visible desde afuera

encrypt :: Int -> String -> String
encrypt n = map (shiftChar n)

shiftChar :: Int -> Char -> Char           -- privado: no está en la lista
shiftChar = …
```

- Un módulo por archivo. El nombre del módulo coincide con el del archivo (`Caesar` → `Caesar.hs`) y empieza con mayúscula.
- Sin lista de exportación (`module Exercises where`) se exporta **todo**.
- `Main` es el módulo con `main :: IO ()`.

### 2. Importar

```haskell
import Data.List                          -- todo
import Data.List (sort, group)            -- sólo eso
import Data.List hiding (insert)          -- todo menos eso
import qualified Data.Map as Map          -- con prefijo: Map.insert, Map.lookup
import Data.Map (Map)                     -- el tipo sin prefijo, para las firmas
```

`qualified` evita choques de nombres: `Data.Map` define `filter`, `map`, `lookup` y `null`, que ya existen en el `Prelude`. El `Prelude` se importa siempre de forma implícita.

### 3. `Data.Map`

Un diccionario **inmutable y ordenado por clave** (árbol balanceado: O(log n)). Las claves necesitan `Ord`.

| Función | Tipo (resumido) | Qué hace |
|---|---|---|
| `Map.empty`, `Map.singleton k v` | `Map k v` | Construir |
| `Map.fromList` | `[(k, v)] -> Map k v` | Con claves repetidas, **gana la última** |
| `Map.fromListWith f` | `(v -> v -> v) -> [(k, v)] -> Map k v` | Combina repetidas con `f nuevo viejo` |
| `Map.insert`, `Map.insertWith f` | `k -> v -> Map k v -> Map k v` | Insertar, o combinar si ya está |
| `Map.lookup` | `k -> Map k v -> Maybe v` | Buscar (total) |
| `Map.findWithDefault d` | `v -> k -> Map k v -> v` | Buscar con valor por defecto |
| `Map.member`, `Map.delete`, `Map.adjust f k` | | Consultar, borrar, modificar |
| `Map.toList`, `Map.keys`, `Map.elems` | | Siempre **ordenados por clave** |
| `Map.map`, `Map.filter`, `Map.foldr` | | Como en listas, sobre los valores |
| `Map.unionWith f` | `Map k v -> Map k v -> Map k v` | Unir combinando las claves comunes |

Contar palabras (el ejemplo de la clase):

```haskell
wordCount = foldr (\w m -> Map.insertWith (+) w 1 m) Map.empty . words
-- o bien:  Map.fromListWith (+) [(w, 1) | w <- words texto]
```

Cada "modificación" devuelve un mapa **nuevo**. El original no cambia y las partes comunes se comparten.

### 4. Tipos abstractos

```haskell
module Inventory (Inventory, emptyInventory, addItem, …) where   -- Inventory sin (..)
newtype Inventory = Inventory (Map String Int)
```

Exportar `Inventory` **sin** `(..)` oculta el constructor. Desde afuera no se puede escribir `Inventory (Map.fromList [("x", -5)])`: la única forma de crear o cambiar un inventario es con las funciones del módulo, que mantienen la invariante. Es el encapsulamiento de la programación funcional, como los campos privados de un `struct` en Rust con sus métodos `pub`.

### 5. Comparación con Rust

| Haskell | Rust |
|---|---|
| `module Caesar (encrypt) where` | `mod caesar { pub fn encrypt… }` |
| Lista de exportación | `pub` en cada ítem |
| `import qualified Data.Map as Map` | `use std::collections::HashMap;` |
| Exportar el tipo sin constructor | `pub struct Inventory { items: … }` con campos privados |
| `Data.Map` (árbol, ordenado, inmutable) | `BTreeMap` (árbol, ordenado, mutable) |
| `Map.insertWith (+) k 1 m` | `*m.entry(k).or_insert(0) += 1` |

## Preguntas de teoría

**1.** (Guía 10, ej. 1) ¿De qué tipo es `wordFrequencies`? ¿Por qué hace falta `sort` antes de `group`?

<details><summary>Respuesta</summary>

`String -> [(String, Int)]`. `group` sólo junta elementos iguales **consecutivos**: `group ["a","b","a"]` da tres grupos. Ordenar primero pone todas las apariciones de cada palabra juntas.
</details>

**2.** (Guía 10, ej. 2) ¿Qué pasa con `isSublist "ove" "Beethoven"`? ¿De qué tipo es la función?

<details><summary>Respuesta</summary>

Da `True`. `String` es `[Char]` y "Beethoven" contiene "ove" (las letras 6 a 8). El tipo es `Eq a => [a] -> [a] -> Bool`: sirve para listas de cualquier tipo comparable, y los strings son un caso particular.
</details>

**3.** (Guía 10, ej. 3) La guía dice que "paz" codificada con 3 es "rcb". ¿Es así?

<details><summary>Respuesta</summary>

No: con 3, p→s, a→d, z→c (dando la vuelta), así que es "sdc". "rcb" corresponde a un desplazamiento de 2. El ejemplo de "casa" con 1 → "dbtb" sí es correcto.
</details>

**4.** ¿Por qué conviene `import qualified Data.Map as Map`?

<details><summary>Respuesta</summary>

Porque `Data.Map` exporta funciones con los mismos nombres que el `Prelude` (`map`, `filter`, `lookup`, `null`, `foldr`). Sin `qualified` hay ambigüedad. Con el prefijo, además, se lee de dónde viene cada función.
</details>

**5.** ¿Qué gana `Inventory` al no exportar su constructor?

<details><summary>Respuesta</summary>

Garantiza la invariante (no hay cantidades ≤ 0), porque nadie de afuera puede construir un valor inválido. Además permite cambiar la representación interna (por ejemplo, de `Map` a una lista) sin romper el código que usa el módulo.
</details>

**6.** ¿Qué diferencia hay entre `Map.fromList` y `Map.fromListWith (+)` con claves repetidas?

<details><summary>Respuesta</summary>

`fromList` se queda con el **último** valor de cada clave. `fromListWith f` los **combina**, llamando `f nuevo viejo`: con `(+)` los suma. Por eso es la forma natural de contar o acumular.
</details>

## Ejercicios

Consignas completas en [`Exercises.hs`](Exercises.hs), [`Caesar.hs`](Caesar.hs), [`Distances.hs`](Distances.hs) e [`Inventory.hs`](Inventory.hs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `wordFrequencies` | `words`, `sort`, `group` (Guía 10, ej. 1) |
| 2 | ★ | `isSublist` | `tails`, `isPrefixOf` (Guía 10, ej. 2) |
| 3 | ★★ | Módulo `Caesar` | Lista de exportación (Guía 10, ej. 3) |
| 4 | ★★ | Módulo `Distances` | Módulo con un alias de tipo (Guía 10, ej. 4) |
| 5 | ★★ | `wordCount`, `mostFrequent` | `Map.insertWith`, ordenar con desempate |
| 6 | ★★ | `averages` | `Map.fromListWith` con acumuladores |
| 7 | ★★★ | `invertMap` | Reorganizar un mapa |
| 8 | ★★★ | `groupByKey` | El orden de combinación de `fromListWith` |
| 9 | ★★★ | Módulo `Inventory` | Tipo abstracto con invariante |
| 10 | ★★★ | `mergeStocks`, `lowStock` | `unionWith`, `filter`, `keys` |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\haskell\07-modules-maps
stack exec -- runghc -i.. Tests.hs
stack exec -- runghc -i -i.. -isolutions Tests.hs
```

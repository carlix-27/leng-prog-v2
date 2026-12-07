# Rust y Haskell, lado a lado

Una tabla de referencia para el final. Cada fila es la **misma idea** en los dos lenguajes. Si podés explicar por qué cada lenguaje la resuelve así, tenés el panorama conceptual de la materia.

## Modelo de ejecución

| Idea | Rust | Haskell |
|---|---|---|
| Paradigma | Imperativo, con mucho de funcional | Funcional puro |
| Evaluación | Estricta. Los iteradores son perezosos | **Perezosa** por defecto |
| Memoria | Ownership y préstamos, sin GC. Se libera al salir de scope (RAII) | Garbage collector |
| Mutabilidad | `let mut`, `&mut`, `RefCell` | Todo es inmutable. "Modificar" es construir uno nuevo |
| Efectos | En cualquier función | Sólo en `IO`, y el tipo lo dice |
| Repetición | `for`, `while`, `loop`, iteradores | Recursión, `map`, `filter`, folds |

## Tipos

| Idea | Rust | Haskell |
|---|---|---|
| Tipo suma | `enum Shape { Circle(f64), Rect(f64, f64) }` | `data Shape = Circle Double \| Rect Double Double` |
| Tipo producto | `struct Point { x: f64, y: f64 }` | `data Point = Point { x :: Double, y :: Double }` |
| Valor que puede faltar | `Option<T>`: `Some(x)`, `None` | `Maybe a`: `Just x`, `Nothing` |
| Error con información | `Result<T, E>`: `Ok`, `Err` | `Either e a`: `Right`, `Left` (orden invertido) |
| Propagar errores | `?` | `do` sobre `Either` o `Maybe` |
| Envoltorio sin costo | `struct Meters(f64);` | `newtype Meters = Meters Double` |
| Alias | `type Name = String;` | `type Name = String` |
| Tipo recursivo | `Box<List>` para tener tamaño finito | Directo: `data List = Cons Int List \| Nil` |
| Coincidencia de patrones | `match` (exhaustivo) | Ecuaciones por patrón o `case` |

## Polimorfismo

| Idea | Rust | Haskell |
|---|---|---|
| Interfaz de comportamiento | `trait Shape { fn area(&self) -> f64; }` | `class Shape a where area :: a -> Double` |
| Implementarla | `impl Shape for Circle { … }` | `instance Shape Circle where …` |
| Método por defecto | Sí | Sí |
| Herencia de interfaces | `trait Ord: Eq + PartialOrd` | `class Eq a => Ord a` |
| Restricción en genéricos | `fn max<T: PartialOrd>(…)` / `where T: …` | `max :: Ord a => [a] -> a` |
| Implementación condicional | `impl<T: Display> Display for Wrapper<T>` | `instance Show a => Show (Tree a)` |
| Derivar automáticamente | `#[derive(Debug, PartialEq, Clone)]` | `deriving (Show, Eq, Ord)` |
| Orden parcial y total | `PartialOrd` y `Ord` (por `NaN`) | Sólo `Ord` |
| Despacho estático | Generics (monomorfización) | Clases (diccionarios, que GHC suele especializar) |
| Colección heterogénea | `Vec<Box<dyn Shape>>` | Tipo suma, o tipos existenciales (extensión) |

## Funciones

| Idea | Rust | Haskell |
|---|---|---|
| Función anónima | `\|x\| x + 1` | `\x -> x + 1` |
| Aplicación parcial | Con un closure: `\|y\| add(5, y)` | Directa: `add 5`, `(+ 5)` |
| Currificación | No | Toda función recibe un solo argumento |
| Composición | `\|x\| f(g(x))` | `f . g` |
| Recibir una función | `F: Fn(i32) -> i32`, `impl Fn`, `&dyn Fn` | `(Int -> Int)` |
| Devolver una función | `impl Fn(i32) -> i32` o `Box<dyn Fn>` | Un valor más |
| map / filter / fold | `iter().map(f).filter(p).fold(z, g)` | `foldl g z (filter p (map f xs))` |

## Colecciones

| Idea | Rust | Haskell |
|---|---|---|
| Secuencia | `Vec<T>` (arreglo contiguo, mutable) | `[a]` (lista enlazada, inmutable) |
| Agregar adelante | `v.insert(0, x)` es O(n) | `x : xs` es O(1) y comparte la cola |
| Diccionario ordenado | `BTreeMap<K, V>` | `Data.Map` |
| Contar | `*m.entry(k).or_insert(0) += 1` | `Map.insertWith (+) k 1 m` |
| Strings | `String` (dueño) y `&str` (préstamo), UTF-8 | `String = [Char]` |

## Lo que cada lenguaje garantiza

| | Rust | Haskell |
|---|---|---|
| Sin *use after free* ni *double free* | Por el borrow checker, en compilación | Por el GC |
| Sin *data races* | `Send` y `Sync`, en compilación | Inmutabilidad (y STM o `MVar` para estado compartido) |
| Sin `null` | `Option` | `Maybe` |
| Funciones parciales | `unwrap`, `v[i]` hacen *panic* | `head`, `fromJust` y patrones incompletos fallan |
| Vía de escape | `unsafe` | `unsafePerformIO`, `unsafeCoerce` |

## Una misma función, dos veces

**Contar palabras**

```rust
fn word_count(text: &str) -> HashMap<&str, usize> {
    let mut m = HashMap::new();
    for w in text.split_whitespace() { *m.entry(w).or_insert(0) += 1; }
    m
}
```

```haskell
wordCount :: String -> Map String Int
wordCount = Map.fromListWith (+) . map (\w -> (w, 1)) . words
```

**Máximo genérico**

```rust
fn largest<T: PartialOrd>(xs: &[T]) -> Option<&T> {
    let mut it = xs.iter();
    let first = it.next()?;
    Some(it.fold(first, |m, x| if x > m { x } else { m }))
}
```

```haskell
largest :: Ord a => [a] -> Maybe a
largest [] = Nothing
largest (x : xs) = Just (foldr max x xs)
```

**Dividir con error**

```rust
fn parse_and_divide(a: &str, b: &str) -> Result<i32, String> {
    let x: i32 = a.parse().map_err(|_| format!("no es un numero: {a}"))?;
    let y: i32 = b.parse().map_err(|_| format!("no es un numero: {b}"))?;
    if y == 0 { return Err("division por cero".into()); }
    Ok(x / y)
}
```

```haskell
parseAndDivide :: String -> String -> Either String Int
parseAndDivide a b = do
  x <- parseInt a
  y <- parseInt b
  if y == 0 then Left "division por cero" else Right (x `div` y)
```

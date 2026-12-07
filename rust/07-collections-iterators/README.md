# 07 · Colecciones e iteradores

> Clase [Rust-04](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-04-traits-collections.md) (slices, vectores, mapas) · [Rust-07](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-07-dyn.md) (`iter().map(..).sum()`) · Ejercicios de [Guía 1](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-1.md) reescritos en Rust

## Qué tenés que dominar

- Slices (`&[T]`, `&str`): referencias a una porción contigua.
- `Vec<T>`: crecer, acceder con `[i]` o con `get(i)`, y recorrer de tres formas.
- `HashMap<K, V>`: insertar, consultar, la API `entry` y qué pasa con el ownership.
- Iteradores: adaptadores *lazy* y consumidores, y la diferencia entre `iter`, `iter_mut` e `into_iter`.

## Teoría

### 1. Slices

Un slice es una **referencia** a una porción contigua de memoria: un puntero más una longitud (*fat pointer*).

```rust
let s = String::from("hello world");
let hello: &str = &s[..5];      // bytes 0..5
let a = [1, 2, 3, 4, 5];
let tail: &[i32] = &a[3..];     // [4, 5]
```

- Como son referencias, siguen las reglas de préstamo: mientras `hello` esté vivo, no podés modificar `s`.
- **Los índices de `&str` son de bytes, no de caracteres.** `&"ñandú"[0..1]` hace *panic*, porque `ñ` ocupa 2 bytes en UTF-8. Para recorrer caracteres se usa `s.chars()`.
- En parámetros preferí `&str` sobre `&String` y `&[T]` sobre `&Vec<T>`: aceptan más cosas.

### 2. `Vec<T>`

```rust
let mut v = Vec::new();  v.push(10);           // o vec![10, 20]
let first = v[0];         // copia (i32 es Copy); con índice inválido hace panic
let second = &v[1];       // referencia
match v.get(100) { Some(e) => …, None => … }   // acceso que no hace panic
```

**Tres formas de recorrer**, con tres semánticas:

| Forma | Equivale a | Cada elemento es | ¿`v` se puede usar después? |
|---|---|---|---|
| `for x in &v` | `v.iter()` | `&T` | Sí |
| `for x in &mut v` | `v.iter_mut()` | `&mut T` (modificás con `*x = …`) | Sí |
| `for x in v` | `v.into_iter()` | `T` (por valor) | **No**: se consumió |

### 3. `HashMap<K, V>`

```rust
use std::collections::HashMap;
let mut prices = HashMap::new();
prices.insert("Apples", 2.50);
prices["Apples"];                       // panic si no existe
prices.get("Apples");                   // Option<&f64>
*stock.entry("Pears").or_insert(0) += 20;   // insertar o actualizar con una sola búsqueda
*stock.entry("Kiwi").or_default() += 1;
for (fruit, price) in &prices { … }     // el orden NO está definido
```

- **Ownership**: `insert` **mueve** las claves y los valores que no son `Copy`. Si insertás referencias, lo referido tiene que vivir más que el mapa (ver la pregunta 1).
- El orden de iteración de un `HashMap` es arbitrario. Si necesitás orden: ordená el resultado, o usá `BTreeMap`, que mantiene las claves ordenadas.
- Para usar un tipo como clave hace falta `K: Eq + Hash`.

### 4. Iteradores

Un iterador es cualquier cosa que implemente `Iterator` (tema 05). Hay dos tipos de métodos:

- **Adaptadores** (*lazy*, devuelven otro iterador): `map`, `filter`, `enumerate`, `zip`, `rev`, `take`, `skip`, `take_while`, `chain`, `flat_map`, `copied`, `cloned`.
- **Consumidores** (recorren y producen un resultado): `sum`, `count`, `collect`, `fold`, `any`, `all`, `find`, `position`, `max`, `min`, `max_by_key`, `for_each`.

```rust
let total: i32 = v.iter().filter(|x| **x % 2 == 0).map(|x| x * 10).sum();
let names: Vec<String> = people.iter().map(|p| p.name.clone()).collect();
```

Sin un consumidor **no pasa nada**: `v.iter().map(|x| println!("{x}"));` no imprime, y el compilador avisa con `unused must be used`. Es la misma pereza (*laziness*) que en Haskell, pero acotada a los iteradores.

Los **closures** `|x| x * 2` son funciones anónimas que pueden capturar variables del entorno. `collect` necesita saber qué construir: lo indicás con el tipo de la variable (`let v: Vec<_> = …`) o con *turbofish* (`collect::<Vec<_>>()`).

### 5. Comparación con Haskell

| Rust | Haskell |
|---|---|
| `v.iter().map(f).collect()` | `map f xs` |
| `.filter(p)` | `filter p xs` |
| `.fold(init, f)` | `foldl f init xs` |
| `.sum()`, `.any(p)`, `.all(p)` | `sum`, `any p`, `all p` |
| `.zip(other)` | `zip xs ys` |
| `.take_while(p)` | `takeWhile p xs` |
| `HashMap` / `BTreeMap` | `Data.Map` (ordenado, inmutable) |
| `*map.entry(k).or_insert(0) += 1` | `Map.insertWith (+) k 1 m` |

## Preguntas de teoría

**1.** (Clase Rust-04) ¿Dónde está el error?

```rust
let mut map = HashMap::new();
{
    let fruit = String::from("Apples");
    let price = String::from("10.20");
    map.insert(fruit, &price);
}
println!("{map:?}");
```

<details><summary>Respuesta</summary>

`fruit` se **mueve** al mapa y eso está bien. Pero el valor es `&price`, una referencia a un `String` que se libera al cerrar el bloque, mientras el mapa se sigue usando en el `println`. El error es E0597, `price does not live long enough`. Para arreglarlo, insertá `price` por valor o declaralo fuera del bloque.
</details>

**2.** (Clase Rust-04) Este código no compila, ¿por qué? ¿Qué bug de C previene?

```rust
let mut v = vec![1, 2, 3];
let first = &v[0];
v.push(4);
println!("{first}");
```

<details><summary>Respuesta</summary>

`first` es un préstamo inmutable de `v` y `push` necesita `&mut v` mientras ese préstamo sigue vivo (E0502). Si `push` tuviera que realocar, `first` quedaría apuntando a memoria liberada: es el bug de C de guardar un puntero y después hacer `realloc`.
</details>

**3.** ¿Qué diferencia hay entre `v.iter().map(|x| x * 2)` y `v.into_iter().map(|x| x * 2)`?

<details><summary>Respuesta</summary>

`iter()` presta: `x` es `&T` y `v` sigue disponible después. `into_iter()` consume `v`: `x` es `T` y `v` queda movido. Con `Vec<String>`, `into_iter` permite mover cada `String` sin clonarlo.
</details>

**4.** ¿Por qué `&s[0..1]` puede hacer *panic* con un `&str` y `s.chars().next()` no?

<details><summary>Respuesta</summary>

Los índices de un `&str` son posiciones en **bytes**. Si el corte cae en medio de un carácter multibyte (como `ñ` o `é` en UTF-8), el slice no sería UTF-8 válido y Rust hace *panic*. `chars()` recorre caracteres completos.
</details>

**5.** ¿Por qué la prueba de `keys_above_threshold` exige el resultado ordenado?

<details><summary>Respuesta</summary>

Porque el orden de iteración de un `HashMap` depende del hash y además es aleatorio entre ejecuciones (`RandomState` es una defensa contra ataques de colisiones). Una función que devuelve "las claves" sin ordenar no tiene un resultado determinístico. Para un orden estable, se ordena el resultado o se usa `BTreeMap`.
</details>

**6.** ¿Qué ventaja tiene `*map.entry(k).or_insert(0) += 1` sobre un `if map.contains_key(&k) { … } else { map.insert(k, 1) }`?

<details><summary>Respuesta</summary>

Hace **una sola** búsqueda en lugar de dos, y queda en una línea. Además, el `if`/`else` tiende a chocar con el borrow checker cuando dentro de una rama se toma un `&mut` del mapa.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `first_word` | Slices de `&str` |
| 2 | ★ | `sum_evens_loop`, `sum_evens_iter` | Bucle contra cadena de iteradores |
| 3 | ★ | `reverse_in_place`, `rotate_right` | `&mut [T]`, `swap`, `pop` e `insert` |
| 4 | ★ | `get_or` | `get` en lugar de indexar |
| 5 | ★★ | `word_count` | `HashMap` y `entry` |
| 6 | ★★ | `word_length_histogram`, `render_histogram` | `BTreeMap`, filtrar caracteres (Guía 1) |
| 7 | ★★ | `merge_sorted` | `extend_from_slice` |
| 8 | ★★ | `apply_sales` | `get_mut` con guarda en el `match` |
| 9 | ★★★ | `keys_above_threshold`, `names_above` | Tu ejercicio de examen, y devolver `&str` prestados |
| 10 | ★★★ | `group_by_initial` | `entry(..).or_default().push(..)` |
| 11 | ★★★ | `top_k_words` | `sort_by` con desempate |
| 12 | ★★★ | `invert` | Invertir un mapa y normalizar el orden |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p collections-iterators
cargo test -p collections-iterators --features solutions
```

## Para defender en un examen

- Un slice es una vista prestada. No es dueño de nada y siempre tiene longitud conocida (por eso no hay *overread*).
- `HashMap` mueve lo que insertás. Si guarda referencias, lo referido tiene que sobrevivir al mapa.
- Los iteradores son *lazy* y de costo cero: el compilador los convierte en bucles tan rápidos como los escritos a mano.

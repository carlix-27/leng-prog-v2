# 03 · Ownership y borrowing

> Clase [Rust-02](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-02-refs-and-memory.md) · [Memory-Managment](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Memory-Managment.md) · [Guía 5](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-5.md) (completa)

Este es **el** tema de Rust. Casi todos los errores de compilación de los temas siguientes se explican con estas reglas.

## Qué tenés que dominar

- Stack y heap: qué vive en cada uno y por qué `String` necesita el heap.
- Las tres reglas de ownership y la diferencia entre *mover*, *copiar* y *clonar*.
- Las reglas de préstamo: muchas `&T` **o** una sola `&mut T`.
- Leer una firma y saber quién conserva cada valor: `T`, `&T` o `&mut T`.

## Teoría

### 1. Stack, heap y `String`

- **Stack**: valores de tamaño conocido en compilación (`i32`, `f64`, `bool`, tuplas y arreglos de esos tipos). Se liberan solos al salir del bloque.
- **Heap**: datos de tamaño variable o que tienen que sobrevivir al bloque. Un `String` son tres palabras en el stack (puntero, longitud y capacidad) que apuntan a los bytes en el heap.
- `&str` es una referencia a texto que vive en otro lado. Un literal `"hola"` es un `&'static str` que está en la memoria estática del binario.

### 2. Las tres reglas de ownership

1. Cada valor tiene **un dueño**.
2. Hay **un solo dueño a la vez**.
3. Cuando el dueño sale de scope, el valor se libera (`drop`).

Así Rust libera memoria sin *garbage collector* y sin `free` manual. Es imposible tener un *double free* o un *use after free* en código seguro.

### 3. Mover, copiar y clonar

```rust
let s1 = String::from("hello");
let s2 = s1;            // MOVE: se copia la cabecera (ptr, len, cap) y s1 queda inválido
// println!("{s1}");    // E0382: borrow of moved value

let x = 5;
let y = x;              // COPY: i32 implementa Copy; x e y son válidos

let s3 = s2.clone();    // CLONE: copia profunda, con otro bloque de heap
```

- Es `Copy` todo lo que puede duplicarse copiando bits: escalares, `char`, `bool`, referencias compartidas `&T`, y tuplas o arreglos formados sólo por tipos `Copy`.
- `String`, `Vec`, `Box` no son `Copy`: copiar bits generaría dos dueños del mismo heap, y eso terminaría en un *double free*.
- Pasar un argumento a una función y devolverlo también **mueven**.

### 4. Préstamos (borrowing)

```rust
fn len(s: &String) -> usize { s.len() }          // presta para leer
fn change(s: &mut String) { s.push_str("!"); }   // presta para modificar

let mut s = String::from("hi");
let n = len(&s);       // s sigue siendo del llamador
change(&mut s);
```

**Regla de oro**: en cada momento podés tener **muchas `&T`** o **una sola `&mut T`**, nunca ambas. Así se evitan las *data races* y la invalidación de punteros, sin costo en ejecución.

```rust
let mut v = vec![1, 2, 3];
let first = &v[0];     // préstamo inmutable
v.push(4);             // E0502: push puede realocar y dejar `first` colgando
println!("{first}");
```

Es el mismo bug que en C, cuando guardás un puntero a un elemento y después hacés `realloc`. Rust lo rechaza en compilación.

Los préstamos duran hasta su **último uso** (*non-lexical lifetimes*), no hasta el fin del bloque: si `first` no se usara después del `push`, compilaría.

### 5. `mut` en la variable o en la referencia

```rust
let mut p = &n;      // p puede apuntar a otra cosa; el valor apuntado no se modifica
p = &m;
let q = &mut n;      // q no se reasigna, pero *q = ... modifica n
let mut r = &mut n;  // ambas cosas
```

### 6. Firmas: quién conserva el valor

| Firma | Qué significa | Después de la llamada |
|---|---|---|
| `fn f(s: String)` | `f` se queda con el valor | La variable del llamador queda movida |
| `fn f(s: &String)` / `fn f(s: &str)` | `f` sólo lee | El llamador sigue siendo dueño |
| `fn f(s: &mut String)` | `f` modifica en el lugar | El llamador ve los cambios |
| `fn f(s: String) -> String` | Toma y devuelve | Hay que recibir el retorno |

Preferí `&str` sobre `&String` y `&[T]` sobre `&Vec<T>` en parámetros de sólo lectura: aceptan más cosas (literales, slices, arreglos) gracias a la *deref coercion*.

## Preguntas de teoría · Guía 5 resuelta

Intentá cada una antes de abrir la respuesta.

**1.** ¿Dónde se almacena una variable de tipo `String`? ¿Por qué?

<details><summary>Respuesta</summary>

La variable, con puntero, longitud y capacidad, vive donde vive la variable (normalmente el stack). El contenido vive en el **heap**, porque su tamaño no se conoce en compilación y puede crecer (`push_str`). Al crecer puede realocarse en otra dirección, como muestra la clase.
</details>

**2.** Programa 1 (`let x = 5; let y = x;`) contra Programa 2 (`let st1 = String::from("hello"); let st2 = st1;`) y después imprimir ambos.

<details><summary>Respuesta</summary>

El 1 compila porque `i32` es `Copy` y `y` es una copia independiente. El 2 no compila (E0382): `String` no es `Copy`, `let st2 = st1` **mueve** el ownership y `st1` queda inutilizable.
</details>

**3.** ¿Por qué `st2` toma el ownership y no lo mantienen ambas?

<details><summary>Respuesta</summary>

Si ambas fueran dueñas del mismo bloque, al salir de scope las dos intentarían liberarlo (*double free*). Además, una podría modificarlo o liberarlo mientras la otra lo lee. La regla de un único dueño hace que la liberación sea automática y segura.
</details>

**4.** Programa 3 usa `st1.clone()`. ¿Qué inconveniente tiene? ¿Qué pasó en memoria? ¿Por qué el Programa 1 no lo necesitó?

<details><summary>Respuesta</summary>

`clone` hace una copia profunda: reserva otro bloque de heap y copia todos los bytes, con costo O(n) en tiempo y memoria. Quedan dos `String` independientes. El Programa 1 no lo necesita porque `i32` es `Copy`: vive entero en el stack y copiarlo cuesta lo mismo que copiar un puntero.
</details>

**5.** Programa 4 (`toma_prop`, `toma_y_devuelve_prop(s2)` y después imprimir `s2`).

<details><summary>Respuesta</summary>

`s1` recibe el ownership del `String` creado dentro de `toma_prop`: el retorno lo mueve hacia afuera. `s2` se mueve a `toma_y_devuelve_prop`, que lo devuelve como `s3`. Imprimir `s2` falla (E0382) porque se movió. Además, el fragmento no define `toma_y_devuelve_prop`, así que tampoco compila por eso (E0425).
</details>

**6.** Programa 5 (`calcular_longitud(s: String) -> (String, usize)`) contra Programa 6 (`calcular_longitud(s: &String) -> usize`). ¿Cuál es mejor?

<details><summary>Respuesta</summary>

El 6. El 5 mueve el `String` y lo devuelve en una tupla sólo para poder seguir usándolo, lo cual es engorroso. El 6 **presta** el valor y quien llama nunca pierde el ownership. (Mejor todavía: `s: &str`.)
</details>

**7.** Programa 7: hacé que funcione sin tocar `main` (`let s2 = take_ownership(s1); println!("{}", s2);`).

<details><summary>Respuesta</summary>

`take_ownership` no devuelve nada (`()`), así que `s2` sería `()`, que no implementa `Display`. Hay que devolver el `String`:

```rust
fn take_ownership(s: String) -> String { println!("{}", s); s }
```
</details>

**8.** Programa 8: `let _s = s.into_bytes(); println!("{}", s);` no compila. Explicalo y resolvelo sin tocar `main`.

<details><summary>Respuesta</summary>

`into_bytes(self)` **consume** el `String` para reutilizar su buffer como `Vec<u8>`, así que `s` queda movido. Lo normal sería cambiar `main` para usar `s.as_bytes()` (presta) o `s.clone().into_bytes()`. Si la condición es no tocar `main`, la única salida es que `give_ownership` devuelva un tipo `Copy` que tenga su propio `into_bytes`:

```rust
#[derive(Clone, Copy)]
struct Greeting(&'static str);
impl Greeting { fn into_bytes(self) -> &'static [u8] { self.0.as_bytes() } }
impl std::fmt::Display for Greeting {
    fn fmt(&self, f: &mut std::fmt::Formatter) -> std::fmt::Result { write!(f, "{}", self.0) }
}
fn give_ownership() -> Greeting { Greeting("hello, world") }
```

Funciona porque un tipo `Copy` se copia al llamar a un método que recibe `self`. Ojo: esta solución sirve para mostrar el concepto, no para usarla en código real.
</details>

**9.** Programa 9: `let s1 = s; s1.push_str("World!");`

<details><summary>Respuesta</summary>

Falla (E0596) porque `s1` no es `mut`. Se arregla con `let mut s1 = s;`. **Conclusión**: la mutabilidad es una propiedad del *binding*, no del valor. Al mover un valor a otra variable podés cambiar su mutabilidad.
</details>

**10.** Programa 10: completá `let ...` para que `*y = 4;` no altere `*x == 5`.

<details><summary>Respuesta</summary>

`let mut y = Box::new(*x);`, o bien `let mut y = x.clone();`. `Box::new(5)` reserva el entero en el heap y `y` necesita **su propio** `Box`. `*x` copia el `i32` porque es `Copy`.
</details>

**11.** Programa 11: `let _s = t.0; println!("{:?}", t);`. Cambiá sólo la línea del `println`.

<details><summary>Respuesta</summary>

`t.0` se **movió** a `_s` (movimiento parcial), así que `t` ya no puede usarse como un todo. Sí se puede usar el campo que no se movió: `println!("{:?}", t.1);`. **Conclusión**: Rust sigue el ownership campo por campo.
</details>

**12.** Programa 12: `let (__, __) = __;` para imprimir `"Alban", "Berg", ("Alban", "Berg")`.

<details><summary>Respuesta</summary>

`let (s1, s2) = t.clone();`, o sin copiar: `let (s1, s2) = &t;`. En el segundo caso, `s1` y `s2` son `&String` y `t` queda intacta. `{:?}` de un `&String` imprime `"Alban"` con comillas.
</details>

**13.** Programa 13: imprimir la dirección de `x` con `{:p}`.

<details><summary>Respuesta</summary>

`let p = &x;`. `{:p}` formatea un puntero o una referencia como dirección.
</details>

**14.** Programa 14: `assert_eq!(5, y);` con `y = &x`.

<details><summary>Respuesta</summary>

`assert_eq!(5, *y);`. No se puede comparar `i32` con `&i32` (E0277), así que hay que desreferenciar.
</details>

**15.** Escribí `longer(s1, s2)` que devuelva el `&String` más largo.

<details><summary>Respuesta</summary>

```rust
fn longer<'a>(s1: &'a String, s2: &'a String) -> &'a String {
    if s1.len() >= s2.len() { s1 } else { s2 }
}
```

Sin `'a`, el compilador no sabe de cuál de los dos argumentos sale la referencia devuelta (E0106). Se ve a fondo en el [tema 09](../09-lifetimes/README.md).
</details>

**16.** (Clase Rust-04) ¿Dónde está el error?

```rust
let mut hw = "Hello World".to_string();
let fw = first_word(&hw);
hw.clear();
println!("{fw}");
```

<details><summary>Respuesta</summary>

`fw` es un `&str` que apunta **dentro** de `hw`. `clear` necesita `&mut hw` mientras `fw` (préstamo inmutable) sigue vivo, porque se usa en el `println`. Error E0502. Si compilara, `fw` apuntaría a texto borrado.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `swap` | `&mut` y desreferencia |
| 2 | ★ | `inc10`, `count_vowels` | `&mut i32` y `&str` |
| 3 | ★ | `add_suffix`, `with_suffix` | Modificar en el lugar o crear un valor nuevo |
| 4 | ★★ | `shout` | Tomar y devolver ownership |
| 5 | ★★ | `swap_pair` | Mover componentes de una tupla |
| 6 | ★★ | `double_all`, `doubled` | `iter_mut` y por qué `&[T]` en vez de `&Vec<T>` |
| 7 | ★★ | `append_moved`, `append_cloned` | Mover contra clonar |
| 8 | ★★ | `dedup_owned` | Consumir un vector elemento por elemento |
| 9 | ★★★ | `transfer` | Dos `&mut` a valores distintos, atomicidad ante errores |
| 10 | ★★★ | `take_longest` | Esquivar E0502 guardando índices en lugar de referencias |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p ownership-borrowing
cargo test -p ownership-borrowing --features solutions
```

## Para defender en un examen

- Rust no tiene GC ni `free` manual: libera según el ownership, y eso se decide en compilación.
- *Mover* es copiar la cabecera e invalidar el origen. *Clonar* es copiar el heap. *Copiar* (`Copy`) es para tipos que viven enteros en el stack.
- La regla "muchas `&` o una `&mut`" previene a la vez las *data races* y los punteros colgantes por realocación.
- **Comparación con C**: los bugs de la Guía 3 (*use after free*, *double free*, puntero colgante después de `realloc`) son errores de **compilación** en Rust.

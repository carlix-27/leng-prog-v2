# 11 · Unsafe Rust

> Clase [Rust-08](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-08-Unsafe.md) · [The Rust Book, cap. 20.1](https://doc.rust-lang.org/book/ch20-01-unsafe-rust.html)

## Qué tenés que dominar

- Qué permite `unsafe` y qué **no** desactiva.
- Punteros crudos (`*const T`, `*mut T`): crearlos es seguro y desreferenciarlos no.
- `unsafe fn` con su sección `# Safety`, y la idea de **abstracción segura**.
- FFI con C, `static mut` y traits `unsafe`.

## Teoría

### 1. Por qué existe

El análisis estático del compilador es **conservador**: prefiere rechazar un programa correcto antes que aceptar uno incorrecto. Además, hay cosas que el compilador no puede verificar: el hardware, el sistema operativo o código escrito en C. `unsafe` es la forma de decir *"esto lo verifico yo"*.

### 2. Los cinco superpoderes

Dentro de un bloque `unsafe { … }` (o de una `unsafe fn`) podés:

1. Desreferenciar un **puntero crudo**.
2. Llamar a una función o método `unsafe`, incluidas las funciones externas (FFI).
3. Leer o modificar una variable `static mut`.
4. Implementar un trait `unsafe`.
5. Acceder a los campos de una `union`.

**Nada más.** El borrow checker, los tipos y el ownership siguen funcionando. Un `&mut` dentro de `unsafe` sigue siendo exclusivo.

### 3. Punteros crudos

```rust
let mut num = 5;
let r1 = &num as *const i32;      // crear: seguro
let r2 = &mut num as *mut i32;
unsafe {
    println!("{}", *r1);           // desreferenciar: unsafe
    *r2 = 10;
}
```

A diferencia de las referencias, un puntero crudo **puede** ser nulo, apuntar a memoria liberada, coexistir con otros `*mut` al mismo dato y no tiene lifetime. Es un puntero de C.

### 4. `unsafe fn` y abstracciones seguras

```rust
/// # Safety
/// Todos los índices tienen que ser `< v.len()`.
pub unsafe fn sum_unchecked(v: &[i32], indices: &[usize]) -> i32 { … }
```

Marcar una función `unsafe` traslada la responsabilidad a quien la llama: debe cumplir el contrato escrito en `# Safety`. El patrón correcto es **encapsular** lo inseguro detrás de una API segura que verifique las precondiciones:

```rust
pub fn split_at_mut(v: &mut [i32], mid: usize) -> (&mut [i32], &mut [i32]) {
    assert!(mid <= v.len());
    let ptr = v.as_mut_ptr();
    unsafe { (from_raw_parts_mut(ptr, mid), from_raw_parts_mut(ptr.add(mid), v.len() - mid)) }
}
```

El borrow checker no sabe que `[0, mid)` y `[mid, len)` son disjuntos y rechaza los dos `&mut v[..]` (E0499). Nosotros sí lo sabemos, lo verificamos con el `assert!` y quien usa la función no escribe `unsafe`. Así está implementada buena parte de la biblioteca estándar (`Vec`, `String`, `HashMap`).

### 5. FFI

```rust
extern "C" { fn abs(input: i32) -> i32; }
fn main() { println!("{}", unsafe { abs(-3) }); }
```

El compilador no puede ver qué hace el código C. Los strings de C terminan en `\0`: para pasarlos se usa `CString` (Rust → C) y `CStr` (C → Rust). Con `#[no_mangle] pub extern "C" fn` se exporta una función de Rust para llamarla desde C.

### 6. `static mut`

```rust
static mut COUNTER: u32 = 0;
unsafe { COUNTER += 1; }
```

Es `unsafe` porque dos hilos podrían modificarlo a la vez (*data race*). La alternativa segura son los atómicos (`AtomicU32`) o un `Mutex`.

### 7. Traits `unsafe`

Un trait se declara `unsafe` cuando implementarlo implica una **promesa** que el compilador no puede verificar. Los ejemplos de la biblioteca estándar son `Send` (es seguro mover el valor a otro hilo) y `Sync` (es seguro compartir `&T` entre hilos).

### 8. `std::mem`

- `mem::transmute::<A, B>(x)` reinterpreta los bits de `x` como un `B`. Es `unsafe` y muy peligroso: `transmute::<u32, char>(65)` da `'A'`, pero con `0xD800` crea un `char` inválido (UB).
- Funciones **seguras** que adentro usan `unsafe`:
  - `mem::replace(&mut dest, nuevo)` pone `nuevo` y devuelve el valor anterior.
  - `mem::take(&mut dest)` hace lo mismo, dejando `Default::default()` en su lugar.
  - `mem::swap(&mut a, &mut b)` intercambia dos valores.

  Resuelven el problema de la clase: `let old = v[1];` no compila (E0507) porque mover un `String` fuera de un `Vec` dejaría un hueco. `mem::replace(&mut v[1], String::from("kiwi"))` saca el valor viejo y deja uno nuevo en el mismo paso.

### 9. *Undefined behavior*

Si un bloque `unsafe` rompe una regla (desreferenciar un puntero nulo, dos `&mut` al mismo dato, leer fuera de un slice, crear un `bool` con el valor 2), el comportamiento del programa **entero** queda indefinido: el compilador optimiza suponiendo que eso nunca pasa. Por eso cada bloque `unsafe` lleva un comentario `// SAFETY:` que justifica por qué es correcto, y por eso conviene que los bloques sean chicos.

### 10. Comparación con Haskell

Haskell tiene su equivalente: `unsafePerformIO`, `unsafeCoerce` y la FFI (`foreign import ccall`). La filosofía es la misma: una vía de escape explícita y fácil de buscar en el código (`grep unsafe`), encapsulada detrás de una interfaz pura o segura.

## Preguntas de teoría

**1.** ¿`unsafe` desactiva el borrow checker?

<details><summary>Respuesta</summary>

No. Sólo habilita los cinco superpoderes. Las referencias `&` y `&mut` siguen verificándose igual. Lo que se "salta" el borrow checker es el uso de **punteros crudos**, que no tienen lifetime.
</details>

**2.** ¿Por qué crear un puntero crudo es seguro y desreferenciarlo no?

<details><summary>Respuesta</summary>

Crear un puntero es tener una dirección, sin acceder a la memoria. El peligro aparece al leer o escribir en esa dirección: podría ser nula, estar liberada o no estar alineada.
</details>

**3.** ¿Por qué el borrow checker rechaza esta versión de `split_at_mut` y cómo se resuelve?

```rust
fn split_at_mut(v: &mut [i32], mid: usize) -> (&mut [i32], &mut [i32]) {
    (&mut v[..mid], &mut v[mid..])
}
```

<details><summary>Respuesta</summary>

Ve dos préstamos mutables de `v` a la vez (E0499). No sabe que los rangos son disjuntos. Se resuelve con punteros crudos y `slice::from_raw_parts_mut`, verificando `mid <= len` antes. La firma pública sigue siendo segura.
</details>

**4.** ¿Qué diferencia hay entre una `unsafe fn` y una función segura que adentro tiene un bloque `unsafe`?

<details><summary>Respuesta</summary>

La `unsafe fn` tiene precondiciones que **quien llama** debe garantizar, documentadas en `# Safety`, y sólo se puede llamar desde `unsafe`. La función segura con un bloque `unsafe` adentro garantiza **ella misma** que el uso es correcto para cualquier entrada. Ante una entrada inválida devuelve un error o hace *panic*, pero nunca causa UB.
</details>

**5.** ¿Por qué `static mut` requiere `unsafe` y un `static` común no?

<details><summary>Respuesta</summary>

Un `static` inmutable sólo se lee, así que compartirlo entre hilos es seguro. Un `static mut` puede modificarse desde varios hilos a la vez sin sincronización (*data race*, que es UB). La alternativa segura es `AtomicU32` o `Mutex`.
</details>

**6.** ¿Qué es un `unsafe trait`? Dá un ejemplo de la biblioteca estándar.

<details><summary>Respuesta</summary>

Es un trait cuya implementación es una promesa que el compilador no puede verificar. Por ejemplo, `unsafe impl Send for MyType {}` afirma que es seguro mover el valor entre hilos. Si es falso, puede haber *data races*. El compilador implementa `Send` y `Sync` automáticamente cuando todos los campos los cumplen. Hacerlo a mano es `unsafe`.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `read_through_raw`, `write_through_raw` | `*const`, `*mut` |
| 2 | ★ | `swap_raw` | Leer y escribir por punteros |
| 3 | ★★ | `sum_unchecked`, `checked_sum` | `unsafe fn`, `# Safety`, abstracción segura |
| 4 | ★★ | `my_split_at_mut` | El ejemplo clásico: `from_raw_parts_mut` |
| 5 | ★★ | `c_abs`, `c_strlen` | FFI y `CString` |
| 6 | ★★ | `next_ticket`, `next_ticket_atomic` | `static mut` contra atómicos |
| 7 | ★★★ | `Zeroable`, `zeroed` | Traits `unsafe` |
| 8 | ★★★ | `reverse_raw` | Aritmética de punteros |
| 9 | ★★ | `char_unchecked`, `char_checked` | `mem::transmute` (clase Rust-08) |
| 10 | ★★ | `replace_at`, `drain_buffer` | `mem::replace` y `mem::take`: funciones seguras de `std::mem` |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p unsafe-code
cargo test -p unsafe-code --features solutions
```

## Para defender en un examen

- `unsafe` no significa "inseguro": significa **"verificado por el programador en lugar del compilador"**.
- Bloques chicos, comentario `// SAFETY:` y una API segura por fuera.
- Rust seguro garantiza la ausencia de UB. Si aparece UB, el error está en algún bloque `unsafe`, y por eso son fáciles de auditar.

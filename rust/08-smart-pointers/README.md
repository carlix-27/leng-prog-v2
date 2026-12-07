# 08 · Smart pointers

> Clase [Rust-05](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-05-smart-pointers.md) · [Guía 6](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-6.md) (ejercicios 12 y 13) · [Guía 5](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-5.md) (programa 10)

## Qué tenés que dominar

- Para qué sirve `Box<T>` y por qué un tipo recursivo lo necesita.
- `Rc<T>`: varios dueños, conteo de referencias y por qué sólo da acceso de lectura.
- `RefCell<T>`: mutabilidad interior, con las reglas de préstamo verificadas en ejecución.
- El patrón `Rc<RefCell<T>>` y los traits `Deref` y `Drop` (RAII).

## Teoría

### 1. Qué es un smart pointer

> Un smart pointer es una estructura que actúa como puntero pero tiene capacidades adicionales.

Implementa `Deref` (se usa como referencia: `*b`, `b.metodo()`) y `Drop` (libera solo al salir de scope). `String` y `Vec<T>` también son smart pointers: son dueños de un buffer en el heap.

### 2. `Box<T>`: un dueño, en el heap

```rust
let b = Box::new(5);    // el 5 vive en el heap; b (un puntero) en el stack
println!("{}", *b);
}                        // al salir de scope, Box libera el heap
```

Casos de uso:

1. **Tipos recursivos.** `enum List { Cons(i32, List), Nil }` no compila (E0072, *recursive type has infinite size*). Para calcular el tamaño de `List`, el compilador necesita el tamaño de `List`. Un `Box<List>` tiene tamaño fijo (un puntero), así que `Cons(i32, Box<List>)` tiene tamaño conocido.
2. **Trait objects**: `Box<dyn Shape>` (tema 10).
3. Datos grandes que se quieren mover sin copiarlos (se mueve el puntero).

### 3. `Rc<T>`: varios dueños

```rust
use std::rc::Rc;
let p = Rc::new(Person { name: "John".into() });
let ac1 = Account { number: 1, owner: Rc::clone(&p) };   // contador = 2
let ac2 = Account { number: 2, owner: Rc::clone(&p) };   // contador = 3
Rc::strong_count(&p);   // 3
```

- `Rc::clone` **no copia** la `Person`: incrementa un contador. Cuando el contador llega a 0, se libera.
- Sólo da `&T`, nunca `&mut T`: si varios dueños pudieran mutar, se violaría "muchas `&` o una `&mut`".
- No es seguro entre hilos. Para eso existe `Arc<T>` (*atomic reference counted*), que actualiza el contador con operaciones atómicas y por eso es un poco más caro.
- **Ciclos**: si `a` apunta a `b` y `b` apunta a `a`, los contadores nunca llegan a 0 y hay una fuga de memoria. Para romper ciclos se usa `Weak<T>`, una referencia que no cuenta como dueña.

### 4. `RefCell<T>`: mutabilidad interior

```rust
use std::cell::RefCell;
let value = RefCell::new(5);
*value.borrow_mut() += 1;      // préstamo mutable
println!("{}", value.borrow()); // préstamo compartido
```

- Permite mutar a través de una referencia `&` (de ahí *interior*).
- Las reglas de préstamo **siguen valiendo**, pero se verifican **en ejecución**: un `borrow_mut()` mientras hay otro préstamo vivo hace *panic* (`BorrowMutError`). `try_borrow_mut()` devuelve un `Result` en lugar de hacer *panic*.
- `Cell<T>` es la versión para tipos `Copy`: `get` y `set`, sin préstamos.

### 5. El patrón `Rc<RefCell<T>>`

`Rc` da varios dueños y `RefCell` da mutabilidad. Juntos permiten que varias partes del programa compartan y modifiquen el mismo dato:

```rust
let person = Rc::new(RefCell::new(Person { name: "John".into() }));
let alias = Rc::clone(&person);
person.borrow_mut().name = "Sean".into();
println!("{}", alias.borrow().name);   // Sean
```

### 6. ¿Cuál uso?

| Necesito… | Uso |
|---|---|
| Un dueño, heap, tipo recursivo o `dyn` | `Box<T>` |
| Varios dueños, sólo lectura, un hilo | `Rc<T>` |
| Varios dueños entre hilos | `Arc<T>` |
| Mutar a través de `&` (un hilo) | `RefCell<T>` (o `Cell<T>` si es `Copy`) |
| Varios dueños que mutan (un hilo) | `Rc<RefCell<T>>` |
| Varios dueños que mutan entre hilos | `Arc<Mutex<T>>` |

### 7. `Drop` y RAII

```rust
impl Drop for Noisy { fn drop(&mut self) { println!("drop {}", self.name); } }
```

*Resource Acquisition Is Initialization*: el recurso (memoria, archivo, lock) se libera cuando el dueño sale de scope. Las variables locales se liberan en **orden inverso** al de su declaración. No se puede llamar a `x.drop()` directamente: se usa `drop(x)`, que mueve el valor y lo libera.

### 8. Comparación con Haskell

En Haskell todo es inmutable y lo maneja un *garbage collector*, así que compartir estructura es gratis y automático. `let b = 3 : a; c = 4 : a` comparte `a` sin `Rc`. Lo que en Rust pide `Rc` explícito, en Haskell lo hace el runtime. A cambio, Rust no tiene pausas de GC y el costo de cada decisión es visible en el código.

## Preguntas de teoría

**1.** (Guía 6, ejercicio 12) `enum List { Cons(i32, List), Nil }` no compila. Explicá el problema, una solución y por qué funciona.

<details><summary>Respuesta</summary>

El tamaño de un enum es el de su variante más grande. `Cons` contiene un `List`, que contiene un `List`… y el tamaño sería infinito (E0072). Solución: `Cons(i32, Box<List>)`. Un `Box` es un puntero de tamaño fijo, así que `List` ocupa lo que ocupa un `i32` más un puntero (más el discriminante), y la lista continúa en el heap.
</details>

**2.** (Guía 6, ejercicio 13) Con `Box`, `let b = Cons(3, Box::new(a)); let c = Cons(4, Box::new(a));` no compila. ¿Por qué? ¿Cómo se resuelve?

<details><summary>Respuesta</summary>

`Box::new(a)` **mueve** `a` dentro de `b`, así que el segundo uso es un *use after move* (E0382). `Box` tiene un único dueño, y `b` y `c` quieren compartir la cola. Solución: `Rc<List>`. `Cons(3, Rc::clone(&a))` y `Cons(4, Rc::clone(&a))` incrementan el contador y ambas listas apuntan al mismo nodo. El nodo se libera cuando se liberan las tres referencias.
</details>

**3.** ¿`Rc::clone(&a)` hace una copia profunda?

<details><summary>Respuesta</summary>

No. Copia el puntero e incrementa el contador de referencias (O(1)). Por convención se escribe `Rc::clone(&a)` en lugar de `a.clone()`, para que se vea que no es una copia cara.
</details>

**4.** ¿Por qué `Rc<T>` no permite `&mut T`? ¿Cómo se modifica un dato compartido?

<details><summary>Respuesta</summary>

Con varios dueños podrían existir a la vez dos `&mut` al mismo dato, o un `&mut` y un `&`, violando la regla de préstamos. Para modificar, se envuelve el dato en `RefCell`: `Rc<RefCell<T>>`. La exclusividad se verifica en ejecución en cada `borrow_mut()`.
</details>

**5.** ¿Qué pasa al ejecutar esto?

```rust
let cell = RefCell::new(vec![1]);
let r = cell.borrow();
cell.borrow_mut().push(2);
println!("{:?}", r);
```

<details><summary>Respuesta</summary>

Compila, pero hace **panic** en ejecución (`already borrowed: BorrowMutError`): `r` es un préstamo compartido vivo cuando se pide uno mutable. Es el mismo error que el compilador detectaría con referencias comunes, pero `RefCell` lo detecta en ejecución.
</details>

**6.** (Guía 5, programa 10) ¿Por qué `let mut y = Box::new(*x);` hace que `*y = 4` no cambie `*x`?

<details><summary>Respuesta</summary>

`*x` copia el `i32` (es `Copy`) y `Box::new` reserva **otro** bloque en el heap. `x` e `y` son dos dueños de dos bloques distintos. Con `let y = x;` el `Box` se habría movido y `x` quedaría inutilizable.
</details>

**7.** ¿Rust garantiza que no haya fugas de memoria?

<details><summary>Respuesta</summary>

No. Garantiza que no haya *use after free* ni *double free*, pero las fugas son posibles y "seguras": un ciclo de `Rc` nunca se libera, y `std::mem::forget` o `Box::leak` lo hacen a propósito. Para evitar ciclos se usa `Weak`.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `List` con `Box`: `cons`, `sum`, `len` | Tipo recursivo (Guía 6, ej. 12) |
| 2 | ★ | `to_vec`, `from_slice` | Recorrer con `while let` y construir al revés |
| 3 | ★★ | `Tree` (BST) | `&mut Box<Tree>`, reemplazar `*self` |
| 4 | ★★ | `RcList`, `shared_lists` | Compartir la cola con `Rc` (Guía 6, ej. 13) |
| 5 | ★★ | `open_accounts` | `Rc::clone`, `strong_count`, `ptr_eq` |
| 6 | ★★ | `HitCounter`, `mut_borrow_fails_while_reading` | `RefCell`, préstamos en ejecución |
| 7 | ★★★ | `Logger` con `SharedLog` | `Rc<RefCell<Vec<_>>>` |
| 8 | ★★★ | `Customer` con cuenta conjunta | Modelar co-titularidad |
| 9 | ★★★ | `LinkedStack<T>` | `Option<Box<Node<T>>>`, `take()` |
| 10 | ★★ | `Drop for Noisy` | RAII y orden de liberación |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p smart-pointers
cargo test -p smart-pointers --features solutions
```

## Para defender en un examen

- `Box` resuelve **tamaño** (recursión) y **dyn**. `Rc` resuelve **varios dueños**. `RefCell` resuelve **mutar a través de `&`**.
- `Rc` cambia una verificación de compilación (un único dueño) por un contador en ejecución. `RefCell` hace lo mismo con los préstamos (en compilación → en ejecución, con *panic*). Usalos cuando el diseño lo necesita, no para callar al compilador.

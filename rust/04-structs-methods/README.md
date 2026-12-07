# 04 · Structs y métodos

> Clase [Rust-03](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-03-methods-and-traits.md) (primera mitad) · [Guía 6](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-6.md) (ejercicios 1 a 3 y 6 a 10) · Banco de la [Guía 4](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-4.md)

## Qué tenés que dominar

- Definir structs con campos nombrados, structs tupla y structs unidad.
- Escribir bloques `impl` con funciones asociadas (`new`) y métodos.
- Elegir el receptor correcto: `&self`, `&mut self` o `self`.
- Mantener invariantes con campos privados y constructores que validan.

## Teoría

### 1. Tres formas de struct

```rust
struct Rectangle { width: u32, height: u32 }   // campos nombrados
struct Complex(f64, f64);                       // tupla: campos .0, .1
struct Marker;                                  // unidad: sin datos
```

Azúcares útiles:

```rust
let width = 10;
let r = Rectangle { width, height: 20 };        // field init shorthand
let r2 = Rectangle { height: 5, ..r };          // struct update: el resto se toma de r
```

Ojo: `..r` **mueve** los campos que no son `Copy`, igual que una asignación.

### 2. De función libre a método

```rust
fn area(rectangle: &Rectangle) -> u32 { rectangle.width * rectangle.height }
area(&r);

impl Rectangle {
    fn area(&self) -> u32 { self.width * self.height }   // &self = self: &Rectangle
}
r.area();       // Rust agrega el & automáticamente (auto-referencia)
```

Un método es una función cuyo primer parámetro es `self`, y `r.area()` es azúcar para `Rectangle::area(&r)`. Las ventajas son organizar el código por tipo, la sintaxis de punto y el autocompletado.

### 3. El receptor dice qué hace el método

| Receptor | Equivale a | Úsalo para | Ejemplo |
|---|---|---|---|
| `&self` | `self: &Self` | Consultar | `area`, `find`, `len` |
| `&mut self` | `self: &mut Self` | Modificar en el lugar | `push`, `add_stock`, `apply` |
| `self` | `self: Self` | Consumir o transformar | `into_ids`, `into_bytes` |
| (ninguno) | función asociada | Construir | `Point::new(…)`, `String::from(…)` |

`Self` es un alias del tipo del `impl`. Las reglas de préstamo del tema 03 se aplican igual: no podés llamar a un método `&mut self` mientras haya una referencia de `&self` viva.

### 4. Privacidad e invariantes

Los campos son privados al **módulo** por defecto. Si `Fraction` tiene `num` y `den` privados y la única forma de construirla es `Fraction::new`, que normaliza, entonces **todas** las fracciones están normalizadas y `#[derive(PartialEq)]` compara correctamente. Es el mismo principio que el encapsulamiento en Java, pero a nivel de módulo y no de clase.

### 5. `derive` de uso diario

| Derive | Te da | Requiere |
|---|---|---|
| `Debug` | `{:?}` | Que los campos sean `Debug` |
| `Clone` | `.clone()` | Campos `Clone` |
| `Copy` | Copia implícita en vez de *move* | `Clone` y campos `Copy` (nada de `String` ni `Vec`) |
| `PartialEq` | `==`, `!=`, `assert_eq!` | Campos `PartialEq` |
| `Default` | `T::default()` | Campos `Default` |

## Preguntas de teoría

**1.** ¿Qué diferencia hay entre `fn area(r: &Rectangle)` y `fn area(&self)` dentro de `impl Rectangle`?

<details><summary>Respuesta</summary>

Semánticamente ninguna: el método es una función con el primer parámetro `self: &Rectangle`. Cambia la forma de llamarla (`r.area()` contra `area(&r)`), el espacio de nombres (queda asociada al tipo) y la auto-referencia, que agrega el `&` o `&mut` automáticamente.
</details>

**2.** ¿Por qué `Inventory::into_ids` recibe `self` y no `&self`? ¿Qué pasa con el inventario después?

<details><summary>Respuesta</summary>

Porque quiere **mover** los elementos fuera del vector sin copiarlos (`into_iter`). Con `&self` sólo podría prestar o clonar. Después de la llamada, el inventario se movió dentro del método y ya no existe para quien llamó, así que usarlo da E0382.
</details>

**3.** ¿Por qué `IntStack::peek` devuelve `Option<&i32>` y `pop` devuelve `Option<i32>`?

<details><summary>Respuesta</summary>

`peek` no saca el elemento: sólo puede **prestarlo** y la pila sigue siendo su dueña. `pop` lo saca, así que entrega el ownership. Además, la referencia que devuelve `peek` mantiene un préstamo de la pila: mientras la uses, no podés hacer `push`.
</details>

**4.** Con `#[derive(PartialEq)]`, ¿por qué `Fraction::new(1, 2) == Fraction::new(2, 4)`? ¿Qué pasaría si los campos fueran públicos?

<details><summary>Respuesta</summary>

El derive compara campo a campo, y funciona porque `new` normaliza: 2/4 se guarda como 1/2. Si los campos fueran públicos, alguien podría escribir `Fraction { num: 2, den: 4 }` y romper la invariante, y entonces 1/2 ≠ 2/4. La alternativa sería implementar `PartialEq` a mano comparando `a·d == c·b` (tema 05).
</details>

**5.** En `Account::apply`, ¿por qué conviene calcular el saldo nuevo antes de asignarlo?

<details><summary>Respuesta</summary>

Para que la operación sea **atómica**: o se aplica entera, o no cambia nada. Si primero asignaras y después validaras, un error dejaría la cuenta modificada. La Guía 4 lo pide explícitamente: "si la operación no es posible, no se producirán modificaciones".
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `Point::new`, `distance`, `translate` | Función asociada, `&self` y `&mut self` |
| 2 | ★ | `are_collinear`, `Point::is_on_line` | Función libre y método equivalente, tolerancia en `f64` |
| 3 | ★ | `rectangle_area`, `Rectangle::area` | Campos tupla, delegar |
| 4 | ★★ | `Rectangle::intersection_area` | Razonar con `max` y `min`, casos borde |
| 5 | ★★ | `Item` | Validar antes de modificar |
| 6 | ★★ | `IntStack` | Encapsular un `Vec`, `Option<&T>` contra `Option<T>` |
| 7 | ★★★ | `Account::apply`, `apply_code` | Enum de operaciones, errores y atomicidad |
| 8 | ★★★ | `Inventory` | `find` y `find_mut`, consumir con `self` |
| 9 | ★★★ | `Fraction` | Invariantes con campos privados, normalización |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p structs-methods
cargo test -p structs-methods --features solutions
```

## Para defender en un examen

- El receptor es parte del contrato. `&self` promete no modificar, `&mut self` pide exclusividad y `self` consume.
- Un constructor que valida, junto con campos privados, garantiza invariantes, y eso simplifica todo el resto del código.
- **Relación con Haskell**: un struct con campos es un *record* (`data Book = Book { title :: String, … }`). Los métodos son funciones comunes que reciben el record. En Haskell no existe `&mut`: "modificar" es devolver un record nuevo con la sintaxis `book { title = "…" }`.

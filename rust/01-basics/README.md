# 01 · Fundamentos de Rust

> Clase [Rust-01](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-01.md) · [Guía 4](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-4.md) (primera parte)

## Qué tenés que dominar

- La diferencia entre **expresión** y **sentencia**, y qué le hace un `;` al tipo de un bloque.
- Inmutabilidad por defecto, `mut` y *shadowing*.
- Tipos numéricos, conversión explícita con `as` y overflow.
- `if` como expresión, rangos y los tres bucles (`for`, `while`, `loop`).
- Firmas de funciones con tipos explícitos y tuplas con desestructuración.

## Teoría

### 1. Todo bloque es una expresión

En Rust casi todo devuelve un valor. Un bloque `{ ... }` vale lo que vale su **última expresión sin `;`**. Si termina en `;`, el bloque vale `()` (*unit*, el equivalente a `void`).

```rust
fn sqr(x: f64) -> f64 { x * x }      // devuelve x * x
fn broken(x: f64) -> f64 { x * x; }  // error E0308: el bloque vale (), no f64
```

Por eso `return` casi no se usa: sólo para salir antes de tiempo. Y por eso no existe el operador ternario `?:`. Su lugar lo ocupa `if` como expresión.

```rust
let kind = if n % 2 == 0 { "par" } else { "impar" };  // ambas ramas: &str
```

Las dos ramas deben tener **el mismo tipo**. Un `if` sin `else` vale `()`, así que no puede usarse para producir un valor.

### 2. Variables: inmutables, `mut` y shadowing

| Código | ¿Compila? | Qué pasa |
|---|---|---|
| `let x = 1; x = 2;` | No | `x` es inmutable (E0384). |
| `let mut x = 1; x = 2;` | Sí | Mismo binding, mismo tipo, valor nuevo. |
| `let x = 1; let x = 2;` | Sí | *Shadowing*: un binding **nuevo** que tapa al anterior. Puede cambiar de tipo. |

```rust
let spaces = "   ";        // &str
let spaces = spaces.len(); // usize: shadowing permite cambiar el tipo
```

Con `mut` eso no compila, porque el tipo de una variable no cambia nunca.

### 3. Tipos numéricos y conversiones

- Enteros con signo `i8 … i128`, sin signo `u8 … u128`, y `isize`/`usize` (tamaño de puntero, usado para índices).
- Flotantes `f32` y `f64`. El literal `2.0` es `f64` por defecto, y `2` es `i32`.
- **No hay conversión implícita**: `1 + 2.0` no compila. Se convierte con `as`: `i as f64`.
- División entera trunca hacia cero: `7 / 2 == 3`, `-7 / 2 == -3`, `-7 % 2 == -1`.
- **Overflow**: en modo debug, `255u8 + 1` produce un *panic*. En release da la vuelta (*wrapping*). Si el overflow es posible, usá `checked_add` (devuelve `Option`), `wrapping_add` o `saturating_add` para dejarlo explícito.

### 4. Funciones

Los parámetros y el retorno **siempre** llevan tipo. Dentro del cuerpo la inferencia completa el resto. Una función sin `->` devuelve `()`.

```rust
fn hypotenuse(a: f64, b: f64) -> f64 {
    (a * a + b * b).sqrt()   // sqrt es un método de f64
}
```

### 5. Bucles y rangos

```rust
for i in 0..5 { }        // 0, 1, 2, 3, 4  (excluye el 5)
for i in 0..=5 { }       // 0 … 5          (incluye el 5)
for i in (0..5).rev() { } // 4, 3, 2, 1, 0
while n > 0 { n /= 10; }
let found = loop {        // loop también es una expresión:
    if cond { break 42; } // el valor de `break` es el valor del loop
};
```

### 6. Tuplas y arreglos

```rust
let t: (i32, f64, bool) = (500, 6.4, true);
let first = t.0;              // acceso por posición
let (a, b, c) = t;            // desestructuración
let arr: [i32; 4] = [1, 2, 3, 4];  // tamaño fijo, parte del tipo
let zeros = [0; 10];          // diez ceros
```

Indexar fuera de rango (`arr[20]`) produce un *panic* en tiempo de ejecución, y si el índice es una constante, el compilador lo rechaza antes.

## Errores típicos del compilador

| Error | Mensaje | Causa habitual | Arreglo |
|---|---|---|---|
| E0384 | `cannot assign twice to immutable variable` | Falta `mut` | `let mut x` o shadowing |
| E0308 | `mismatched types … expected f64, found ()` | `;` al final del cuerpo | Sacar el `;` |
| E0277 | `cannot add a float to an integer` | Mezcla de tipos numéricos | Convertir con `as` |
| E0317 | `if may be missing an else clause` | `if` usado como valor sin `else` | Agregar la rama `else` |

## Preguntas de teoría

Respondé por escrito antes de abrir la respuesta.

**1.** (Guía 4) Explicá la diferencia entre los tres programas:

```rust
// Programa 1
let x = 1; println!("{}", x); x = 2; println!("{}", x);
// Programa 2
let mut x = 1; println!("{}", x); x = 2; println!("{}", x);
// Programa 3
let x = 1; println!("{}", x); let x = 2; println!("{}", x);
```

<details><summary>Respuesta</summary>

El 1 no compila (E0384): `x` es inmutable. El 2 compila: `x` es mutable y se le asigna otro valor del mismo tipo. El 3 compila por **shadowing**: el segundo `let` crea una variable nueva que tapa a la primera. La primera no cambió, simplemente dejó de ser accesible por ese nombre. Shadowing permite cambiar el tipo y deja el resultado inmutable, mientras que `mut` permite reasignar sin cambiar el tipo.
</details>

**2.** ¿Qué tipo tiene el bloque `{ let y = 3; y + 1; }`? ¿Y `{ let y = 3; y + 1 }`?

<details><summary>Respuesta</summary>

El primero vale `()` porque su última línea termina en `;` y por lo tanto es una sentencia. El segundo vale `4` de tipo `i32`, porque `y + 1` sin `;` es la expresión final del bloque.
</details>

**3.** `let x: u8 = 255; let y = x + 1;` ¿Qué pasa en debug y en release? ¿Cómo lo escribirías para que el comportamiento sea explícito?

<details><summary>Respuesta</summary>

En debug, *panic* `attempt to add with overflow`. En release, `y == 0` (wrapping). Para dejarlo explícito: `x.checked_add(1)` devuelve `None`, `x.wrapping_add(1)` devuelve 0 y `x.saturating_add(1)` devuelve 255.
</details>

**4.** (Guía 4) Explicá el programa:

```rust
let num = Some(7);
if let Some(x) = num { println!("Match: {:?}", x); }
```

<details><summary>Respuesta</summary>

`num` es un `Option<i32>`. `if let` intenta encajar el patrón `Some(x)`: si `num` es `Some`, liga `x = 7` y ejecuta el bloque; si fuera `None`, no hace nada. Es un `match` con un solo brazo interesante (se ve en el tema 02).
</details>

**5.** (Guía 4) Leer la posición 20 del arreglo `[1, 2, 3]` produce un *panic*, aunque sólo sea una lectura (*overread*). ¿Está justificado?

<details><summary>Respuesta</summary>

Sí. En C esa lectura es comportamiento indefinido: devuelve basura o datos de otra variable, y así ocurrieron fugas reales como Heartbleed. Rust verifica el índice y prefiere cortar el programa antes que devolver un valor inventado. Si el índice puede ser inválido, la alternativa idiomática es `arr.get(20)`, que devuelve `Option<&T>` y obliga a manejar el `None`.
</details>

**6.** ¿Por qué `fn f(x) { x + 1 }` no compila, si Rust tiene inferencia de tipos?

<details><summary>Respuesta</summary>

Por diseño, las firmas de funciones son explícitas. Son el contrato entre quien llama y quien implementa, y permiten verificar cada función por separado. La inferencia trabaja **dentro** de los cuerpos. En Haskell, en cambio, la firma es opcional porque el sistema de tipos Hindley–Milner puede inferirla.
</details>

## Ejercicios

Las consignas completas están en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `is_leap_year` | Expresiones booleanas |
| 2 | ★ | `cube`, `hypotenuse` | Firmas, `f64`, métodos de números |
| 3 | ★ | `factorial`, `factorial_iter` | Recursión, `if` como expresión, rangos `..=` |
| 4 | ★★ | `is_prime`, `count_primes_up_to` | `while`, retorno temprano, reutilización |
| 5 | ★★ | `digit_sum` | Shadowing con `mut`, `%` y `/` |
| 6 | ★★ | `gcd`, `gcd_fast` | Recursión con varias ramas |
| 7 | ★★ | `average`, `std_dev` | Tuplas, desestructuración, `as f64` |
| 8 | ★★ | `fibonacci` | `loop` con `break valor` |
| 9 | ★★★ | `merge_sorted` | Arreglos de tamaño fijo, dos índices |
| 10 | ★★★ | `collatz_steps`, `longest_collatz_below` | Combinación de bucles y tuplas de resultado |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p basics                       # todas tus soluciones
cargo test -p basics ej4                   # sólo el ejercicio 4
cargo test -p basics --features solutions  # la solución de referencia
```

La referencia está en [`src/solutions.rs`](src/solutions.rs). Abrila después de tu intento.

## Para defender en un examen

- *"¿Por qué no hay operador ternario?"* Porque `if` ya es una expresión.
- *"¿Shadowing o `mut`?"* Shadowing para transformar un valor en otro, incluso de otro tipo, y que el resultado quede inmutable. `mut` para acumular sobre la misma variable.
- *"¿Por qué hay que escribir `as f64`?"* Las conversiones numéricas pueden perder información (truncar o redondear), y Rust te obliga a hacerlas visibles.

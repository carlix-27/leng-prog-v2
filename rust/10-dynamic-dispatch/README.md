# 10 · Polimorfismo dinámico (`dyn Trait`)

> Clase [Rust-07](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Rust-07-dyn.md)

## Qué tenés que dominar

- La diferencia entre despacho **estático** (generics) y **dinámico** (`dyn Trait`).
- Las dos condiciones para usar `dyn`: una **referencia** al trait y la palabra **`dyn`**.
- Qué es una vtable y un *fat pointer*.
- Qué traits pueden usarse como `dyn` (*dyn compatibility*, antes *object safety*).
- Closures guardadas como `Box<dyn Fn>`.

## Teoría

### 1. El problema: colecciones heterogéneas

```rust
let shapes = vec![Circle { radius: 1.0 }, Rectangle { width: 2.0, height: 3.0 }];
// error[E0308]: mismatched types: expected `Circle`, found `Rectangle`
```

Un `Vec<T>` tiene **un** `T`. Con generics, `fn total<T: Shape>(v: &[T])` sólo acepta círculos **o** rectángulos. Hace falta un tipo que represente "cualquier cosa que implemente `Shape`".

### 2. `dyn Trait`

```rust
let shapes: Vec<Box<dyn Shape>> = vec![
    Box::new(Circle { radius: 1.0 }),
    Box::new(Rectangle { width: 2.0, height: 3.0 }),
];
let total: f64 = shapes.iter().map(|s| s.area()).sum();
```

Resumen de la clase: para usar polimorfismo dinámico

1. hace falta una **referencia** al trait (`&dyn T`, o un smart pointer como `Box<dyn T>` o `Rc<dyn T>`);
2. hay que marcar el trait como dinámico con **`dyn`**.

¿Por qué una referencia? `dyn Shape` no tiene tamaño conocido en compilación (un `Circle` y un `Rectangle` ocupan distinto): es un tipo *unsized*. Sólo se puede manejar a través de un puntero.

### 3. Cómo funciona: vtable y *fat pointer*

Un `&dyn Shape` (o `Box<dyn Shape>`) es un **fat pointer** de dos palabras:

```
&dyn Shape  =  [ puntero a los datos | puntero a la vtable de Circle para Shape ]
                                              │
                                              ▼
                                vtable: area → Circle::area
                                        name → Circle::name
                                        drop, size, align
```

`s.area()` busca la función en la vtable **en ejecución** y la llama de forma indirecta. Es lo mismo que hacen las funciones virtuales de C++ o los métodos de Java.

### 4. Estático contra dinámico

| | Generics `<T: Shape>` | `dyn Shape` |
|---|---|---|
| Cuándo se elige la función | En compilación | En ejecución (vtable) |
| Código generado | Una copia por tipo (monomorfización) | Una sola versión |
| Costo por llamada | Ninguno; permite *inlining* | Una indirección; sin *inlining* |
| Colecciones | Homogéneas | **Heterogéneas** |
| Tipo decidido en ejecución | No | Sí (por ejemplo, según la entrada del usuario) |
| Tamaño del binario | Mayor | Menor |

```rust
fn make_animal(kind: &str) -> Box<dyn Animal> { … }   // el tipo depende de `kind`
fn make_animal(kind: &str) -> impl Animal { … }       // E0308: impl Trait es UN tipo concreto
```

### 5. *Dyn compatibility*

No todo trait puede usarse como `dyn`. Para armar la vtable, cada método tiene que poder llamarse sin conocer el tipo concreto. Un trait **no** es compatible si tiene métodos que:

- devuelven `Self` (`fn clone(&self) -> Self`: ¿qué tamaño tiene el resultado?);
- son genéricos (`fn f<T>(&self, x: T)`: habría infinitas entradas en la vtable);
- no reciben `self` (funciones asociadas como `fn new() -> Self`), salvo que lleven `where Self: Sized`.

Por eso `Box<dyn Clone>` no existe. El patrón para clonar trait objects es un método propio que devuelve `Box<dyn Trait>` (`clone_box`, ejercicio 9).

### 6. Closures como trait objects

Cada closure tiene un tipo anónimo y único. Para guardar varias en una colección o devolver una de entre varias, se usa `Box<dyn Fn(i64) -> i64>`:

```rust
let ops: Vec<Box<dyn Fn(i64) -> i64>> = vec![Box::new(|x| x + 1), Box::new(move |x| x * factor)];
```

`Box<dyn Fn>` sin lifetime significa `Box<dyn Fn + 'static>`: la closure no puede tener préstamos de vida corta. Por eso `subscribe` pide `F: 'static`, y las closures capturan **por movimiento** (`move`).

### 7. Comparación con Haskell

Haskell resuelve las clases de tipos de forma estática (como los generics). Para una lista heterogénea se usa un tipo suma (`data AnyShape = C Circle | R Rectangle`) o la extensión de tipos existenciales. A cambio, las funciones son valores de primera clase sin ceremonia: `[(+1), (*2)] :: [Int -> Int]` no necesita `Box`.

El **problema de la expresión** se ve claro comparando el ejercicio 8 (`dyn Expr`) con el `enum Expr` del tema 02 o el `data Expr` de Haskell. Con traits, agregar un **tipo nuevo** de nodo es fácil (un `struct` más y su `impl`) y agregar una **operación nueva** obliga a tocar todos los `impl`. Con enums es al revés.

## Preguntas de teoría

**1.** ¿Qué dos cosas hacen falta para usar polimorfismo dinámico? ¿Por qué no alcanza con `Vec<dyn Shape>`?

<details><summary>Respuesta</summary>

Una referencia o smart pointer al trait (`&dyn T`, `Box<dyn T>`) y la palabra `dyn`. `Vec<dyn Shape>` no compila porque `dyn Shape` no tiene tamaño conocido (E0277, `the size for values of type dyn Shape cannot be known`), y un `Vec` necesita elementos de tamaño fijo. `Box<dyn Shape>` sí tiene tamaño fijo: dos punteros.
</details>

**2.** ¿Cuánto ocupa un `&dyn Shape`? ¿Y un `&Circle`?

<details><summary>Respuesta</summary>

`&Circle` es un puntero: una palabra (8 bytes en 64 bits). `&dyn Shape` es un *fat pointer*: dos palabras, el puntero a los datos y el puntero a la vtable. La prueba del ejercicio 3 lo verifica con `size_of`.
</details>

**3.** ¿Por qué `make_animal` no puede devolver `impl Animal`?

<details><summary>Respuesta</summary>

`impl Trait` en el retorno es **un único** tipo concreto, decidido en compilación y oculto para quien llama. `make_animal` devuelve un `Dog`, un `Cat` o un `Cow` según un valor que se conoce en ejecución, y las ramas del `match` tendrían tipos distintos (E0308). Con `Box<dyn Animal>`, las tres ramas tienen el mismo tipo.
</details>

**4.** ¿Por qué no existe `Box<dyn Clone>`? ¿Cómo se clona un `Box<dyn Shape>`?

<details><summary>Respuesta</summary>

`Clone::clone` devuelve `Self`, cuyo tamaño se desconoce detrás de `dyn`, así que el trait no es *dyn compatible*. Se agrega un método `fn clone_box(&self) -> Box<dyn Shape>` que cada tipo implementa con `Box::new(self.clone())`.
</details>

**5.** ¿Cuándo elegirías generics y cuándo `dyn`?

<details><summary>Respuesta</summary>

Generics, cuando el tipo se conoce en compilación y el rendimiento importa (código caliente, sin indirecciones). `dyn`, cuando hay que mezclar tipos en una colección, decidir el tipo en ejecución (plugins, comandos parseados de un texto) o reducir el tamaño del binario y el tiempo de compilación.
</details>

**6.** ¿Por qué `EventBus::subscribe` pide `F: 'static`?

<details><summary>Respuesta</summary>

La closure se guarda en un `Vec<Box<dyn Fn(&str) -> Option<String>>>`, y un `Box<dyn Trait>` sin lifetime explícito es `Box<dyn Trait + 'static>`. Si la closure tuviera préstamos de variables locales, el bus podría sobrevivirlas. Con `move`, la closure se vuelve dueña de lo que captura y cumple `'static`.
</details>

## Ejercicios

Consignas completas en [`src/exercises.rs`](src/exercises.rs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `Shape` para `Circle`, `Rectangle`, `Triangle` | Implementar el trait |
| 2 | ★ | `total_area`, `names` | `&[Box<dyn Shape>]` |
| 3 | ★ | `print_area`, `total_area_static` | `&dyn` contra generics, *fat pointer* |
| 4 | ★★ | `largest` | Devolver `Option<&dyn Shape>` prestado |
| 5 | ★★ | `Animal`, `make_animal`, `chorus` | Fábrica que decide el tipo en ejecución |
| 6 | ★★ | `make_adder`, `compose`, `apply_all` | `Box<dyn Fn>` |
| 7 | ★★★ | `Command`, `parse_command`, `run_program` | Intérprete con trait objects |
| 8 | ★★★ | Árbol `dyn Expr` | El problema de la expresión |
| 9 | ★★★ | `CloneShape::clone_box` | *Dyn compatibility* |
| 10 | ★★★ | `EventBus` | Closures guardadas, `'static` |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p dynamic-dispatch
cargo test -p dynamic-dispatch --features solutions
```

## Para defender en un examen

- `dyn` = vtable = despacho en ejecución. Generics = monomorfización = despacho en compilación.
- Un `Box<dyn T>` es un *fat pointer*: datos más vtable.
- Si un trait tiene métodos que devuelven `Self` o son genéricos, no se puede usar como `dyn` (salvo con `where Self: Sized`).

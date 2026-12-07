# Exámenes integradores · Rust

Tres parciales simulados que **combinan** los temas 01–11. Hacelos con reloj, sin mirar la solución y con el compilador como única ayuda. Recién después corré las pruebas.

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p exams exam1                       # tu código
cargo test -p exams exam1 --features solutions  # la referencia
```

| Examen | Tema | Tiempo | Temas que combina |
|---|---|---|---|
| [1](#examen-1--biblioteca-2-h) | Biblioteca | 2 h | 02, 04, 05, 07 |
| [2](#examen-2--registro-de-sensores-2-h) | Registro de sensores | 2 h | 02, 06, 07, 09 |
| [3](#examen-3--sistema-de-archivos-2-h-30-min) | Sistema de archivos | 2 h 30 min | 04, 07, 08, 10 |

Además de cada ejercicio de código hay **preguntas teóricas**. En el examen real valen tanto como el código.

---

## Examen 1 · Biblioteca (2 h)

Código: [`src/exam1.rs`](src/exam1.rs)

Una biblioteca guarda sus libros en un `HashMap<String, Book>` (clave: ISBN) y sus préstamos en un `Vec<Loan>`. Un socio puede tener a lo sumo `MAX_LOANS = 3` préstamos.

| Ej. | Pts | Consigna |
|---|---|---|
| 1 | 20 | `new`, `add_book` (rechaza ISBN duplicado) y `get`. |
| 2 | 25 | `lend`, verificando **en orden**: existe, quedan copias, el socio no llegó al límite. `give_back` y `loans_of`. |
| 3 | 20 | Consultas con iteradores: `books_by` (por año y título), `available_titles` (orden alfabético) y `count_by_genre`. |
| 4 | 15 | `Display` para `Book` y para `LibraryError` (los formatos exactos están en el código). |
| 5 | 20 | Teoría (abajo). |

**Teoría (20 pts)**

1. `Genre` necesita `#[derive(PartialEq, Eq, Hash)]`. ¿Por qué? ¿Qué error da el compilador si falta `Hash`?
2. En `lend`, ¿por qué conviene contar los préstamos del socio **antes** de llamar a `self.books.get_mut(isbn)`? ¿Qué error aparece si se hace después?
3. `books_by` devuelve `Vec<&Book>`. ¿Qué cambiaría si devolviera `Vec<Book>`? ¿Qué trait haría falta y cuánto costaría?
4. `add_book(&mut self, book: Book)` recibe el libro por valor. ¿Qué pasa con el `Book` de quien llama? ¿Y si la función devuelve `Err`?

<details><summary>Respuestas</summary>

1. `HashMap` necesita calcular el hash de la clave (`Hash`) y compararla por igualdad exacta (`Eq`). Sin `Hash`: E0277 (`the trait bound Genre: Hash is not satisfied`) al usar `entry` o `insert`.
2. `get_mut` devuelve un `&mut Book` que mantiene prestado (mutable) a `self.books`, que es parte de `self`. Mientras ese préstamo vive, se puede usar **otro campo**, como `self.loans`, porque son préstamos disjuntos. Pero si el conteo se hiciera con un método `&self` (por ejemplo, `self.loans_of(member)`), sería E0502, porque toma prestado `self` entero. Contar antes evita el problema y deja el código claro.
3. Habría que clonar (`Book: Clone`), con una copia de cada `String`. Las referencias son gratis y alcanzan para leer.
4. El `Book` se **mueve** al llamar, y quien llama ya no puede usarlo. Si hay error, se pierde, salvo que el `Err` lo devuelva. En la solución se devuelve el ISBN dentro de `DuplicateIsbn`, que se mueve fuera del `book` ya consumido.
</details>

---

## Examen 2 · Registro de sensores (2 h)

Código: [`src/exam2.rs`](src/exam2.rs)

Un log tiene líneas `hora tipo ambiente valor` (ejemplo: `14:00 temp cocina 31.5`). Hay que parsearlo **sin copiar texto**: las lecturas guardan `&str` que apuntan dentro del log.

| Ej. | Pts | Consigna |
|---|---|---|
| 1 | 20 | `parse_reading` con errores detallados (`MissingField`, `UnknownKind`, `BadValue`). |
| 2 | 15 | `parse_log`: separar lecturas válidas de errores con número de línea. |
| 3 | 20 | `summarize<T, F>` genérico: cantidad, mínimo, máximo y promedio. |
| 4 | 15 | `max_by_room<'a>`: un mapa cuyas claves sobreviven al `Vec` de lecturas. |
| 5 | 15 | `top_by<T, K, F>`: **agregá vos** el bound que falta. |
| 6 | 15 | `alerts`: un `String` formateado por cada temperatura sobre el límite. |

**Teoría**

1. ¿Por qué `parse_reading(line: &str) -> Result<Reading<'_>, ParseError>` no necesita escribir `'a`? ¿A qué queda atado el `Reading`?
2. `max_by_room<'a>(readings: &[Reading<'a>], …) -> HashMap<&'a str, f64>`: ¿por qué el mapa puede seguir vivo después de liberar el `Vec<Reading>`? ¿Y después de liberar el `String` del log?
3. ¿Qué bound le agregaste a `K` en `top_by`? ¿Por qué no `Ord`?
4. `ParseError::MissingField(&'static str)`: ¿por qué `'static` y no un lifetime atado a la línea?

<details><summary>Respuestas</summary>

1. Por elisión: hay una sola referencia de entrada, así que `Reading<'_>` queda atado a `line`. El `Reading` no puede vivir más que el texto.
2. Las claves son `&'a str` que apuntan al **texto del log**, no al `Vec`. El `Vec` puede liberarse. Si se liberara el `String` del log, el compilador lo rechazaría (E0505/E0597).
3. `K: PartialOrd`. Con `Ord` no se podría ordenar por `f64`, que no tiene orden total por `NaN`. Se ordena con `partial_cmp`.
4. Los nombres de los campos son literales del programa (`"hora"`, `"valor"`), que viven siempre. Así el error no depende de la línea y puede guardarse o devolverse sin restricciones.
</details>

---

## Examen 3 · Sistema de archivos (2 h 30 min)

Código: [`src/exam3.rs`](src/exam3.rs)

| Ej. | Pts | Consigna |
|---|---|---|
| 1 | 25 | Árbol de archivos: `name`, `total_size`, `count_files`, `find("docs/tp/main.rs")` y `paths`. |
| 2 | 25 | Filtros componibles con `dyn Filter`: `MinSize`, `Extension`, `And`, `Not`, y `search`. |
| 3 | 30 | Cuota compartida con `Rc<RefCell<Quota>>`: `upload`, `available` y `delete`. |
| 4 | 20 | **Arreglá el código** (abajo). |

**Ejercicio 4 · Arreglá el código (20 pts)**

Cada fragmento tiene un error de compilación o un *panic*. Explicá la causa y proponé el arreglo mínimo.

```rust
// (a)
fn largest_name(nodes: &Vec<Node>) -> &String {
    let mut best = String::new();
    for n in nodes { if n.name().len() > best.len() { best = n.name().to_string(); } }
    &best
}

// (b)
let quota = Rc::new(RefCell::new(Quota { used: 0, limit: 10 }));
let q = quota.borrow();
quota.borrow_mut().used += 5;
println!("{}", q.used);

// (c)
let filters: Vec<Box<dyn Filter>> = vec![Box::new(MinSize(1))];
let copy = filters.clone();

// (d)
fn biggest(a: &Node, b: &Node) -> &Node {
    if a.total_size() >= b.total_size() { a } else { b }
}
```

<details><summary>Respuestas</summary>

- **(a)** E0515: devuelve una referencia a `best`, una variable local que se libera al salir. Arreglo: devolver `String` por valor, o devolver `&str` prestado de `nodes` (guardando `best: &str`).
- **(b)** Compila, pero hace **panic** en ejecución (`already borrowed`): `q` es un préstamo compartido vivo cuando se pide `borrow_mut`. Arreglo: soltar `q` antes (`drop(q)`, o limitar su scope) o no guardarlo.
- **(c)** E0599: `Vec<Box<dyn Filter>>` no implementa `Clone` porque `Box<dyn Filter>` no lo implementa. `Clone` no es *dyn compatible*. Arreglo: el patrón `clone_box` (tema 10, ejercicio 9) o compartir con `Rc<dyn Filter>`.
- **(d)** E0106: dos referencias de entrada y la salida no sabe de cuál sale. Arreglo: `fn biggest<'a>(a: &'a Node, b: &'a Node) -> &'a Node`.
</details>

**Teoría**

1. ¿Por qué `enum Node { Dir { children: Vec<Node>, … }, … }` compila sin `Box`, y `enum List { Cons(i32, List), Nil }` no?
2. `search(root: &Node, filter: &dyn Filter)`: ¿qué diferencia hay con `fn search<F: Filter>(root: &Node, filter: &F)`? ¿Cuál permite construir el filtro en ejecución, por ejemplo a partir de lo que escribe el usuario?
3. ¿Por qué la cuota es `Rc<RefCell<Quota>>` y no `Rc<Quota>` ni `&mut Quota` en cada usuario?

<details><summary>Respuestas</summary>

1. `Vec<Node>` guarda los hijos en el heap y en el struct ocupa un tamaño fijo (puntero, longitud y capacidad). Ya cumple el papel del `Box`. En `List`, el `List` interno está **en línea**, así que el tamaño sería infinito.
2. Con `&dyn Filter` hay una sola versión de `search` y las llamadas a `accepts` pasan por la vtable. Permite combinar filtros armados en ejecución (`Vec<Box<dyn Filter>>`, `And(Box<dyn Filter>, …)`). Con genéricos hay una copia por tipo y el despacho es estático, pero el tipo del filtro tiene que conocerse en compilación.
3. Varios usuarios necesitan **compartir** la misma cuota (`Rc`: varios dueños) y **modificarla** (`RefCell`: mutabilidad interior, porque `Rc` sólo da `&`). Con `&mut Quota` no podría haber dos usuarios vivos a la vez (un único `&mut`).
</details>

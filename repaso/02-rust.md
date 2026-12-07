# Rust · ¿Quién conserva el valor?

Completá [repaso.rs](practica/repaso.rs). Desde `practica`, con Rust instalado, usá `rustc --edition=2021 --test repaso.rs -o pruebas-rust.exe` y `.\pruebas-rust.exe`. La prueba de R2 empieza ignorada. Quitale `#[ignore]` cuando implementes la función y agregá tus casos en el mismo módulo.

**Para retomar.** En `fn largo(s: &str) -> usize { s.len() }`, la función toma prestado el texto y cuenta sus bytes. Si hacés `let ciudad = String::from("Salta");` y llamás a `largo(&ciudad)`, obtenés 5 y después podés imprimir `ciudad`. Al resolver R1 fijate si cada operación necesita leer, modificar o adueñarse del valor.

### R1 · Predecir qué acepta el compilador

Clasificá cada bloque independiente. Si es válido, escribí qué imprime. Si falla, señalá la línea y proponé el cambio mínimo que preserve la intención.

```rust
// A. Conservar el original y poder editar la copia.
let a = String::from("sur");
let mut b = a;
b.push('!');
println!("{a} {b}");

// B. Compartir la lectura y después editar.
let mut v = vec![2, 4];
let r = &v[0];
println!("{r}");
v.push(6);
println!("{}", v.len());

// C. Copiar un contador.
let a = 4_i32;
let mut b = a;
b += 1;
println!("{a} {b}");
```

En B, ¿qué cambia si movés la primera impresión para después de `push`? Relacioná cada resultado con move, `Copy`, `Clone` o la duración de un préstamo.

### R2 · Devolver una porción prestada

Implementá `etiqueta`. En una línea con forma `clave=valor`, devolvé la parte anterior al primer `=`, sin reservar un `String`. Una clave vacía o la ausencia de separador dan `None`. Probá `"área=sur"` → `Some("área")`, `"x="` → `Some("x")`, `"=sur"` y `"sur"` → `None`. Escribí la firma con lifetime explícito y explicá de qué entrada puede depender la salida.

### R3 · Procesar una secuencia que puede fallar

Implementá `aplicar(inicial: u32, pasos: &[Paso]) -> Result<u32, usize>`. Procesá `Sumar(n)` o `Restar(n)` en orden. Devolvé el índice, desde cero, del primer desborde o intento de restar más de lo disponible. Usá aritmética comprobada y mantené los pasos disponibles para el llamador. Desde 3, `[Sumar(4), Restar(5)]` da `Ok(2)`, `[Restar(4)]` da `Err(0)`. Probá también la secuencia vacía y sumar 1 a `u32::MAX`. ¿Qué información perderías con `Option<u32>`?

### R4 · Consultar un mapa y poder seguir usándolo

Implementá `por_encima` para un `HashMap<String, i32>`. Devolvé las claves cuyos valores **superan** el umbral, prestadas como `&str` y ordenadas alfabéticamente. Usá iteradores y evitá copiar las cadenas. Para `{"oeste":7,"sur":4,"norte":9}` y umbral 4 se espera `["norte","oeste"]`. Probá igualdad y mapa vacío. ¿Cuál es el costo de ordenar las `k` coincidencias? ¿Qué operación sobre el mapa queda restringida mientras volvés a usar esas referencias?

### R5 · Un trait para dos tipos

Definí el trait `Costo` con `fn costo(&self) -> u32`. Implementalo para `Libro { paginas: u32 }` (una unidad por página) y `Audio { minutos: u32 }` (dos por minuto). Suponé que los resultados caben en `u32`. Escribí `total<T: Costo>(xs: &[T]) -> u32` y una segunda función que sume una lista heterogénea de `&dyn Costo`. Probá dos libros de 5 y 3 páginas → 8, un libro de 5 y un audio de 3 → 11, y una colección vacía → 0. Explicá en qué llamada el tipo concreto se conoce al compilar.

### R6 · Dos ramas de un historial persistente

Representá un historial con `Option<Rc<Nodo<T>>>`. Cada nodo conserva un dato y el historial anterior. Implementá `nuevo`, `anotar(&self, dato: T) -> Historial<T>`, `ultimo(&self) -> Option<&T>` y `anterior(&self) -> Option<Historial<T>>`, sin exigir `T: Clone`. Desde vacío anotá `"inicio"` y creá dos ramas con `"norte"` y `"sur"`. Las tres versiones deben seguir disponibles. Retroceder desde cualquiera de las ramas debe mostrar `"inicio"`. Dibujá qué nodos se liberan si descartás una rama. Compará el papel de `Rc` con el de `Box` en un árbol de dueño único.

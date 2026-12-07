# Rust · Temas, ejercicios y exámenes

Un *workspace* de Cargo con un crate por tema. Cada tema trae:

- `README.md`: la teoría, una tabla de errores típicos y preguntas de examen con respuesta desplegable.
- `src/exercises.rs`: las consignas, con firmas y `todo!()`. **Acá escribís vos.**
- `src/solutions.rs`: una solución de referencia comentada.
- `tests/tests.rs`: las pruebas, agrupadas por ejercicio (`ej1_…`, `ej2_…`).

Los ejercicios van de ★ (aplicar la idea) a ★★★ (combinarla con otras o con casos borde).

## Temas

| # | Tema | Paquete | Clase de la cátedra |
|---|---|---|---|
| 01 | [Fundamentos: tipos, control de flujo, funciones](01-basics/README.md) | `basics` | Rust-01 |
| 02 | [Enums, `Option`, `Result` y `match`](02-enums-option-result/README.md) | `enums-option-result` | Rust-01, Rust-02 |
| 03 | [Ownership y préstamos](03-ownership-borrowing/README.md) | `ownership-borrowing` | Rust-02 |
| 04 | [Structs y métodos](04-structs-methods/README.md) | `structs-methods` | Rust-03 |
| 05 | [Traits](05-traits/README.md) | `traits` | Rust-03, Rust-04 |
| 06 | [Generics y trait bounds](06-generics-trait-bounds/README.md) | `generics-trait-bounds` | Rust-03, Rust-04 |
| 07 | [Colecciones e iteradores](07-collections-iterators/README.md) | `collections-iterators` | Rust-04 |
| 08 | [Smart pointers: `Box`, `Rc`, `RefCell`](08-smart-pointers/README.md) | `smart-pointers` | Rust-05 |
| 09 | [Lifetimes](09-lifetimes/README.md) | `lifetimes` | Rust-05, Rust-06 |
| 10 | [Polimorfismo dinámico (`dyn Trait`)](10-dynamic-dispatch/README.md) | `dynamic-dispatch` | Rust-07 |
| 11 | [Unsafe y `std::mem`](11-unsafe/README.md) | `unsafe-code` | Rust-08 |
| ✎ | [Exámenes integradores](exams/README.md) | `exams` | Todas |

Además:

- [`class-exercises`](class-exercises): tus ejercicios de clase (`cargo run -p class-exercises --bin leap_year`).
- [`../review/tournament`](../review/tournament/README.md): la práctica integradora *Copa del Barrio*, en Rust y Haskell.

## Cómo trabajar

```powershell
cd C:\Projects\leng-prog\rust
cargo test -p traits                        # todas las pruebas del tema
cargo test -p traits ej3                    # sólo el ejercicio 3
cargo test -p traits --features solutions   # la solución de referencia
cargo test -p exams exam2                   # un examen
```

Al principio, todas las pruebas fallan con `not yet implemented`. Resolvé un ejercicio, corré sus pruebas y seguí.

Un orden recomendado para cada tema:

1. Leé la teoría del `README.md` y tapá las respuestas de las preguntas.
2. Resolvé los ejercicios en orden, **leyendo los mensajes del compilador**: en los temas 06 y 09, buena parte del ejercicio es entender qué te pide.
3. Recién después compará con `solutions.rs`. A veces hay más de una solución buena.
4. Respondé las preguntas en voz alta, como en un oral.

## Si Windows bloquea las pruebas

Si `cargo test` termina con `An Application Control policy has blocked this file. (os error 4551)`, el bloqueo viene de **Smart App Control** de Windows. Bloquea los ejecutables nuevos sin firma, y cada binario de pruebas que genera Cargo lo es. No tiene que ver con tu código. Tenés tres opciones:

- Verificar que compila con `cargo test -p <tema> --no-run`, o con `cargo build`.
- Correr las pruebas en Docker, con Docker Desktop abierto:

  ```powershell
  docker run --rm -v "C:/Projects/leng-prog/rust:/work" -v leng-cargo-target:/target -e CARGO_TARGET_DIR=/target -w /work rust:slim cargo test -p traits
  ```

- Desactivar Smart App Control en *Seguridad de Windows → Control de aplicaciones y del navegador*. **Ojo:** después no se puede volver a activar sin reinstalar Windows.

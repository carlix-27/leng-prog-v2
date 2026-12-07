# Lenguajes de Programación · Práctica por temas

Material de estudio basado en el [repositorio de la cátedra](https://github.com/FacultadDeIngenieria/leng-prog): las clases (`Lectures`) y las guías (`Practice`). Cada tema de **Rust** y de **Haskell** tiene su propia carpeta, con teoría, preguntas de examen y ejercicios graduados (★ a ★★★) con pruebas automáticas y solución de referencia. Al final de cada lenguaje hay **exámenes integradores** que combinan todo.

## Estructura

```
leng-prog/
├── rust/                       Workspace de Cargo: un crate por tema
│   ├── 01-basics … 11-unsafe   Teoría (README.md), consignas (src/exercises.rs),
│   │                           solución (src/solutions.rs) y pruebas (tests/tests.rs)
│   ├── exams/                  3 parciales simulados
│   └── class-exercises/        Tus ejercicios de clase
├── haskell/                    Un tema por carpeta
│   ├── 01-basics … 08-io-laziness   README.md, Exercises.hs, solutions/, Tests.hs
│   ├── exams/                  3 parciales simulados
│   ├── class-exercises/        Tu ejercicio de clase
│   └── TestKit.hs              Mini framework de pruebas
├── review/                     Repaso general (C, Rust, Haskell, Prolog), simulacros
│   └── tournament/             Práctica integradora "Copa del Barrio" en Rust y Haskell
└── rust-vs-haskell.md          Tabla comparativa de conceptos
```

## Por dónde empezar

| Si querés… | Abrí |
|---|---|
| Aprender o repasar un tema de Rust | [rust/README.md](rust/README.md) |
| Aprender o repasar un tema de Haskell | [haskell/README.md](haskell/README.md) |
| Practicar como en un parcial | [rust/exams](rust/exams/README.md) y [haskell/exams](haskell/exams/README.md) |
| Ver los conceptos en paralelo | [rust-vs-haskell.md](rust-vs-haskell.md) |
| Repasar los cuatro lenguajes del final | [review/README.md](review/README.md) |

Un orden posible: los temas de Rust 01–05 y Haskell 01–04 en paralelo (son las bases), después Rust 06–11 y Haskell 05–08, y al final los exámenes. Para cada tema, leé primero la teoría, resolvé los ejercicios con las pruebas y recién después mirá la solución.

## Comandos

```powershell
# Rust
cd C:\Projects\leng-prog\rust
cargo test -p traits                        # tus soluciones del tema 05
cargo test -p traits ej3                    # sólo el ejercicio 3
cargo test -p traits --features solutions   # la referencia

# Haskell
cd C:\Projects\leng-prog\haskell\05-algebraic-data-types
stack exec -- runghc -i.. Tests.hs                    # tus soluciones
stack exec -- runghc -i.. Tests.hs ej5                # sólo el ejercicio 5
stack exec -- runghc -i -i.. -isolutions Tests.hs     # la referencia
```

Si en Windows `cargo test` falla con `An Application Control policy has blocked this file`, la causa es Smart App Control. Ver [rust/README.md](rust/README.md#si-windows-bloquea-las-pruebas).

## Erratas detectadas en el material de la cátedra

| Dónde | Qué dice | Qué corresponde |
|---|---|---|
| Guía 8, ej. 5 | `[7, 2, 1]` en octal = 79 | **87** (2·8¹ = 16) |
| Guía 10, ej. 3 | "paz" con desplazamiento 3 = "rcb" | **"sdc"**. "rcb" es con desplazamiento 2 |
| Haskell-04, `Ord Fraction` | `compare (n1*d2) (n2*d1)` | Sólo vale con denominadores positivos: hay que normalizar primero |
| Clases de Rust, tabla de `Option` | `expect_or` | No existe: lo que describe esa fila es `unwrap_or` |

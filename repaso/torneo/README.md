# Copa del Barrio · Simulacro de Rust y Haskell

El domingo a las 18:00, la liga publica la tabla de la fecha. A las 18:10 llega un acta arbitral: el 2–0 cargado para Sur era un 0–2. La radio quiere saber quién quedó primero. La liga necesita reconstruir la tabla corregida y conservar la versión que ya publicó. Vas a implementar ese circuito en dos lenguajes.

**Modalidad de parcial.** Tenés 120 minutos y 100 puntos **por lenguaje**. Cada tema tiene su propia carpeta con el enunciado, una plantilla Rust y otra Haskell. Para simular el examen, resolvé una versión completa, corré sus pruebas y defendé tus decisiones. En la segunda vuelta, implementá el otro lenguaje a partir del enunciado. Para repasar sólo traits y structs podés empezar directamente por Puntaje.

| Orden | Carpeta | Decisión que tenés que tomar | Tiempo | Puntos |
|---|---|---|---:|---:|
| 1 | [Modelo](Modelo/README.md) | ¿Cómo distinguir un partido pendiente de un empate 0–0? | 20 min | 15 |
| 2 | [Puntaje](Puntaje/README.md) | ¿Cómo cambiar de reglamento sin reescribir la tabla? | 20 min | 20 |
| 3 | [Tabla](Tabla/README.md) | ¿Cómo incorporar a quien todavía no jugó y ordenar los empates? | 35 min | 30 |
| 4 | [Revisión de actas](Revision/README.md) | Si falla la segunda corrección, ¿qué versión se puede publicar? | 25 min | 20 |
| 5 | [Prensa](Prensa/README.md) | ¿Cómo consultar la fecha y armar un boletín reutilizando el cálculo? | 20 min | 15 |

### La fecha que usan ambos lenguajes

Los equipos inscriptos son `Norte`, `Sur`, `Rio` y `Faro`. Escribí `Rio` así en el código. Los nombres son identificadores ASCII únicos y sensibles a mayúsculas. Podés asumir IDs positivos, planteles sin duplicados y acumulados representables en los tipos provistos. El fixture es la lista ordenada de partidos.

| ID | Local | Visitante | Acta inicial |
|---:|---|---|---|
| 101 | Sur | Norte | 2–0 |
| 102 | Rio | Sur | 1–1 |
| 103 | Norte | Rio | 3–2 |
| 104 | Faro | Norte | Pendiente |

Antes de programar, calculá en papel los puntos de Sur con ambos reglamentos y la posición de Rio después de la rectificación. Guardá esa predicción para contrastarla con las pruebas.

### Trabajar desde VS Code

En la terminal **PowerShell**, ubicáte en la carpeta del torneo. Si el prompt dice `ghci>`, escribí `:quit` primero.

```powershell
cd C:\Projects\leng-prog\repaso\torneo
cargo test puntaje
stack exec -- runghc Pruebas.hs puntaje
```

En esos dos comandos, reemplazá `puntaje` por `modelo`, `tabla`, `revision` o `prensa` para corregir un tema. Para toda la fecha, usá `cargo test` y `stack exec -- runghc Pruebas.hs`. Las plantillas compilan y las pruebas de las funciones pendientes fallan hasta que las implementes. La prueba de prensa sobre la rectificación integra los temas anteriores.

Si preferís probar una expresión a mano, desde esa carpeta ejecutá `stack exec -- ghci Puntaje/Reglas.hs`. Una vez resuelto el tema Puntaje, evaluá `puntos (ConBonus 2) (Marcador 3 2)` en `ghci>`.

Las estructuras de datos compartidas están en [dominio.rs](dominio.rs) y [Dominio.hs](Dominio.hs). Las dos suites leen la misma [tabla esperada](casos/clasica.tsv). Cuando termines, podés consultar las [dos implementaciones resueltas y la corrección teórica](soluciones/README.md).

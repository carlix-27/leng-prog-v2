# Repaso de Lenguajes de Programación

> Para profundizar tema por tema, con teoría y ejercicios con pruebas, mirá [c/](../c/README.md), [rust/](../rust/README.md) y [haskell/](../haskell/README.md). Este repaso recorre los cuatro lenguajes del final.

**Para empezar hoy**, abrí [C](01-c.md) y resolvé C1 en papel. Antes de usar el compilador, anotá el valor del arreglo y a qué elemento apunta cada puntero. Si podés explicar cada cambio, pasá a C2. Si te trabás, dibujá primero las celdas y las flechas.

| Etapa | Qué vas a practicar | Cuándo avanzar |
|---|---|---|
| [1 · C](01-c.md) | Seguir punteros, recorrer texto y administrar memoria | Podés dibujar quién posee cada bloque y qué pasa si falla una reserva. |
| [2 · Rust](02-rust.md) | Pasar de esa administración manual a ownership, préstamos, tipos y colecciones | Podés elegir la firma de una función y justificar quién conserva los datos. |
| [3 · Haskell](03-haskell.md) | Resolver con patrones, funciones de orden superior, tipos y acciones de IO | Podés explicar un resultado por reducción y separar el cálculo de la entrada/salida. |
| [4 · Prolog](04-prolog.md) | Formular relaciones, pedir más respuestas y razonar sobre terminación | Podés enumerar las soluciones de una consulta y explicar cuándo se descarta una rama. |
| [Simulacros](05-mock-exams.md) | A · C y Rust. B · Haskell. C · Integrador de los cuatro lenguajes. | Resolvé de corrido, anotá los supuestos y corregite al terminar. |

Cada guía contiene seis ejercicios. Podés repartirla en dos tandas de tres. Los archivos de [práctica](practice) traen firmas, tipos y datos para completar. En los ejercicios de teoría alcanza con escribir la respuesta y justificarla. En los de código agregá al menos una prueba propia además de los ejemplos. Para corregirte, abrí la [clave de las guías y los simulacros](06-answer-key.md) después del intento.

### Práctica integradora en dos lenguajes

La [consigna de Copa del Barrio](tournament/copa-del-barrio.pdf) reúne las cinco partes del parcial. Las plantillas, pruebas y soluciones de ambos lenguajes están en [tournament](tournament/README.md).

### De dónde salen las consignas

| Material | Qué retoma este repaso |
|---|---|
| [Clases de la materia](https://github.com/FacultadDeIngenieria/leng-prog/tree/main/Lectures) y [guías oficiales](https://github.com/FacultadDeIngenieria/leng-prog/tree/main/Practice) | Modelo de memoria, tipos, traits, funciones de orden superior, módulos, IO y programación lógica. Para memoria en C, la guía 3 pide diagnosticar y reparar. |
| [Tus ejercicios de C](https://github.com/carlix-27/lengprog-exercises) | Arreglos dinámicos, cadenas, colas y diagnóstico. Acá se agregan fallas de reserva y datos que también podrían confundirse con un centinela. |
| [Tus ejercicios de Rust](https://github.com/carlix-27/rust-exercises) | En `src/bin/exam-exercises`, mapas por umbral, torneos y versiones de una pila. Se retoma la posibilidad de seguir usando el original. |
| [Tus modelos de Haskell](https://github.com/carlix-27/haskell-exercises) | En `exercises/exams`, rachas, promedios por estudiante, filtrado con `Maybe`, árboles y explicación de errores. El simulacro B combina estas habilidades con un registro de sensores. |
| [Guía 7 de Prolog](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/Guia7.md) y tus adjuntos | El PDF introductorio y la guía resuelta orientan parentescos, listas, grafos y árboles. Las dos hojas de fórmulas orientan las trazas de punteros, préstamos, folds, IO y resolución. |

Los tiempos y puntajes de los tres simulacros son propuestas para practicar. El integrador incluye Prolog a partir de la guía y tus apuntes.


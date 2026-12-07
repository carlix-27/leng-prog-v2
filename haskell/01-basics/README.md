# 01 · Fundamentos de Haskell

> Clase [Haskell-Introduction](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-Introduction.md) · [Guía 8](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Practice/guide-8.md) (ejercicio 8)

## Qué tenés que dominar

- Qué significa que Haskell sea **funcional, puro, perezoso y con tipos estáticos inferidos**.
- Definir funciones con firmas de tipo, `if`, guardas, `where` y `let`.
- Pattern matching sobre números y tuplas.
- Leer una evaluación como **reducción** paso a paso.

## Teoría

### 1. Programación funcional

Un programa es una **expresión** que se evalúa, no una secuencia de órdenes. Las funciones son **puras**: el mismo argumento siempre da el mismo resultado y no hay efectos (no se modifican variables ni se imprime). Por eso podés reemplazar `square 3` por `9` en cualquier lugar: es la **transparencia referencial**.

| | Imperativo (C, Rust) | Funcional (Haskell) |
|---|---|---|
| Unidad | Instrucción | Expresión |
| Variables | Celdas que cambian | Nombres para valores (inmutables) |
| Repetición | `for`, `while` | Recursión y funciones de orden superior |
| Efectos | En cualquier lugar | Sólo en `IO` (tema 08) |

### 2. Funciones y tipos

```haskell
square :: Double -> Double      -- firma: recibe Double, devuelve Double
square x = x * x                -- sin paréntesis ni return

average3 :: Double -> Double -> Double -> Double
average3 a b c = (a + b + c) / 3
```

- La aplicación de funciones es por **yuxtaposición** (`square 3`) y tiene la mayor precedencia: `square 3 + 1` es `(square 3) + 1`.
- Un número negativo como argumento va entre paréntesis: `absolute (-7)`. `absolute -7` se lee como `absolute - 7`.
- El compilador **infiere** los tipos, pero escribir la firma documenta la intención y da mejores mensajes de error.
- Operadores como funciones: `(+) 2 3`. Funciones como operadores: `` 10 `mod` 3 ``.
- `Int` está acotado (64 bits) e `Integer` no tiene límite. `/` es para fraccionarios y `div` para enteros. Para convertir: `fromIntegral`.

### 3. Condicionales, guardas, `where` y `let`

```haskell
absolute n = if n < 0 then negate n else n     -- if SIEMPRE lleva else: es una expresión

bmiCategory w h
  | bmi < 18.5 = "bajo peso"                   -- guardas: se prueban en orden
  | bmi < 25   = "normal"
  | otherwise  = "obesidad"                    -- otherwise = True
  where bmi = w / h ^ 2                        -- visible en todas las guardas

cylinder r h = let side = 2 * pi * r * h       -- let ... in: es una expresión
                   top  = pi * r ^ 2
               in side + 2 * top
```

### 4. Pattern matching

```haskell
factorial :: Integer -> Integer
factorial 0 = 1                          -- los casos se prueban de arriba hacia abajo
factorial n = n * factorial (n - 1)

first3 (x, _, _) = x                     -- desarmar una tupla; _ ignora
```

Si ningún patrón coincide, hay un error en ejecución (*non-exhaustive patterns*). Con `-Wall`, GHC avisa en compilación.

### 5. Evaluación por reducción

```
factorial 3
= 3 * factorial 2
= 3 * (2 * factorial 1)
= 3 * (2 * (1 * factorial 0))
= 3 * (2 * (1 * 1))
= 6
```

Razonar así (reemplazar iguales por iguales) es la herramienta principal para predecir resultados en un examen.

### 6. GHCi

```powershell
cd C:\Projects\leng-prog\haskell\01-basics
stack exec -- ghci Exercises.hs
```

`:type expr` (o `:t`) muestra el tipo, `:info Num` muestra una clase, `:reload` (`:r`) recarga el archivo y `:quit` sale.

## Preguntas de teoría

**1.** ¿Qué es la transparencia referencial y qué permite?

<details><summary>Respuesta</summary>

Que una expresión siempre se pueda reemplazar por su valor sin cambiar el significado del programa. Permite razonar por sustitución, cachear resultados, reordenar o paralelizar evaluaciones y probar funciones de forma aislada. Es posible porque las funciones no tienen efectos.
</details>

**2.** ¿Por qué `if` en Haskell siempre necesita `else`?

<details><summary>Respuesta</summary>

Porque es una **expresión** y siempre tiene que producir un valor del mismo tipo en ambas ramas. En C, `if` es una instrucción y puede no hacer nada.
</details>

**3.** ¿Qué diferencia hay entre `where` y `let … in`?

<details><summary>Respuesta</summary>

`where` va al final de una definición y es visible en **todas** sus guardas. `let … in` es una expresión y puede aparecer en cualquier lugar, pero sus nombres sólo son visibles dentro del `in`.
</details>

**4.** ¿Qué tipo infiere GHC para `average3 a b c = (a + b + c) / 3` sin firma?

<details><summary>Respuesta</summary>

`Fractional a => a -> a -> a -> a`. `+` pide `Num` y `/` pide `Fractional`, que incluye a `Num`. Es el tipo **más general**: sirve para `Double`, `Float` o `Rational`.
</details>

**5.** En `power`, ¿por qué calcular `half` una vez en un `where` cambia la complejidad?

<details><summary>Respuesta</summary>

`half * half` hace una sola llamada recursiva por nivel, así que son O(log n) llamadas. Escribir `power x (n/2) * power x (n/2)` hace dos llamadas por nivel, y el total vuelve a ser O(n). GHC no hace esta optimización automáticamente en general.
</details>

**6.** ¿Qué pasa con `factorial (-1)`?

<details><summary>Respuesta</summary>

No termina: `-1` nunca coincide con el patrón `0`, así que la recursión baja para siempre, hasta agotar la memoria (*stack overflow*). Se arregla con una guarda (`| n < 0 = error "negativo"`) o con un tipo que no admita negativos.
</details>

## Ejercicios

Consignas completas en [`Exercises.hs`](Exercises.hs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `square`, `average3` | Funciones y firmas |
| 2 | ★ | `absolute`, `sign` | `if` contra guardas |
| 3 | ★ | `isLeapYear` | Expresiones booleanas |
| 4 | ★ | `factorial`, `fib` | Pattern matching y recursión |
| 5 | ★★ | `roots` | La cuadrática de la clase, `where` y `Maybe` |
| 6 | ★★ | `bmiCategory` | Guardas con `where` |
| 7 | ★★ | `swapPair`, `addVectors`, `first3` | Tuplas |
| 8 | ★★ | `euclid` | Euclides (Guía 8, ej. 8) |
| 9 | ★★★ | `power`, `collatzSteps` | Recursión eficiente |
| 10 | ★★★ | `classifyTriangle` | Guardas con casos borde |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\haskell\01-basics
stack exec -- runghc -i.. Tests.hs                    # tus soluciones
stack exec -- runghc -i.. Tests.hs ej5                # sólo el ejercicio 5
stack exec -- runghc -i -i.. -isolutions Tests.hs     # la referencia
```

# HINT: Ejercicio 8 (inferir el tipo más general en Haskell)

> Esto es una pista, no la resolución. Los ejemplos usan **otras funciones** (`doble`, `distintos`,
> `componer`, `menoresQue`) a propósito, para que vos derives los tipos de las cuatro del ejercicio.

---

## 0. La consigna, desarmada

> *"Indicá el tipo más general de cada función Haskell, incluyendo las restricciones de typeclass que
> correspondan. Explicá cómo llegaste al tipo de aplicarDos."*

```haskell
sumar x y = x + y
iguales x y = x == y
aplicarDos f x = f (f x)
positivos xs = filter (> 0) xs
```

| Frase de la consigna | Qué significa |
|---|---|
| tipo **más general** | el más polimórfico posible: con variables de tipo (`a`, `b`), no con `Int` |
| restricciones de typeclass | lo que va antes del `=>`: `Num a =>`, `Eq a =>`, etc. |
| explicá cómo llegaste | escribir la **derivación** paso a paso, no solo el resultado |

Son **4 firmas** y **1 derivación escrita** (la de `aplicarDos`).

---

## 1. ¿Qué significa "más general"?

`doble x = x * 2` admite muchas firmas:

```haskell
doble :: Int -> Int          -- ✅ compila, pero solo sirve para Int
doble :: Double -> Double    -- ✅ compila, pero solo sirve para Double
doble :: a -> a              -- ❌ no compila: ¿y si a es Bool? No se puede multiplicar
doble :: Num a => a -> a     -- ✅ la MÁS GENERAL
```

La más general admite **todos** los tipos con los que la función funciona y **ninguno** con el que no.
Cualquier otra firma válida se obtiene reemplazando `a` por un tipo concreto.

Es la que el compilador **infiere** cuando no escribís firma, y la que muestra `:t` en GHCi.

---

## 2. El método (siempre el mismo)

1. **Una variable de tipo nueva para cada parámetro**, y otra para el resultado.
2. **Mirá cada uso** en el cuerpo. Cada uso te da una ecuación:
   - si algo se **aplica** como función (`g e`), entonces `g :: (tipo de e) -> algo`;
   - si se le pasa a un operador o a una función conocida, tiene que encajar con su tipo.
3. **Igualá** lo que tenga que ser igual (*unificación*).
4. **Juntá las restricciones** de los operadores y literales que aparecen.
5. **Renombrá** las variables a `a`, `b`, `c`… y escribí la firma.

### Lo que tenés que saber de memoria

| Expresión | Tipo | Qué aporta |
|---|---|---|
| `(+)`, `(-)`, `(*)` | `Num a => a -> a -> a` | restricción `Num`. **Los dos operandos y el resultado son del mismo tipo** |
| `(/)` | `Fractional a => a -> a -> a` | restricción `Fractional` |
| `(==)`, `(/=)` | `Eq a => a -> a -> Bool` | restricción `Eq`. El resultado es `Bool`, no `a` |
| `(<)`, `(>)`, `(<=)`, `(>=)` | `Ord a => a -> a -> Bool` | restricción `Ord` |
| un literal entero (`0`, `2`) | `Num a => a` | ¡un literal **también** agrega `Num`! |
| `filter` | `(a -> Bool) -> [a] -> [a]` | sin restricciones |

Teoría: [`haskell/06-type-classes/README.md`](../../haskell/06-type-classes/README.md), secciones
*1* y *2* (qué es una restricción), y [`haskell/04-currying-partial-application/README.md`](../../haskell/04-currying-partial-application/README.md),
secciones *1* (por qué se escribe `a -> a -> a`) y *3. Secciones* (qué es `(> 0)`).

---

## 3. Ejemplos resueltos (parecidos, no iguales)

### 3.1 · `distintos x y = x /= y` → te sirve para `sumar` e `iguales`

1. `x :: t1`, `y :: t2`, resultado `:: t3`.
2. `x /= y` usa `(/=) :: Eq a => a -> a -> Bool`:
   - el primer argumento es `x` → `t1 = a`
   - el segundo es `y` → `t2 = a` (**los dos del mismo tipo**)
   - el resultado es `Bool` → `t3 = Bool`
3. Restricción: `Eq a`.

```haskell
distintos :: Eq a => a -> a -> Bool
```

Preguntas para `sumar` e `iguales`:

- ¿Qué operador usa cada una, y de qué clase viene?
- El resultado de cada una, ¿es `a` o `Bool`?
- ¿Por qué `sumar` **no** puede tener tipo `a -> b -> c`? ¿Se puede hacer `sumar (1 :: Int) (2.5 :: Double)`?

### 3.2 · `componer f g x = f (g x)` → te sirve para `aplicarDos`

Esta función **no usa ningún operador**: su tipo sale solamente de cómo se **aplican** sus parámetros.

1. `f :: tf`, `g :: tg`, `x :: tx`, resultado `:: tr`.
2. De adentro hacia afuera:
   - `g x`: `g` se aplica a `x`, así que `g` recibe un `tx`. Llamemos `b` a lo que devuelve:
     `tg = tx -> b`, y `g x :: b`.
   - `f (g x)`: `f` se aplica a algo de tipo `b`. Llamemos `c` a lo que devuelve:
     `tf = b -> c`, y `f (g x) :: c`.
   - El resultado de la función es `f (g x)`, así que `tr = c`.
3. No hay restricciones: no aparece ningún operador ni literal.
4. Renombrando `tx` como `a`:

```haskell
componer :: (b -> c) -> (a -> b) -> a -> c
```

(Es exactamente el tipo de `(.)`, la composición de funciones.)

```
 x :: a ──▶ [ g :: a -> b ] ──▶ g x :: b ──▶ [ f :: b -> c ] ──▶ f (g x) :: c
```

#### La diferencia clave con `aplicarDos`

En `componer` hay **dos funciones distintas** (`f` y `g`), y cada una tiene su propio tipo.
En `aplicarDos f x = f (f x)` hay **una sola** (`f`), que aparece en **los dos lugares**:

```
 x ──▶ [ f ] ──▶ f x ──▶ [ f ] ──▶ f (f x)
```

Preguntas para armar tu derivación:

1. Por el `f x` de adentro: ¿qué tipo de argumento recibe `f`?
2. Por el `f (...)` de afuera: ¿qué tipo de argumento recibe `f`? (es lo que devolvió la primera aplicación)
3. Dentro de una definición, un parámetro tiene **un único tipo**. Si las respuestas 1 y 2 hablan de
   la misma `f`, ¿qué tienen que cumplir esos dos tipos?
4. ¿Aparece algún operador o literal? Entonces, ¿lleva `=>`?
5. El primer parámetro es una función. ¿Por qué su tipo tiene que ir **entre paréntesis** en la firma?
   (Pista: `->` asocia a la derecha. ¿Qué significaría la firma sin paréntesis?)
6. `componer length words "hola che"` funciona y da `2`. ¿Por qué `aplicarDos length [1,2,3]` **no** compila?

### 3.3 · `menoresQue n xs = filter (< n) xs` → te sirve para `positivos`

1. `(< n)` es una **sección**: equivale a `\y -> y < n`. Usa `(<) :: Ord a => a -> a -> Bool`,
   así que `y` y `n` son del mismo tipo `a`, y `(< n) :: a -> Bool`.
2. `filter :: (a -> Bool) -> [a] -> [a]` recibe ese predicado, así que `xs :: [a]` y el resultado es `[a]`.
3. Restricción: solo `Ord a`.

```haskell
menoresQue :: Ord a => a -> [a] -> [a]
```

Preguntas para `positivos`:

- En `menoresQue`, el valor contra el que se compara viene de un **parámetro** (`n`). En `positivos`, ¿de dónde viene?
- Mirá la tabla de la sección 2: ¿qué restricción aporta un literal numérico?
- ¿Alcanza con una sola restricción? ¿`Num` implica `Ord`? (Pensá: ¿se pueden ordenar los números
  complejos? `Data.Complex` es instancia de `Num` pero no de `Ord`.)
- Cuando hay más de una restricción, se escriben juntas entre paréntesis: `(C1 a, C2 a) => ...`

---

## 4. Cómo escribir la explicación de `aplicarDos` en el examen

Seguí el formato del ejemplo 3.2, en este orden:

1. Variables de tipo para `f`, `x` y el resultado.
2. Qué te dice `f x` (la aplicación de adentro).
3. Qué te dice `f (f x)` (la aplicación de afuera).
4. Por qué eso obliga a que ciertos tipos sean iguales (es la misma `f`).
5. Por qué no hay restricciones de typeclass.
6. La firma final, con los paréntesis bien puestos y una frase que diga por qué van.

---

## 5. Cómo comprobarlo

Escribí las cuatro funciones **sin firma** en `Exercise8.hs`, con `module Exercise8 where` en la primera línea,
y pedile a GHCi los tipos inferidos:

```powershell
stack exec -- ghci Exercise8.hs
ghci> :t sumar
ghci> :t aplicarDos
```

Si coincide con lo que derivaste a mano, está bien. Puede cambiar el nombre de las variables:
GHCi a veces escribe `t` en vez de `a`.

Preguntas de control (sin respuesta acá):

1. ¿Por qué `sumar :: Int -> Int -> Int` es un tipo **válido** pero no el **más general**?
2. ¿Por qué `iguales` lleva `Eq` y no `Ord`?
3. ¿Cómo cambiaría el tipo de `sumar` si el cuerpo fuera `(x + y) / 2`?
4. ¿Por qué `aplicarDos not True` funciona y `aplicarDos length [1,2,3]` no?

**Conexión con Rust:** una restricción como `Num a =>` es el equivalente de un *trait bound*
(`fn sumar<T: Add<Output = T>>(x: T, y: T) -> T`). Mirá la sección *9. Comparación con Rust* de
[`haskell/06-type-classes/README.md`](../../haskell/06-type-classes/README.md).

# HINT: Ejercicio 9 (pereza, folds y `Maybe` en Haskell)

> Esto es una pista, no la resolución. Los ejemplos usan **otros valores** (`[3,4]`, `10`, `x * 10`, `even`)
> a propósito, para que vos hagas las cuentas con los del ejercicio.

> ⚠️ La sección *3. Folds* de [`haskell/03-higher-order-functions/README.md`](../../haskell/03-higher-order-functions/README.md)
> tiene **resuelto el punto b** con los mismos números. Hacelo primero con esta pista y usá esa sección
> solo para **verificar** al final.

---

## 0. La consigna, desarmada

> *"a) Sin ejecutar, indicá el resultado de `take 3 [x * 2 | x <- [1..], odd x]` y explicá por qué termina.
> b) Desarrollá por sustitución `foldl (-) 0 [2,5,1]` y `foldr (-) 0 [2,5,1]`.
> c) Escribí una función `cabezaSegura` que devuelva `Nothing` para una lista vacía y `Just` con su primer
> elemento en otro caso. Indicá su tipo."*

| Punto | Qué te piden | Concepto |
|---|---|---|
| a | un resultado **y** el porqué | listas por comprensión + **evaluación perezosa** |
| b | dos desarrollos **paso a paso** hasta llegar a un número | definición de `foldl`/`foldr` + **asociatividad** |
| c | código **y** su tipo | `Maybe` + **pattern matching** sobre listas |

---

## Parte a) `take 3 [x * 2 | x <- [1..], odd x]`

### a.1 · Leer la lista por comprensión

```
[ x * 10  |  x <- [1..]  ,  even x ]
  ───┬──     ─────┬────     ───┬──
  qué se      generador:     guarda (filtro):
  produce     de dónde salen  cuáles se quedan
              los candidatos
```

Se lee como en matemática: { 10x | x ∈ {1, 2, 3, …}, x par }. Es lo mismo que `map (* 10) (filter even [1..])`.

Con una lista **finita** es fácil: `[x * 10 | x <- [1..10], even x]` da `[20,40,60,80,100]`.
La pregunta es qué pasa cuando el generador es **infinito** (`[1..]`).

### a.2 · Por qué no se cuelga: evaluación perezosa

Haskell no calcula nada hasta que **alguien lo pide**. La lista infinita nunca se construye entera:
cada elemento se genera recién cuando alguien lo pide. Y el que pide es `take`:

```haskell
take 0 _        = []                  -- ya tengo todos: NO mira el resto de la lista
take _ []       = []
take n (x : xs) = x : take (n - 1) xs -- pide UN elemento más
```

Traza de `take 2 [x * 10 | x <- [1..], even x]`:

| `take` necesita… | candidato `x` | ¿pasa `even x`? | se produce |
|---|---|---|---|
| el 1.º elemento | 1 | no, se descarta | — |
| | 2 | sí | `20` |
| el 2.º elemento | 3 | no, se descarta | — |
| | 4 | sí | `40` |
| nada más (`take 0`) | — | **no se evalúa ningún candidato más** | `[]` |

Resultado: `[20,40]`. Se revisaron los candidatos del 1 al 4 y nada más.

### a.3 · Las dos condiciones para que termine

1. **El consumidor pide una cantidad finita**: `take n` necesita `n` elementos y no mira el resto.
2. **Cada elemento pedido aparece en una cantidad finita de pasos**: el filtro siempre vuelve a encontrar
   otro candidato que pasa.

Si falla cualquiera de las dos, **no termina**:

```haskell
length [x * 10 | x <- [1..], even x]   -- falla la 1: length necesita TODA la lista
take 3 [x | x <- [1..], x < 3]          -- falla la 2: imprime [1,2 y se queda buscando el 3.º para siempre
```

Preguntas para tu respuesta:

1. ¿Qué candidatos de `[1..]` pasan `odd x`? ¿Qué produce cada uno al aplicarle `x * 2`?
2. ¿Hasta qué candidato `x` llega la evaluación antes de que `take` tenga sus 3 elementos?
3. En tu explicación, nombrá las **dos** condiciones: ¿por qué se cumple cada una en este caso?

Teoría: [`haskell/02-lists-recursion/README.md`](../../haskell/02-lists-recursion/README.md), sección
*4. Listas por comprensión*, y [`haskell/08-io-laziness/README.md`](../../haskell/08-io-laziness/README.md),
sección *5. Evaluación perezosa*.

---

## Parte b) `foldl` y `foldr` por sustitución (el foco)

### b.1 · Las definiciones son las reglas de sustitución

```haskell
foldl f z []       = z                         -- (L1)
foldl f z (x : xs) = foldl f (f z x) xs        -- (L2)

foldr f z []       = z                         -- (R1)
foldr f z (x : xs) = f x (foldr f z xs)        -- (R2)
```

**"Desarrollar por sustitución"** quiere decir: en cada paso, mirá qué ecuación encaja con la expresión
actual, identificá quién es `z`, `x` y `xs`, y reemplazá por el lado derecho. Igual que en álgebra.
En el examen, **anotá qué ecuación usaste en cada línea**.

Dos detalles que deciden todo:

| | en `foldl` | en `foldr` |
|---|---|---|
| cómo se llama a `f` | `f z x`: **acumulador** a la izquierda, elemento a la derecha | `f x (...)`: **elemento** a la izquierda, resto a la derecha |
| tipo de `f` | `b -> a -> b` | `a -> b -> b` |

Y un operador entre paréntesis es una función común: `(-) 5 2` es `5 - 2 = 3`, **no** `2 - 5`.
Así que con `f = (-)`, `f z x` es `z - x`, y `f x r` es `x - r`.

### b.2 · Ejemplo resuelto: `foldl (-) 10 [3,4]`

```
foldl (-) 10 [3,4]
= foldl (-) (10 - 3) [4]            -- (L2) con z = 10,       x = 3, xs = [4]
= foldl (-) ((10 - 3) - 4) []       -- (L2) con z = (10 - 3), x = 4, xs = []
= (10 - 3) - 4                      -- (L1)
= 7 - 4
= 3
```

El acumulador **va creciendo hacia la izquierda**. Por la pereza, Haskell no calcula `10 - 3` en el
momento: guarda la expresión (un *thunk*) y la resuelve al final. En el examen podés ir calculando en
cada paso o dejar la expresión armada hasta el final. Las dos formas sirven si se ve la estructura.

### b.3 · Ejemplo resuelto: `foldr (-) 10 [3,4]`

```
foldr (-) 10 [3,4]
= 3 - (foldr (-) 10 [4])            -- (R2) con x = 3, xs = [4]
= 3 - (4 - (foldr (-) 10 []))       -- (R2) con x = 4, xs = []
= 3 - (4 - 10)                      -- (R1)
= 3 - (-6)
= 9
```

Acá la expresión **va anidándose hacia la derecha**, y las restas recién se pueden hacer cuando se
llega a la lista vacía.

### b.4 · La forma: dos árboles

```
  foldl (-) 10 [3,4]           foldr (-) 10 [3,4]

          (-)                       (-)
         /   \                     /   \
       (-)    4                   3    (-)
      /   \                           /   \
    10     3                         4     10

  (10 - 3) - 4  =  3           3 - (4 - 10)  =  9
```

Fijate:

- El **orden de los elementos es el mismo** en los dos (`3` antes que `4`). Lo que cambia es **cómo se agrupan**
  (los paréntesis) y **dónde queda `z`**.
- En `foldl`, `z` queda en la punta **izquierda** y se combina con el **primer** elemento.
- En `foldr`, `z` queda en la punta **derecha** y se combina con el **último** elemento.

### b.5 · ¿Por qué dan distinto?

Porque `(-)` **no es asociativa**: `(a - b) - c` no es lo mismo que `a - (b - c)`.
Con `(+)`, que sí lo es, los dos dan lo mismo: `foldl (+) 10 [3,4]` y `foldr (+) 10 [3,4]` dan `17`.

### b.6 · Trampas típicas

| ❌ Error | Por qué está mal |
|---|---|
| "`foldr` recorre al revés, así que es `foldl` sobre la lista invertida" | `foldl (-) 10 [4,3]` da `3`, pero `foldr (-) 10 [3,4]` da `9`. En `foldr` el **elemento** va a la izquierda del operador |
| escribir `x - z` en vez de `z - x` en `foldl` | la regla (L2) dice `f z x`: el acumulador va primero |
| perder los paréntesis: `3 - 4 - 10` | `-` asocia a la izquierda, así que eso es `(3 - 4) - 10 = -11`, otro número |
| olvidarse de `z` | siempre aparece exactamente una vez: es lo que devuelve el caso `[]` |
| equivocarse con el signo: `3 - (-6)` | restar un negativo es sumar: `3 + 6` |

### b.7 · Plantilla para tu desarrollo

Una lista de 3 elementos necesita **3 usos de (L2)/(R2) y 1 de (L1)/(R1)**, y después las cuentas.

```
foldl (-) 0 [2,5,1]
= ...                               -- (L2) con z = ?, x = ?, xs = ?
= ...                               -- (L2)
= ...                               -- (L2)
= ...                               -- (L1)
= ...                               -- cuentas
```

```
foldr (-) 0 [2,5,1]
= ...                               -- (R2) con x = ?, xs = ?
= ...                               -- (R2)
= ...                               -- (R2)
= ...                               -- (R1)
= ...                               -- cuentas
```

Para comprobar tu desarrollo, dibujá los dos árboles para `[2,5,1]`. Cada uno tiene que coincidir con la
expresión con paréntesis a la que llegaste.

Teoría: [`haskell/03-higher-order-functions/README.md`](../../haskell/03-higher-order-functions/README.md),
secciones *3* y *4* (recordá: la 3 tiene la respuesta).

---

## Parte c) `cabezaSegura`

### c.1 · Para qué existe `Maybe`

```haskell
data Maybe a = Nothing | Just a
```

`head []` **lanza una excepción** en tiempo de ejecución (`head` es una función *parcial*: no está definida
para todas las entradas). GHC 9.10 incluso avisa con un *warning* cada vez que usás `head`.
`Maybe` hace la función **total**: el "no hay resultado" queda **en el tipo**, y quien la llame
está obligado a manejar los dos casos.

Ejemplo con otra función:

```haskell
divSegura :: Int -> Int -> Maybe Int
divSegura _ 0 = Nothing              -- caso que no tiene resultado
divSegura x y = Just (x `div` y)     -- caso normal: el resultado, envuelto en Just
```

### c.2 · Pattern matching sobre listas

| Patrón | Encaja con | Ejemplo |
|---|---|---|
| `[]` | la lista vacía | `[]` |
| `[x]` | una lista de **exactamente** un elemento | `[7]` |
| `(x : xs)` | cualquier lista **no vacía**: `x` es la cabeza y `xs` la cola | `[7,8,9]` → `x = 7`, `xs = [8,9]` |
| `(x : _)` | ídem, pero **descartando** la cola (no la vas a usar) | |
| `(_ : xs)` | ídem, pero descartando la cabeza | |

```haskell
describir :: [Int] -> String
describir []      = "vacia"
describir [x]     = "un solo elemento: " ++ show x
describir (x : _) = "empieza con " ++ show x
```

⚠️ Los paréntesis en `(x : _)` son **obligatorios**: `primero x : _ = x` da `Parse error in pattern`.

Teoría: [`haskell/02-lists-recursion/README.md`](../../haskell/02-lists-recursion/README.md), sección
*2. Pattern matching sobre listas*, y [`haskell/05-algebraic-data-types/README.md`](../../haskell/05-algebraic-data-types/README.md),
sección *4. `Maybe` y `Either`*.

### c.3 · Preguntas para armarla

1. ¿Cuántos casos tiene la función? ¿Qué patrón usás para cada uno?
2. En el caso no vacío, ¿necesitás la cola? Entonces, ¿le ponés nombre o `_`?
3. **El tipo**: ¿qué recibe (una lista de qué)? ¿Qué devuelve? ¿Usás algún operador que agregue una
   restricción (`Eq`, `Num`, …)?
4. **Trampa:** `cabezaSegura xs = if xs == [] then Nothing else Just (head xs)` funciona, pero su tipo
   inferido es `Eq a => [a] -> Maybe a`. ¿De dónde sale ese `Eq`? ¿Por qué es **menos general** que la
   versión con pattern matching? (Con `null xs` en vez de `xs == []` la restricción desaparece.)
5. ¿Por qué `Just head xs` no compila y `Just (head xs)` sí?

### c.4 · Esqueleto para completar

```haskell
cabezaSegura :: ???
cabezaSegura ???  = ???
cabezaSegura ???  = ???
```

**Conexión con Rust:** `Maybe a` es `Option<T>`. `Nothing` es `None` y `Just x` es `Some(x)`.
De hecho, en Rust `v.first()` hace exactamente esto: devuelve un `Option<&T>`.

---

## Cómo comprobarlo

Escribí la parte c en `Exercise9.hs` (con `module Exercise9 where` arriba) y abrí GHCi:

```powershell
stack exec -- ghci Exercise9.hs
ghci> take 3 [x * 2 | x <- [1..], odd x]
ghci> foldl (-) 0 [2,5,1]
ghci> foldr (-) 0 [2,5,1]
ghci> :t cabezaSegura
ghci> cabezaSegura ""
ghci> cabezaSegura "hola"
```

Preguntas de control (sin respuesta acá):

1. a) ¿Por qué `length [x * 2 | x <- [1..], odd x]` no termina y `take 3` sobre la misma lista sí?
2. b) ¿Qué dan `foldl (+) 0 [2,5,1]` y `foldr (+) 0 [2,5,1]`? ¿Por qué ahí coinciden y con `(-)` no?
3. b) ¿Cuál de los dos folds podría terminar sobre una lista infinita? (sección *4* de la teoría de folds)
4. c) ¿Qué devuelve `cabezaSegura [[]]`? ¿Es `Nothing`? ¿Por qué no?

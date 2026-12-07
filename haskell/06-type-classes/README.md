# 06 · Clases de tipos

> Clase [Haskell-04-TypeClasses](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-04-TypeClasses.md)

## Qué tenés que dominar

- Qué es una *type class* y en qué se parece y en qué no a una interfaz o a un trait.
- Escribir instancias de `Eq`, `Ord`, `Show` y `Num`, y cuándo alcanza con `deriving`.
- Definir clases propias, con métodos por defecto y con superclases.
- Instancias con restricciones (`instance Show a => Show (Tree a)`) y `newtype` para tener otra instancia.
- Orden parcial contra orden total.

## Teoría

### 1. Qué es una clase de tipos

Una clase define un **conjunto de funciones** que distintos tipos pueden implementar. Un tipo que las implementa es una **instancia** de la clase.

```haskell
class Eq a where
  (==), (/=) :: a -> a -> Bool
  x /= y = not (x == y)              -- método POR DEFECTO

data Fraction = Fraction Int Int
instance Eq Fraction where
  Fraction n1 d1 == Fraction n2 d2 = n1 * d2 == n2 * d1
```

Las clases son **abiertas**: cualquier tipo, incluso uno de otra biblioteca, puede hacerse instancia de una clase nueva sin modificarlo. En eso se parecen a los traits de Rust más que a las interfaces de Java.

### 2. Restricciones de clase en las firmas

```haskell
elem :: Eq a => a -> [a] -> Bool      -- "para todo a que sea instancia de Eq"
sort :: Ord a => [a] -> [a]
```

Es el equivalente exacto de los *trait bounds* de Rust: `fn contains<T: PartialEq>(…)`.

### 3. Herencia de clases (superclases)

```haskell
class Eq a => Ord a where              -- para ser Ord hay que ser Eq
  compare :: a -> a -> Ordering        -- data Ordering = LT | EQ | GT
  (<), (<=), (>), (>=) :: a -> a -> Bool
  x < y = compare x y == LT            -- … todos definidos a partir de compare

class Shape a => ColoredShape a where
  color :: a -> String
```

Alcanza con definir `compare` (la *definición mínima completa*) y `<`, `max`, `sort`, etc. se obtienen gratis.

### 4. `deriving`

```haskell
data Suit = Clubs | Diamonds | Hearts | Spades deriving (Show, Eq, Ord, Enum, Bounded)
```

| Clase | Qué genera el compilador |
|---|---|
| `Eq` | Iguales si tienen el mismo constructor y campos iguales |
| `Ord` | Orden de **declaración** de los constructores, y después los campos en orden (lexicográfico) |
| `Show` | El código fuente: `Card {rank = Ace, suit = Spades}` |
| `Enum` | `succ`, `pred` y rangos `[Clubs ..]` (sólo constructores sin campos) |
| `Bounded` | `minBound` y `maxBound` |

### 5. Instancias con restricciones

```haskell
instance Explain a => Explain [a] where
  explain xs = "[" ++ intercalate ", " (map explain xs) ++ "]"
```

"Una lista es explicable **si** sus elementos lo son." Es el *impl condicional* de Rust (`impl<T: Display> Display for Wrapper<T>`).

### 6. `newtype` para otra instancia

Un tipo puede tener **una sola** instancia de cada clase. Para ordenar `Int` de mayor a menor sin tocar su `Ord`, se envuelve en un tipo nuevo con su propia instancia:

```haskell
newtype Desc a = Desc a
instance Ord a => Ord (Desc a) where compare (Desc x) (Desc y) = compare y x
```

En ejecución no cuesta nada: el `newtype` desaparece al compilar.

### 7. Clases sobre constructores de tipos

```haskell
class Container f where        -- f no es un tipo: es Stack, Queue, Maybe, []…
  empty  :: f a
  insert :: a -> f a -> f a
```

`f` tiene *kind* `* -> *`: le falta un tipo para ser un tipo completo. Así están definidas `Functor` y `Monad`.

### 8. Orden parcial contra orden total

`Ord` modela un **orden total**: para todo par, `compare` responde `LT`, `EQ` o `GT`. Hay órdenes naturales que son **parciales**. Por ejemplo, los conjuntos por inclusión: {1} y {2} no son comparables, y forzarlos a una respuesta rompe las leyes (`a <= b || b <= a`). Los `Double` con `NaN` tampoco cumplen las leyes: `NaN == NaN` es `False`. Rust separa `PartialOrd` de `Ord` por esto mismo, y Haskell no los distingue.

### 9. Comparación con Rust

| Haskell | Rust |
|---|---|
| `class Shape a where area :: a -> Double` | `trait Shape { fn area(&self) -> f64; }` |
| `instance Shape Circle where …` | `impl Shape for Circle { … }` |
| `class Eq a => Ord a` | `trait Ord: Eq + PartialOrd` |
| `f :: Ord a => [a] -> a` | `fn f<T: Ord>(xs: &[T]) -> T` |
| `deriving (Eq, Show)` | `#[derive(PartialEq, Debug)]` |
| Método por defecto | Método por defecto |
| `[a]` homogénea | `Vec<T>` homogéneo; para mezclar: `Vec<Box<dyn Shape>>` |

## Preguntas de teoría

**1.** ¿En qué se diferencia una clase de tipos de una interfaz de Java?

<details><summary>Respuesta</summary>

(1) Es **abierta**: un tipo existente puede hacerse instancia sin modificar su definición. En Java, la clase tiene que declarar `implements`. (2) El despacho se resuelve en compilación según el tipo, no con un objeto en ejecución. (3) Puede despachar por el tipo de **retorno**: `fromInteger :: Num a => Integer -> a`, `minBound`, `empty`.
</details>

**2.** La clase define `compare (Fraction n1 d1) (Fraction n2 d2) = compare (n1*d2) (n2*d1)`. ¿Siempre es correcto?

<details><summary>Respuesta</summary>

No. Con un denominador negativo, multiplicar por él invierte la desigualdad. Ejemplo: 1/(−2) < 1/3, pero la fórmula compara 1·3 = 3 con 1·(−2) = −2 y responde `GT`. Se arregla normalizando primero (denominador positivo). El `Eq` de la clase sí es correcto, porque `n1*d2 == n2*d1` no depende del signo.
</details>

**3.** ¿Qué orden genera `deriving Ord` en `data Card = Card { rank :: Rank, suit :: Suit }`?

<details><summary>Respuesta</summary>

Primero compara `rank` y, si son iguales, `suit`: el orden **lexicográfico** de los campos en el orden en que están declarados. Para `Rank`, el orden es el de los constructores: `Two < Three < … < Ace`. Si se declarara `suit` primero, el orden cambiaría.
</details>

**4.** ¿Se puede escribir `totalArea [Circle 1, Square 2]`? ¿Cómo se resolvería?

<details><summary>Respuesta</summary>

No: una lista es homogénea, y `Circle` y `Square` son tipos distintos. Las opciones son (1) un tipo suma `data AnyShape = C Circle | S Square`, (2) guardar directamente lo que importa, por ejemplo `[area (Circle 1), area (Square 2)]`, o (3) tipos existenciales, una extensión de GHC equivalente a `dyn Shape` de Rust.
</details>

**5.** ¿Para qué sirve `newtype Desc a = Desc a`?

<details><summary>Respuesta</summary>

Para darle a un tipo **otra** instancia de `Ord` (orden inverso) sin modificar la original. Un tipo no puede tener dos instancias de la misma clase, pero `Desc Int` es un tipo distinto de `Int`. Como es `newtype`, no hay costo en ejecución.
</details>

**6.** ¿Por qué la clase `Ord` puede definir `x == y = compare x y == EQ`? ¿Qué pasa si `Eq` y `Ord` no son coherentes?

<details><summary>Respuesta</summary>

Porque `Ord` exige `Eq` y se espera que `x == y` si y sólo si `compare x y == EQ`. Si no son coherentes (como un `Eq` que compara representación exacta y un `Ord` que normaliza), funciones como `nub`, `sort` o `Data.Map` se comportan de forma inconsistente. En `Version`, `==` se define a partir de `compare` para garantizar la coherencia.
</details>

## Ejercicios

Consignas completas en [`Exercises.hs`](Exercises.hs).

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `Fraction`: `Eq`, `Show`, `normalize` | Instancias a mano |
| 2 | ★★ | `Ord Fraction` | Arreglar el `compare` de la clase |
| 3 | ★ | Cartas: `fullDeck`, `highestCard`, `isFlush` | `deriving (Ord, Enum, Bounded)` |
| 4 | ★★ | `Shape`: `Circle`, `Square`, `totalArea` | Clase propia con método por defecto |
| 5 | ★★ | `ColoredShape`, `label` | Superclases |
| 6 | ★★ | `Explain` para `Bool`, `Int`, `[a]` y `Maybe a` | Instancias con restricciones |
| 7 | ★★ | `Desc`, `sortDesc` | `newtype` para otra instancia |
| 8 | ★★★ | `Version`: `Show`, `Ord`, `parseVersion` | Orden propio y coherencia con `Eq` |
| 9 | ★★★ | `Container` para `Stack` y `Queue` | Clases sobre constructores de tipos |
| 10 | ★★★ | `Num Fraction` | `sum`, `product` y literales gratis |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\haskell\06-type-classes
stack exec -- runghc -i.. Tests.hs
stack exec -- runghc -i -i.. -isolutions Tests.hs
```

-- | # 06 · Clases de tipos
--
-- Instancias a mano (@Eq@, @Ord@, @Show@, @Num@), @deriving@, clases propias
-- con métodos por defecto, herencia de clases, instancias con restricciones
-- y @newtype@ para tener otra instancia.
module Exercises where

import Data.List (intercalate, sort)
import Text.Printf (printf)
import Text.Read (readMaybe)

-- ── Ejercicio 1 ★ ──────────────────────────────────────────────────────────
-- | Numerador y denominador (distinto de 0).
data Fraction = Fraction Int Int

-- | 1/2 == 2/4 (producto cruzado, como en la clase).
instance Eq Fraction where
  (==) = undefined

-- | Reducida y con el denominador positivo: @show (Fraction 2 (-4)) == "-1/2"@.
-- Usá @normalize@.
instance Show Fraction where
  show = undefined

-- | Dividí por el MCD (@gcd@) y dejá el signo en el numerador.
normalize :: Fraction -> Fraction
normalize = undefined

-- ── Ejercicio 2 ★★ ─────────────────────────────────────────────────────────
-- | La clase define @compare (Fraction n1 d1) (Fraction n2 d2) = compare (n1*d2) (n2*d1)@.
-- Eso **falla** si algún denominador es negativo: probá con 1/(-2) y 1/3.
-- Escribí una versión correcta. Con @compare@ definido, @<@, @max@, @sort@,
-- etc. salen gratis.
instance Ord Fraction where
  compare = undefined

-- ── Ejercicio 3 ★ ──────────────────────────────────────────────────────────
-- | @deriving@: el orden derivado es el orden de declaración de los constructores.
data Suit = Clubs | Diamonds | Hearts | Spades
  deriving (Show, Eq, Ord, Enum, Bounded)

data Rank = Two | Three | Four | Five | Six | Seven | Eight | Nine | Ten | Jack | Queen | King | Ace
  deriving (Show, Eq, Ord, Enum, Bounded)

-- | El 'Ord' derivado de un record compara los campos **en orden**: primero
-- @rank@ y, ante empate, @suit@.
data Card = Card {rank :: Rank, suit :: Suit}
  deriving (Show, Eq, Ord)

-- | Las 52 cartas: palo por palo (en el orden de 'Suit') y, dentro de cada
-- palo, de 'Two' a 'Ace'. Usá @[minBound .. maxBound]@.
fullDeck :: [Card]
fullDeck = undefined

highestCard :: [Card] -> Maybe Card
highestCard = undefined

-- | Todas del mismo palo (la mano vacía no es color).
isFlush :: [Card] -> Bool
isFlush = undefined

-- ── Ejercicio 4 ★★ ─────────────────────────────────────────────────────────
-- | Una clase propia, con un método **por defecto** que usa los otros dos.
class Shape a where
  area :: a -> Double
  perimeter :: a -> Double
  describe :: a -> String
  describe x = printf "area %.2f, perimetro %.2f" (area x) (perimeter x)

newtype Circle = Circle Double -- radio

newtype Square = Square Double -- lado

instance Shape Circle where
  area = undefined
  perimeter = undefined

instance Shape Square where
  area = undefined
  perimeter = undefined

-- | Suma de áreas. Fijate que la lista es **homogénea**: no se pueden mezclar
-- círculos y cuadrados (ver la pregunta 4).
totalArea :: Shape a => [a] -> Double
totalArea = undefined

-- ── Ejercicio 5 ★★ ─────────────────────────────────────────────────────────
-- | **Herencia**: para ser 'ColoredShape' hay que ser 'Shape' (clase Haskell-04).
class Shape a => ColoredShape a where
  color :: a -> String

data ColoredSquare = ColoredSquare String Double -- color, lado

instance Shape ColoredSquare where
  area = undefined
  perimeter = undefined

instance ColoredShape ColoredSquare where
  color = undefined

-- | @"rojo: area 4.00, perimetro 8.00"@. Podés usar @describe@ porque toda
-- 'ColoredShape' es 'Shape'.
label :: ColoredShape a => a -> String
label = undefined

-- ── Ejercicio 6 ★★ ─────────────────────────────────────────────────────────
class Explain a where
  explain :: a -> String

-- | @"verdadero"@ / @"falso"@
instance Explain Bool where
  explain = undefined

-- | @"el numero 5"@
instance Explain Int where
  explain = undefined

-- | **Instancia con restricción**: una lista se explica si sus elementos se
-- explican. @explain [True, False] == "[verdadero, falso]"@.
instance Explain a => Explain [a] where
  explain = undefined

-- | @"nada"@ / @"algo: el numero 3"@
instance Explain a => Explain (Maybe a) where
  explain = undefined

-- ── Ejercicio 7 ★★ ─────────────────────────────────────────────────────────
-- | Un tipo sólo puede tener **una** instancia de cada clase. Para ordenar al
-- revés sin tocar 'Ord' de @a@, se envuelve en un @newtype@ con otra instancia.
newtype Desc a = Desc a
  deriving (Show, Eq)

instance Ord a => Ord (Desc a) where
  compare = undefined

-- | Ordená de mayor a menor con @sort@ y 'Desc' (sin @sortBy@ ni @reverse@).
sortDesc :: Ord a => [a] -> [a]
sortDesc = undefined

-- ── Ejercicio 8 ★★★ ────────────────────────────────────────────────────────
-- | Versiones como @1.2.10@. Los ceros finales no cuentan: @1.0 == 1@.
newtype Version = Version [Int]

-- | @show (Version [1, 2, 10]) == "1.2.10"@
instance Show Version where
  show = undefined

-- | Comparación componente a componente: @1.10 > 1.9@ y @1.2 < 1.2.1@.
-- Pista: sacá los ceros finales y compará las listas (su 'Ord' ya es lexicográfico).
instance Ord Version where
  compare = undefined

-- | Definido a partir de @compare@, para que sean coherentes.
instance Eq Version where
  v1 == v2 = compare v1 v2 == EQ

-- | @parseVersion "1.2.10" == Just (Version [1,2,10])@. Cualquier parte vacía
-- o no numérica da 'Nothing' (@""@, @"1..2"@, @"1.a"@).
parseVersion :: String -> Maybe Version
parseVersion = undefined

-- ── Ejercicio 9 ★★★ ────────────────────────────────────────────────────────
-- | Una clase sobre **constructores de tipos** (@f@ tiene kind @* -> *@, como @Maybe@ o @[]@).
class Container f where
  empty :: f a
  insert :: a -> f a -> f a
  toL :: f a -> [a]

newtype Stack a = Stack [a]

-- | Cola con dos listas: el frente y el fondo **invertido**.
data Queue a = Queue [a] [a]

-- | @toL@ devuelve primero el último insertado (LIFO).
instance Container Stack where
  empty = undefined
  insert = undefined
  toL = undefined

-- | @toL@ devuelve en orden de llegada (FIFO). Insertar es O(1): va al fondo.
instance Container Queue where
  empty = undefined
  insert = undefined
  toL = undefined

-- | Insertá los elementos en orden. El tipo del resultado decide el contenedor.
fillFrom :: Container f => [a] -> f a
fillFrom = undefined

-- ── Ejercicio 10 ★★★ ───────────────────────────────────────────────────────
-- | Con una instancia de 'Num', las fracciones aceptan @+@, @*@, @-@, los
-- literales (@fromInteger@) y funciones como @sum@ y @product@.
-- Devolvé siempre fracciones normalizadas.
instance Num Fraction where
  (+) = undefined
  (*) = undefined
  negate = undefined
  abs = undefined
  signum = undefined
  fromInteger = undefined

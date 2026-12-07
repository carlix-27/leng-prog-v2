-- | # 05 · Tipos algebraicos
--
-- @data@ (sumas y productos), records, tipos paramétricos y recursivos,
-- @Maybe@, @Either@, @type@ y @newtype@. Las definiciones de tipos vienen
-- dadas para que las pruebas compilen. **Antes de leerlas, intentá
-- escribirlas vos.**
module Exercises where

import Text.Read (readMaybe)

-- ── Ejercicio 1 ★ ──────────────────────────────────────────────────────────
-- | Tipo **suma** de tres variantes, cada una un **producto** de lados.
data Shape
  = Circle Double -- radio
  | Rectangle Double Double -- ancho, alto
  | Triangle Double Double Double -- tres lados
  deriving (Show, Eq)

-- | Para el triángulo, fórmula de Herón: con s = semiperímetro,
-- área = sqrt (s (s-a) (s-b) (s-c)).
area :: Shape -> Double
area = undefined

perimeter :: Shape -> Double
perimeter = undefined

-- ── Ejercicio 2 ★ ──────────────────────────────────────────────────────────
data Weekday = Monday | Tuesday | Wednesday | Thursday | Friday | Saturday | Sunday
  deriving (Show, Eq, Ord, Enum, Bounded)

isWeekend :: Weekday -> Bool
isWeekend = undefined

-- | El día siguiente; después de 'Sunday' viene 'Monday'. Usá @succ@,
-- @maxBound@ y @minBound@ (gracias a @Enum@ y @Bounded@).
nextDay :: Weekday -> Weekday
nextDay = undefined

-- ── Ejercicio 3 ★ ──────────────────────────────────────────────────────────
-- | **Record**: cada campo define una función de acceso (@title :: Book -> String@).
data Book = Book {title :: String, author :: String, year :: Int}
  deriving (Show, Eq)

-- | Los títulos de un autor, en orden.
titlesBy :: String -> [Book] -> [String]
titlesBy = undefined

-- | Los libros publicados antes de cierto año.
publishedBefore :: Int -> [Book] -> [Book]
publishedBefore = undefined

-- | Cambiá el autor @old@ por @new@ en todos los libros, con la sintaxis de
-- actualización de records: @b { author = new }@.
renameAuthor :: String -> String -> [Book] -> [Book]
renameAuthor = undefined

-- ── Ejercicio 4 ★★ ─────────────────────────────────────────────────────────
-- | División entera; con divisor 0, @Left "division por cero"@.
safeDiv :: Int -> Int -> Either String Int
safeDiv = undefined

-- | Buscá la edad, **sin** usar @lookup@.
lookupAge :: String -> [(String, Int)] -> Maybe Int
lookupAge = undefined

-- | Parseá una edad con @readMaybe@. Errores:
-- @Left "no es un numero: abc"@ y @Left "edad fuera de rango: 200"@ (válido: 0 a 150).
parseAge :: String -> Either String Int
parseAge = undefined

-- ── Ejercicio 5 ★★ ─────────────────────────────────────────────────────────
-- | **Árbol binario de búsqueda** (ejercicio de la clase, *binary-tree*).
data BT a = Nil | BT a (BT a) (BT a)
  deriving (Show, Eq)

-- | Subárbol izquierdo, o 'Nothing' si el árbol es vacío.
left :: BT a -> Maybe (BT a)
left = undefined

right :: BT a -> Maybe (BT a)
right = undefined

singleton :: a -> BT a
singleton = undefined

-- | Insertá respetando el orden; los repetidos se ignoran.
-- @insert 2 (singleton 4) == BT 4 (BT 2 Nil Nil) Nil@
insert :: Ord a => a -> BT a -> BT a
insert = undefined

-- | Insertando de izquierda a derecha:
-- @fromList [2, 4, 6] == BT 2 Nil (BT 4 Nil (BT 6 Nil Nil))@
fromList :: Ord a => [a] -> BT a
fromList = undefined

-- | Recorrido in-order: @toList (fromList [4, 2, 1]) == [1, 2, 4]@
toList :: BT a -> [a]
toList = undefined

size :: BT a -> Int
size = undefined

-- | Altura: 'Nil' mide 0.
height :: BT a -> Int
height = undefined

member :: Ord a => a -> BT a -> Bool
member = undefined

-- ── Ejercicio 6 ★★ ─────────────────────────────────────────────────────────
-- | **Pila** (Guía 10, ej. 5). La guía llama @emptyStack@ a la pregunta
-- "¿está vacía?". Acá es @isEmptyStack@, y @newStack@ es la pila vacía.
newtype Stack a = Stack [a]
  deriving (Show, Eq)

newStack :: Stack a
newStack = undefined

push :: a -> Stack a -> Stack a
push = undefined

-- | En un lenguaje puro, "sacar" devuelve el tope **y la pila nueva**.
pop :: Stack a -> Maybe (a, Stack a)
pop = undefined

top :: Stack a -> Maybe a
top = undefined

isEmptyStack :: Stack a -> Bool
isEmptyStack = undefined

-- ── Ejercicio 7 ★★ ─────────────────────────────────────────────────────────
-- | **Conjunto** (Guía 10, ej. 6) sobre una lista **sin repetidos**.
newtype Set a = Set [a]
  deriving (Show)

emptySet :: Set a
emptySet = undefined

-- | No agrega si ya está.
add :: Eq a => a -> Set a -> Set a
add = undefined

isIn :: Eq a => a -> Set a -> Bool
isIn = undefined

delete :: Eq a => a -> Set a -> Set a
delete = undefined

isEmpty :: Set a -> Bool
isEmpty = undefined

-- | Un elemento cualquiera, o 'Nothing' si está vacío.
choose :: Set a -> Maybe a
choose = undefined

-- | Los elementos ordenados (para poder comparar resultados).
setToList :: Ord a => Set a -> [a]
setToList = undefined

-- ── Ejercicio 8 ★★★ ────────────────────────────────────────────────────────
-- | **Multiconjunto** (Guía 10, ej. 7): cada elemento con su multiplicidad
-- (siempre mayor que 0).
newtype Bag a = Bag [(a, Int)]
  deriving (Show)

emptyBag :: Bag a
emptyBag = undefined

-- | Agrega una ocurrencia.
addBag :: Eq a => a -> Bag a -> Bag a
addBag = undefined

-- | 0 si no está.
multiplicity :: Eq a => a -> Bag a -> Int
multiplicity = undefined

-- | Quita una ocurrencia; si la multiplicidad llega a 0, el elemento sale.
deleteOne :: Eq a => a -> Bag a -> Bag a
deleteOne = undefined

deleteAll :: Eq a => a -> Bag a -> Bag a
deleteAll = undefined

isEmptyBag :: Bag a -> Bool
isEmptyBag = undefined

chooseBag :: Bag a -> Maybe a
chooseBag = undefined

-- | Cantidad total de ocurrencias.
bagSize :: Bag a -> Int
bagSize = undefined

-- ── Ejercicio 9 ★★★ ────────────────────────────────────────────────────────
-- | **Libros** (Guía 10, ej. 8). Los campos no pueden llamarse @title@ ni
-- @author@: esos nombres ya son funciones de 'Book' en este módulo.
data Entry = Entry {entryAuthor :: String, entryTitle :: String, pages :: Int}
  deriving (Show, Eq)

newtype Books = Books [Entry]
  deriving (Show, Eq)

noBooks :: Books
noBooks = undefined

-- | Agrega al final.
addEntry :: Entry -> Books -> Books
addEntry = undefined

-- | Una línea por libro, con el formato @"Rayuela - Cortazar (600 pags)"@,
-- unidas con @"\n"@ (sin salto final).
showBooks :: Books -> String
showBooks = undefined

-- | Igual, sólo los de un autor.
showAuthor :: String -> Books -> String
showAuthor = undefined

-- | Elimina las entradas con ese título.
deleteEntry :: String -> Books -> Books
deleteEntry = undefined

-- ── Ejercicio 10 ★★★ ───────────────────────────────────────────────────────
-- | **Expresiones aritméticas.**
data Expr
  = Lit Int
  | Add Expr Expr
  | Sub Expr Expr
  | Mul Expr Expr
  | Div Expr Expr
  | Neg Expr
  deriving (Show, Eq)

-- | Evaluá con @div@. Si algún divisor da 0, @Left "division por cero"@
-- (el error se propaga desde cualquier subexpresión).
eval :: Expr -> Either String Int
eval = undefined

-- | Totalmente parentizada: @render (Add (Lit 1) (Mul (Lit 2) (Lit 3))) == "(1 + (2 * 3))"@.
-- 'Sub' usa @-@, 'Div' usa @/@ y @Neg e@ es @"-e"@.
render :: Expr -> String
render = undefined

-- | Simplificá **de abajo hacia arriba** (primero los hijos) con estas reglas:
-- @0 + e = e@, @e + 0 = e@, @1 * e = e@, @e * 1 = e@, @0 * e = 0@, @e * 0 = 0@,
-- @e - 0 = e@ y @-(-e) = e@.
simplify :: Expr -> Expr
simplify = undefined

-- | Soluciones de referencia del tema 05.
module Exercises where

import Data.List (intercalate, sort)
import Text.Read (readMaybe)

data Shape
  = Circle Double
  | Rectangle Double Double
  | Triangle Double Double Double
  deriving (Show, Eq)

area :: Shape -> Double
area (Circle r) = pi * r * r
area (Rectangle w h) = w * h
area (Triangle a b c) = sqrt (s * (s - a) * (s - b) * (s - c))
  where
    s = (a + b + c) / 2

perimeter :: Shape -> Double
perimeter (Circle r) = 2 * pi * r
perimeter (Rectangle w h) = 2 * (w + h)
perimeter (Triangle a b c) = a + b + c

data Weekday = Monday | Tuesday | Wednesday | Thursday | Friday | Saturday | Sunday
  deriving (Show, Eq, Ord, Enum, Bounded)

isWeekend :: Weekday -> Bool
isWeekend d = d == Saturday || d == Sunday

nextDay :: Weekday -> Weekday
nextDay d
  | d == maxBound = minBound
  | otherwise = succ d

data Book = Book {title :: String, author :: String, year :: Int}
  deriving (Show, Eq)

titlesBy :: String -> [Book] -> [String]
titlesBy a books = [title b | b <- books, author b == a]

publishedBefore :: Int -> [Book] -> [Book]
publishedBefore y = filter ((< y) . year)

renameAuthor :: String -> String -> [Book] -> [Book]
renameAuthor old new = map rename
  where
    rename b
      | author b == old = b {author = new}
      | otherwise = b

safeDiv :: Int -> Int -> Either String Int
safeDiv _ 0 = Left "division por cero"
safeDiv a b = Right (a `div` b)

lookupAge :: String -> [(String, Int)] -> Maybe Int
lookupAge _ [] = Nothing
lookupAge name ((n, age) : rest)
  | n == name = Just age
  | otherwise = lookupAge name rest

parseAge :: String -> Either String Int
parseAge s = case readMaybe s of
  Nothing -> Left ("no es un numero: " ++ s)
  Just n
    | n < 0 || n > 150 -> Left ("edad fuera de rango: " ++ show n)
    | otherwise -> Right n

data BT a = Nil | BT a (BT a) (BT a)
  deriving (Show, Eq)

left :: BT a -> Maybe (BT a)
left Nil = Nothing
left (BT _ l _) = Just l

right :: BT a -> Maybe (BT a)
right Nil = Nothing
right (BT _ _ r) = Just r

singleton :: a -> BT a
singleton x = BT x Nil Nil

insert :: Ord a => a -> BT a -> BT a
insert x Nil = singleton x
insert x t@(BT v l r)
  | x < v = BT v (insert x l) r
  | x > v = BT v l (insert x r)
  | otherwise = t

fromList :: Ord a => [a] -> BT a
fromList = foldl (flip insert) Nil

toList :: BT a -> [a]
toList Nil = []
toList (BT v l r) = toList l ++ [v] ++ toList r

size :: BT a -> Int
size Nil = 0
size (BT _ l r) = 1 + size l + size r

height :: BT a -> Int
height Nil = 0
height (BT _ l r) = 1 + max (height l) (height r)

member :: Ord a => a -> BT a -> Bool
member _ Nil = False
member x (BT v l r)
  | x < v = member x l
  | x > v = member x r
  | otherwise = True

newtype Stack a = Stack [a]
  deriving (Show, Eq)

newStack :: Stack a
newStack = Stack []

push :: a -> Stack a -> Stack a
push x (Stack xs) = Stack (x : xs)

pop :: Stack a -> Maybe (a, Stack a)
pop (Stack []) = Nothing
pop (Stack (x : xs)) = Just (x, Stack xs)

top :: Stack a -> Maybe a
top = fmap fst . pop

isEmptyStack :: Stack a -> Bool
isEmptyStack (Stack xs) = null xs

newtype Set a = Set [a]
  deriving (Show)

emptySet :: Set a
emptySet = Set []

add :: Eq a => a -> Set a -> Set a
add x s@(Set xs)
  | x `elem` xs = s
  | otherwise = Set (x : xs)

isIn :: Eq a => a -> Set a -> Bool
isIn x (Set xs) = x `elem` xs

delete :: Eq a => a -> Set a -> Set a
delete x (Set xs) = Set (filter (/= x) xs)

isEmpty :: Set a -> Bool
isEmpty (Set xs) = null xs

choose :: Set a -> Maybe a
choose (Set []) = Nothing
choose (Set (x : _)) = Just x

setToList :: Ord a => Set a -> [a]
setToList (Set xs) = sort xs

newtype Bag a = Bag [(a, Int)]
  deriving (Show)

emptyBag :: Bag a
emptyBag = Bag []

addBag :: Eq a => a -> Bag a -> Bag a
addBag x (Bag entries)
  | any ((== x) . fst) entries = Bag [(y, if y == x then n + 1 else n) | (y, n) <- entries]
  | otherwise = Bag ((x, 1) : entries)

multiplicity :: Eq a => a -> Bag a -> Int
multiplicity x (Bag entries) = sum [n | (y, n) <- entries, y == x]

deleteOne :: Eq a => a -> Bag a -> Bag a
deleteOne x (Bag entries) = Bag [(y, m) | (y, n) <- entries, let m = if y == x then n - 1 else n, m > 0]

deleteAll :: Eq a => a -> Bag a -> Bag a
deleteAll x (Bag entries) = Bag [e | e@(y, _) <- entries, y /= x]

isEmptyBag :: Bag a -> Bool
isEmptyBag (Bag entries) = null entries

chooseBag :: Bag a -> Maybe a
chooseBag (Bag []) = Nothing
chooseBag (Bag ((x, _) : _)) = Just x

bagSize :: Bag a -> Int
bagSize (Bag entries) = sum (map snd entries)

data Entry = Entry {entryAuthor :: String, entryTitle :: String, pages :: Int}
  deriving (Show, Eq)

newtype Books = Books [Entry]
  deriving (Show, Eq)

noBooks :: Books
noBooks = Books []

addEntry :: Entry -> Books -> Books
addEntry e (Books es) = Books (es ++ [e])

formatEntry :: Entry -> String
formatEntry e = entryTitle e ++ " - " ++ entryAuthor e ++ " (" ++ show (pages e) ++ " pags)"

showBooks :: Books -> String
showBooks (Books es) = intercalate "\n" (map formatEntry es)

showAuthor :: String -> Books -> String
showAuthor a (Books es) = showBooks (Books [e | e <- es, entryAuthor e == a])

deleteEntry :: String -> Books -> Books
deleteEntry t (Books es) = Books [e | e <- es, entryTitle e /= t]

data Expr
  = Lit Int
  | Add Expr Expr
  | Sub Expr Expr
  | Mul Expr Expr
  | Div Expr Expr
  | Neg Expr
  deriving (Show, Eq)

-- Con `case` sobre cada Either. En el tema 08 se ve que `do` (la mónada
-- Either) escribe lo mismo sin tanta repetición.
eval :: Expr -> Either String Int
eval (Lit n) = Right n
eval (Neg e) = negate <$> eval e -- `<$>` (fmap): aplica dentro del Right, deja pasar el Left
eval (Add a b) = binary (+) a b
eval (Sub a b) = binary (-) a b
eval (Mul a b) = binary (*) a b
eval (Div a b) = case (eval a, eval b) of
  (Left err, _) -> Left err
  (_, Left err) -> Left err
  (Right _, Right 0) -> Left "division por cero"
  (Right x, Right y) -> Right (x `div` y)

binary :: (Int -> Int -> Int) -> Expr -> Expr -> Either String Int
binary op a b = case (eval a, eval b) of
  (Left err, _) -> Left err
  (_, Left err) -> Left err
  (Right x, Right y) -> Right (op x y)

render :: Expr -> String
render (Lit n) = show n
render (Neg e) = "-" ++ render e
render (Add a b) = "(" ++ render a ++ " + " ++ render b ++ ")"
render (Sub a b) = "(" ++ render a ++ " - " ++ render b ++ ")"
render (Mul a b) = "(" ++ render a ++ " * " ++ render b ++ ")"
render (Div a b) = "(" ++ render a ++ " / " ++ render b ++ ")"

simplify :: Expr -> Expr
simplify (Add a b) = simplifyAdd (simplify a) (simplify b)
  where
    simplifyAdd (Lit 0) e = e
    simplifyAdd e (Lit 0) = e
    simplifyAdd x y = Add x y
simplify (Sub a b) = case (simplify a, simplify b) of
  (e, Lit 0) -> e
  (x, y) -> Sub x y
simplify (Mul a b) = simplifyMul (simplify a) (simplify b)
  where
    simplifyMul (Lit 0) _ = Lit 0
    simplifyMul _ (Lit 0) = Lit 0
    simplifyMul (Lit 1) e = e
    simplifyMul e (Lit 1) = e
    simplifyMul x y = Mul x y
simplify (Div a b) = Div (simplify a) (simplify b)
simplify (Neg e) = case simplify e of
  Neg inner -> inner
  other -> Neg other
simplify e = e

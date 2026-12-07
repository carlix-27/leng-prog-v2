-- | Soluciones de referencia del tema 06.
module Exercises where

import Data.List (intercalate, sort)
import Text.Printf (printf)
import Text.Read (readMaybe)

data Fraction = Fraction Int Int

instance Eq Fraction where
  Fraction n1 d1 == Fraction n2 d2 = n1 * d2 == n2 * d1

instance Show Fraction where
  show f = let Fraction n d = normalize f in show n ++ "/" ++ show d

normalize :: Fraction -> Fraction
normalize (Fraction n d) = Fraction (s * n `div` g) (abs d `div` g)
  where
    g = gcd n d
    s = signum d

-- Con denominadores positivos, a/b < c/d equivale a a*d < c*b. Si uno es
-- negativo, multiplicar invierte la desigualdad: por eso se normaliza primero.
instance Ord Fraction where
  compare f1 f2 = compare (n1 * d2) (n2 * d1)
    where
      Fraction n1 d1 = normalize f1
      Fraction n2 d2 = normalize f2

data Suit = Clubs | Diamonds | Hearts | Spades
  deriving (Show, Eq, Ord, Enum, Bounded)

data Rank = Two | Three | Four | Five | Six | Seven | Eight | Nine | Ten | Jack | Queen | King | Ace
  deriving (Show, Eq, Ord, Enum, Bounded)

data Card = Card {rank :: Rank, suit :: Suit}
  deriving (Show, Eq, Ord)

fullDeck :: [Card]
fullDeck = [Card r s | s <- [minBound .. maxBound], r <- [minBound .. maxBound]]

highestCard :: [Card] -> Maybe Card
highestCard [] = Nothing
highestCard cs = Just (maximum cs)

isFlush :: [Card] -> Bool
isFlush [] = False
isFlush (c : cs) = all ((== suit c) . suit) cs

class Shape a where
  area :: a -> Double
  perimeter :: a -> Double
  describe :: a -> String
  describe x = printf "area %.2f, perimetro %.2f" (area x) (perimeter x)

newtype Circle = Circle Double

newtype Square = Square Double

instance Shape Circle where
  area (Circle r) = pi * r * r
  perimeter (Circle r) = 2 * pi * r

instance Shape Square where
  area (Square s) = s * s
  perimeter (Square s) = 4 * s

totalArea :: Shape a => [a] -> Double
totalArea = sum . map area

class Shape a => ColoredShape a where
  color :: a -> String

data ColoredSquare = ColoredSquare String Double

instance Shape ColoredSquare where
  area (ColoredSquare _ s) = s * s
  perimeter (ColoredSquare _ s) = 4 * s

instance ColoredShape ColoredSquare where
  color (ColoredSquare c _) = c

label :: ColoredShape a => a -> String
label x = color x ++ ": " ++ describe x

class Explain a where
  explain :: a -> String

instance Explain Bool where
  explain True = "verdadero"
  explain False = "falso"

instance Explain Int where
  explain n = "el numero " ++ show n

instance Explain a => Explain [a] where
  explain xs = "[" ++ intercalate ", " (map explain xs) ++ "]"

instance Explain a => Explain (Maybe a) where
  explain Nothing = "nada"
  explain (Just x) = "algo: " ++ explain x

newtype Desc a = Desc a
  deriving (Show, Eq)

instance Ord a => Ord (Desc a) where
  compare (Desc x) (Desc y) = compare y x

sortDesc :: Ord a => [a] -> [a]
sortDesc = map (\(Desc x) -> x) . sort . map Desc

newtype Version = Version [Int]

instance Show Version where
  show (Version parts) = intercalate "." (map show parts)

instance Ord Version where
  compare (Version a) (Version b) = compare (trim a) (trim b)
    where
      trim = reverse . dropWhile (== 0) . reverse

instance Eq Version where
  v1 == v2 = compare v1 v2 == EQ

parseVersion :: String -> Maybe Version
parseVersion s = Version <$> mapM parsePart (splitOn '.' s)
  where
    parsePart "" = Nothing
    parsePart p
      | all (`elem` ['0' .. '9']) p = readMaybe p
      | otherwise = Nothing

-- | @splitOn '.' "1.2" == ["1", "2"]@ y @splitOn '.' "" == [""]@.
splitOn :: Char -> String -> [String]
splitOn sep s = case break (== sep) s of
  (part, []) -> [part]
  (part, _ : rest) -> part : splitOn sep rest

class Container f where
  empty :: f a
  insert :: a -> f a -> f a
  toL :: f a -> [a]

newtype Stack a = Stack [a]

data Queue a = Queue [a] [a]

instance Container Stack where
  empty = Stack []
  insert x (Stack xs) = Stack (x : xs)
  toL (Stack xs) = xs

instance Container Queue where
  empty = Queue [] []
  insert x (Queue front back) = Queue front (x : back)
  toL (Queue front back) = front ++ reverse back

fillFrom :: Container f => [a] -> f a
fillFrom = foldl (flip insert) empty

instance Num Fraction where
  Fraction a b + Fraction c d = normalize (Fraction (a * d + c * b) (b * d))
  Fraction a b * Fraction c d = normalize (Fraction (a * c) (b * d))
  negate (Fraction a b) = normalize (Fraction (negate a) b)
  abs f = let Fraction n d = normalize f in Fraction (abs n) d
  signum f = let Fraction n _ = normalize f in Fraction (signum n) 1
  fromInteger n = Fraction (fromInteger n) 1

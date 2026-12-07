import Data.List (sort)
import Exercises
import TestKit

main :: IO ()
main =
  runTests
    [ ( "ej1 Fraction Eq, Show"
      , [ check "1/2 == 2/4" True (Fraction 1 2 == Fraction 2 4)
        , check "1/2 /= 1/3" True (Fraction 1 2 /= Fraction 1 3)
        , check "show 2/4" "1/2" (show (Fraction 2 4))
        , check "show 2/(-4)" "-1/2" (show (Fraction 2 (-4)))
        , check "show (-3)/(-9)" "1/3" (show (Fraction (-3) (-9)))
        , check "show 0/5" "0/1" (show (Fraction 0 5))
        ]
      )
    , ( "ej2 Fraction Ord"
      , [ check "1/3 < 1/2" True (Fraction 1 3 < Fraction 1 2)
        , check "1/(-2) < 1/3" True (Fraction 1 (-2) < Fraction 1 3)
        , check "compare 2/4 1/2" EQ (compare (Fraction 2 4) (Fraction 1 2))
        , check "maximum" "3/4" (show (maximum [Fraction 1 2, Fraction 3 4, Fraction (-5) (-8)]))
        , check "sort" ["-1/2", "1/3", "1/2"] (map show (sort [Fraction 1 2, Fraction 1 (-2), Fraction 1 3]))
        ]
      )
    , ( "ej3 cartas"
      , [ check "length fullDeck" 52 (length fullDeck)
        , check "take 2 fullDeck" [Card Two Clubs, Card Three Clubs] (take 2 fullDeck)
        , check "last fullDeck" (Card Ace Spades) (last fullDeck)
        , check "fullDeck !! 13" (Card Two Diamonds) (fullDeck !! 13)
        , check "highestCard" (Just (Card King Spades)) (highestCard [Card Ten Hearts, Card King Clubs, Card King Spades, Card Two Spades])
        , check "highestCard []" Nothing (highestCard [])
        , check "isFlush" (True, False, False) (isFlush [Card Two Hearts, Card Ace Hearts], isFlush [Card Two Hearts, Card Two Clubs], isFlush [])
        ]
      )
    , ( "ej4 Shape"
      , [ checkApprox "area Circle 1" pi (area (Circle 1))
        , checkApprox "perimeter Square 2" 8 (perimeter (Square 2))
        , check "describe Square 2" "area 4.00, perimetro 8.00" (describe (Square 2))
        , check "describe Circle 1" "area 3.14, perimetro 6.28" (describe (Circle 1))
        , checkApprox "totalArea" 13 (totalArea [Square 2, Square 3])
        ]
      )
    , ( "ej5 ColoredShape"
      , [ check "color" "rojo" (color (ColoredSquare "rojo" 2))
        , check "label" "rojo: area 4.00, perimetro 8.00" (label (ColoredSquare "rojo" 2))
        ]
      )
    , ( "ej6 Explain"
      , [ check "Bool" "verdadero" (explain True)
        , check "Int" "el numero 5" (explain (5 :: Int))
        , check "[Bool]" "[verdadero, falso]" (explain [True, False])
        , check "Maybe Int" "algo: el numero 3" (explain (Just (3 :: Int)))
        , check "Maybe nada" "nada" (explain (Nothing :: Maybe Bool))
        , check "[Maybe Int]" "[algo: el numero 1, nada]" (explain [Just (1 :: Int), Nothing])
        ]
      )
    , ( "ej7 Desc"
      , [ check "Desc 1 > Desc 2" True (Desc (1 :: Int) > Desc 2)
        , check "sortDesc" [9, 5, 3, 1] (sortDesc [3, 1, 9, 5 :: Int])
        , check "sortDesc strings" ["c", "b", "a"] (sortDesc ["b", "c", "a"])
        ]
      )
    , ( "ej8 Version"
      , [ check "show" "1.2.10" (show (Version [1, 2, 10]))
        , check "1.10 > 1.9" True (Version [1, 10] > Version [1, 9])
        , check "1.2 < 1.2.1" True (Version [1, 2] < Version [1, 2, 1])
        , check "1.0 == 1" True (Version [1, 0] == Version [1])
        , check "parseVersion" (Just "1.2.10") (show <$> parseVersion "1.2.10")
        , check "parseVersion inválidas" [True, True, True, True] (map ((== Nothing) . fmap show . parseVersion) ["", "1..2", "1.a", "1.2."])
        , check "ordenar" ["1.2", "1.2.1", "1.9", "1.10", "2"] (map show (sort [Version [1, 10], Version [2], Version [1, 2, 1], Version [1, 9], Version [1, 2]]))
        ]
      )
    , ( "ej9 Container"
      , [ check "Stack LIFO" [3, 2, 1] (toL (fillFrom [1, 2, 3 :: Int] :: Stack Int))
        , check "Queue FIFO" [1, 2, 3] (toL (fillFrom [1, 2, 3 :: Int] :: Queue Int))
        , check "Queue vacía" "" (toL (empty :: Queue Char))
        , check "insert en Queue" "abc" (toL (insert 'c' (fillFrom "ab" :: Queue Char)))
        ]
      )
    , ( "ej10 Num Fraction"
      , [ check "1/2 + 1/3" "5/6" (show (Fraction 1 2 + Fraction 1 3))
        , check "sum" True (sum [Fraction 1 2, Fraction 1 3, Fraction 1 6] == 1)
        , check "producto con literal" "2/1" (show (Fraction 1 2 * 4))
        , check "resta" "-1/6" (show (Fraction 1 3 - Fraction 1 2))
        , check "abs, signum" ("1/2", "-1/1") (show (abs (Fraction 1 (-2))), show (signum (Fraction 1 (-2))))
        ]
      )
    ]

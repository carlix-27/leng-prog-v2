import Exercises
import TestKit

main :: IO ()
main =
  runTests
    [ ( "ej1 square, average3"
      , [ checkApprox "square 3" 9 (square 3)
        , checkApprox "square (-1.5)" 2.25 (square (-1.5))
        , checkApprox "average3 1 2 6" 3 (average3 1 2 6)
        ]
      )
    , ( "ej2 absolute, sign"
      , [ check "absolute (-7)" 7 (absolute (-7))
        , check "absolute 4" 4 (absolute 4)
        , check "absolute 0" 0 (absolute 0)
        , check "sign (-3)" (-1) (sign (-3))
        , check "sign 0" 0 (sign 0)
        , check "sign 9" 1 (sign 9)
        ]
      )
    , ( "ej3 isLeapYear"
      , [ check "2024" True (isLeapYear 2024)
        , check "1900" False (isLeapYear 1900)
        , check "2000" True (isLeapYear 2000)
        , check "2023" False (isLeapYear 2023)
        ]
      )
    , ( "ej4 factorial, fib"
      , [ check "factorial 0" 1 (factorial 0)
        , check "factorial 5" 120 (factorial 5)
        , check "factorial 20" 2432902008176640000 (factorial 20)
        , check "fib 0..10" [0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55] (map fib [0 .. 10])
        ]
      )
    , ( "ej5 roots"
      , [ check "x^2 - 3x + 2" (Just (1.0, 2.0)) (roots 1 (-3) 2)
        , check "x^2 + 1" Nothing (roots 1 0 1)
        , check "x^2 - 2x + 1" (Just (1.0, 1.0)) (roots 1 (-2) 1)
        , check "2x^2 - 8" (Just (-2.0, 2.0)) (roots 2 0 (-8))
        ]
      )
    , ( "ej6 bmiCategory"
      , [ check "50kg 1.80m" "bajo peso" (bmiCategory 50 1.8)
        , check "70kg 1.75m" "normal" (bmiCategory 70 1.75)
        , check "85kg 1.75m" "sobrepeso" (bmiCategory 85 1.75)
        , check "110kg 1.70m" "obesidad" (bmiCategory 110 1.7)
        ]
      )
    , ( "ej7 tuplas"
      , [ check "swapPair" ("a", 1 :: Int) (swapPair (1 :: Int, "a"))
        , check "addVectors" (4.0, 1.0) (addVectors (1, 2) (3, -1))
        , check "first3" 'x' (first3 ('x', True, "z"))
        ]
      )
    , ( "ej8 euclid"
      , [ check "euclid 48 18" 6 (euclid 48 18)
        , check "euclid 18 48" 6 (euclid 18 48)
        , check "euclid 17 5" 1 (euclid 17 5)
        , check "euclid 7 0" 7 (euclid 7 0)
        ]
      )
    , ( "ej9 power, collatzSteps"
      , [ check "power 2 10" 1024 (power 2 10)
        , check "power 3 0" 1 (power 3 0)
        , check "power 7 13" (7 ^ (13 :: Int)) (power 7 13)
        , check "power 2 200" (2 ^ (200 :: Int)) (power 2 200)
        , check "collatzSteps 1" 0 (collatzSteps 1)
        , check "collatzSteps 6" 8 (collatzSteps 6)
        , check "collatzSteps 27" 111 (collatzSteps 27)
        ]
      )
    , ( "ej10 classifyTriangle"
      , [ check "3 3 3" "equilatero" (classifyTriangle 3 3 3)
        , check "3 3 5" "isosceles" (classifyTriangle 3 3 5)
        , check "5 3 3" "isosceles" (classifyTriangle 5 3 3)
        , check "3 4 5" "escaleno" (classifyTriangle 3 4 5)
        , check "1 2 3" "invalido" (classifyTriangle 1 2 3)
        , check "0 1 1" "invalido" (classifyTriangle 0 1 1)
        , check "-2 3 4" "invalido" (classifyTriangle (-2) 3 4)
        ]
      )
    ]

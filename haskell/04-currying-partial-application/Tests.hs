import Control.Exception (ErrorCall, evaluate, throwIO, try)
import Data.List (isInfixOf)
import Exercises
import TestKit

-- | ¿Falla `suma1 []` en ejecución? (debería: foldl1 es parcial). Si todavía
-- vale undefined, se relanza para que figure como pendiente.
suma1EmptyFails :: IO Bool
suma1EmptyFails = do
  r <- try (evaluate (suma1 ([] :: [Int]))) :: IO (Either ErrorCall Int)
  case r of
    Left e
      | "undefined" `isInfixOf` show e -> throwIO e
      | otherwise -> pure True
    Right _ -> pure False

main :: IO ()
main =
  runTests
    [ ( "ej1 secciones"
      , [ check "double 21" 42 (double 21)
        , check "increment 1" 2 (increment 1)
        , checkApprox "halve 5" 2.5 (halve 5)
        , check "isPositive" [False, False, True] (map isPositive [-1, 0, 3])
        , check "subtractFrom10 3" 7 (subtractFrom10 3)
        , check "minus10 3" (-7) (minus10 3)
        ]
      )
    , ( "ej2 aplicación parcial"
      , [ check "add5 1 2" 8 (add5 1 2)
        , check "add5 parcial dos veces" 15 ((add5 4) 6)
        , check "add100ToAll" [101, 102] (add100ToAll [1, 2])
        ]
      )
    , ( "ej3 composición"
      , [ check "sumOfOddSquares [1..5]" 35 (sumOfOddSquares [1 .. 5])
        , check "countWords" 3 (countWords "  uno dos\ttres ")
        , check "shout" "HOLA MUNDO" (shout "hola  mundo")
        ]
      )
    , ( "ej4 flip, curry, uncurry"
      , [ check "myFlip (-) 1 10" 9 (myFlip (-) 1 (10 :: Int))
        , check "myFlip (:)" "ab" (myFlip (:) "b" 'a')
        , check "myCurry fst" 'x' (myCurry fst 'x' True)
        , check "myUncurry (+)" 7 (myUncurry (+) (3, 4 :: Int))
        , check "map (myUncurry max)" [5, 9] (map (myUncurry max) [(1, 5), (9, 2 :: Int)])
        ]
      )
    , ( "ej5 suma, suma1"
      , [ check "suma [1..100]" 5050 (suma [1 .. 100 :: Int])
        , check "suma []" 0 (suma ([] :: [Int]))
        , checkApprox "suma Double" 0.75 (suma [0.25, 0.5])
        , check "suma1 [1..100]" 5050 (suma1 [1 .. 100 :: Int])
        , checkIO "suma1 [] falla" True suma1EmptyFails
        ]
      )
    , ( "ej6 applyAll, zipApply"
      , [ check "applyAll" [6, 10] (applyAll [(+ 1), (* 2)] (5 :: Int))
        , check "applyAll []" [] (applyAll ([] :: [Int -> Int]) 1)
        , check "zipApply" [2, 20, -3] (zipApply [(+ 1), (* 10), negate] [1, 2, 3 :: Int])
        ]
      )
    , ( "ej7 makeMultipliers, tabulate"
      , [ check "makeMultipliers" [10, 20, 30] (map ($ 10) (makeMultipliers [1, 2, 3]))
        , check "tabulate (^2)" [(1, 1), (2, 4), (3, 9)] (tabulate (^ (2 :: Int)) 1 3)
        , check "tabulate vacío" [] (tabulate id 5 1)
        ]
      )
    , ( "ej8 on, sortOnKey"
      , [ check "on (==) length" True (on (==) length "ab" "xy")
        , check "on compare negate" GT (on compare negate (1 :: Int) 2)
        , check "sortOnKey length" ["b", "cc", "aa", "ddd"] (sortOnKey length ["cc", "b", "ddd", "aa"])
        , check "sortOnKey snd" [(2, 'a'), (1, 'b')] (sortOnKey snd [(1 :: Int, 'b'), (2, 'a')])
        ]
      )
    , ( "ej9 countIf"
      , [ check "countIf even" 5 (countIf even [1 .. 10 :: Int])
        , check "map (countIf (> 2))" [1, 2] (map (countIf (> 2)) [[1, 5], [3, 4, 1 :: Int]])
        ]
      )
    ]

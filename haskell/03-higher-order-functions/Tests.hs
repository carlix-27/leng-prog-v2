import Exercises
import TestKit

main :: IO ()
main =
  runTests
    [ ( "ej1 applyTwice, applyN"
      , [ check "applyTwice (+3) 10" 16 (applyTwice (+ 3) (10 :: Int))
        , check "applyTwice reverse" "abc" (applyTwice reverse "abc")
        , check "applyN 5 (*2) 1" 32 (applyN 5 (* 2) (1 :: Int))
        , check "applyN 0" 'x' (applyN 0 succ 'x')
        ]
      )
    , ( "ej2 myMap, myFilter"
      , [ check "myMap (+1)" [2, 3, 4] (myMap (+ 1) [1, 2, 3 :: Int])
        , check "myMap show" ["1", "2"] (myMap show [1, 2 :: Int])
        , check "myFilter even" [2, 4] (myFilter even [1 .. 5 :: Int])
        , check "myFilter []" [] (myFilter odd ([] :: [Int]))
        ]
      )
    , ( "ej3 myFoldr, myFoldl"
      , [ check "myFoldr (-) 0 [2,5,1]" (-2) (myFoldr (-) 0 [2, 5, 1 :: Int])
        , check "myFoldl (-) 0 [2,5,1]" (-8) (myFoldl (-) 0 [2, 5, 1 :: Int])
        , check "myFoldr (:) []" [1, 2, 3] (myFoldr (:) [] [1, 2, 3 :: Int])
        , check "myFoldl con String" "cba" (myFoldl (flip (:)) "" "abc")
        ]
      )
    , ( "ej4 con folds"
      , [ check "sumF" 55 (sumF [1 .. 10])
        , check "lengthF" 4 (lengthF "hola")
        , check "reverseF" [3, 2, 1] (reverseF [1, 2, 3 :: Int])
        , check "elemF 3" True (elemF 3 [1, 2, 3 :: Int])
        , check "elemF 9" False (elemF 9 [1, 2, 3 :: Int])
        , check "maximumF" (Just 9) (maximumF [3, 9, 2 :: Int])
        , check "maximumF []" Nothing (maximumF ([] :: [Int]))
        ]
      )
    , ( "ej5 collatz"
      , [ check "collatz 6" [6, 3, 10, 5, 16, 8, 4, 2, 1] (collatz 6)
        , check "collatz 1" [1] (collatz 1)
        , check "length longCollatz" 80 (length longCollatz)
        , check "take 5 longCollatz" [7, 9, 11, 14, 15] (take 5 longCollatz)
        ]
      )
    , ( "ej6 composeAll, pipeline"
      , [ check "composeAll" 11 (composeAll [(+ 1), (* 2)] (5 :: Int))
        , check "pipeline" 12 (pipeline [(+ 1), (* 2)] (5 :: Int))
        , check "composeAll []" 'z' (composeAll [] 'z')
        , check "pipeline strings" "!!HOLA" (pipeline [map succ, reverse, ("!!" ++)] "@KNG")
        ]
      )
    , ( "ej7 zipWith, takeWhile, dropWhile"
      , [ check "myZipWith (+)" [11, 22] (myZipWith (+) [1, 2, 3] [10, 20 :: Int])
        , check "myZipWith pares" [(1, 'a'), (2, 'b')] (myZipWith (,) [1, 2 :: Int] "abc")
        , check "myTakeWhile" [1, 2] (myTakeWhile (< 3) [1, 2, 3, 1 :: Int])
        , check "myTakeWhile infinita" [1, 2, 3] (myTakeWhile (< 4) [1 :: Int ..])
        , check "myDropWhile" " mundo" (myDropWhile (/= ' ') "hola mundo")
        ]
      )
    , ( "ej8 anyF, findF"
      , [ check "anyF even [1,3,4]" True (anyF even [1, 3, 4 :: Int])
        , check "anyF even []" False (anyF even ([] :: [Int]))
        , check "anyF infinita" True (anyF (> 1000) [1 :: Int ..])
        , check "findF" (Just 12) (findF (\x -> x `mod` 4 == 0) [9, 10, 12, 16 :: Int])
        , check "findF infinita" (Just 101) (findF (> 100) [1 :: Int ..])
        , check "findF nada" Nothing (findF (> 9) [1, 2 :: Int])
        ]
      )
    , ( "ej9 partitionF, mapMaybeF"
      , [ check "partitionF even" ([2, 4], [1, 3, 5]) (partitionF even [1 .. 5 :: Int])
        , check "partitionF []" ([], []) (partitionF even ([] :: [Int]))
        , check "mapMaybeF" [10, 30] (mapMaybeF (\x -> if x > 0 then Just (x * 10) else Nothing) [1, -2, 3 :: Int])
        ]
      )
    , ( "ej10 myScanl, runningMax"
      , [ check "myScanl (+) 0" [0, 1, 3, 6] (myScanl (+) 0 [1, 2, 3 :: Int])
        , check "myScanl con []" [7] (myScanl (+) 7 ([] :: [Int]))
        , check "runningMax" [3, 3, 4, 4, 5] (runningMax [3, 1, 4, 1, 5])
        , check "runningMax []" [] (runningMax [])
        ]
      )
    ]

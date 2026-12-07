import Exercises
import TestKit

main :: IO ()
main =
  runTests
    [ ( "ej1 myLength, mySum, myLast"
      , [ check "myLength [1,2,3]" 3 (myLength [1, 2, 3 :: Int])
        , check "myLength \"\"" 0 (myLength "")
        , check "mySum [1..10]" 55 (mySum [1 .. 10])
        , check "mySum []" 0 (mySum [])
        , check "myLast [1,2,3]" (Just 3) (myLast [1, 2, 3 :: Int])
        , check "myLast []" Nothing (myLast ([] :: [Int]))
        ]
      )
    , ( "ej2 safeHead, myReverse"
      , [ check "safeHead \"hola\"" (Just 'h') (safeHead "hola")
        , check "safeHead []" Nothing (safeHead ([] :: [Int]))
        , check "myReverse [1,2,3]" [3, 2, 1] (myReverse [1, 2, 3 :: Int])
        , check "myReverse \"\"" "" (myReverse "")
        , check "myReverse grande" [100000, 99999] (take 2 (myReverse [1 .. 100000 :: Int]))
        ]
      )
    , ( "ej3 conjuntos"
      , [ check "union'" [1, 2, 3, 4] (union' [1, 2, 3] [3, 4 :: Int])
        , check "intersection" [1, 3] (intersection [1, 2, 3] [3, 1, 5 :: Int])
        , check "difference" [2] (difference [1, 2, 3] [3, 1, 5 :: Int])
        , check "symmetricDifference" [2, 5] (symmetricDifference [1, 2, 3] [3, 1, 5 :: Int])
        , check "union' con vacío" "ab" (union' "" "ab")
        ]
      )
    , ( "ej4 bases"
      , [ check "fromBase 8 [7,2,1]" 87 (fromBase 8 [7, 2, 1])
        , check "octalToDecimal [7,2,1]" 87 (octalToDecimal [7, 2, 1])
        , check "fromBase 2 [1,0,1,1]" 13 (fromBase 2 [1, 0, 1, 1])
        , check "fromBase 10 [3,2,1]" 123 (fromBase 10 [3, 2, 1])
        , check "hexToDecimal [15,15]" 255 (hexToDecimal [15, 15])
        , check "fromBase 5 []" 0 (fromBase 5 [])
        ]
      )
    , ( "ej5 insertSorted, insertionSort"
      , [ check "insertSorted 3" [1, 2, 3, 5, 7] (insertSorted 3 [1, 2, 5, 7 :: Int])
        , check "insertSorted al final" [1, 2, 9] (insertSorted 9 [1, 2 :: Int])
        , check "insertSorted en vacía" "x" (insertSorted 'x' "")
        , check "insertionSort" [1, 1, 2, 3, 4, 5, 9] (insertionSort [3, 1, 4, 1, 5, 9, 2 :: Int])
        , check "insertionSort strings" ["ana", "beto", "carla"] (insertionSort ["carla", "ana", "beto"])
        ]
      )
    , ( "ej6 merge, mergeSort"
      , [ check "merge" [1, 1, 2, 2, 3, 4, 7, 8] (merge [1, 3, 4, 7] [1, 2, 2, 8 :: Int])
        , check "merge con vacía" [1, 2] (merge [] [1, 2 :: Int])
        , check "mergeSort" [1, 1, 2, 3, 4, 5, 6, 9] (mergeSort [3, 1, 4, 1, 5, 9, 2, 6 :: Int])
        , check "mergeSort []" [] (mergeSort ([] :: [Int]))
        ]
      )
    , ( "ej7 fibList"
      , [ check "fibList 6" [0, 1, 1, 2, 3, 5, 8] (fibList 6)
        , check "fibList 0" [0] (fibList 0)
        , check "last (fibList 90)" 2880067194370816120 (last (fibList 90))
        ]
      )
    , ( "ej8 comprensiones"
      , [ check "length triples" 1000 (length triples)
        , check "take 2 triples" [[1, 1, 1], [1, 1, 2]] (take 2 triples)
        , check "rightTriangles" [[3, 4, 5], [4, 3, 5], [6, 8, 10], [8, 6, 10]] rightTriangles
        , check "perimeter24" [[6, 8, 10], [8, 6, 10]] perimeter24
        ]
      )
    , ( "ej9 rotate"
      , [ check "rotate 3" "defghijklmnopabc" (rotate 3 "abcdefghijklmnop")
        , check "rotate 0" "abc" (rotate 0 "abc")
        , check "rotate 4 de 3" "bca" (rotate 4 "abc")
        , check "rotate en vacía" "" (rotate 5 "")
        ]
      )
    , ( "ej10 compress, decompress"
      , [ check "compress" [('a', 3), ('b', 1), ('c', 2), ('a', 2)] (compress "aaabccaa")
        , check "compress []" [] (compress ([] :: [Int]))
        , check "decompress" "aaabccaa" (decompress [('a', 3), ('b', 1), ('c', 2), ('a', 2)])
        , check "ida y vuelta" [1, 1, 2, 3, 3, 3] (decompress (compress [1, 1, 2, 3, 3, 3 :: Int]))
        ]
      )
    , ( "ej11 subsets, quicksort"
      , [ check "subsets [1,2]" [[], [2], [1], [1, 2]] (subsets [1, 2 :: Int])
        , check "subsets []" [[]] (subsets ([] :: [Int]))
        , check "length (subsets [1..10])" 1024 (length (subsets [1 .. 10 :: Int]))
        , check "quicksort" [1, 1, 2, 3, 4, 5, 9] (quicksort [3, 1, 4, 1, 5, 9, 2 :: Int])
        , check "quicksort repetidos" "aabbc" (quicksort "babca")
        ]
      )
    ]

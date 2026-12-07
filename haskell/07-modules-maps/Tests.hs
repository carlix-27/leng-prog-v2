import Caesar (decrypt, encrypt)
import qualified Data.Map as Map
import Distances (chebyshev, euclidean, manhattan)
import Exercises
import Inventory
import TestKit

inventory :: Inventory
inventory = addItem "yerba" 2 (addItem "mate" 3 (addItem "yerba" 5 emptyInventory))

main :: IO ()
main =
  runTests
    [ ( "ej1 wordFrequencies"
      , [ check "ejemplo de la guía" [("aa", 3), ("ab", 2), ("bb", 1), ("cc", 1)] (wordFrequencies "ab aa bb aa cc ab aa")
        , check "vacío" [] (wordFrequencies "   ")
        ]
      )
    , ( "ej2 isSublist"
      , [ check "[2,3] en [1..5]" True (isSublist [2, 3] [1 .. 5 :: Int])
        , check "[1,3] en [1..5]" False (isSublist [1, 3] [1 .. 5 :: Int])
        , check "\"ove\" en \"Beethoven\"" True (isSublist "ove" "Beethoven")
        , check "[] en cualquiera" True (isSublist [] "abc")
        , check "más larga" False (isSublist "abcd" "abc")
        ]
      )
    , ( "ej3 Caesar"
      , [ check "casa con 1" "dbtb" (encrypt 1 "casa")
        , check "paz con 3" "sdc" (encrypt 3 "paz")
        , check "paz con 2 (el ejemplo de la guía)" "rcb" (encrypt 2 "paz")
        , check "mayúsculas y otros" "Krod, Pxqgr!" (encrypt 3 "Hola, Mundo!")
        , check "ñ queda igual" "dñr" (encrypt 3 "año")
        , check "desplazamiento negativo" "xyz" (encrypt (-3) "abc")
        , check "más de 26" "bcd" (encrypt 27 "abc")
        , check "decrypt" "Hola, Mundo!" (decrypt 3 "Krod, Pxqgr!")
        , check "ida y vuelta" "Zapato Zz" (decrypt 13 (encrypt 13 "Zapato Zz"))
        ]
      )
    , ( "ej4 Distances"
      , [ checkApprox "euclidean" 5 (euclidean (0, 0) (3, 4))
        , checkApprox "manhattan" 7 (manhattan (0, 0) (3, -4))
        , checkApprox "chebyshev" 4 (chebyshev (1, 1) (4, -3))
        , checkApprox "mismo punto" 0 (euclidean (2, 2) (2, 2))
        ]
      )
    , ( "ej5 wordCount, mostFrequent"
      , [ check "wordCount" (Map.fromList [("a", 3), ("b", 2), ("c", 1)]) (wordCount "a b a c b a")
        , check "mostFrequent 2" [("a", 3), ("b", 2)] (mostFrequent 2 "a b a c b a")
        , check "empates alfabéticos" [("x", 2), ("y", 2), ("w", 1)] (mostFrequent 3 "y x w y x")
        ]
      )
    , ( "ej6 averages"
      , [ check "averages" (Map.fromList [("ana", 7.5), ("leo", 4.0)]) (averages [("ana", 8), ("leo", 4), ("ana", 7)])
        , check "vacío" Map.empty (averages [])
        ]
      )
    , ( "ej7 invertMap"
      , [ check "invertMap" (Map.fromList [(7, ["ana", "bea"]), (9, ["leo"])]) (invertMap (Map.fromList [("ana", 7 :: Int), ("leo", 9), ("bea", 7)]))
        ]
      )
    , ( "ej8 groupByKey"
      , [ check "por longitud" (Map.fromList [(1, ["b"]), (2, ["aa", "cc"])]) (groupByKey length ["aa", "b", "cc"])
        , check "por paridad, en orden" (Map.fromList [(False, [1, 3, 5]), (True, [2, 4])]) (groupByKey even [1 .. 5 :: Int])
        ]
      )
    , ( "ej9 Inventory"
      , [ check "items" [("mate", 3), ("yerba", 7)] (items inventory)
        , check "stock" (7, 0) (stock "yerba" inventory, stock "termo" inventory)
        , check "addItem 0 no cambia" [("mate", 3), ("yerba", 7)] (items (addItem "termo" 0 inventory))
        , check "removeItem" (Right [("mate", 1), ("yerba", 7)]) (items <$> removeItem "mate" 2 inventory)
        , check "removeItem hasta 0 saca" (Right [("yerba", 7)]) (items <$> removeItem "mate" 3 inventory)
        , check "removeItem inexistente" (Left "no hay termo") (items <$> removeItem "termo" 1 inventory)
        , check "removeItem insuficiente" (Left "stock insuficiente de mate: hay 3") (items <$> removeItem "mate" 5 inventory)
        , check "totalUnits" 10 (totalUnits inventory)
        ]
      )
    , ( "ej10 mergeStocks, lowStock"
      , [ check "mergeStocks" (Map.fromList [("a", 5), ("b", 2), ("c", 1)]) (mergeStocks (Map.fromList [("a", 2), ("b", 2)]) (Map.fromList [("a", 3), ("c", 1)]))
        , check "lowStock 3" ["b", "c"] (lowStock 3 (Map.fromList [("a", 5), ("b", 2), ("c", 1)]))
        ]
      )
    ]

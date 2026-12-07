import Exercises
import TestKit

books :: [Book]
books =
  [ Book "Rayuela" "Cortazar" 1963
  , Book "Ficciones" "Borges" 1944
  , Book "Bestiario" "Cortazar" 1951
  ]

library :: Books
library =
  addEntry (Entry "Borges" "Ficciones" 200) $
    addEntry (Entry "Cortazar" "Bestiario" 150) $
      addEntry (Entry "Cortazar" "Rayuela" 600) noBooks

bag :: Bag Char
bag = foldr addBag emptyBag "banana"

main :: IO ()
main =
  runTests
    [ ( "ej1 Shape"
      , [ checkApprox "area Circle 1" pi (area (Circle 1))
        , checkApprox "area Rectangle 2 3" 6 (area (Rectangle 2 3))
        , checkApprox "area Triangle 3 4 5" 6 (area (Triangle 3 4 5))
        , checkApprox "perimeter Circle 1" (2 * pi) (perimeter (Circle 1))
        , checkApprox "perimeter Rectangle 2 3" 10 (perimeter (Rectangle 2 3))
        , checkApprox "perimeter Triangle 3 4 5" 12 (perimeter (Triangle 3 4 5))
        ]
      )
    , ( "ej2 Weekday"
      , [ check "isWeekend" [False, False, False, False, False, True, True] (map isWeekend [minBound .. maxBound])
        , check "nextDay Monday" Tuesday (nextDay Monday)
        , check "nextDay Sunday" Monday (nextDay Sunday)
        ]
      )
    , ( "ej3 records"
      , [ check "titlesBy Cortazar" ["Rayuela", "Bestiario"] (titlesBy "Cortazar" books)
        , check "publishedBefore 1960" ["Ficciones", "Bestiario"] (map title (publishedBefore 1960 books))
        , check "renameAuthor" ["Julio Cortazar", "Borges", "Julio Cortazar"] (map author (renameAuthor "Cortazar" "Julio Cortazar" books))
        , check "renameAuthor no toca el resto" [1963, 1944, 1951] (map year (renameAuthor "Cortazar" "X" books))
        ]
      )
    , ( "ej4 Maybe, Either"
      , [ check "safeDiv 7 2" (Right 3) (safeDiv 7 2)
        , check "safeDiv 1 0" (Left "division por cero") (safeDiv 1 0)
        , check "lookupAge ana" (Just 30) (lookupAge "ana" [("leo", 5), ("ana", 30)])
        , check "lookupAge nadie" Nothing (lookupAge "x" [("leo", 5)])
        , check "parseAge \"42\"" (Right 42) (parseAge "42")
        , check "parseAge \"abc\"" (Left "no es un numero: abc") (parseAge "abc")
        , check "parseAge \"200\"" (Left "edad fuera de rango: 200") (parseAge "200")
        , check "parseAge \"-1\"" (Left "edad fuera de rango: -1") (parseAge "-1")
        ]
      )
    , ( "ej5 BT"
      , [ check "insert 2 (singleton 4)" (BT 4 (BT 2 Nil Nil) Nil) (insert 2 (singleton (4 :: Int)))
        , check "insert 6 ..." (BT 4 (BT 2 Nil Nil) (BT 6 Nil Nil)) (insert 6 (insert 2 (singleton (4 :: Int))))
        , check "fromList [2,4,6]" (BT 2 Nil (BT 4 Nil (BT 6 Nil Nil))) (fromList [2, 4, 6 :: Int])
        , check "toList (fromList [4,2,1])" [1, 2, 4] (toList (fromList [4, 2, 1 :: Int]))
        , check "left" (Just (BT 2 Nil Nil)) (left (fromList [4, 2 :: Int]))
        , check "right Nil" Nothing (right (Nil :: BT Int))
        , check "size con repetidos" 7 (size (fromList [4, 2, 6, 1, 3, 5, 7, 4 :: Int]))
        , check "height balanceado" 3 (height (fromList [4, 2, 6, 1, 3, 5, 7 :: Int]))
        , check "height degenerado" 4 (height (fromList [1, 2, 3, 4 :: Int]))
        , check "member" (True, False) (member 5 (fromList [4, 2, 6, 5 :: Int]), member 9 (fromList [4, 2 :: Int]))
        ]
      )
    , ( "ej6 Stack"
      , [ check "push y top" (Just 'b') (top (push 'b' (push 'a' newStack)))
        , check "pop" (Just ('b', Stack "a")) (pop (push 'b' (push 'a' newStack)))
        , check "pop vacía" Nothing (pop (newStack :: Stack Int))
        , check "isEmptyStack" (True, False) (isEmptyStack (newStack :: Stack Int), isEmptyStack (push 1 (newStack :: Stack Int)))
        ]
      )
    , ( "ej7 Set"
      , [ check "add sin repetidos" [1, 2, 3] (setToList (add 2 (add 3 (add 2 (add 1 emptySet)))) :: [Int])
        , check "isIn" (True, False) (isIn 3 (add 3 emptySet :: Set Int), isIn 4 (add 3 emptySet :: Set Int))
        , check "delete" [1, 3] (setToList (delete 2 (add 3 (add 2 (add 1 emptySet)))) :: [Int])
        , check "isEmpty" (True, False) (isEmpty (emptySet :: Set Int), isEmpty (add 'x' emptySet))
        , check "choose vacío" Nothing (choose (emptySet :: Set Int))
        , checkTrue "choose pertenece" (maybe False (`isIn` s) (choose s))
        ]
      )
    , ( "ej8 Bag"
      , [ check "multiplicity" (3, 2, 1, 0) (multiplicity 'a' bag, multiplicity 'n' bag, multiplicity 'b' bag, multiplicity 'z' bag)
        , check "bagSize" 6 (bagSize bag)
        , check "deleteOne" 2 (multiplicity 'a' (deleteOne 'a' bag))
        , check "deleteOne hasta 0" 0 (multiplicity 'b' (deleteOne 'b' bag))
        , check "deleteAll" (0, 3) (multiplicity 'a' (deleteAll 'a' bag), bagSize (deleteAll 'a' bag))
        , check "isEmptyBag" (True, False) (isEmptyBag (deleteOne 'x' (addBag 'x' emptyBag)), isEmptyBag bag)
        , check "chooseBag vacío" Nothing (chooseBag (emptyBag :: Bag Int))
        , checkTrue "chooseBag pertenece" (maybe False (\c -> multiplicity c bag > 0) (chooseBag bag))
        ]
      )
    , ( "ej9 Books"
      , [ check "showBooks" "Rayuela - Cortazar (600 pags)\nBestiario - Cortazar (150 pags)\nFicciones - Borges (200 pags)" (showBooks library)
        , check "showAuthor" "Ficciones - Borges (200 pags)" (showAuthor "Borges" library)
        , check "showAuthor nadie" "" (showAuthor "Sabato" library)
        , check "deleteEntry" "Rayuela - Cortazar (600 pags)\nFicciones - Borges (200 pags)" (showBooks (deleteEntry "Bestiario" library))
        , check "showBooks vacío" "" (showBooks noBooks)
        ]
      )
    , ( "ej10 Expr"
      , [ check "eval" (Right 7) (eval (Add (Lit 1) (Mul (Lit 2) (Lit 3))))
        , check "eval Div" (Right (-4)) (eval (Div (Neg (Lit 8)) (Lit 2)))
        , check "eval division por cero" (Left "division por cero") (eval (Add (Lit 1) (Div (Lit 5) (Sub (Lit 2) (Lit 2)))))
        , check "render" "(1 + (2 * 3))" (render (Add (Lit 1) (Mul (Lit 2) (Lit 3))))
        , check "render Neg y Div" "(-8 / (4 - 2))" (render (Div (Neg (Lit 8)) (Sub (Lit 4) (Lit 2))))
        , check "simplify suma y producto" (Lit 7) (simplify (Add (Lit 0) (Mul (Lit 1) (Lit 7))))
        , check "simplify cero" (Lit 0) (simplify (Mul (Add (Lit 1) (Lit 2)) (Lit 0)))
        , check "simplify de abajo arriba" (Mul (Lit 5) (Lit 2)) (simplify (Mul (Add (Lit 5) (Lit 0)) (Sub (Lit 2) (Lit 0))))
        , check "simplify doble negación" (Lit 3) (simplify (Neg (Neg (Lit 3))))
        , check "simplify no cambia" (Add (Lit 2) (Lit 3)) (simplify (Add (Lit 2) (Lit 3)))
        ]
      )
    ]
  where
    s = add 'q' (add 'p' emptySet)

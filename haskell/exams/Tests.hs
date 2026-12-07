import qualified Data.Map as Map
import Exam1
import Exam2
import Exam3
import System.Directory (createDirectoryIfMissing, getTemporaryDirectory)
import System.FilePath ((</>))
import TestKit

grades :: [Grade]
grades =
  validGrades
    [ "ana;Haskell;8"
    , "leo;Rust;3"
    , "ana;Rust;7"
    , "bea;C;10"
    , "leo;C;9"
    , "bea;Prolog;7"
    , "mal formada"
    , "zoe;Rust;11"
    ]

expr :: Expr
expr = Let "x" (Add (Num 2) (Num 3)) (Mul (Var "x") (Var "y"))

main :: IO ()
main = do
  tmp <- getTemporaryDirectory
  let dir = tmp </> "leng-prog-haskell-exams"
      txFile = dir </> "movimientos.txt"
  createDirectoryIfMissing True dir
  writeFile txFile "dep ana 1000\n\ndep beto 50\ntra ana beto 30\nret beto 500\nfoo bar\nret ana x\ndep ana 100\n"
  runTests
    [ ( "exam1 ej1 parseGrade"
      , [ check "válida" (Right (Grade "ana" "Haskell" 8)) (parseGrade "ana;Haskell;8")
        , check "campos" (Left "campos incorrectos: ana;8") (parseGrade "ana;8")
        , check "nota fuera de rango" (Left "nota invalida: 11") (parseGrade "zoe;Rust;11")
        , check "nota no numérica" (Left "nota invalida: diez") (parseGrade "zoe;Rust;diez")
        , check "validGrades" 6 (length grades)
        ]
      )
    , ( "exam1 ej2 averageByStudent"
      , [ check "promedios" (Map.fromList [("ana", 7.5), ("bea", 8.5), ("leo", 6.0)]) (averageByStudent grades)
        ]
      )
    , ( "exam1 ej3 longestPassingStreak"
      , [ check "ejemplo" 3 (longestPassingStreak [2, 5, 6, 3, 7, 8, 9, 1])
        , check "todas" 3 (longestPassingStreak [4, 4, 4])
        , check "ninguna" 0 (longestPassingStreak [1, 2])
        , check "vacía" 0 (longestPassingStreak [])
        ]
      )
    , ( "exam1 ej4 status"
      , [ check "promociona" Promoted (status [7, 10, 8])
        , check "regular" Regular (status [7, 4])
        , check "libre" Free (status [8, 2])
        , check "sin notas" Free (status [])
        ]
      )
    , ( "exam1 ej5 report"
      , [ check "report" ["ana: 7.50 (Promoted)", "bea: 8.50 (Promoted)", "leo: 6.00 (Free)"] (report grades)
        , check "vacío" [] (report [])
        ]
      )
    , ( "exam2 ej1 show"
      , [ check "show" "let x = (2 + 3) in (x * y)" (show expr)
        , check "show Num" "-4" (show (Num (-4)))
        ]
      )
    , ( "exam2 ej2 eval"
      , [ check "con y = 4" (Right 20) (eval (Map.fromList [("y", 4)]) expr)
        , check "sin y" (Left "variable no definida: y") (eval Map.empty expr)
        , check "let tapa" (Right 7) (eval (Map.fromList [("x", 100)]) (Let "x" (Num 3) (Add (Var "x") (Num 4))))
        , check "el let no se escapa" (Left "variable no definida: x") (eval Map.empty (Add (Let "x" (Num 1) (Var "x")) (Var "x")))
        ]
      )
    , ( "exam2 ej3 freeVars"
      , [ check "freeVars expr" ["y"] (freeVars expr)
        , check "ejemplo" ["y", "z"] (freeVars (Let "x" (Var "y") (Add (Var "x") (Var "z"))))
        , check "sin repetidos" ["a", "b"] (freeVars (Add (Var "b") (Mul (Var "a") (Var "b"))))
        , check "x libre en e1" ["x"] (freeVars (Let "x" (Var "x") (Var "x")))
        ]
      )
    , ( "exam2 ej4 simplify"
      , [ check "constantes" (Num 11) (simplify (Add (Num 2) (Mul (Num 3) (Num 3))))
        , check "neutros" (Var "a") (simplify (Mul (Num 1) (Add (Var "a") (Num 0))))
        , check "cero" (Num 0) (simplify (Mul (Var "a") (Add (Num 0) (Num 0))))
        , check "let" (Let "x" (Num 5) (Var "x")) (simplify (Let "x" (Add (Num 2) (Num 3)) (Mul (Var "x") (Num 1))))
        , check "no cambia" (Add (Var "a") (Var "b")) (simplify (Add (Var "a") (Var "b")))
        ]
      )
    , ( "exam2 ej5 substitute"
      , [ check "simple" (Add (Num 1) (Num 1)) (substitute "x" (Num 1) (Add (Var "x") (Var "x")))
        , check "respeta el let" (Let "y" (Num 9) (Mul (Var "y") (Var "y"))) (substitute "y" (Num 9) (Let "y" (Var "y") (Mul (Var "y") (Var "y"))))
        , check "entra al let" (Let "x" (Num 2) (Add (Var "x") (Num 7))) (substitute "z" (Num 7) (Let "x" (Num 2) (Add (Var "x") (Var "z"))))
        ]
      )
    , ( "exam3 ej1 parseTx"
      , [ check "dep" (Right (Deposit "ana" 100)) (parseTx "dep ana 100")
        , check "tra" (Right (Transfer "ana" "beto" 30)) (parseTx "  tra ana beto 30 ")
        , check "monto" (Left "monto invalido: -5") (parseTx "ret ana -5")
        , check "forma" (Left "transaccion invalida: dep ana") (parseTx "dep ana")
        ]
      )
    , ( "exam3 ej2 applyTx"
      , [ check "depósito nuevo" (Right (Map.fromList [("ana", 10)])) (applyTx Map.empty (Deposit "ana" 10))
        , check "extracción" (Right (Map.fromList [("ana", 4)])) (applyTx (Map.fromList [("ana", 10)]) (Withdraw "ana" 6))
        , check "sin saldo" (Left "saldo insuficiente: ana") (applyTx (Map.fromList [("ana", 10)]) (Withdraw "ana" 11))
        , check "transferencia" (Right (Map.fromList [("ana", 7), ("beto", 3)])) (applyTx (Map.fromList [("ana", 10)]) (Transfer "ana" "beto" 3))
        , check "transferencia sin cuenta" (Left "saldo insuficiente: zoe") (applyTx Map.empty (Transfer "zoe" "ana" 1))
        ]
      )
    , ( "exam3 ej3 runAll"
      , [ check "runAll" (Map.fromList [("ana", 5), ("beto", 2)], ["saldo insuficiente: beto"]) (runAll [Deposit "ana" 7, Transfer "ana" "beto" 2, Withdraw "beto" 3])
        , check "vacío" (Map.empty, []) (runAll [])
        ]
      )
    , ( "exam3 ej4 Money"
      , [ check "millones" "$1.234.567" (show (Money 1234567))
        , check "negativo" "-$1.500" (show (Money (-1500)))
        , check "chico" "$50" (show (Money 50))
        , check "cero" "$0" (show (Money 0))
        , check "miles exactos" "$100.000" (show (Money 100000))
        ]
      )
    , ( "exam3 ej5 processFile"
      , [ checkIO
            "informe"
            ["linea 6: transaccion invalida: foo bar", "linea 7: monto invalido: x", "saldo insuficiente: beto", "ana: $1.070", "beto: $80"]
            (processFile txFile)
        ]
      )
    ]

module Main where

import Control.Monad (forM_, unless)
import Data.List (intercalate)
import System.Environment (getArgs)
import Domain
import Model.Matches
import Scoring.Rules
import Standings.Table
import Corrections.Reports
import Press.Bulletin

plantel :: [Equipo]
plantel = ["Norte","Sur","Rio","Faro"]

fecha :: [Partido]
fecha = [Partido 101 "Sur" "Norte" (Jugado (Marcador 2 0)), Partido 102 "Rio" "Sur" (Jugado (Marcador 1 1)),
         Partido 103 "Norte" "Rio" (Jugado (Marcador 3 2)), Partido 104 "Faro" "Norte" Pendiente]

igual :: (Show a, Eq a) => String -> a -> a -> IO ()
igual caso esperado obtenido = unless (esperado == obtenido) $
  fail (caso ++ "\nEsperado: " ++ show esperado ++ "\nObtenido: " ++ show obtenido)

modelo :: IO ()
modelo = do
  let p = Partido 105 "Sur" "Faro" Pendiente
      m = Marcador 0 0
  igual "Alta" (Right p) (programar plantel fecha 105 "Sur" "Faro")
  igual "Cierre" (Right (p { estado = Jugado m })) (cerrar p m)
  igual "Segundo cierre" (Left YaJugado) (cerrar (p { estado = Jugado m }) (Marcador 1 0))
  forM_ [("X","X",MismoEquipo),("Sur","X",EquipoDesconocido),("Sur","Rio",IdDuplicado)] $
    \(a,b,e) -> igual "Validacion" (Left e) (programar plantel fecha 101 a b)

puntaje :: IO ()
puntaje = do
  forM_ [(3,2,(3,0),(4,1)),(0,2,(0,3),(0,4)),(2,2,(1,1),(2,2)),(0,0,(1,1),(1,1))] $
    \(a,b,c,d) -> do
      igual "Clasica" c (puntos Clasica (Marcador a b))
      igual "Bonus" d (puntos (ConBonus 2) (Marcador a b))
  igual "Umbral configurable" (1,1) (puntos (ConBonus 3) (Marcador 2 2))

posiciones :: IO ()
posiciones = do
  esperadas <- lines <$> readFile "cases/classic.tsv"
  let linea f = intercalate "\t" (equipo f : map show [pj f, gf f, gc f, pts f])
  igual "Fecha completa" esperadas (map linea (tabla plantel fecha Clasica))
  igual "Plantel vacio" [] (tabla [] [] Clasica)
  igual "Bonus" [5,4,2,0] (map pts (tabla plantel fecha (ConBonus 2)))
  let nombres = map (:[]) "HGFEDCBA"
      partidos = [Partido 1 "A" "D" (Jugado (Marcador 2 1)), Partido 2 "B" "E" (Jugado (Marcador 1 0)),
                  Partido 3 "C" "F" (Jugado (Marcador 3 0))]
  igual "Desempates" (map (:[]) "CABGHDEF") (map equipo (tabla nombres partidos Clasica))

revision :: IO ()
revision = do
  let m = Marcador 0 2
  igual "Vacio" (Right fecha) (rectificar fecha [])
  igual "Pendiente" (Left (1,SinResultado)) (rectificar fecha [(101,m),(104,m),(999,m)])
  igual "Desconocido" (Left (0,IdDesconocido)) (rectificar fecha [(999,m)])
  let nueva = [if identificador p == 101 then p { estado = Jugado m } else p | p <- fecha]
  igual "Ultima correccion" (Right nueva) (rectificar fecha [(101,Marcador 1 0),(101,m)])

prensa :: IO ()
prensa = do
  igual "Existe" (Just (fecha !! 3)) (buscar fecha 104)
  igual "Ausente" Nothing (buscar fecha 999)
  let filas = [Fila "Rio" 2 3 4 1]
  igual "Sin cupo" [] (boletin filas 0)
  igual "Cupo mayor" ["1. Rio | 1 pts | DG -1"] (boletin filas 3)
  case rectificar fecha [(101,Marcador 0 2)] of
    Left err -> fail (show err)
    Right nueva -> igual "Portada rectificada" ["1. Norte | 6 pts | DG 3","2. Rio | 1 pts | DG -1"]
                         (boletin (tabla plantel nueva Clasica) 2)

main :: IO ()
main = do
  args <- getArgs
  let grupos = [("modelo",modelo),("puntaje",puntaje),("tabla",posiciones),("revision",revision),("prensa",prensa)]
  elegidos <- case args of
    [] -> pure grupos
    [nombre] | Just accion <- lookup nombre grupos -> pure [(nombre,accion)]
    _ -> fail "Elegí modelo, puntaje, tabla, revision o prensa"
  forM_ elegidos $ \(nombre,accion) -> accion >> putStrLn ("OK " ++ nombre)

module Repaso where

import Data.Map.Strict (Map)
import qualified Data.Map.Strict as Map
import Text.Read (readMaybe)

data Entrega = Entrega { curso :: String, puntos :: Int } deriving (Eq, Show)
data Arbol a = Vacio | Nodo (Arbol a) a (Arbol a) deriving (Eq, Show)

primerPar :: [Int] -> Maybe Int
primerPar = error "Resolver H2"

tramos :: Eq a => [a] -> [(a, Int)]
tramos = error "Resolver H3"

expandir :: [(a, Int)] -> [a]
expandir = error "Resolver H3"

promedios :: [Entrega] -> Map String Double
promedios = error "Resolver H4"

insertar :: Ord a => a -> Arbol a -> Arbol a
insertar = error "Resolver H5"

enOrden :: Arbol a -> [a]
enOrden = error "Resolver H5"

minimo :: Arbol a -> Maybe a
minimo = error "Resolver H5"

dobleLeido :: String -> Either String Integer
dobleLeido = error "Resolver H6"

pedirDoble :: IO ()
pedirDoble = error "Resolver H6"

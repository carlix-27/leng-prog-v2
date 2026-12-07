-- | Solución de referencia: distancias en el plano.
module Distances (Point, euclidean, manhattan, chebyshev) where

type Point = (Double, Double)

euclidean :: Point -> Point -> Double
euclidean (x1, y1) (x2, y2) = sqrt ((x1 - x2) ^ (2 :: Int) + (y1 - y2) ^ (2 :: Int))

manhattan :: Point -> Point -> Double
manhattan (x1, y1) (x2, y2) = abs (x1 - x2) + abs (y1 - y2)

chebyshev :: Point -> Point -> Double
chebyshev (x1, y1) (x2, y2) = max (abs (x1 - x2)) (abs (y1 - y2))

-- | ── Ejercicio 4 ★★ ── **Distancias en el plano** (Guía 10, ej. 4).
--
-- - Euclídea: √((x1−x2)² + (y1−y2)²)
-- - Manhattan: |x1−x2| + |y1−y2| (las cuadras de una ciudad)
-- - Chebyshev: max(|x1−x2|, |y1−y2|) (las jugadas de un rey de ajedrez)
module Distances (Point, euclidean, manhattan, chebyshev) where

type Point = (Double, Double)

euclidean :: Point -> Point -> Double
euclidean = undefined

manhattan :: Point -> Point -> Double
manhattan = undefined

chebyshev :: Point -> Point -> Double
chebyshev = undefined

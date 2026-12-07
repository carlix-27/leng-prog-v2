-- | # 01 · Fundamentos
--
-- Expresiones, funciones, tipos, condicionales, guardas, @where@/@let@,
-- pattern matching y tuplas. Reemplazá cada @undefined@ por tu solución.
--
-- > stack exec -- runghc -i.. Tests.hs        -- todas las pruebas
-- > stack exec -- runghc -i.. Tests.hs ej3    -- sólo el ejercicio 3
module Exercises where

-- ── Ejercicio 1 ★ ──────────────────────────────────────────────────────────
-- | El cuadrado de un número.
square :: Double -> Double
square = x * x 

-- | El promedio de tres números.
average3 :: Double -> Double -> Double -> Double
average3 x y z = (x+y+z)/3

-- ── Ejercicio 2 ★ ──────────────────────────────────────────────────────────
-- | Valor absoluto **con @if@** (sin usar @abs@).
absolute :: Int -> Int
absolute x
    | x < 0: -x 
    | otherwise: x  

absoluteif :: Int -> Int 
absoluteif x: if x < 0 then -x else x 

-- | -1, 0 o 1 según el signo, **con guardas**.
sign :: Int -> Int
sign x 
    | x < 0: -1
    | x > 0: 1
    | otherwise: 0 

-- ── Ejercicio 3 ★ ──────────────────────────────────────────────────────────
-- | Bisiesto: divisible por 4 y no por 100, o divisible por 400.
isLeapYear :: Int -> Bool
isLeapYear = undefined

-- ── Ejercicio 4 ★ ──────────────────────────────────────────────────────────
-- | Factorial con **pattern matching** (un caso para 0 y otro general).
factorial :: Integer -> Integer
factorial 0 = 1
factorial n 
    | n < 0: error "Negative"
    | otherwise: n * factorial n-1

-- | Fibonacci: @fib 0 = 0@, @fib 1 = 1@.
fib :: Int -> Integer
fib 0 = 0
fib 1 = 1
fib n = fib n-1 + fib n-2

-- ── Ejercicio 5 ★★ ─────────────────────────────────────────────────────────
-- | **Ecuación cuadrática** (clase Haskell-Introduction): las raíces reales de
-- @a*x^2 + b*x + c@, primero la menor (con @a > 0@). Sin raíces reales,
-- 'Nothing'. Usá @where@ para el discriminante.
--
-- > roots 1 (-3) 2 == Just (1.0, 2.0)
roots :: Double -> Double -> Double -> Maybe (Double, Double)
roots = undefined

-- ── Ejercicio 6 ★★ ─────────────────────────────────────────────────────────
-- | Índice de masa corporal = peso / altura². Con guardas y @where@:
-- menos de 18.5 → "bajo peso"; menos de 25 → "normal";
-- menos de 30 → "sobrepeso"; si no → "obesidad".
bmiCategory :: Double -> Double -> String
bmiCategory weight height = undefined

-- ── Ejercicio 7 ★★ ─────────────────────────────────────────────────────────
-- | Tuplas y pattern matching sobre ellas.
swapPair :: (a, b) -> (b, a)
swapPair = undefined

addVectors :: (Double, Double) -> (Double, Double) -> (Double, Double)
addVectors = undefined

-- | El primer componente de una terna (no existe @fst@ para ternas).
first3 :: (a, b, c) -> a
first3 = undefined

-- ── Ejercicio 8 ★★ ─────────────────────────────────────────────────────────
-- | Máximo común divisor por el **algoritmo de Euclides** (Guía 8, ej. 8).
-- Sin usar @gcd@.
euclid :: Int -> Int -> Int
euclid = undefined

-- ── Ejercicio 9 ★★★ ────────────────────────────────────────────────────────
-- | Potencia rápida: @x^0 = 1@; si @n@ es par, @x^n = (x^(n/2))^2@; si es
-- impar, @x * x^(n-1)@. Calculá la mitad **una sola vez** con @where@ o @let@.
power :: Integer -> Int -> Integer
power = undefined

-- | Cantidad de pasos de Collatz hasta llegar a 1: si @n@ es par, @n/2@; si
-- es impar, @3n+1@. @collatzSteps 1 == 0@, @collatzSteps 6 == 8@.
collatzSteps :: Int -> Int
collatzSteps = undefined

-- ── Ejercicio 10 ★★★ ───────────────────────────────────────────────────────
-- | Clasificá un triángulo por sus lados: "invalido" (algún lado no
-- positivo, o no cumple la desigualdad triangular estricta), "equilatero",
-- "isosceles" o "escaleno".
classifyTriangle :: Int -> Int -> Int -> String
classifyTriangle = undefined

-- | Solución de referencia: código de César.
module Caesar (encrypt, decrypt) where

import Data.Char (chr, isAsciiLower, isAsciiUpper, ord)

encrypt :: Int -> String -> String
encrypt n = map (shiftChar n)

decrypt :: Int -> String -> String
decrypt n = encrypt (negate n)

-- No se exporta: es un detalle de implementación.
shiftChar :: Int -> Char -> Char
shiftChar n c
  | isAsciiLower c = rotate 'a'
  | isAsciiUpper c = rotate 'A'
  | otherwise = c
  where
    -- `mod` de Haskell siempre da un resultado no negativo con divisor
    -- positivo, así que también funciona con n negativo.
    rotate base = chr (ord base + (ord c - ord base + n) `mod` 26)

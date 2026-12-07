-- | ── Ejercicio 3 ★★ ── **Código de César** (Guía 10, ej. 3).
--
-- Desplazá cada letra @n@ lugares en el alfabeto inglés, dando la vuelta:
-- @encrypt 1 "casa" == "dbtb"@ y @encrypt 3 "paz" == "sdc"@. Las mayúsculas
-- siguen siendo mayúsculas y lo que no es letra (espacios, @ñ@, signos)
-- queda igual. @n@ puede ser negativo o mayor que 26.
--
-- La guía dice que "paz" con 3 da "rcb", pero eso corresponde a un
-- desplazamiento de 2.
--
-- La lista de exportación decide qué ve quien importa el módulo. Escribí la
-- función auxiliar @shiftChar@ y **no** la exportes.
module Caesar (encrypt, decrypt) where

import Data.Char (chr, isAsciiLower, isAsciiUpper, ord)

encrypt :: Int -> String -> String
encrypt = undefined

-- | @decrypt n (encrypt n s) == s@
decrypt :: Int -> String -> String
decrypt = undefined

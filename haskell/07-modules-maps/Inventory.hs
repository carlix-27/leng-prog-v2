-- | ── Ejercicio 9 ★★★ ── **Tipo abstracto.**
--
-- El módulo exporta el tipo 'Inventory' **sin su constructor**: desde afuera
-- no se puede armar un inventario a mano, sólo con estas funciones. Así se
-- protege la invariante: **ningún producto tiene cantidad 0 o negativa**.
module Inventory
  ( Inventory
  , emptyInventory
  , addItem
  , removeItem
  , stock
  , items
  , totalUnits
  ) where

import Data.Map (Map)
import qualified Data.Map as Map

newtype Inventory = Inventory (Map String Int)

emptyInventory :: Inventory
emptyInventory = undefined

-- | Sumá @qty@ unidades. Con @qty <= 0@, el inventario no cambia.
addItem :: String -> Int -> Inventory -> Inventory
addItem = undefined

-- | Quitá @qty@ unidades. Errores, con estos textos:
-- @"no hay mate"@ si el producto no está y
-- @"stock insuficiente de mate: hay 3"@ si no alcanza.
-- Si queda en 0, el producto **sale** del inventario.
removeItem :: String -> Int -> Inventory -> Either String Inventory
removeItem = undefined

-- | 0 si no está.
stock :: String -> Inventory -> Int
stock = undefined

-- | Los productos con su cantidad, en orden alfabético.
items :: Inventory -> [(String, Int)]
items = undefined

totalUnits :: Inventory -> Int
totalUnits = undefined

-- | Solución de referencia: inventario como tipo abstracto.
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

-- Invariante: todas las cantidades del mapa son > 0.
newtype Inventory = Inventory (Map String Int)

emptyInventory :: Inventory
emptyInventory = Inventory Map.empty

addItem :: String -> Int -> Inventory -> Inventory
addItem name qty inv@(Inventory m)
  | qty <= 0 = inv
  | otherwise = Inventory (Map.insertWith (+) name qty m)

removeItem :: String -> Int -> Inventory -> Either String Inventory
removeItem name qty (Inventory m) = case Map.lookup name m of
  Nothing -> Left ("no hay " ++ name)
  Just available
    | available < qty -> Left ("stock insuficiente de " ++ name ++ ": hay " ++ show available)
    | available == qty -> Right (Inventory (Map.delete name m))
    | otherwise -> Right (Inventory (Map.insert name (available - qty) m))

stock :: String -> Inventory -> Int
stock name (Inventory m) = Map.findWithDefault 0 name m

items :: Inventory -> [(String, Int)]
items (Inventory m) = Map.toList m

totalUnits :: Inventory -> Int
totalUnits (Inventory m) = sum (Map.elems m)

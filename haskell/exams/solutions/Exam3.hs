-- | Solución de referencia del examen 3.
module Exam3
  ( Tx (..)
  , Money (..)
  , parseTx
  , applyTx
  , runAll
  , processFile
  ) where

import Data.List (intercalate)
import Data.Map (Map)
import qualified Data.Map as Map
import System.IO (readFile')
import Text.Read (readMaybe)

data Tx
  = Deposit String Int
  | Withdraw String Int
  | Transfer String String Int
  deriving (Show, Eq)

parseAmount :: String -> Either String Int
parseAmount raw = case readMaybe raw of
  Just n | n > 0 -> Right n
  _ -> Left ("monto invalido: " ++ raw)

parseTx :: String -> Either String Tx
parseTx line = case words line of
  ["dep", who, amount] -> Deposit who <$> parseAmount amount
  ["ret", who, amount] -> Withdraw who <$> parseAmount amount
  ["tra", from, to, amount] -> Transfer from to <$> parseAmount amount
  _ -> Left ("transaccion invalida: " ++ line)

withdraw :: String -> Int -> Map String Int -> Either String (Map String Int)
withdraw who amount accounts
  | balance < amount = Left ("saldo insuficiente: " ++ who)
  | otherwise = Right (Map.insert who (balance - amount) accounts)
  where
    balance = Map.findWithDefault 0 who accounts

applyTx :: Map String Int -> Tx -> Either String (Map String Int)
applyTx accounts (Deposit who amount) = Right (Map.insertWith (+) who amount accounts)
applyTx accounts (Withdraw who amount) = withdraw who amount accounts
applyTx accounts (Transfer from to amount) = do
  afterWithdraw <- withdraw from amount accounts
  applyTx afterWithdraw (Deposit to amount)

runAll :: [Tx] -> (Map String Int, [String])
runAll txs = (accounts, reverse errors)
  where
    (accounts, errors) = foldl step (Map.empty, []) txs
    step (acc, errs) tx = case applyTx acc tx of
      Left err -> (acc, err : errs)
      Right acc' -> (acc', errs)

newtype Money = Money Int
  deriving (Eq)

instance Show Money where
  show (Money n)
    | n < 0 = "-" ++ show (Money (negate n))
    | otherwise = "$" ++ groupThousands (show n)
    where
      groupThousands = reverse . intercalate "." . chunks 3 . reverse
      chunks _ [] = []
      chunks k xs = take k xs : chunks k (drop k xs)

processFile :: FilePath -> IO [String]
processFile path = do
  content <- readFile' path
  let numbered = [(i, l) | (i, l) <- zip [1 :: Int ..] (lines content), not (null (words l))]
      parsed = [(i, parseTx l) | (i, l) <- numbered]
      parseErrors = ["linea " ++ show i ++ ": " ++ err | (i, Left err) <- parsed]
      (accounts, runErrors) = runAll [tx | (_, Right tx) <- parsed]
      balances = [who ++ ": " ++ show (Money b) | (who, b) <- Map.toList accounts]
  return (parseErrors ++ runErrors ++ balances)

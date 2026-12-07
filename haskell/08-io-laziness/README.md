# 08 · Entrada/salida y evaluación perezosa

> Clase [Haskell-06-IO](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-06-IO.md) · Evaluación perezosa: [Haskell-Introduction](https://github.com/FacultadDeIngenieria/leng-prog/blob/main/Lectures/Haskell-Introduction.md) (*Haskell Key Features*)

## Qué tenés que dominar

- Qué es un valor de tipo `IO a` y por qué no se puede "sacar" el `a`.
- Notación `do`: `<-` contra `let`, y qué hace realmente `return`.
- Leer y escribir archivos, argumentos de línea de comandos e `interact`.
- La evaluación perezosa: *thunks*, listas infinitas, y sus trampas (IO perezoso, *space leaks*).
- `do` sobre `Maybe` y `Either`: el mismo mecanismo que en `IO`.

## Teoría

### 1. `IO a`: una descripción de efectos

Una función pura no puede leer el teclado: con el mismo argumento tiene que devolver siempre lo mismo. La solución de Haskell es que `getLine` no sea un `String` sino una **acción**: `getLine :: IO String`, una receta que, **al ejecutarse**, produce un `String`. `main :: IO ()` es la acción que ejecuta el runtime.

```haskell
putStrLn :: String -> IO ()       -- () es la tupla vacía: "no devuelve nada útil"
getLine  :: IO String
print    :: Show a => a -> IO ()  -- print x = putStrLn (show x)
```

```haskell
main = putStrLn ("Hello " ++ getLine)
-- error: Couldn't match expected type: String  with actual type: IO String
```

`getLine` no es un `String`, es una acción que **produce** un `String`. Para usar el resultado hace falta `<-` dentro de un `do`.

### 2. Notación `do`

```haskell
main :: IO ()
main = do
  putStrLn "Nombre?"
  name <- getLine                   -- <- ejecuta la acción y liga su RESULTADO
  let greeting = "Hola " ++ name    -- let liga un valor PURO (sin ejecutar nada)
  putStrLn greeting                 -- la última línea es el resultado del bloque
```

| | Lado derecho | Ejemplo |
|---|---|---|
| `x <- accion` | Una acción `IO a`; `x :: a` | `name <- getLine` |
| `let x = expr` | Un valor puro | `let n = length name` |

`let texto = getLine` **no lee nada**: le pone otro nombre a la acción, y `texto :: IO String`.

### 3. `return` no es el `return` de C

```haskell
return :: a -> IO a                 -- ENVUELVE un valor puro en una acción

readReversed :: IO String
readReversed = do
  name <- getLine
  return (reverse name)             -- sin return: error de tipos (String vs IO String)
```

`return` **no termina** la función: es una acción que no hace nada y produce su argumento. `pure` es lo mismo.

### 4. Bucles, archivos y argumentos

```haskell
printN :: Show a => Int -> a -> IO ()
printN n x = unless (n <= 0) $ do       -- unless/when de Control.Monad
  print x
  printN (n - 1) x                      -- la repetición es recursión

content <- readFile "datos.txt"         -- String (perezoso)
writeFile "salida.txt" texto
appendFile "log.txt" "linea\n"
args <- getArgs                          -- System.Environment
eof <- isEOF                             -- System.IO
mapM_ putStrLn lineas                    -- una acción por elemento, descarta resultados
resultados <- mapM procesar archivos     -- una acción por elemento, junta resultados
main = interact (map toUpper)            -- todo stdin -> función pura -> stdout
```

**Patrón:** la lógica en funciones puras (fáciles de probar), y una capa de IO fina que lee, llama a lo puro e imprime. En este tema, `formatCounts` es pura y `wordCounts` hace el IO.

### 5. Evaluación perezosa

Haskell no evalúa una expresión hasta que su valor **se necesita**. Mientras tanto, la guarda como un *thunk* (un cálculo pendiente).

```haskell
take 3 [1 ..]                    -- [1,2,3]: la lista infinita nunca se construye entera
length [undefined, undefined]    -- 2: length no mira los elementos
fst (1, undefined)               -- 1
fibs = 0 : 1 : zipWith (+) fibs (tail fibs)   -- se define usando su propio resultado
```

Ventajas: estructuras infinitas, separar la **generación** del **consumo** (`takeWhile (< 1000) primes`) y no calcular lo que no se usa.

### 6. Trampas de la pereza

- **IO perezoso**: `readFile` deja el archivo abierto hasta consumir todo su contenido. Leer un archivo y escribirlo antes de terminar de leerlo da `resource busy (file is locked)`. Se soluciona con `readFile'`, que es estricto.
- ***Space leaks***: `foldl (+) 0 [1..10^7]` arma una cadena de 10⁷ *thunks* `(((0+1)+2)+…)` antes de sumar. `foldl'` de `Data.List` evalúa el acumulador en cada paso.
- `seq a b` fuerza `a` (hasta su primer constructor) antes de devolver `b`.

### 7. `do` también sirve para `Maybe` y `Either`

```haskell
parseAndDivide :: String -> String -> Either String Int
parseAndDivide a b = do
  x <- parseInt a                  -- si es Left, todo el bloque es ese Left
  y <- parseInt b
  if y == 0 then Left "division por cero" else Right (x `div` y)
```

`IO`, `Maybe` y `Either e` son **mónadas**: tipos con una forma de encadenar pasos (`>>=`). En `Either`, encadenar significa "seguir sólo si el anterior fue `Right`". Es el operador `?` de Rust, generalizado.

### 8. Comparación con Rust

| Haskell | Rust |
|---|---|
| `IO a` marca los efectos en el tipo | Cualquier función puede tener efectos |
| `x <- accion` | `let x = accion();` |
| `do` sobre `Either` | `?` sobre `Result` |
| Perezoso por defecto | Estricto. Los iteradores sí son perezosos |
| `readFile'` (estricto) contra `readFile` | `fs::read_to_string` (siempre estricto) |

## Preguntas de teoría

**1.** ¿Por qué `main = putStrLn ("Hello " ++ getLine)` no compila? Arreglalo.

<details><summary>Respuesta</summary>

`(++)` necesita un `String` y `getLine :: IO String` es una acción, no un string. Arreglo: `main = do { name <- getLine; putStrLn ("Hello " ++ name) }`.
</details>

**2.** ¿Qué diferencia hay entre `let x = getLine` y `x <- getLine` dentro de un `do`?

<details><summary>Respuesta</summary>

`let x = getLine` le pone el nombre `x` a la **acción** (`x :: IO String`) y no lee nada. `x <- getLine` **ejecuta** la acción y liga el resultado (`x :: String`).
</details>

**3.** ¿Qué imprime esto?

```haskell
main = do
  return ()
  putStrLn "sigo"
```

<details><summary>Respuesta</summary>

Imprime `sigo`. `return ()` no termina el bloque: es una acción que no hace nada, y después se ejecuta la siguiente línea.
</details>

**4.** ¿Por qué `take 5 (filter even [1..])` termina y `length (filter even [1..])` no?

<details><summary>Respuesta</summary>

Por la evaluación perezosa: `take 5` pide sólo 5 elementos, y `filter` genera candidatos hasta encontrarlos. `length` necesita llegar al final de la lista, que es infinita.
</details>

**5.** ¿Por qué `numberFileInPlace` falla con `readFile` y funciona con `readFile'`?

<details><summary>Respuesta</summary>

`readFile` devuelve el contenido de forma perezosa y mantiene el archivo abierto hasta leerlo todo. Al intentar escribirlo mientras sigue abierto para lectura, el runtime lo detecta y falla (`resource busy (file is locked)`). `readFile'` lee todo y cierra el archivo antes de devolver.
</details>

**6.** ¿Por qué es buena idea que `formatCounts` sea pura y `wordCounts` no?

<details><summary>Respuesta</summary>

Lo puro se prueba sin archivos y se puede reutilizar (por ejemplo, para mostrar en una web). La parte con efectos queda mínima y concentrada. Además, el tipo `IO` en la firma avisa qué funciones tocan el mundo exterior.
</details>

**7.** ¿Qué tiene en común `do` sobre `Either` con el `?` de Rust?

<details><summary>Respuesta</summary>

Los dos encadenan pasos que pueden fallar y cortan en el primer error, propagándolo. Sin ellos habría que escribir un `case` (un `match`) en cada paso.
</details>

## Ejercicios

Consignas completas en [`Exercises.hs`](Exercises.hs). [`Main.hs`](Main.hs) es el programa *wordcount* completo.

| # | Nivel | Ejercicio | Practicás |
|---|---|---|---|
| 1 | ★ | `greeting`, `greetUser` | El ejercicio de la clase (probalo en GHCi) |
| 2 | ★ | `numberLines` | Numerar líneas (como `num` de la clase) |
| 3 | ★★ | `reverseFile`, `countLinesIn` | `readFile` y `return` |
| 4 | ★★ | `wordCounts`, `formatCounts` | *wordcount* de la clase: `mapM`, separar puro de IO |
| 5 | ★★ | `parseNumbers`, `sumFile` | Errores con número de línea |
| 6 | ★★ | `primes`, `fibs`, `powersOf2`, `cycleTake` | Listas infinitas |
| 7 | ★★★ | `numberFileInPlace` | La trampa del IO perezoso |
| 8 | ★★★ | `runningTotals` | El núcleo puro de un `interact` |
| 9 | ★★★ | `parseInt`, `parseAndDivide`, `sumAll` | `do` sobre `Either`, `mapM` |
| 10 | ★★★ | `appendLog`, `lastLines` | Escribir y releer archivos |

## Cómo correr

```powershell
cd C:\Projects\leng-prog\haskell\08-io-laziness
stack exec -- runghc -i.. Tests.hs
stack exec -- runghc -i -i.. -isolutions Tests.hs
stack exec -- runghc Main.hs README.md Exercises.hs      # wordcount
```

Las pruebas crean archivos temporales en una carpeta `leng-prog-haskell-08` dentro de `%TEMP%`.

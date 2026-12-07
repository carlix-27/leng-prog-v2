# Haskell · De una expresión a un programa

Cargá [Review.hs](practice/Review.hs) desde la terminal de VS Code, ubicada en `C:\Projects\leng-prog`, con `stack exec -- ghci review/practice/Review.hs`. En GHCi, probá `puntos (Entrega "Haskell" 8)`: devuelve `8`. Usá `:reload` después de editar, `:type` para contrastar tipos y `:info` para inspeccionar una clase. Las funciones pendientes se pueden cargar y dan un error si las evaluás antes de resolverlas.

**Para retomar.** Podés definir `sumaLista [] = 0` y `sumaLista (x:xs) = x + sumaLista xs`. El primer patrón reconoce la lista vacía. El segundo separa cabeza y cola. A mano, `sumaLista [2,3]` se reduce a `2 + sumaLista [3]`, luego a `2 + (3 + 0)`. Usá esa misma forma de razonar cuando aparezca un fold en H2.

### H1 · Saber cuánto se evalúa

Antes de abrir GHCi, predecí `take 3 [n*n | n <- [1..], odd n]`, `take 0 (error "sin dato") :: [Int]` y `length (take 3 [1..])`. Indicá hasta qué candidato llega la primera expresión y por qué. Inferí el tipo más general de `aplicarDos f x = f (f x)`. Distinguilo del tipo de `map (aplicarDos (+1))`.

### H2 · Folds y orden de los operandos

Desarrollá por sustitución `foldl (-) 0 [2,5,1]` y `foldr (-) 0 [2,5,1]` hasta obtener dos números. Implementá `primerPar :: [Int] -> Maybe Int` con `foldr`. Debe dar `Nothing` para `[]` y para `[3,5]`, y `Just 4` para `[3,4,6]`. Explicá por qué también termina con `[1..]` y qué pasa con una lista infinita de impares.

### H3 · Agrupar sólo vecinos

Implementá `tramos :: Eq a => [a] -> [(a, Int)]` para listas finitas. Cada par guarda el dato y la longitud de su corrida. Probá `"aabba"` → `[('a',2),('b',2),('a',1)]`, `[] :: [Int]` y un único elemento. Escribí después `expandir` con una comprensión de listas. Enunciá una propiedad que relacione ambas funciones y explicá por qué contar en un mapa perdería información para este problema.

### H4 · Un informe por curso

Con el record `Entrega` del archivo, implementá `promedios`. Los puntos válidos van de 0 a 10 inclusive. Acumulá en un `Map` suma y cantidad por curso y calculá la media al final. Un curso sin entradas válidas queda ausente. Usá una función auxiliar de tipo `Entrega -> Maybe (String, Int)` y una comprensión que sólo tome los `Just`. Para `[Entrega "A" 8, Entrega "B" 12, Entrega "A" 5, Entrega "C" 0]`, el mapa tiene A → 6.5 y C → 0.0. Explicá qué conversión exige `(/)` y por qué no se pueden promediar promedios sin pesos.

### H5 · Un árbol con una interfaz pública

Para `Arbol a`, implementá `insertar` (BST, sin duplicados), `enOrden` y `minimo` con resultado `Maybe a`. Insertá 6, 2, 9, 2, 4 en ese orden desde `Vacio` y verificá recorrido `[2,4,6,9]` y mínimo `Just 2`. En el árbol vacío esperá `[]` y `Nothing`. ¿Qué operación requiere `Ord a`? Definí un módulo `Indice` en `Indice.hs` que exporte el tipo sin sus constructores, una constante `vacio` y esas tres operaciones. Explicá qué invariante protege esa interfaz y qué aporta `deriving (Eq, Show)`.

### H6 · Efectos en el borde

Implementá `dobleLeido :: String -> Either String Integer` con `readMaybe`. Una entrada válida produce su doble. Para texto inválido devolvé `Left "entero invalido"`. Después implementá `pedirDoble :: IO ()`: leé una línea e imprimí el resultado numérico o el mensaje, una sola vez. Probá `"21"`, `"-3"`, `""` y `"dos"`. En papel, corregí `let texto = getLine` seguido de `print (dobleLeido texto)` dentro de un `do`. Anotá los tipos de `getLine`, del valor ligado con `<-` y de la última acción.

# Simulacros de parcial

Reservá el tiempo indicado. Primero escribí la predicción, el código y la justificación. Después ejecutá tus pruebas y compará con la [rúbrica](06-autocorreccion.md). Los modelos A y B retoman formatos de tus repositorios. El C sirve para transferir un mismo problema entre paradigmas.

## A · Memoria en C y diseño en Rust · 80 minutos · 100 puntos

**A1 · Tabla dinámica en C (25 minutos, 30 puntos).** Escribí `bool quitar(Vector *v, size_t i, int *salida)` sobre el tipo de C4. Conservá el orden, la capacidad y el puntero al bloque. Si el índice no existe, tanto el vector como la salida conservan su valor. Suponé que la salida es válida y externa al vector. Para `[5,-1,7]`, quitar índice 1 entrega −1 y deja `[5,7]`. Volver a quitar índice 2 falla. Mostrá las operaciones que escriben memoria, su costo y qué cambia si también hay que achicar la reserva.

**A2 · Mapa de partidos en Rust (30 minutos, 40 puntos).** Modelá un partido como `Pendiente` o `Jugado` con los nombres de ambos equipos y, para los jugados, sus goles. Escribí una función que reciba un slice prestado y devuelva un `HashMap<String,u32>` con puntos acumulados sólo para equipos que jugaron. Victoria 3, empate 1 por lado, derrota 0. Los equipos de un partido son distintos y los puntos caben en `u32`. Con Sol–Mar 1–0, Mar–Rio 2–2 y Rio–Sur pendiente, el mapa debe contener Sol 3, Mar 1, Rio 1. Después de la llamada, el fixture debe poder imprimirse. Probá un único perdedor y un fixture vacío.

**A3 · Diagnóstico cruzado (25 minutos, 30 puntos).** En C se conserva un puntero a un elemento de un vector y luego se amplía el bloque con `realloc`. En Rust se conserva `let primero = &v[0];`, se hace `v.push(x);` y por último se imprime `primero`. Suponé vectores inicialmente no vacíos. Explicá el peligro, el momento en que cada lenguaje permite detectarlo y una reparación en cada lenguaje si se necesita consultar el **valor original**. En C distinguí una reserva exitosa de una fallida y en Rust suponé elementos `i32`.

## B · Haskell · 75 minutos · 100 puntos

**B1 · Limpiar y agrupar lecturas (30 minutos, 40 puntos).** Un sensor produce `[Maybe Char]`. Un `Nothing` corta una corrida, aunque a ambos lados haya la misma letra. Implementá `episodios :: [Maybe Char] -> [(Char,Int)]`. Sobre `[Just 'a',Just 'a',Nothing,Just 'a',Just 'b']` se espera `[('a',2),('a',1),('b',1)]`. Probá vacío y varios cortes seguidos. Usá patrones o una función de orden superior. Explicá por qué eliminar primero todos los `Nothing` cambia el significado.

**B2 · Árbol de estaciones (25 minutos, 35 puntos).** Con el tipo `Arbol a` de H5, escribí `enRango :: Ord a => a -> a -> Arbol a -> [a]`. El árbol satisface el invariante de un BST sin duplicados. Devolvé en orden las claves dentro del intervalo cerrado, podando ramas que no pueden aportar resultados. Si el mínimo supera al máximo, devolvé `[]`. Para el árbol construido con 6, 2, 9, 4, el intervalo [4,6] devuelve `[4,6]`. Dibujá las ramas omitidas para [7,10].

**B3 · Tipos, efectos y pereza (20 minutos, 25 puntos).** Un compañero escribe `anunciar :: IO (); anunciar = putStrLn ("codigo " ++ getLine)`. Explicá el conflicto de tipos y corregilo. Después predecí `take 2 (filter (>3) [1..])` y `foldr (||) False (True : repeat False)`. Mostrá la reducción que permite obtener el segundo resultado y discutí si invertir el orden de operandos del operador combinador preservaría la terminación.

## C · Integrador con Prolog · 60 minutos · 100 puntos

Una red dirigida tiene estas aristas, en este orden: `s→u, s→v, u→s, u→t, v→t`. Cada ruta debe ser simple. Que no exista ruta es un resultado válido.

1. **Prolog · 25 puntos.** Cargá esa red como hechos y escribí `ruta(S,T,R)` para extremos conocidos, admitiendo la ruta trivial. Para `ruta(s,t,R)` enumerá todas las respuestas y señalá dónde retrocede la búsqueda. Probá un destino inalcanzable desde `t`.
2. **Haskell · 25 puntos.** Implementá `masCorta :: [[a]] -> Maybe [a]`, que elija la primera de las rutas más cortas de una lista finita de rutas finitas. Sólo recibe rutas ya construidas. Probá sin rutas, con una ruta de un nodo y con las dos rutas de la red empatadas.
3. **Rust · 25 puntos.** Escribí `fn mas_corta<T>(rutas: &[Vec<T>]) -> Option<&[T]>` con la misma regla de desempate. Devolvé un slice prestado sin clonar nodos. Explicá qué garantiza el lifetime de salida y por qué no podrías devolver una referencia a un vector local.
4. **C · 25 puntos.** Una ruta es `typedef struct { const int *nodos; size_t n; } Ruta;`. Implementá `const Ruta *mas_corta(const Ruta *rutas, size_t n)`. Para `n == 0` admití `rutas == NULL` y devolvé `NULL`. En otro caso devolvé la dirección de la primera ruta mínima dentro del arreglo del llamador. Dibujá qué datos tienen que seguir vivos para consultar el primer nodo de la ruta elegida. Usá rutas no vacías en este ejemplo.

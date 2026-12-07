# Autocorrección

Abrí la sección del ejercicio después de intentarlo. Para cada respuesta, marcá **resuelto** si coinciden el comportamiento y la explicación, **parcial** si sólo acertaste el ejemplo y **reintentar** si necesitaste mirar la clave para elegir el enfoque. En un simulacro, asignate los puntos por criterio.

## C

**C1.** La tabla registra el estado *después* de cada instrucción. `q` apunta siempre a la variable `p`. Escribir en `*q` modifica esa variable.

| Instrucción | Arreglo | Índice de p | Valor de `**q` |
|---|---|---:|---:|
| `**q += 2` | 3, 10, 13, 21 | 1 | 10 |
| `*q += 1` | 3, 10, 13, 21 | 2 | 13 |
| `(*p)--` | 3, 10, 12, 21 | 2 | 12 |
| `p = a` | 3, 10, 12, 21 | 0 | 3 |

El parámetro declarado `int a[]` se ajusta a `int *a`. Dentro de la función, `sizeof a` mide ese puntero. Pasá la cantidad de elementos como `size_t`. El tamaño en bytes de un puntero depende de la implementación.

**C2.** Mantené índices de lectura y escritura. Copiá cada carácter excepto un espacio que sigue a otro ya emitido. El índice de escritura nunca supera al de lectura. Al final, guardá `'\0'` en la posición de escritura. El ejemplo largo queda en 11 caracteres. Un arreglo local inicializado con el literal contiene una copia modificable. Intentar modificar el literal tiene comportamiento indefinido.

**C3.** Sea `n = min(strlen(s), max)`. Reservá `n + 1` bytes, comprobá el resultado, copiá `n` bytes y terminá con `r[n] = '\0'`. En el primer caso la copia ocupa tres bytes. El caso de longitud cero necesita un byte para el terminador. Cada resultado exitoso queda a cargo del llamador.

**C4.** Las capacidades son 1, 2 y 4. Antes de duplicar comprobá que la capacidad cabe en `SIZE_MAX / 2`. Antes de multiplicar la nueva capacidad por `sizeof *v->datos`, comprobá también ese producto. Guardá el resultado de `realloc` en un temporal. Sólo después de verificar éxito actualizá puntero y capacidad, escribí y aumentá longitud. Con la tercera reserva fallida siguen los datos `[4,7]`, longitud 2 y capacidad 2. Tras éxito, volvé a derivar los punteros a elementos desde el nuevo puntero, incluso si la dirección numérica coincide. Al terminar, liberá el bloque una vez.

**C5.** (a) `strcpy` intenta escribir el terminador fuera de los tres bytes reservados. Es una escritura fuera de límites con comportamiento indefinido. Reservar `sizeof "sur"` da los cuatro bytes requeridos. (b) La lectura `*alias` usa memoria liberada y tiene comportamiento indefinido. Copiá el entero antes de liberar o demorá la liberación hasta después de la última lectura. Asignar `NULL` a `p` deja el alias colgante. (c) La segunda asignación pierde la única referencia al primer bloque. La fuga puede pasar inadvertida aunque el programa termine normalmente. Liberá el primer bloque antes de reemplazarlo si ya no necesitás los datos.

**C6.** Al encolar, reservá primero. El nuevo último enlaza a `NULL`. Si la cola estaba vacía, también pasa a ser el primero. Al desencolar, guardá el dato y el enlace antes de liberar. Al extraer 8, ambos punteros quedan en `NULL`. La extracción siguiente devuelve `false` y la salida continúa en 8. Vaciar repetidamente debe ser seguro. Un `Nodo *` por valor permite editar el nodo apuntado. Un `Cola *` permite reasignar sus campos `primero` y `ultimo` en la cola original.

## Rust

**R1.** A falla al intentar imprimir `a` tras mover el `String` a `b`. Si ambas cadenas deben poder cambiar por separado, `let mut b = a.clone();` produce la salida `sur sur!`. B imprime 2 y después 3. El último uso del préstamo ocurre antes de la mutación. Si se usa `r` después de `push`, los préstamos se superponen y el compilador rechaza ese código. C imprime `4 5` porque `i32` implementa `Copy`.

**R2.** La firma explícita es `fn etiqueta<'a>(linea: &'a str) -> Option<&'a str>`. `linea.split_once('=')?` separa en un límite válido de UTF-8. Devolvé `Some(clave)` sólo cuando la clave tenga contenido. El slice comparte almacenamiento con la línea.

**R3.** Recorré con `pasos.iter().enumerate()`. Elegí `checked_add` o `checked_sub` por patrón y convertí el `None` con `.ok_or(indice)?`. La lista vacía devuelve `Ok(inicial)`. Sumar 1 a `u32::MAX` en el primer paso devuelve `Err(0)`. El índice distingue en qué paso se interrumpió la operación.

**R4.** Sobre cada `(clave, valor)` de `mapa.iter()`, conservá `clave.as_str()` cuando `*valor > umbral`. Ordená el vector con `sort_unstable()`. El orden de iteración del mapa por sí solo no fija el resultado. Ordenar cuesta O(k log k) comparaciones, cada una con costo dependiente de las cadenas. Mientras se vuelvan a usar los slices, el mapa debe seguir vivo y no admite un préstamo mutable como el que requiere `insert`.

**R5.** En ambos totales alcanza con recorrer, aplicar `costo()` y sumar. La firma genérica usa despacho estático y el mismo tipo concreto en todo el slice. La heterogénea puede recibir `&[&dyn Costo]` y resuelve el método por despacho dinámico. Los resultados pedidos son 8, 11 y 0.

**R6.** Representación posible: `struct Historial<T>(Option<Rc<Nodo<T>>>);`, con `dato: T` y `previo: Option<Rc<Nodo<T>>>` en el nodo. Al anotar, cloná el enlace anterior con `self.0.clone()` y creá un único nodo. Para consultar, `self.0.as_ref().map(|n| &n.dato)`. Para retroceder, `self.0.as_ref().map(|n| Historial(n.previo.clone()))`. Retroceder desde la primera anotación produce `Some(historial_vacío)` y desde vacío da `None`. Descartar la rama norte libera su nodo propio cuando nadie más lo referencia. El nodo inicio sigue compartido. Un `Box<T>` tiene un dueño, mientras que clonar un `Rc<T>` suma una referencia fuerte al mismo valor.

## Haskell

**H1.** Los resultados son `[1,9,25]`, `[]` y `3`. Para producir el tercer cuadrado se examina hasta 5 inclusive. `take 0` puede construir la lista vacía sin demandar la expresión con `error`. Los tipos son `aplicarDos :: (a -> a) -> a -> a` y `map (aplicarDos (+1)) :: Num a => [a] -> [a]`.

**H2.** `((0-2)-5)-1 = -8` y `2-(5-(1-0)) = -2`. Una solución es `foldr (\x resto -> if even x then Just x else resto) Nothing`. La rama par devuelve el elemento sin evaluar el resto. En `[1..]` alcanza con llegar a 2. Con infinitos impares nunca se encuentra un par ni el final.

**H3.** Para `x:xs`, usá `span (== x) xs`, emití el par con uno más que la longitud del prefijo y seguí sobre el resto. Para expandir sirve `[x | (x,n) <- pares, _ <- [1..n]]`. Para toda lista finita `xs`, `expandir (tramos xs) == xs`. Un mapa de frecuencias globales unificaría las dos corridas de `'a'` en el ejemplo.

**H4.** Reuní los pares en un mapa con acumuladores `(suma,cantidad)`, combinados por suma componente a componente. Una comprensión puede extraerlos con `Just par <- [validar e]`. Al final aplicá `fromIntegral suma / fromIntegral cantidad`. Cada grupo tiene al menos un dato válido. Si combinás promedios de grupos de tamaños 1 y 9 con peso igual, la única nota del primer grupo pesa tanto como las nueve del segundo.

**H5.** Insertar en vacío crea una hoja. En un nodo, compará, reconstruí sólo la rama visitada y ante igualdad devolvé el árbol. En orden se visita izquierda, raíz, derecha. Para el mínimo bajá a la izquierda hasta que falte ese hijo. Sólo insertar requiere `Ord a`; la búsqueda del mínimo usa el invariante ya establecido. Una lista de exportación posible es `module Indice (Arbol, vacio, insertar, enOrden, minimo) where`. Ocultar los constructores impide construir externamente árboles arbitrarios con nodos fuera de orden. Derivar `Eq` y `Show` aporta comparación estructural y representación textual cuando los elementos admiten esas operaciones.

**H6.** `readMaybe` puede devolver `Maybe Integer`; transformá `Nothing` en el mensaje y `Just n` en `Right (2*n)`. Los casos producen 42, −6 y dos mensajes de error. En el bloque de IO, `texto <- getLine` liga un `String`. La acción original tiene tipo `IO String`. Podés terminar con `either putStrLn print (dobleLeido texto)` de tipo `IO ()`.

## Prolog

**P1.** `mentor_de_mentor(X,Y) :- guia(X,Z), guia(Z,Y).` Para que se cumpla la cabeza alcanza con encontrar algún Z que satisfaga ambos hechos. Con X ligada a `ana`, primero Z es `bea` e Y es `ines`. Al agotar esa rama se deshacen esas ligaduras. Con Z igual a `leo`, Y es `teo`. La consulta cerrada con `ana, ines` tiene éxito y con `ana, bea` falla.

**P2.** (1) X = a, Y = b, R = [c]. (2) Falla: el término `2+3` no es idéntico al entero 5. (3) X = 5 y la comparación numérica tiene éxito. (4) Error de instanciación al evaluar el operando X. (5) Falla de entrada porque X libre puede unificarse con `ana`. (6) X = bea y luego X = leo. `dif(X,ana), guia(ana,X)` mantiene una restricción hasta conocer X.

**P3.** Usá estas dos cláusulas en orden. Para el ejemplo se obtienen los pares `([], [rojo,azul])`, `([rojo], [azul])` y `([rojo,azul], [])`. Cada llamada recursiva consume una celda del tercer argumento conocido. Con las tres variables libres, esa estructura puede crecer indefinidamente. La segunda prueba falla. La tercera liga B a `[]`.

```prolog
juntar([], B, B).
juntar([H|A], B, [H|C]) :- juntar(A, B, C).
```

**P4.** Con dos cabezas iguales, conservá la segunda para seguir y descartá la primera. Con dos distintas, emití la primera y seguí desde la segunda. Asegurá que ambas cláusulas sean excluyentes, por ejemplo con `dif/2` en la segunda. El acumulador para `[a,b,a]` pasa por `[]`, `[a]`, `[b,a]`, `[a,b,a]`. Para detectar errores que oculte ese palíndromo, probá también `[a,b,c]` → `[c,b,a]`. Anteponer por paso cuesta O(n) total. Agregar al final de una lista creciente cuesta O(n²) total.

**P5.** Las rutas de a a d son `[a,b,d]`, `[a,c,b,d]` y `[a,c,d]` recorriendo aristas en orden. De d a a falla y de b a b se obtiene sólo `[b]`. Un caso base cuando coinciden los extremos alcanza. En cada paso elegí una arista, descartá el destino si está entre los visitados de esa rama e incorporalo antes de recurrir. Evitá agregar una segunda cláusula para la arista directa si el caso recursivo ya la cubre: daría respuestas repetidas. Con extremos iguales, detené la expansión. Cada paso consume una estación aún disponible en una red finita.

**P6.** El vacío no tiene hojas. Una hoja tiene ambos hijos vacíos. Para nodos internos, buscá en el hijo izquierdo y luego en el derecho por backtracking. Altura de vacío 0, de un nodo `1 + max(AI,AD)`. Los dos resultados recursivos deben estar instanciados antes de evaluar la expresión. Un nodo aislado tiene altura 1 y produce su propio valor exactamente una vez.

## Rúbricas de simulacro

| Ítem | Cómo distribuir los puntos | Control para detectar un error |
|---|---|---|
| A1 · 30 | 8 validar índice sin efectos, 10 salvar valor y desplazar, 6 actualizar longitud y salida, 6 costos y reserva | Guardá el valor antes de desplazar. El costo es O(n−i) para índice válido. Achicar agrega una reserva que puede fallar o invalidar punteros. |
| A2 · 40 | 8 enum y slice, 14 puntaje, 10 acumulación y casos límite, 8 ownership | Un triunfo aislado debe crear también la clave del perdedor con cero. Un equipo que sólo figura en pendientes queda ausente. El mapa devuelto posee sus nombres. |
| A3 · 30 | 12 distinguir éxito y fallo en C, 8 explicar el rechazo de Rust, 10 dos reparaciones | En C, usá un temporal para la reserva y guardá el entero por valor antes de ella. Si falla una reserva de tamaño positivo, sigue válido el bloque previo. En Rust, copiá el `i32` antes de `push`. |
| B1 · 40 | 12 vacío y cortes, 14 conteo, 8 orden y casos, 6 justificación | `[Just 'x',Nothing,Nothing,Just 'x']` debe dar dos episodios independientes de longitud 1. |
| B2 · 35 | 7 casos vacío e intervalo invertido, 12 poda, 10 orden y extremos, 6 dibujo | Para [7,10], en la raíz 6 se omite toda la izquierda. Para [4,6], tanto 4 como 6 aparecen. |
| B3 · 25 | 10 tipo y arreglo de IO, 5 lista, 10 reducción y terminación | Ligá la línea antes de concatenar. Se obtiene `[4,5]`. `True \|\| resto` da `True` sin pedir el resto. Un combinador que mira primero el resultado recursivo demanda primero la cola infinita. |
| C1 · 25 | 6 hechos y base, 9 visitados, 6 rutas y orden, 4 fallo | `[s,u,t]`, luego `[s,v,t]`. En u se descarta volver a s. Desde t hacia s falla. |
| C2 · 25 | 6 vacío, 10 mínimo, 5 desempate, 4 pruebas | Una reducción de izquierda a derecha reemplaza la mejor sólo cuando aparece una estrictamente más corta. `[]` produce `Nothing`. |
| C3 · 25 | 8 firma y slice, 8 mínimo, 5 empate, 4 lifetime | `rutas.iter().min_by_key(\|v\| v.len()).map(Vec::as_slice)` elige el primer mínimo. La salida depende del préstamo de entrada. |
| C4 · 25 | 6 vacío, 8 recorrer por índice, 5 empate, 6 direcciones y duración | Inicializá el índice ganador tras descartar n=0. Actualizá sólo ante menor longitud. Deben vivir el arreglo de descriptores y el bloque de nodos que luego se lea. |

Si un simulacro te costó, volvé al ejercicio que usa el mismo razonamiento. Para A1 y A3, C1–C5 y R1–R2. Para A2, R3–R4. Para B1–B3, H1–H6. Para la búsqueda del integrador, P1, P3 y P5.

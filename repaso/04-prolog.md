# Prolog · ¿Qué soluciones quedan por explorar?

Los hechos para esta guía están en [repaso.pl](practica/repaso.pl). Desde `practica`, abrí `swipl -s repaso.pl`. Ingresá las consultas terminadas en punto. Usá `;` para pedir otra respuesta cuando haya alternativas, `make.` para recargar después de editar y `halt.` para salir.

**Para retomar.** En la base hay un hecho `guia(ana, bea).`. La consulta `?- guia(ana, X).` encaja con él al ligar X con `bea`. Si pedís otra respuesta, Prolog deshace esa ligadura y busca otro hecho compatible. Probalo con la base cargada antes de escribir tu primera regla.

### P1 · De un enunciado a una regla

Los hechos `guia(Tutor, Persona)` indican tutoría directa. Escribí `mentor_de_mentor(X,Y)` para una tutoría de exactamente dos pasos. Leé la regla en castellano, identificá la variable intermedia y explicá qué se busca al consultar `mentor_de_mentor(ana,Y)`. Anticipá todas las respuestas en el orden de los hechos. Dibujá qué sustitución se deshace al pedir la siguiente solución. Probá también una consulta cerrada exitosa y otra que falle.

### P2 · Unificar, comparar o calcular

Resolvé en papel cada consulta independiente. Indicá sustituciones, éxito, fallo o error de instanciación, según corresponda. Luego verificá en el intérprete.

```prolog
?- [X,b|R] = [a,Y,c].
?- X = 2+3, X == 5.
?- X is 2+3, X =:= 5.
?- 5 is X+1.
?- X \= ana, guia(ana,X).
?- guia(ana,X), X \= ana.
```

Explicá por qué cambiar el orden de los dos últimos objetivos cambia las respuestas. Escribí también una versión con `dif(X,ana)` que permita poner primero la condición de desigualdad.

### P3 · Una relación en varias direcciones

Definí `juntar(A,B,C)` recursivamente usando `[]` y `[H|T]`. Debe valer cuando C es la concatenación de A y B. Sin usar `append/3`, predecí y comprobá **todas** las soluciones de `juntar(A,B,[rojo,azul])`. Probá además `juntar([a],B,[b,c])` y `juntar([],B,[])`. Explicá por qué termina la primera consulta y qué ocurre si las tres variables están libres y pedís soluciones indefinidamente.

### P4 · Eliminar corridas y dar vuelta una lista

Para listas finitas de átomos instanciados, implementá `compacta(+Lista,-Salida)`: cada corrida conserva una sola copia. Especificá los casos vacío, unitario y de dos o más elementos. Una entrada debe tener exactamente una respuesta. Para `[a,a,b,a,a]` esperá `[a,b,a]`. Para `[a,a]` esperá una sola solución `[a]`, incluso al insistir con `;`. Después escribí `invertida(+L,-R)` con un acumulador y trazá los estados para invertir la salida del primer ejemplo. Compará con agregar al final usando `append/3` en cada paso.

### P5 · Todos los caminos sin repetir un nodo

Usá los hechos dirigidos `tramo/2` del archivo. Escribí `camino(+Desde,+Hasta,-Ruta)` para estaciones existentes e instanciadas. Incluí ambos extremos en orden. De una estación a sí misma admití sólo la ruta de longitud cero en aristas. Enumerá caminos simples sin corte. Probá `camino(a,d,R)`, `camino(d,a,R)` y `camino(b,b,R)`. Dibujá la rama que intenta volver de `b` a `a`. Diferenciá un ciclo en los datos de la recursión a izquierda que aparecería si una regla se llamara con los mismos argumentos antes de consumir una arista.

### P6 · Árboles como términos

Para árboles finitos ya construidos, usá `vacio` o `nodo(Izq,Valor,Der)`. Definí `hoja(Arbol,X)` que enumere los valores de hojas de izquierda a derecha, una respuesta por posición. Definí `altura(Arbol,H)` contando nodos en el camino más largo. Para `muestra(T)` en el archivo, las hojas son `luz` y `sol`, y la altura es 3. Probá también el árbol vacío y un árbol unitario. Justificá por qué se puede usar `is/2` al calcular la altura después de las llamadas recursivas.

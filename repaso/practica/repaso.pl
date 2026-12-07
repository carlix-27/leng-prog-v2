% P1. El orden de estos hechos fija el orden de la traza.
guia(ana, bea).
guia(ana, leo).
guia(bea, ines).
guia(leo, teo).

% P5. Aristas dirigidas. d no tiene salidas.
tramo(a, b).
tramo(a, c).
tramo(b, a).
tramo(b, d).
tramo(c, b).
tramo(c, d).

% P6. Los argumentos de nodo son izquierda, valor y derecha.
muestra(nodo(nodo(vacio, luz, vacio), raiz,
             nodo(vacio, cielo, nodo(vacio, sol, vacio)))).

% Escribí tus reglas debajo. Por ejemplo, una vez resuelto P1:
% ?- mentor_de_mentor(ana, Y).

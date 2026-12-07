#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *datos;
    size_t longitud;
    size_t capacidad;
} Vector;

typedef struct Nodo {
    int valor;
    struct Nodo *siguiente;
} Nodo;

typedef struct {
    Nodo *primero;
    Nodo *ultimo;
} Cola;

/* Implementá estas funciones debajo de sus declaraciones. */
size_t compactar(char *s);
char *prefijo(const char *s, size_t max);
bool agregar(Vector *v, int x);
bool encolar(Cola *c, int x);
bool desencolar(Cola *c, int *salida);
void vaciar(Cola *c);

int main(void) {
    /* Activá esta primera prueba al terminar C2.
    char texto[] = "  sol   y mar ";
    assert(compactar(texto) == 11);
    assert(strcmp(texto, " sol y mar ") == 0);
    */
    return 0;
}

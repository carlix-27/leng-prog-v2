#include <stdio.h>
#include <stdlib.h> // De aca sale malloc

int main(void){
    int* p = malloc(sizeof *p); // Reserva sizeof(int) bytes. p es un puntero a int; sizeof *p = sizeof(int)
    if (p == NULL){
        fprintf(stderr, "no se pudo reservar memoria\n");
        return EXIT_FAILURE;
    }
    
    *p = 111; // Escribe 111, dentro del bloque

    printf("Value: %d\n", *p);
    printf("Address: %p\n", (void*) p);

    free(p); // Liberas la memoria del malloc (bloque del heap)
    p = NULL; // Para que no quede como dangling pointer

    return 0;
}

/*
Que sucede si existe otra copia del puntero? 

Tenemos por ejemplo:
int* p = malloc(sizeof *p);
int* q = p; // Copia la direccion de p

Bien, lo que ocurre es que si se hace un free de p. Como vemos despues, 
tendriamos un dangling pointer.


*/
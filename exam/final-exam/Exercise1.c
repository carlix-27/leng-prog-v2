// Ejercicio 1: direccion inicial y direccion resultante de sumar 1 a un puntero.
//
// Todo esta dentro de main: ahi las expresiones se evaluan en tiempo de ejecucion,
// por eso desaparecio el error "expression must have a constant value"
// (fuera de una funcion, los inicializadores tienen que ser constantes).

// Pasado en limpio:
int mainog(void){
    int list[2] = {1, 2};

    int* p1 = list; 

    int* q = p1 + 1;

    char charlist[2] = {'a', 'b'};

    char* p2 = charlist;

    char* r = p2 + 1;

    return 0; 
}

#include <stdio.h>

int main(void) {

    /* ===================== Arreglo de int ===================== */

    // list: 2 int guardados uno al lado del otro en memoria.
    //       Ocupa 2 * sizeof(int) bytes contiguos: list[0] = 1, list[1] = 2.
    int list[2] = {1, 2};

    // p1: puntero a int. Guarda la DIRECCION de list[0], no su valor.
    //     Es la "direccion inicial" del arreglo.
    //     El valor 1 se obtiene desreferenciando: *p1.
    //     Al usar "list" en una expresion, el arreglo decae a &list[0].
    int *p1 = list;

    // Redundante: p1 ya apuntaba a list[0]. Se deja para mostrar que
    // "list" y "&list[0]" son la misma direccion.
    p1 = &list[0];

    // q: la "direccion resultante" de sumar 1 a p1.
    //    p1 + 1 NO suma 1 byte: avanza UN ELEMENTO int, o sea sizeof(int) bytes.
    //    Por eso q apunta a list[1].
    //    Es int * porque sumarle un entero a un int * da otro int *.
    //    p1 no cambia: "p1 + 1" calcula una direccion nueva, no mueve p1 (eso seria p1++).
    int *q = p1 + 1;

    /* ===================== Arreglo de char ===================== */

    // clist: 2 char contiguos. Un char ocupa 1 byte por definicion (sizeof(char) == 1).
    char clist[2] = {'a', 'b'};

    // p2: puntero a char. Guarda la DIRECCION de clist[0] ("direccion inicial").
    char *p2 = clist;

    // Redundante, igual que con p1: clist y &clist[0] son la misma direccion.
    p2 = &clist[0];

    // r: la "direccion resultante" de sumar 1 a p2.
    //    Avanza UN ELEMENTO char, o sea sizeof(char) bytes, asi que apunta a clist[1].
    //    Tiene que ser char * (antes era int *): el tipo del puntero es lo que
    //    le dice al compilador cuantos bytes ocupa cada elemento.
    char *r = p2 + 1;

    /* ===================== Salida ===================== */
    // %p  imprime una direccion (en hexadecimal) y espera un void *: de ahi el cast.
    // %td imprime la diferencia entre dos punteros (tipo ptrdiff_t).

    printf("== Arreglo de int ==\n");
    printf("direccion inicial      p1     = %p\n", (void *)p1);
    printf("direccion resultante   p1 + 1 = %p\n", (void *)q);
    // Restar dos punteros del mismo tipo cuenta ELEMENTOS, no bytes.
    printf("distancia en elementos q - p1 = %td\n", q - p1);
    // Convertidos a char * (1 byte por elemento), la resta cuenta BYTES.
    printf("distancia en bytes            = %td\n", (char *)q - (char *)p1);
    printf("valores apuntados      *p1 = %d, *q = %d\n\n", *p1, *q);

    printf("== Arreglo de char ==\n");
    printf("direccion inicial      p2     = %p\n", (void *)p2);
    printf("direccion resultante   p2 + 1 = %p\n", (void *)r);
    printf("distancia en elementos r - p2 = %td\n", r - p2);
    // p2 y r ya son char *: aca el cast no cambia nada, elementos y bytes coinciden.
    printf("distancia en bytes            = %td\n", (char *)r - (char *)p2);
    printf("valores apuntados      *p2 = %c, *r = %c\n", *p2, *r);

    return 0;
}

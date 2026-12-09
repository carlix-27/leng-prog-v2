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
¿Qué sucede si existe otra copia del puntero?

Tenemos por ejemplo:
    int* p = malloc(sizeof *p);
    int* q = p;   // Copia la DIRECCIÓN guardada en p, no el bloque:
                  // hay un solo bloque y dos punteros que lo apuntan.

    Antes del free:               Después de free(p); p = NULL;

    p --+                         p = NULL
        +--> [ 111 ]  (heap)      q ------> [ ??? ]  (bloque liberado)
    q --+

1. free(p) libera el BLOQUE, no la variable p. Como q apunta al mismo
   bloque, q también queda apuntando a memoria que ya no es nuestra.

2. p = NULL modifica solo la variable p. q es otra variable y sigue
   guardando la dirección vieja: q es ahora un dangling pointer.

3. Si se sigue usando q, hay comportamiento indefinido:
   - Leer o escribir *q es un "use after free". Puede imprimir 111, basura,
     o pisar datos de otro malloc que reutilizó ese bloque. Muchas veces
     no falla de forma visible, y eso lo hace peligroso.
   - free(q) es un "double free": el mismo bloque se libera dos veces y se
     corrompe el allocator (glibc suele abortar con "double free detected").

4. Conclusión: p = NULL protege solo esa variable, no todas las copias.
   C no lleva la cuenta de cuántas copias de una dirección existen; evitarlo
   es responsabilidad del programador (por ejemplo, que haya un único dueño
   que libera, y anular también las copias después del free).

5. El compilador no puede detectarlo en general. En tiempo de ejecución lo
   detectan AddressSanitizer (-fsanitize=address) o Valgrind, que reportan
   el heap-use-after-free o el double-free con la línea exacta.

En Rust esto no compila: con un Box, "let q = p;" MUEVE la propiedad, así
que p ya no se puede usar y el bloque se libera una sola vez (cuando q sale
de alcance). Y una referencia (&) no puede vivir más que su dueño: lo
verifica el borrow checker en tiempo de compilación.
*/
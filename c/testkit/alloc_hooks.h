/* test.sh agrega este archivo a cada compilación con `-include`: no hace falta
 * incluirlo a mano.
 *
 * Redirige malloc, calloc, realloc y free a versiones del kit de pruebas que
 * cuentan los bloques reservados y pueden simular que una reserva falla. Para
 * tu código no cambia nada: se comportan igual que las originales. */
#ifndef ALLOC_HOOKS_H
#define ALLOC_HOOKS_H

#include <stdlib.h>

void *tk_malloc(size_t size);
void *tk_calloc(size_t count, size_t size);
void *tk_realloc(void *block, size_t size);
void tk_free(void *block);

#define malloc(size) tk_malloc(size)
#define calloc(count, size) tk_calloc(count, size)
#define realloc(block, size) tk_realloc(block, size)
#define free(block) tk_free(block)

#endif

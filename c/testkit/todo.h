/* Marca una función que todavía no resolviste.
 *
 * Mientras una función tenga TODO(), sus pruebas aparecen como PENDIENTE en
 * lugar de fallar o colgarse. Borrá la línea TODO() cuando escribas el cuerpo.
 *
 * Como `todo` no vuelve nunca (_Noreturn), el compilador no pide un `return`
 * en las funciones que todavía no hiciste. */
#ifndef TODO_H
#define TODO_H

_Noreturn void todo(const char *function);

#define TODO() todo(__func__)

#endif

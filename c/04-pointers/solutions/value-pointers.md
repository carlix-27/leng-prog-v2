# 04 · Punteros: trazas de valores, resueltas

> Soluciones de [`../value-pointers.c`](../value-pointers.c). Resolvé cada traza en papel **antes** de leer
> la suya acá. En las tablas, **negrita** marca lo que cambió en esa línea y `—` lo que todavía no existe.
> Los punteros se anotan según a dónde apuntan (`&a`), porque la dirección real cambia en cada ejecución.

## El método

Para cada línea con un `=`, contá los `*` del lado izquierdo. Cada `*` sigue **una flecha**:

| Lado izquierdo | Flechas que seguís | Qué cambia |
|---|---|---|
| `p = ...` | 0 | la caja de `p`: **a dónde apunta** `p` |
| `*p = ...` | 1 (desde `p`) | la variable a la que apunta `p` |
| `*q = ...` con `q` de tipo `int **` | 1 (desde `q`) | el puntero al que apunta `q` |
| `**q = ...` | 2 (desde `q`) | el `int` al final de la cadena |

Sólo cambia **una** caja por asignación: la última a la que llegás. Todas las demás quedan igual.

---

## Traza 1 ★: `&` y `*`

| Línea | a | b | p | *p |
|---|---|---|---|---|
| `int a = 3, b = 7;` | 3 | 7 | — | — |
| `int *p = &a;` | 3 | 7 | **&a** | 3 |
| `*p = *p + b;` | **10** | 7 | &a | 10 |
| `p = &b;` | 10 | 7 | **&b** | 7 |
| `*p -= a;` | 10 | **-3** | &b | -3 |

**Salida:** `10 -3 -3`

**Pregunta.** `p = &b` no modifica ningún `int`: cambia a dónde apunta `p`. `a` sigue valiendo 10.
`*p` pasa de 10 a 7 porque ahora "mira" otra variable, no porque se haya escrito un valor.

---

## Traza 2 ★: ojo con la declaración

| Línea | a | q | p | *p |
|---|---|---|---|---|
| `int a = 2;` | 2 | — | — | — |
| `int *p, q;` | 2 | ? | ? | — |
| `p = &a;` | 2 | ? | **&a** | 2 |
| `q = *p + 1;` | 2 | **3** | &a | 2 |
| `*p = q * q;` | **9** | 3 | &a | 9 |
| `q = q + *p;` | 9 | **12** | &a | 9 |

**Salida:** `9 12 9`

**Pregunta.** `q` es un `int`, no un puntero: en `int *p, q;` el `*` va sólo con `p`. Para dos punteros
se escribe `int *p, *q;`. La línea `q = &a;` asignaría una dirección (`int *`) a un `int`: gcc 14 lo
rechaza como error (`-Wint-conversion`) y compiladores más viejos sólo avisan. Aunque compilara,
guardaría la dirección como número, y además podría cortarla: un puntero ocupa 8 bytes y un `int`, 4.

---

## Traza 3 ★: dos punteros a la misma variable

| Línea | x | y | p | q |
|---|---|---|---|---|
| `int x = 5, y = 1;` | 5 | 1 | — | — |
| `int *p = &x;` | 5 | 1 | **&x** | — |
| `int *q = p;` | 5 | 1 | &x | **&x** |
| `*q = 8;` | **8** | 1 | &x | &x |
| `q = &y;` | 8 | 1 | &x | **&y** |
| `*p = *q + *p;` | **9** | 1 | &x | &y |
| `*q = *p * 2;` | 9 | **18** | &x | &y |

**Salida:** `9 18 9 18`

**Pregunta.** `int *q = p;` copia lo que guarda `p`, que es una **dirección** (`&x`), no el 5. Desde ahí
`p` y `q` apuntan a la misma variable, así que `*q = 8` se ve también por `*p`. `q = &y` cambia sólo la
caja de `q`: `p` es otra variable y sigue apuntando a `x`.

---

## Traza 4 ★: `*p = *q` contra `p = q`

| Línea | a | b | c | p | q |
|---|---|---|---|---|---|
| `int a = 1, b = 2, c = 3;` | 1 | 2 | 3 | — | — |
| `int *p = &a, *q = &b;` | 1 | 2 | 3 | **&a** | **&b** |
| `*p = *q;` | **2** | 2 | 3 | &a | &b |
| `p = q;` | 2 | 2 | 3 | **&b** | &b |
| `*p = c;` | 2 | **3** | 3 | &b | &b |
| `q = &c;` | 2 | 3 | 3 | &b | **&c** |
| `*q = *p + a;` | 2 | 3 | **5** | &b | &c |

**Salida:** `2 3 5 3 5`

**Pregunta.**
- `*p = *q` copia un **valor**: el 2 de `b` pasa a `a`. Siguen siendo dos variables independientes;
  si después cambia `b`, `a` no se entera.
- `p = q` copia una **dirección**: los dos punteros apuntan a `b`. Desde ahí, modificar `*p` es
  modificar `*q` (son la misma variable), hasta que uno de los dos se reasigna (`q = &c`).

---

## Traza 5 ★★: comparar punteros contra comparar valores

| Línea | a | b | p | q | Imprime |
|---|---|---|---|---|---|
| `int a = 5, b = 5;` | 5 | 5 | — | — | |
| `int *p = &a, *q = &b;` | 5 | 5 | **&a** | **&b** | |
| `printf(..., p == q, *p == *q);` | 5 | 5 | &a | &b | `0 1` |
| `q = p;` | 5 | 5 | &a | **&a** | |
| `*q = 6;` | **6** | 5 | &a | &a | |
| `printf(..., p == q, *p == *q, a == b);` | 6 | 5 | &a | &a | `1 1 0` |

**Salida:**

```
0 1
1 1 0
```

**Pregunta.** `p == q` compara **direcciones** (¿apuntan al mismo lugar?) y `*p == *q` compara los
**valores** apuntados.
- `p == q` en 1 y `*p == *q` en 0 es imposible: si apuntan al mismo lugar, leen la misma variable.
- Al revés sí puede pasar, como en el primer `printf`: dos variables distintas con el mismo valor.

---

## Traza 6 ★★: puntero a puntero

| Línea | a | b | p | q | *p | **q |
|---|---|---|---|---|---|---|
| `int a = 4, b = 9;` | 4 | 9 | — | — | — | — |
| `int *p = &a;` | 4 | 9 | **&a** | — | 4 | — |
| `int **q = &p;` | 4 | 9 | &a | **&p** | 4 | 4 |
| `**q *= 3;` | **12** | 9 | &a | &p | 12 | 12 |
| `*q = &b;` | 12 | 9 | **&b** | &p | 9 | 9 |
| `(*p)--;` | 12 | **8** | &b | &p | 8 | 8 |
| `**q += a;` | 12 | **20** | &b | &p | 20 | 20 |

**Salida:** `12 20 20 20`

**Pregunta.**
- `*q = ...` sigue una flecha desde `q` y llega a `p`: cambia **a dónde apunta `p`**.
- `**q = ...` sigue dos flechas y llega al `int`: primero `a`, después `b`.
- `q` vale `&p` desde que se declara y nunca cambia, así que `*q` **es** `p` y `**q` **es** `*p`.
  Son dos caminos al mismo `int`, por eso valen siempre lo mismo.

```
   q              p              b
┌──────┐      ┌──────┐      ┌──────┐
│  &p  │ ───► │  &b  │ ───► │  20  │        a (12) ya no tiene flechas
└──────┘      └──────┘      └──────┘
```

---

## Traza 7 ★★: `*p++` contra `(*p)++`

| Línea | v[0] | v[1] | v[2] | p | *p |
|---|---|---|---|---|---|
| `int v[3] = {10, 20, 30};` | 10 | 20 | 30 | — | — |
| `int *p = v;` | 10 | 20 | 30 | **&v[0]** | 10 |
| `(*p)++;` | **11** | 20 | 30 | &v[0] | 11 |
| `p++;` | 11 | 20 | 30 | **&v[1]** | 20 |
| `*p++ = 5;` | 11 | **5** | 30 | **&v[2]** | 30 |
| `*p += v[0];` | 11 | 5 | **41** | &v[2] | 41 |

**Salida:** `11 5 41 41`

**Pregunta.** El `++` postfijo tiene **más precedencia** que el `*`, así que `*p++` es `*(p++)`:
usa la dirección actual para el `*` y después avanza `p`. Por eso `*p++ = 5` escribe el 5 en `v[1]`
(la dirección vieja) y deja `p` en `&v[2]`. En cambio, `(*p)++` incrementa el valor apuntado, y `p`
no se mueve.

Otro `p++` dejaría `p` en `&v[3]`, una posición después del final. Calcular esa dirección (y
compararla) es válido, pero leer `*p` es comportamiento indefinido. Se ve en el tema 09.

---

## Traza 8 ★★: por valor contra por puntero

| Momento | a | b | x | y |
|---|---|---|---|---|
| `int a = 2, b = 3;` | 2 | 3 | — | — |
| `acumular(a, &b)`: entrada | 2 | 3 | **2** | **&b** |
| `x = x + 1;` | 2 | 3 | **3** | &b |
| `*y = *y + x;` | 2 | **6** | 3 | &b |
| `acumular(b, &a)`: entrada | 2 | 6 | **6** | **&a** |
| `x = x + 1;` | 2 | 6 | **7** | &a |
| `*y = *y + x;` | **9** | 6 | 7 | &a |

**Salida:** `9 6`

**Pregunta.** C pasa todo por valor. `x` es una **copia** del valor de `a` (o de `b`): cambiar `x`
cambia la copia, que desaparece al volver de la función. `y` también es una copia, pero de una
**dirección**: `*y` llega a la variable de quien llama y la modifica.

---

## Traza 9 ★★: la función cambia su copia del puntero

| Momento | a | b | pa | p | q |
|---|---|---|---|---|---|
| `int a = 1, b = 2;` | 1 | 2 | — | — | — |
| `int *pa = &a;` | 1 | 2 | **&a** | — | — |
| `redirigir(pa, &b)`: entrada | 1 | 2 | &a | **&a** | **&b** |
| `*p = 100;` | **100** | 2 | &a | &a | &b |
| `p = q;` | 100 | 2 | &a | **&b** | &b |
| `*p = 200;` | 100 | **200** | &a | &b | &b |
| (vuelve) `*pa += 1;` | **101** | 200 | &a | — | — |

**Salida:** `101 200 101`

**Pregunta.** `p = q` cambia el parámetro `p`, que es una **copia** de `pa`. `pa` sigue apuntando a `a`.
Para que la función pueda cambiar a dónde apunta `pa`, tiene que recibir la dirección de `pa`, es decir,
un `int **`: `void redirigir(int **p, int *q)` y llamarla con `redirigir(&pa, &b)`. Es la traza 10.

---

## Traza 10 ★★: puntero a puntero como parámetro

| Momento | a | b | p | pp | r |
|---|---|---|---|---|---|
| `int a = 5, b = 10;` | 5 | 10 | — | — | — |
| `int *p = &a;` | 5 | 10 | **&a** | — | — |
| `mover(&p, &b)`: entrada | 5 | 10 | &a | **&p** | **&b** |
| `**pp += 1;` | **6** | 10 | &a | &p | &b |
| `*pp = r;` | 6 | 10 | **&b** | &p | &b |
| `**pp *= 2;` | 6 | **20** | &b | &p | &b |
| (vuelve) `*p -= a;` | 6 | **14** | &b | — | — |

**Salida:** `6 14 14`

**Pregunta.** `pp` también es una copia, pero de la **dirección de `p`**. Por eso `*pp = r` escribe
dentro del `p` de `traza10`. En la traza 9, la función recibía una copia de la dirección de `a`:
podía cambiar `a`, pero no `pa`.

Regla: para que una función modifique una variable de tipo `T`, tiene que recibir un `T *`. Si la
variable es un `int *`, la función recibe un `int **`.

---

## Traza 11 ★★★: dos parámetros que apuntan a la misma variable

| Momento | a | b | *x | *y |
|---|---|---|---|---|
| `int a = 3, b = 4;` | 3 | 4 | — | — |
| 1.ª llamada `(&a, &b)`: `*x = *x * 2;` | **6** | 4 | 6 | 4 |
| `*y = *y + *x;` | 6 | **10** | 6 | 10 |
| 2.ª llamada `(&a, &a)`: `*x = *x * 2;` | **12** | 10 | 12 | 12 |
| `*y = *y + *x;` | **24** | 10 | 24 | 24 |

**Salida:** `24 10`

**Pregunta.** En la segunda llamada, `x` e `y` apuntan **los dos a `a`**: hay *aliasing*. La primera
línea ya cambió `a` a 12, así que la segunda lee `*y == 12` (no 6) y calcula 12 + 12 = 24. El 18
supone que `x` e `y` son variables distintas, que es lo que asumió quien escribió la función.

Rust no lo permite: con `fn duplicar_y_sumar(x: &mut i32, y: &mut i32)`, la llamada
`duplicar_y_sumar(&mut a, &mut a)` no compila, porque toma dos préstamos mutables de `a` al mismo
tiempo. Es la misma regla del ejercicio 6 del final.

---

## Traza 12 ★★★: una función que devuelve un puntero

| Línea | a | b | m | Por qué |
|---|---|---|---|---|
| `int a = 4, b = 9;` | 4 | 9 | — | |
| `int *m = mayor(&a, &b);` | 4 | 9 | **&b** | `4 >= 9` es falso: devuelve `y` |
| `*m = 0;` | 4 | **0** | &b | |
| `m = mayor(&a, &b);` | 4 | 0 | **&a** | `4 >= 0`: devuelve `x` |
| `*m += 10;` | **14** | 0 | &a | |
| `*mayor(&a, &b) -= 20;` | **-6** | 0 | &a | `14 >= 0`: devuelve `&a`; `m` no cambia |

**Salida:** `-6 0 -6`

**Pregunta.**
- Es seguro porque `mayor` devuelve una de las direcciones que **recibió**, y esas apuntan a `a` y `b`
  de `traza12`, que siguen vivas mientras `traza12` corre. En `make_counter`, el puntero apuntaba a
  una variable local de la propia función, que deja de existir al volver.
- `*mayor(&a, &b) -= 20;` compila porque la llamada devuelve un `int *`, y `*` aplicado a un puntero
  da una variable que se puede modificar (un *lvalue*). La llamada se evalúa primero: la llamada a
  función tiene más precedencia que el `*` unario.

---

## Traza 13 ★★★: tres niveles

| Línea | a | b | p | q | pp | ppp |
|---|---|---|---|---|---|---|
| `int a = 1, b = 2;` | 1 | 2 | — | — | — | — |
| `int *p = &a, *q = &b;` | 1 | 2 | **&a** | **&b** | — | — |
| `int **pp = &p;` | 1 | 2 | &a | &b | **&p** | — |
| `int ***ppp = &pp;` | 1 | 2 | &a | &b | &p | **&pp** |
| `***ppp = 7;` | **7** | 2 | &a | &b | &p | &pp |
| `**ppp = q;` | 7 | 2 | **&b** | &b | &p | &pp |
| `***ppp += a;` | 7 | **9** | &b | &b | &p | &pp |
| `*ppp = &q;` | 7 | 9 | &b | &b | **&q** | &pp |
| `*pp = &a;` | 7 | 9 | &b | **&a** | &q | &pp |
| `**pp -= 4;` | **3** | 9 | &b | &a | &q | &pp |

**Salida:** `3 9 9 3 3`

Cómo se lee cada línea, contando flechas:
- `***ppp = 7`: `ppp` → `pp` → `p` → `a`. Tres flechas, cambia `a`.
- `**ppp = q`: `ppp` → `pp` → `p`. Dos flechas, cambia `p` (ahora apunta a `b`).
- `***ppp += a`: `ppp` → `pp` → `p` → `b`. Cambia `b`: 2 + 7 = 9.
- `*ppp = &q`: `ppp` → `pp`. Una flecha, cambia `pp`.
- `*pp = &a`: `pp` → `q`. Cambia `q`.
- `**pp -= 4`: `pp` → `q` → `a`. Cambia `a`: 7 - 4 = 3.

Al final, `***ppp` recorre `ppp` → `pp` → `q` → `a`, y vale 3.

**Pregunta.** `*ppp = &q` modifica **`pp`**: no toca ningún `int`, ni a `p`, ni a `q`. Las cajas al final:

```
  ppp            pp             q              a
┌──────┐      ┌──────┐      ┌──────┐      ┌──────┐
│ &pp  │ ───► │  &q  │ ───► │  &a  │ ───► │  3   │
└──────┘      └──────┘      └──────┘      └──────┘

                              p              b
                            ┌──────┐      ┌──────┐
                            │  &b  │ ───► │  9   │
                            └──────┘      └──────┘
```

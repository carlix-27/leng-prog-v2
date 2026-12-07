/* Solución de referencia del tema 09 · Aritmética de punteros.
 * Sin corchetes: todo con punteros. */
#include "../exercises.h"

/* ── Ejercicio 1 ── */

void print_array(FILE *out, const int *a, size_t n) {
    fputc('[', out);
    for (const int *p = a; p < a + n; p++) fprintf(out, p == a ? "%d" : ", %d", *p);
    fputs("]\n", out);
}

/* La resta de dos punteros al mismo arreglo es la cantidad de ELEMENTOS
 * entre ellos (un ptrdiff_t), no de bytes. */
size_t str_length(const char *s) {
    const char *end = s;
    while (*end != '\0') end++;
    return (size_t)(end - s);
}

/* ── Ejercicio 2 ── */

/* Con n == 0, a + n - 1 apuntaría antes del principio del arreglo, y hasta
 * calcular esa dirección es comportamiento indefinido. Por eso se corta
 * antes. */
void reverse_in_place(int *a, size_t n) {
    if (n < 2) return;
    int *left = a, *right = a + n - 1;
    while (left < right) {
        int tmp = *left;
        *left++ = *right;
        *right-- = tmp;
    }
}

/* ── Ejercicio 3 ── */

long long sum_range(const int *begin, const int *end) {
    long long sum = 0;
    for (const int *p = begin; p != end; p++) sum += *p;
    return sum;
}

int *find_value(int *begin, int *end, int value) {
    int *p = begin;
    while (p != end && *p != value) p++;
    return p;
}

/* ── Ejercicio 4 ── */

/* *d++ = *s++ copia un carácter y avanza los dos punteros (el ++ es
 * posfijo: se usa el valor viejo). El valor de la asignación es el carácter
 * copiado, así que el ciclo termina después de copiar el '\0'. */
char *str_copy(char *dst, const char *src) {
    char *d = dst;
    while ((*d++ = *src++) != '\0') {
    }
    return dst;
}

const char *str_find_char(const char *s, char c) {
    for (;; s++) {
        if (*s == c) return s;
        if (*s == '\0') return NULL;
    }
}

/* ── Ejercicio 5 ── */

/* Para cada posición posible de `haystack`, se avanza en paralelo mientras
 * coincidan. Si `n` llega al final de needle, hubo coincidencia completa. */
const char *str_find(const char *haystack, const char *needle) {
    if (*needle == '\0') return haystack;
    for (const char *start = haystack; *start != '\0'; start++) {
        const char *h = start, *n = needle;
        while (*n != '\0' && *h == *n) {
            h++;
            n++;
        }
        if (*n == '\0') return start;
    }
    return NULL;
}

/* ── Ejercicio 6 ── */

size_t remove_value(int *a, size_t n, int value) {
    int *write = a;
    for (const int *read = a; read < a + n; read++)
        if (*read != value) *write++ = *read;
    return (size_t)(write - a);
}

static bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

char *trim(char *s) {
    while (is_space(*s)) s++;
    char *end = s;
    while (*end != '\0') end++;           /* end apunta al '\0' */
    while (end > s && is_space(*(end - 1))) end--;
    *end = '\0';
    return s;
}

/* ── Ejercicio 7 ── */

long long matrix_trace(const int *m, size_t n) {
    long long sum = 0;
    for (const int *p = m; p < m + n * n; p += n + 1) sum += *p;
    return sum;
}

void transpose(const int *src, int *dst, size_t rows, size_t cols) {
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++) *(dst + j * rows + i) = *(src + i * cols + j);
}

/* ── Ejercicio 8 ── */

/* void * es "una dirección de algo": no tiene tamaño de elemento, así que no
 * se le puede sumar ni desreferenciar. unsigned char * avanza de a un byte y
 * puede leer cualquier objeto. */
void *my_memcpy(void *dst, const void *src, size_t n) {
    unsigned char *d = dst;
    const unsigned char *s = src;
    while (n-- > 0) *d++ = *s++;
    return dst;
}

/* Si dst está antes que src, copiar hacia adelante nunca pisa un byte que
 * falta leer. Si dst está después, copiar hacia adelante pisaría el final de
 * src antes de leerlo: se copia de atrás hacia adelante.
 * (Estrictamente, comparar con < punteros a objetos distintos no está
 * definido por el estándar; las bibliotecas reales lo hacen igual.) */
void *my_memmove(void *dst, const void *src, size_t n) {
    unsigned char *d = dst;
    const unsigned char *s = src;
    if (d < s) {
        while (n-- > 0) *d++ = *s++;
    } else if (d > s) {
        d += n;
        s += n;
        while (n-- > 0) *--d = *--s;
    }
    return dst;
}

/* ── Ejercicio 9 ── */

void generic_swap(void *a, void *b, size_t size) {
    unsigned char *x = a, *y = b;
    while (size-- > 0) {
        unsigned char tmp = *x;
        *x++ = *y;
        *y++ = tmp;
    }
}

void generic_reverse(void *base, size_t n, size_t size) {
    if (n < 2) return;
    unsigned char *left = base;
    unsigned char *right = left + (n - 1) * size;
    while (left < right) {
        generic_swap(left, right, size);
        left += size;
        right -= size;
    }
}

/* ── Ejercicio 10 ── */

/* Como sólo se intercambia cuando el anterior es estrictamente mayor, los
 * iguales nunca se cruzan: el orden es estable. */
void generic_insertion_sort(void *base, size_t n, size_t size,
                            int (*compare)(const void *, const void *)) {
    if (n < 2) return;
    unsigned char *first = base;
    for (unsigned char *current = first + size; current < first + n * size; current += size) {
        for (unsigned char *p = current; p > first && compare(p - size, p) > 0; p -= size)
            generic_swap(p - size, p, size);
    }
}

/* ── Ejercicio 11 ── */

size_t split_fields(char *line, char separator, char **fields, size_t max) {
    size_t count = 0;
    char *start = line;
    for (char *p = line;; p++) {
        if (count + 1 == max) { /* último lugar: el resto va entero */
            *(fields + count++) = start;
            return count;
        }
        if (*p == separator || *p == '\0') {
            bool last = *p == '\0';
            *p = '\0';
            *(fields + count++) = start;
            if (last) return count;
            start = p + 1;
        }
    }
}

/* ── Ejercicio 12 ── */

/* const char **: la función tiene que cambiar A DÓNDE apunta el cursor de
 * quien llama, y para eso necesita su dirección (como Stack en el tema 07). */
bool next_int(const char **cursor, int *out) {
    const char *p = *cursor;
    while (*p == ' ' || *p == '\t') p++;
    bool negative = *p == '-';
    if (negative) p++;
    if (*p < '0' || *p > '9') return false;
    int value = 0;
    while (*p >= '0' && *p <= '9') value = value * 10 + (*p++ - '0');
    *out = negative ? -value : value;
    *cursor = p;
    return true;
}

long long sum_ints(const char *text) {
    long long sum = 0;
    int value;
    while (next_int(&text, &value)) sum += value;
    return sum;
}

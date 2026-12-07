/* Solución de referencia del tema 02 · Arreglos y cadenas. */
#include <ctype.h>
#include "../exercises.h"

/* ── Ejercicio 1 ── */

int array_max(const int a[], int n) {
    int max = a[0];
    for (int i = 1; i < n; i++)
        if (a[i] > max) max = a[i];
    return max;
}

int array_min(const int a[], int n) {
    int min = a[0];
    for (int i = 1; i < n; i++)
        if (a[i] < min) min = a[i];
    return min;
}

/* La suma va en long long para no desbordar, y se convierte a double antes
 * de dividir para no perder los decimales. */
double array_average(const int a[], int n) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    return (double)sum / n;
}

/* ── Ejercicio 2 ── */

/* Se guarda el último y se corre todo de atrás hacia adelante: si se
 * recorriera de adelante hacia atrás, a[1] = a[0] pisaría a[1] antes de
 * moverlo. */
void rotate_right(int a[], int n) {
    if (n <= 1) return;
    int last = a[n - 1];
    for (int i = n - 1; i > 0; i--) a[i] = a[i - 1];
    a[0] = last;
}

/* ── Ejercicio 3 ── */

int my_strlen(const char s[]) {
    int length = 0;
    while (s[length] != '\0') length++;
    return length;
}

/* Se avanza mientras sean iguales y no se haya terminado `a`. Si `b` termina
 * antes, b[i] es '\0' y ya es distinto de a[i]. La diferencia se calcula con
 * unsigned char para que 'á' (un byte mayor que 127) no quede negativo. */
int my_strcmp(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return (unsigned char)a[i] - (unsigned char)b[i];
}

/* ── Ejercicio 4 ── */

void reverse_string(char s[]) {
    int i = 0, j = my_strlen(s) - 1;
    while (i < j) {
        char tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
        i++;
        j--;
    }
}

/* toupper recibe un int que tiene que ser un unsigned char o EOF. Un char
 * con signo puede ser negativo (por ejemplo, un byte de 'á'), y pasarlo así
 * es comportamiento indefinido. */
void to_upper(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) s[i] = (char)toupper((unsigned char)s[i]);
}

/* ── Ejercicio 5 ── */

bool is_palindrome(const char s[]) {
    int i = 0, j = my_strlen(s) - 1;
    while (i < j) {
        if (s[i] == ' ') {
            i++;
        } else if (s[j] == ' ') {
            j--;
        } else {
            if (tolower((unsigned char)s[i]) != tolower((unsigned char)s[j])) return false;
            i++;
            j--;
        }
    }
    return true;
}

/* ── Ejercicio 6 ── */

void letter_frequency(const char s[], int counts[26]) {
    for (int i = 0; i < 26; i++) counts[i] = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        unsigned char c = (unsigned char)s[i];
        if (isalpha(c) && c < 128) counts[tolower(c) - 'a']++;
    }
}

bool is_anagram(const char a[], const char b[]) {
    int counts_a[26], counts_b[26];
    letter_frequency(a, counts_a);
    letter_frequency(b, counts_b);
    for (int i = 0; i < 26; i++)
        if (counts_a[i] != counts_b[i]) return false;
    return true;
}

/* ── Ejercicio 7 ── */

static bool is_separator(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

/* Una palabra empieza donde hay un carácter que no es separador y el
 * anterior sí lo es (o no hay anterior). */
int count_words(const char s[]) {
    int words = 0;
    bool inside = false;
    for (int i = 0; s[i] != '\0'; i++) {
        if (is_separator(s[i])) {
            inside = false;
        } else if (!inside) {
            inside = true;
            words++;
        }
    }
    return words;
}

/* ── Ejercicio 8 ── */

/* low + (high - low) / 2 en vez de (low + high) / 2: con arreglos enormes,
 * low + high podría desbordar. */
int binary_search(const int a[], int n, int target) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (a[middle] == target) return middle;
        if (a[middle] < target)
            low = middle + 1;
        else
            high = middle - 1;
    }
    return -1;
}

int binary_search_goto(const int a[], int n, int target) {
    int low = 0, high = n - 1;
step:
    if (low > high) return -1;
    int middle = low + (high - low) / 2;
    if (a[middle] == target) return middle;
    if (a[middle] < target)
        low = middle + 1;
    else
        high = middle - 1;
    goto step;
}

/* ── Ejercicio 9 ── */

/* `read` siempre va adelante de `write` (o en el mismo lugar), así que nunca
 * se pisa algo que todavía no se leyó. Con un literal, compact_spaces("  sol")
 * intentaría escribir en memoria de sólo lectura: comportamiento indefinido. */
int compact_spaces(char s[]) {
    int write = 0;
    for (int read = 0; s[read] != '\0'; read++) {
        if (s[read] == ' ' && write > 0 && s[write - 1] == ' ') continue;
        s[write++] = s[read];
    }
    s[write] = '\0';
    return write;
}

/* ── Ejercicio 10 ── */

void merge_sorted(const int a[], int na, const int b[], int nb, int out[]) {
    int i = 0, j = 0, k = 0;
    while (i < na && j < nb) out[k++] = a[i] <= b[j] ? a[i++] : b[j++];
    while (i < na) out[k++] = a[i++];
    while (j < nb) out[k++] = b[j++];
}

/* Los que se conservan se van copiando al principio. Para saber si un valor
 * ya apareció, alcanza con buscarlo entre los conservados: O(n²). */
int remove_duplicates(int a[], int n) {
    int kept = 0;
    for (int i = 0; i < n; i++) {
        bool seen = false;
        for (int j = 0; j < kept && !seen; j++) seen = a[j] == a[i];
        if (!seen) a[kept++] = a[i];
    }
    return kept;
}

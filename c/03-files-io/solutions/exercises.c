/* Solución de referencia del tema 03 · Archivos y entrada/salida. */
#include <ctype.h>
#include "../exercises.h"

/* ── Ejercicio 1 ── */

/* fgetc devuelve un int: cualquier byte (0 a 255) o EOF, que es -1. Un char
 * no alcanza para distinguirlos: el byte 255 y EOF quedarían iguales. */
long count_chars(FILE *in) {
    long count = 0;
    while (fgetc(in) != EOF) count++;
    return count;
}

/* ── Ejercicio 2 ── */

void copy_file(FILE *in, FILE *out) {
    int c;
    while ((c = fgetc(in)) != EOF) fputc(c, out);
}

long count_lines(FILE *in) {
    long lines = 0;
    int c, previous = '\n';
    while ((c = fgetc(in)) != EOF) {
        if (c == '\n') lines++;
        previous = c;
    }
    if (previous != '\n') lines++; /* la última línea no terminaba en '\n' */
    return lines;
}

/* ── Ejercicio 3 ── */

void count_whitespace(FILE *in, long counts[3]) {
    counts[0] = counts[1] = counts[2] = 0;
    int c;
    while ((c = fgetc(in)) != EOF) {
        if (c == '\n') counts[0]++;
        else if (c == ' ') counts[1]++;
        else if (c == '\t') counts[2]++;
    }
}

/* ── Ejercicio 4 ── */

void compact_spaces_file(FILE *in, FILE *out) {
    int c, previous = EOF;
    while ((c = fgetc(in)) != EOF) {
        if (!(c == ' ' && previous == ' ')) fputc(c, out);
        previous = c;
    }
}

/* ── Ejercicio 5 ── */

void words_per_line(FILE *in, FILE *out) {
    int c, words = 0;
    bool inside = false, line_started = false;
    while ((c = fgetc(in)) != EOF) {
        if (c == '\n') {
            fprintf(out, "%d\n", words);
            words = 0;
            inside = false;
            line_started = false;
            continue;
        }
        line_started = true;
        if (c == ' ' || c == '\t') {
            inside = false;
        } else if (!inside) {
            inside = true;
            words++;
        }
    }
    if (line_started) fprintf(out, "%d\n", words);
}

/* ── Ejercicio 6 ── */

/* "w" crea el archivo o lo vacía si ya existía. fopen devuelve NULL si no
 * pudo abrirlo: carpeta inexistente, falta de permisos... */
bool write_numbers(const char *path, const int values[], int n) {
    FILE *file = fopen(path, "w");
    if (file == NULL) return false;
    for (int i = 0; i < n; i++) fprintf(file, "%d\n", values[i]);
    fclose(file);
    return true;
}

int read_numbers(const char *path, int out[], int max) {
    FILE *file = fopen(path, "r");
    if (file == NULL) return -1;
    int count = 0;
    while (count < max && fscanf(file, "%d", &out[count]) == 1) count++;
    fclose(file);
    return count;
}

/* ── Ejercicio 7 ── */

int stats_report(FILE *in, FILE *out) {
    int value, count = 0, max = 0, min = 0;
    long long sum = 0;
    while (fscanf(in, "%d", &value) == 1) {
        if (count == 0 || value > max) max = value;
        if (count == 0 || value < min) min = value;
        sum += value;
        count++;
    }
    if (count == 0) {
        fprintf(out, "sin datos\n");
        return 0;
    }
    fprintf(out, "cantidad: %d\npromedio: %.2f\nmáximo: %d\nmínimo: %d\n", count,
            (double)sum / count, max, min);
    return count;
}

/* ── Ejercicio 8 ── */

#define MAX_WORD_LENGTH 15

void word_length_histogram(FILE *in, FILE *out) {
    int histogram[MAX_WORD_LENGTH + 1] = {0};
    int c, letters = 0;
    do {
        c = fgetc(in);
        if (c == EOF || c == ' ' || c == '\t' || c == '\n') {
            if (letters >= 1 && letters <= MAX_WORD_LENGTH) histogram[letters]++;
            letters = 0;
        } else if (isalpha(c)) {
            letters++;
        }
    } while (c != EOF);

    for (int length = 1; length <= MAX_WORD_LENGTH; length++) {
        if (histogram[length] == 0) continue;
        fprintf(out, "%d | ", length);
        for (int i = 0; i < histogram[length]; i++) fputc('#', out);
        fputc('\n', out);
    }
}

/* ── Ejercicio 9 ── */

/* fgets con un buffer fijo corta las líneas largas en varios pedazos, y no
 * sabemos de antemano cuánto mide la más larga. Por eso se mide primero
 * carácter por carácter y se copia en una segunda pasada. */
long longest_line(FILE *in, char out[], int size) {
    long line = 0, length = 0, best_line = -1, best_length = -1;
    int c, previous = '\n';
    while ((c = fgetc(in)) != EOF) {
        if (c == '\n') {
            if (length > best_length) {
                best_length = length;
                best_line = line;
            }
            line++;
            length = 0;
        } else {
            length++;
        }
        previous = c;
    }
    if (previous != '\n' && length > best_length) { /* última línea sin '\n' */
        best_length = length;
        best_line = line;
    }
    out[0] = '\0';
    if (best_line < 0) return -1;

    rewind(in);
    for (long skipped = 0; skipped < best_line;)
        if (fgetc(in) == '\n') skipped++;
    int copied = 0;
    while (copied < size - 1 && (c = fgetc(in)) != EOF && c != '\n') out[copied++] = (char)c;
    out[copied] = '\0';
    return best_length;
}

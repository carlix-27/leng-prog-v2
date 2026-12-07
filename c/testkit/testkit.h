/* Mini framework de pruebas para los temas de C, sin dependencias.
 *
 * Cada tema tiene un tests.c que incluye este archivo PRIMERO y después
 * exercises.h. Las pruebas se agrupan por ejercicio (ej1, ej2, ...):
 *
 *     static void ej1(void) {
 *         CHECK_INT(add(2, 3), 5);
 *     }
 *     TK_MAIN({"ej1 add", ej1})
 *
 * Qué muestra para cada grupo:
 *
 *     [OK]         todas las comprobaciones pasan y no quedó memoria sin liberar
 *     [FALLA]      alguna comprobación no da lo esperado (se listan abajo)
 *     [PENDIENTE]  alguna función todavía llama a TODO()
 *     [MEMORIA]    las comprobaciones pasan, pero quedaron bloques sin liberar
 *     [ERROR]      el programa se cayó: acceso inválido, double free, bucle
 *                  infinito... Si el sanitizer está activo, el reporte queda
 *                  arriba de esta línea.
 *
 * En Linux y macOS cada grupo corre en un proceso aparte (fork): si un
 * ejercicio se cae, los demás se siguen probando. En Windows corren todos en
 * el mismo proceso. */
#ifndef TESTKIT_H
#define TESTKIT_H

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include <setjmp.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__unix__) || defined(__APPLE__)
#define TK_ISOLATE 1
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#else
#define TK_ISOLATE 0
#endif

#include "alloc_hooks.h"
#include "todo.h"

/* Las funciones del kit son static: cada tests.c usa sólo algunas, y así el
 * compilador no avisa por las que no usa. */
#if defined(__GNUC__)
#define TK_HELPER static __attribute__((unused))
#else
#define TK_HELPER static
#endif

/* ── Comprobaciones ─────────────────────────────────────────────────────── */

/* La condición tiene que ser verdadera. */
#define CHECK(condition) tk_check_true((condition) != 0, #condition, __LINE__)
/* Enteros de cualquier tipo (int, long, size_t, char, bool...). */
#define CHECK_INT(actual, expected) \
    tk_check_int((long long)(actual), (long long)(expected), #actual, __LINE__)
/* Números con decimales, con tolerancia 1e-6. */
#define CHECK_DBL(actual, expected) \
    tk_check_dbl((double)(actual), (double)(expected), #actual, __LINE__)
/* Cadenas: compara el contenido. Acepta NULL de cualquiera de los dos lados. */
#define CHECK_STR(actual, expected) tk_check_str((actual), (expected), #actual, __LINE__)
/* Punteros: compara la dirección, no el contenido. */
#define CHECK_PTR(actual, expected) \
    tk_check_ptr((const void *)(actual), (const void *)(expected), #actual, __LINE__)
#define CHECK_NULL(actual) CHECK_PTR(actual, NULL)
#define CHECK_NOT_NULL(actual) \
    tk_check_true((const void *)(actual) != NULL, #actual " != NULL", __LINE__)
/* Los primeros `n` enteros de `actual` tienen que ser exactamente los dados:
 * CHECK_INTS(a, 3, 10, 20, 30). */
#define CHECK_INTS(actual, n, ...)                                                       \
    tk_check_ints((actual), (size_t)(n), (const int[]){__VA_ARGS__},                     \
                  sizeof((const int[]){__VA_ARGS__}) / sizeof(int), #actual, __LINE__)
/* No quedó ningún bloque reservado desde que se tomó `before = tk_live_allocs()`. */
#define CHECK_NO_LEAKS(before) tk_check_leaks((before), __LINE__)

/* ── Memoria ─────────────────────────────────────────────────────────────── */

/* Cantidad de bloques reservados con malloc/calloc/realloc que todavía no se
 * liberaron. */
TK_HELPER long tk_live_allocs(void);
/* Cantidad de reservas pedidas desde que empezó el programa. */
TK_HELPER long tk_alloc_count(void);
/* Hace que falle (devuelva NULL) la reserva número `n` contando desde ahora:
 * 0 es la próxima, 1 la siguiente... Falla una sola vez. */
TK_HELPER void tk_fail_alloc(long n);
/* Cancela una falla pedida con tk_fail_alloc que todavía no ocurrió. */
TK_HELPER void tk_fail_alloc_cancel(void);
/* Llena una zona del stack con basura (0xA5) para que una variable sin
 * inicializar no valga 0 por casualidad. */
TK_HELPER void tk_dirty_stack(void);

/* ── Archivos ────────────────────────────────────────────────────────────── */

/* Un archivo temporal con ese contenido, listo para leer desde el principio. */
TK_HELPER FILE *tk_input(const char *text);
/* Un archivo temporal vacío para que la función escriba. */
TK_HELPER FILE *tk_output(void);
/* Todo lo escrito en `file`. Cierra el archivo. El texto vale hasta la
 * próxima llamada a tk_text. */
TK_HELPER const char *tk_text(FILE *file);

/* ── Grupos ──────────────────────────────────────────────────────────────── */

typedef struct {
    const char *name;
    void (*run)(void);
} TkGroup;

TK_HELPER int tk_run(const TkGroup *groups, size_t count, int argc, char **argv);

#define TK_MAIN(...)                                                       \
    int main(int argc, char **argv) {                                      \
        static const TkGroup groups[] = {__VA_ARGS__};                     \
        return tk_run(groups, sizeof groups / sizeof groups[0], argc, argv); \
    }

/* ════════════════════════════════════════════════════════════════════════
 * Implementación. No hace falta leerla para hacer los ejercicios.
 * ════════════════════════════════════════════════════════════════════════ */

enum { TK_PASS = 0, TK_FAIL = 10, TK_PENDING = 11, TK_LEAK = 12, TK_ERROR = 13 };
enum { TK_MAX_REPORTED = 6 };

TK_HELPER jmp_buf tk_pending_jump;
TK_HELPER const char *tk_pending_function;
TK_HELPER int tk_checks;
TK_HELPER int tk_failed;
TK_HELPER char tk_report[8192];
TK_HELPER size_t tk_report_length;

TK_HELPER long tk_live;
TK_HELPER long tk_calls;
TK_HELPER long tk_fail_at = -1;

/* ── Reservas ─────────────────────────────────────────────────────────── */

TK_HELPER bool tk_should_fail(void) {
    long index = tk_calls++;
    if (tk_fail_at >= 0 && index == tk_fail_at) {
        tk_fail_at = -1;
        return true;
    }
    return false;
}

void *tk_malloc(size_t size) {
    if (tk_should_fail()) return NULL;
    void *block = (malloc)(size);
    if (block) tk_live++;
    return block;
}

void *tk_calloc(size_t count, size_t size) {
    if (tk_should_fail()) return NULL;
    void *block = (calloc)(count, size);
    if (block) tk_live++;
    return block;
}

void *tk_realloc(void *block, size_t size) {
    if (block != NULL && size == 0) {
        (free)(block);
        tk_live--;
        return NULL;
    }
    if (tk_should_fail()) return NULL;
    void *moved = (realloc)(block, size);
    if (moved && block == NULL) tk_live++;
    return moved;
}

void tk_free(void *block) {
    if (block == NULL) return;
    tk_live--;
    (free)(block);
}

TK_HELPER long tk_live_allocs(void) { return tk_live; }
TK_HELPER long tk_alloc_count(void) { return tk_calls; }
TK_HELPER void tk_fail_alloc(long n) { tk_fail_at = tk_calls + n; }
TK_HELPER void tk_fail_alloc_cancel(void) { tk_fail_at = -1; }

TK_HELPER void tk_dirty_stack(void) {
    volatile unsigned char junk[4096];
    for (size_t i = 0; i < sizeof junk; i++) junk[i] = 0xA5;
}

_Noreturn void todo(const char *function) {
    tk_pending_function = function;
    longjmp(tk_pending_jump, 1);
}

/* ── Reporte ──────────────────────────────────────────────────────────── */

TK_HELPER void tk_append(const char *format, ...) {
    if (tk_report_length >= sizeof tk_report - 1) return;
    va_list args;
    va_start(args, format);
    int written = vsnprintf(tk_report + tk_report_length, sizeof tk_report - tk_report_length,
                            format, args);
    va_end(args);
    if (written > 0) {
        tk_report_length += (size_t)written;
        if (tk_report_length > sizeof tk_report - 1) tk_report_length = sizeof tk_report - 1;
    }
}

/* Devuelve true si hay que escribir el detalle de esta falla. */
TK_HELPER bool tk_fail_here(int line, const char *expression) {
    tk_failed++;
    if (tk_failed > TK_MAX_REPORTED) return false;
    tk_append("    - línea %d: %s\n", line, expression);
    return true;
}

TK_HELPER void tk_append_quoted(const char *label, const char *text) {
    tk_append("        %s ", label);
    if (text == NULL) {
        tk_append("NULL\n");
        return;
    }
    tk_append("\"");
    for (const char *c = text; *c; c++) {
        switch (*c) {
        case '\n': tk_append("\\n"); break;
        case '\t': tk_append("\\t"); break;
        case '"': tk_append("\\\""); break;
        case '\\': tk_append("\\\\"); break;
        default: tk_append("%c", *c);
        }
    }
    tk_append("\"\n");
}

TK_HELPER void tk_check_true(bool ok, const char *expression, int line) {
    tk_checks++;
    if (!ok && tk_fail_here(line, expression)) tk_append("        no se cumple\n");
}

TK_HELPER void tk_check_int(long long actual, long long expected, const char *expression, int line) {
    tk_checks++;
    if (actual == expected) return;
    if (tk_fail_here(line, expression))
        tk_append("        esperado: %lld\n        obtenido: %lld\n", expected, actual);
}

TK_HELPER void tk_check_dbl(double actual, double expected, const char *expression, int line) {
    tk_checks++;
    double difference = actual - expected;
    if (difference < 0) difference = -difference;
    double scale = expected < 0 ? -expected : expected;
    if (scale < 1) scale = 1;
    if (difference <= 1e-6 * scale) return;
    if (tk_fail_here(line, expression))
        tk_append("        esperado: %.6f\n        obtenido: %.6f\n", expected, actual);
}

TK_HELPER void tk_check_str(const char *actual, const char *expected, const char *expression,
                         int line) {
    tk_checks++;
    if (actual == NULL && expected == NULL) return;
    if (actual != NULL && expected != NULL && strcmp(actual, expected) == 0) return;
    if (tk_fail_here(line, expression)) {
        tk_append_quoted("esperado:", expected);
        tk_append_quoted("obtenido:", actual);
    }
}

TK_HELPER void tk_check_ptr(const void *actual, const void *expected, const char *expression,
                         int line) {
    tk_checks++;
    if (actual == expected) return;
    if (tk_fail_here(line, expression)) {
        if (expected == NULL)
            tk_append("        esperado: NULL\n        obtenido: %p\n", actual);
        else if (actual == NULL)
            tk_append("        esperado: %p\n        obtenido: NULL\n", expected);
        else
            tk_append("        esperado: %p\n        obtenido: %p\n", expected, actual);
    }
}

TK_HELPER void tk_append_ints(const char *label, const int *values, size_t n) {
    tk_append("        %s [", label);
    for (size_t i = 0; i < n; i++) tk_append(i ? ", %d" : "%d", values[i]);
    tk_append("]\n");
}

TK_HELPER void tk_check_ints(const int *actual, size_t n, const int *expected, size_t expected_n,
                          const char *expression, int line) {
    tk_checks++;
    if (actual == NULL) {
        if (tk_fail_here(line, expression)) tk_append("        obtenido: NULL\n");
        return;
    }
    if (n == expected_n && memcmp(actual, expected, n * sizeof(int)) == 0) return;
    if (tk_fail_here(line, expression)) {
        tk_append_ints("esperado:", expected, expected_n);
        tk_append_ints("obtenido:", actual, n);
    }
}

TK_HELPER void tk_check_leaks(long before, int line) {
    tk_checks++;
    long leaked = tk_live - before;
    if (leaked == 0) return;
    if (tk_fail_here(line, "memoria"))
        tk_append(leaked > 0 ? "        quedaron %ld bloque(s) sin liberar\n"
                             : "        se liberaron %ld bloque(s) de más\n",
                  leaked > 0 ? leaked : -leaked);
}

/* ── Archivos temporales ──────────────────────────────────────────────── */

TK_HELPER char tk_temp_names[32][32];
TK_HELPER int tk_temp_count;

TK_HELPER FILE *tk_temp_file(void) {
    FILE *file = tmpfile();
    if (file == NULL && tk_temp_count < 32) {
        /* En algunas instalaciones de Windows tmpfile() necesita permisos de
         * administrador. Plan B: un archivo en la carpeta actual. */
        char *name = tk_temp_names[tk_temp_count++];
        snprintf(name, sizeof tk_temp_names[0], "testkit-%d.tmp", tk_temp_count);
        file = fopen(name, "w+");
    }
    if (file == NULL) {
        perror("No pude crear un archivo temporal");
        exit(2);
    }
    return file;
}

TK_HELPER FILE *tk_input(const char *text) {
    FILE *file = tk_temp_file();
    fputs(text, file);
    rewind(file);
    return file;
}

TK_HELPER FILE *tk_output(void) { return tk_temp_file(); }

TK_HELPER const char *tk_text(FILE *file) {
    static char text[16384];
    fflush(file);
    rewind(file);
    size_t n = fread(text, 1, sizeof text - 1, file);
    text[n] = '\0';
    fclose(file);
    return text;
}

/* ── Ejecución ────────────────────────────────────────────────────────── */

TK_HELPER int tk_run_group(const TkGroup *group) {
    tk_checks = 0;
    tk_failed = 0;
    tk_report_length = 0;
    tk_report[0] = '\0';
    tk_fail_at = -1;
    long live_before = tk_live;

    if (setjmp(tk_pending_jump) != 0) {
        printf("[PENDIENTE] %s  (falta resolver %s)\n", group->name, tk_pending_function);
        return TK_PENDING;
    }
    group->run();

    int passed = tk_checks - tk_failed;
    if (tk_failed > 0) {
        printf("[FALLA]     %s  (%d/%d)\n%s", group->name, passed, tk_checks, tk_report);
        if (tk_failed > TK_MAX_REPORTED)
            printf("    ... y %d más\n", tk_failed - TK_MAX_REPORTED);
        return TK_FAIL;
    }
    long leaked = tk_live - live_before;
    if (leaked > 0) {
        printf("[MEMORIA]   %s  (%d/%d, pero quedaron %ld %s sin liberar)\n", group->name,
               passed, tk_checks, leaked, leaked == 1 ? "bloque" : "bloques");
        return TK_LEAK;
    }
    printf("[OK]        %s  (%d/%d)\n", group->name, passed, tk_checks);
    return TK_PASS;
}

#if TK_ISOLATE
TK_HELPER const char *tk_signal_text(int signal_number) {
    switch (signal_number) {
    case SIGSEGV: return "SIGSEGV: acceso inválido a memoria, como desreferenciar NULL";
    case SIGBUS: return "SIGBUS: acceso inválido a memoria";
    case SIGABRT: return "SIGABRT: abort, suele ser un double free o un free inválido";
    case SIGFPE: return "SIGFPE: operación aritmética inválida, como dividir por cero";
    case SIGALRM: return "tardó más de 10 segundos: ¿un bucle infinito?";
    default: return "terminó por una señal";
    }
}

TK_HELPER int tk_run_isolated(const TkGroup *group) {
    fflush(stdout);
    fflush(stderr);
    pid_t child = fork();
    if (child < 0) return tk_run_group(group);
    if (child == 0) {
        alarm(10);
        int outcome = tk_run_group(group);
        fflush(stdout);
        _exit(outcome);
    }
    int status = 0;
    waitpid(child, &status, 0);
    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status);
        switch (code) {
        case TK_PASS: case TK_FAIL: case TK_PENDING: case TK_LEAK: return code;
        case 42:
            printf("[ERROR]     %s  (AddressSanitizer detectó un error de memoria: el reporte "
                   "está arriba)\n", group->name);
            break;
        case 43:
            printf("[ERROR]     %s  (UndefinedBehaviorSanitizer detectó comportamiento "
                   "indefinido: el reporte está arriba)\n", group->name);
            break;
        default:
            printf("[ERROR]     %s  (el programa terminó con el código %d)\n", group->name, code);
        }
    } else if (WIFSIGNALED(status)) {
        printf("[ERROR]     %s  (%s)\n", group->name, tk_signal_text(WTERMSIG(status)));
    }
    return TK_ERROR;
}
#endif

TK_HELPER bool tk_selected(const char *name, int argc, char **argv) {
    if (argc <= 1) return true;
    size_t length = strcspn(name, " ");
    for (int i = 1; i < argc; i++)
        if (strlen(argv[i]) == length && strncmp(name, argv[i], length) == 0) return true;
    return false;
}

TK_HELPER int tk_run(const TkGroup *groups, size_t count, int argc, char **argv) {
    int selected = 0, passed = 0, pending = 0;
    for (size_t i = 0; i < count; i++) {
        if (!tk_selected(groups[i].name, argc, argv)) continue;
        selected++;
#if TK_ISOLATE
        int outcome = tk_run_isolated(&groups[i]);
#else
        int outcome = tk_run_group(&groups[i]);
#endif
        if (outcome == TK_PASS) passed++;
        if (outcome == TK_PENDING) pending++;
    }
    for (int i = 0; i < tk_temp_count; i++) remove(tk_temp_names[i]);

    if (selected == 0) {
        printf("Ningún grupo coincide. Los grupos son:\n");
        for (size_t i = 0; i < count; i++) printf("    %s\n", groups[i].name);
        return 2;
    }
    printf("\n%d/%d ejercicios completos", passed, selected);
    if (pending > 0) printf(" (%d %s)", pending, pending == 1 ? "pendiente" : "pendientes");
    printf(".\n");
    return passed == selected ? 0 : 1;
}

#endif

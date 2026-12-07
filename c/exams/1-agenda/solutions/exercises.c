/* Solución de referencia del examen 1 · Agenda de turnos. */
#include <stdlib.h>
#include <string.h>
#include "../exercises.h"

/* ── Ejercicio 1 ── */

static bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

bool parse_time(const char *s, Time *out) {
    for (int i = 0; i < 5; i++)
        if (i == 2 ? s[i] != ':' : !is_digit(s[i])) return false;
    if (s[5] != '\0') return false;
    int hour = (s[0] - '0') * 10 + (s[1] - '0');
    int minute = (s[3] - '0') * 10 + (s[4] - '0');
    if (hour > 23 || minute > 59) return false;
    out->hour = hour;
    out->minute = minute;
    return true;
}

int to_minutes(Time t) {
    return t.hour * 60 + t.minute;
}

Time from_minutes(int minutes) {
    return (Time){minutes / 60, minutes % 60};
}

/* ── Ejercicio 2 ── */

void agenda_init(Agenda *agenda) {
    agenda->head = NULL;
    agenda->next_id = 1;
}

static int end_of(const Appointment *a) {
    return to_minutes(a->start) + a->minutes;
}

static bool overlaps(int start, int end, const Appointment *other) {
    return start < end_of(other) && to_minutes(other->start) < end;
}

static char *copy_string(const char *s) {
    size_t size = strlen(s) + 1;
    char *copy = malloc(size);
    if (copy != NULL) memcpy(copy, s, size);
    return copy;
}

/* Primero se valida todo y recién después se reserva: así un error de
 * validación no tiene nada que deshacer. Si falla la segunda reserva, se
 * libera la primera. */
int agenda_add(Agenda *agenda, const char *patient, Time start, int minutes) {
    int begin = to_minutes(start);
    if (minutes <= 0 || begin + minutes > MINUTES_PER_DAY) return AGENDA_INVALID;
    for (const Appointment *a = agenda->head; a != NULL; a = a->next)
        if (overlaps(begin, begin + minutes, a)) return AGENDA_OVERLAP;

    Appointment *node = malloc(sizeof *node);
    if (node == NULL) return AGENDA_NO_MEMORY;
    node->patient = copy_string(patient);
    if (node->patient == NULL) {
        free(node);
        return AGENDA_NO_MEMORY;
    }
    node->id = agenda->next_id++;
    node->start = start;
    node->minutes = minutes;

    Appointment **link = &agenda->head;
    while (*link != NULL && to_minutes((*link)->start) < begin) link = &(*link)->next;
    node->next = *link;
    *link = node;
    return node->id;
}

/* ── Ejercicio 3 ── */

static void free_appointment(Appointment *a) {
    free(a->patient);
    free(a);
}

bool agenda_cancel(Agenda *agenda, int id) {
    for (Appointment **link = &agenda->head; *link != NULL; link = &(*link)->next) {
        if ((*link)->id == id) {
            Appointment *dead = *link;
            *link = dead->next;
            free_appointment(dead);
            return true;
        }
    }
    return false;
}

void agenda_free(Agenda *agenda) {
    Appointment *a = agenda->head;
    while (a != NULL) {
        Appointment *next = a->next;
        free_appointment(a);
        a = next;
    }
    agenda->head = NULL;
}

/* ── Ejercicio 4 ── */

void agenda_print(FILE *out, const Agenda *agenda) {
    if (agenda->head == NULL) {
        fputs("(sin turnos)\n", out);
        return;
    }
    for (const Appointment *a = agenda->head; a != NULL; a = a->next) {
        int end = end_of(a); /* puede valer 1440: se imprime 24:00 */
        fprintf(out, "%02d:%02d-%02d:%02d %s (#%d)\n", a->start.hour, a->start.minute, end / 60,
                end % 60, a->patient, a->id);
    }
}

/* Como la lista está ordenada, alcanza con mirar cada hueco entre turnos:
 * el candidato empieza en `from` y, cada vez que choca con un turno, pasa al
 * final de ese turno. */
bool agenda_first_gap(const Agenda *agenda, Time from, int minutes, Time *out) {
    if (minutes <= 0) return false;
    int candidate = to_minutes(from);
    for (const Appointment *a = agenda->head; a != NULL; a = a->next) {
        if (end_of(a) <= candidate) continue;                 /* ya pasó */
        if (candidate + minutes <= to_minutes(a->start)) break; /* entra antes */
        candidate = end_of(a);
    }
    if (candidate + minutes > MINUTES_PER_DAY) return false;
    *out = from_minutes(candidate);
    return true;
}

/* Examen 1 · Agenda de turnos. La consigna está en ../README.md y en exercises.c. */
#ifndef EXERCISES_H
#define EXERCISES_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
    int hour;   /* 0 a 23 */
    int minute; /* 0 a 59 */
} Time;

typedef struct Appointment {
    int id;
    char *patient; /* copia propia, reservada con malloc */
    Time start;
    int minutes;   /* duración, mayor que 0 */
    struct Appointment *next;
} Appointment;

/* Los turnos, ordenados por hora de inicio. */
typedef struct {
    Appointment *head;
    int next_id; /* el id que va a recibir el próximo turno: empieza en 1 */
} Agenda;

/* Lo que devuelve agenda_add cuando no puede agregar el turno. */
#define AGENDA_INVALID (-1)
#define AGENDA_OVERLAP (-2)
#define AGENDA_NO_MEMORY (-3)

#define MINUTES_PER_DAY (24 * 60)

/* Ejercicio 1 */
bool parse_time(const char *s, Time *out);
int to_minutes(Time t);
Time from_minutes(int minutes);

/* Ejercicio 2 */
void agenda_init(Agenda *agenda);
int agenda_add(Agenda *agenda, const char *patient, Time start, int minutes);

/* Ejercicio 3 */
bool agenda_cancel(Agenda *agenda, int id);
void agenda_free(Agenda *agenda);

/* Ejercicio 4 */
void agenda_print(FILE *out, const Agenda *agenda);
bool agenda_first_gap(const Agenda *agenda, Time from, int minutes, Time *out);

#endif

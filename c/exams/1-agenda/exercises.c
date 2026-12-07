/* # Examen 1 · Agenda de turnos (2 h)
 *
 * Un consultorio guarda sus turnos del día en una lista enlazada ordenada
 * por hora de inicio. Cada turno tiene una copia propia del nombre del
 * paciente. Los tipos están en exercises.h.
 *
 * Toda reserva puede fallar: si falla, la agenda queda exactamente como
 * estaba y no queda memoria sin liberar.
 *
 *     .\test.ps1 exams/1-agenda
 *     .\test.ps1 exams/1-agenda ej2
 */
#include <stdlib.h>
#include <string.h>
#include "exercises.h"
#include "todo.h"

/* ── Ejercicio 1 (15 pts) ──────────────────────────────────────────────────
 * parse_time lee "HH:MM" (exactamente cinco caracteres, 00:00 a 23:59). Si es
 * válida, la escribe en *out y devuelve true; si no, devuelve false sin
 * tocar *out.
 * to_minutes pasa una hora a minutos desde las 00:00 (09:30 → 570), y
 * from_minutes hace lo contrario (0 <= minutes < MINUTES_PER_DAY). */
bool parse_time(const char *s, Time *out) {
    TODO();
}

int to_minutes(Time t) {
    TODO();
}

Time from_minutes(int minutes) {
    TODO();
}

/* ── Ejercicio 2 (30 pts) ──────────────────────────────────────────────────
 * agenda_init deja la agenda vacía, con next_id == 1.
 *
 * agenda_add agrega un turno y devuelve su id. Verificá EN ESTE ORDEN:
 *   1. minutes <= 0, o el turno termina después de las 24:00:
 *      AGENDA_INVALID.
 *   2. Se superpone con otro turno: AGENDA_OVERLAP. Dos turnos se
 *      superponen si cada uno empieza antes de que termine el otro; un turno
 *      que empieza justo cuando termina otro NO se superpone.
 *   3. Falla una reserva: AGENDA_NO_MEMORY.
 * Si todo sale bien, el turno recibe next_id (que avanza en 1), con una
 * COPIA del nombre, y queda en la lista ordenada por hora de inicio.
 * Si devuelve un error, next_id no cambia. */
void agenda_init(Agenda *agenda) {
    TODO();
}

int agenda_add(Agenda *agenda, const char *patient, Time start, int minutes) {
    TODO();
}

/* ── Ejercicio 3 (15 pts) ──────────────────────────────────────────────────
 * agenda_cancel saca el turno con ese id y libera todo lo suyo. Devuelve
 * false si no existe.
 * agenda_free libera todos los turnos y deja la agenda vacía (next_id no
 * cambia). */
bool agenda_cancel(Agenda *agenda, int id) {
    TODO();
}

void agenda_free(Agenda *agenda) {
    TODO();
}

/* ── Ejercicio 4 (20 pts) ──────────────────────────────────────────────────
 * agenda_print escribe un turno por línea, con el formato
 * "09:30-10:00 Ana (#1)\n". Un turno que termina a medianoche se imprime
 * con "24:00". Si no hay turnos, "(sin turnos)\n".
 *
 * agenda_first_gap busca el primer horario de inicio, a partir de `from`
 * (inclusive), en el que entra un turno nuevo de `minutes` minutos sin
 * superponerse y terminando a más tardar a las 24:00. Si lo encuentra, lo
 * escribe en *out y devuelve true; si no (o si minutes <= 0), devuelve
 * false. */
void agenda_print(FILE *out, const Agenda *agenda) {
    TODO();
}

bool agenda_first_gap(const Agenda *agenda, Time from, int minutes, Time *out) {
    TODO();
}

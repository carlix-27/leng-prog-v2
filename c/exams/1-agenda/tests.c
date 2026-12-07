#include "testkit.h"
#include "exercises.h"

#define T(h, m) ((Time){(h), (m)})

/* Arma turnos sin usar agenda_add, así los ejercicios 3 y 4 se prueban por
 * separado. Los turnos se agregan al final: hay que pasarlos en orden. */
static void push_back(Agenda *agenda, int id, const char *patient, Time start, int minutes) {
    Appointment *node = malloc(sizeof *node);
    node->id = id;
    node->patient = malloc(strlen(patient) + 1);
    strcpy(node->patient, patient);
    node->start = start;
    node->minutes = minutes;
    node->next = NULL;
    Appointment **link = &agenda->head;
    while (*link != NULL) link = &(*link)->next;
    *link = node;
}

static void drop(Agenda *agenda) {
    Appointment *a = agenda->head;
    while (a != NULL) {
        Appointment *next = a->next;
        free(a->patient);
        free(a);
        a = next;
    }
    agenda->head = NULL;
}

static Agenda sample(void) {
    Agenda agenda = {NULL, 4};
    push_back(&agenda, 2, "Beto", T(9, 0), 60);
    push_back(&agenda, 1, "Ana", T(10, 0), 30);
    push_back(&agenda, 3, "Caro", T(11, 0), 15);
    return agenda;
}

/* Copia los ids en orden y devuelve cuántos hay. */
static int ids_of(const Agenda *agenda, int out[16]) {
    int n = 0;
    for (const Appointment *a = agenda->head; a != NULL && n < 16; a = a->next) out[n++] = a->id;
    return n;
}
#define CHECK_IDS(agenda, ...)                  \
    do {                                        \
        int ids_[16];                           \
        int n_ = ids_of(&(agenda), ids_);       \
        CHECK_INTS(ids_, n_, __VA_ARGS__);      \
    } while (0)

static void ej1(void) {
    Time t = {-1, -1};
    CHECK(parse_time("09:30", &t));
    CHECK_INT(t.hour, 9);
    CHECK_INT(t.minute, 30);
    CHECK(parse_time("23:59", &t));
    CHECK_INT(t.hour * 100 + t.minute, 2359);
    t = T(7, 7);
    CHECK(!parse_time("24:00", &t));
    CHECK(!parse_time("12:60", &t));
    CHECK(!parse_time("9:30", &t));
    CHECK(!parse_time("09:300", &t));
    CHECK(!parse_time("09-30", &t));
    CHECK(!parse_time("", &t));
    CHECK_INT(t.hour * 100 + t.minute, 707);

    CHECK_INT(to_minutes(T(9, 30)), 570);
    CHECK_INT(to_minutes(T(0, 0)), 0);
    CHECK_INT(to_minutes(T(23, 59)), 1439);
    Time back = from_minutes(570);
    CHECK_INT(back.hour, 9);
    CHECK_INT(back.minute, 30);
    back = from_minutes(1439);
    CHECK_INT(back.hour * 100 + back.minute, 2359);
    back = from_minutes(0);
    CHECK_INT(back.hour + back.minute, 0);
}

static void ej2(void) {
    long before = tk_live_allocs();
    Agenda agenda = {(Appointment *)1, 99};
    agenda_init(&agenda);
    CHECK_NULL(agenda.head);
    CHECK_INT(agenda.next_id, 1);

    CHECK_INT(agenda_add(&agenda, "Ana", T(10, 0), 30), 1);
    CHECK_INT(agenda_add(&agenda, "Beto", T(9, 0), 60), 2);
    CHECK_INT(agenda_add(&agenda, "Caro", T(11, 0), 15), 3);
    CHECK_IDS(agenda, 2, 1, 3);
    CHECK_STR(agenda.head ? agenda.head->patient : NULL, "Beto");

    char buffer[] = "Dani";
    CHECK_INT(agenda_add(&agenda, buffer, T(12, 0), 30), 4);
    buffer[0] = 'X';
    const Appointment *last = agenda.head;
    while (last != NULL && last->next != NULL) last = last->next;
    CHECK_STR(last ? last->patient : NULL, "Dani");
    CHECK(last == NULL || last->patient != buffer);

    CHECK_INT(agenda_add(&agenda, "Eva", T(14, 0), 0), AGENDA_INVALID);
    CHECK_INT(agenda_add(&agenda, "Eva", T(23, 30), 31), AGENDA_INVALID);
    CHECK_INT(agenda_add(&agenda, "Eva", T(9, 30), 0), AGENDA_INVALID);
    CHECK_INT(agenda_add(&agenda, "Eva", T(9, 30), 10), AGENDA_OVERLAP);
    CHECK_INT(agenda_add(&agenda, "Eva", T(10, 20), 20), AGENDA_OVERLAP);
    CHECK_INT(agenda_add(&agenda, "Eva", T(8, 0), 61), AGENDA_OVERLAP);
    CHECK_INT(agenda_add(&agenda, "Eva", T(8, 30), 240), AGENDA_OVERLAP);
    CHECK_INT(agenda.next_id, 5);

    long blocks = tk_live_allocs();
    tk_fail_alloc(0);
    CHECK_INT(agenda_add(&agenda, "Fede", T(15, 0), 30), AGENDA_NO_MEMORY);
    tk_fail_alloc(1);
    CHECK_INT(agenda_add(&agenda, "Fede", T(15, 0), 30), AGENDA_NO_MEMORY);
    tk_fail_alloc_cancel();
    CHECK_INT(tk_live_allocs() - blocks, 0);
    CHECK_INT(agenda.next_id, 5);

    CHECK_INT(agenda_add(&agenda, "Zoe", T(23, 30), 30), 5);
    CHECK_INT(agenda_add(&agenda, "Gus", T(10, 30), 30), 6);
    CHECK_IDS(agenda, 2, 1, 6, 3, 4, 5);
    drop(&agenda);
    CHECK_NO_LEAKS(before);
}

static void ej3(void) {
    long before = tk_live_allocs();
    Agenda agenda = sample();
    CHECK(agenda_cancel(&agenda, 1));
    CHECK_IDS(agenda, 2, 3);
    CHECK(!agenda_cancel(&agenda, 1));
    CHECK(!agenda_cancel(&agenda, 42));
    CHECK(agenda_cancel(&agenda, 2));
    CHECK_IDS(agenda, 3);
    CHECK(agenda_cancel(&agenda, 3));
    CHECK_NULL(agenda.head);
    CHECK(!agenda_cancel(&agenda, 3));
    CHECK_NO_LEAKS(before);

    agenda = sample();
    agenda_free(&agenda);
    CHECK_NULL(agenda.head);
    CHECK_INT(agenda.next_id, 4);
    agenda_free(&agenda);
    CHECK_NO_LEAKS(before);
}

static void ej4(void) {
    long before = tk_live_allocs();
    Agenda agenda = sample();
    push_back(&agenda, 7, "Zoe", T(23, 30), 30);
    FILE *out = tk_output();
    agenda_print(out, &agenda);
    CHECK_STR(tk_text(out), "09:00-10:00 Beto (#2)\n10:00-10:30 Ana (#1)\n"
                            "11:00-11:15 Caro (#3)\n23:30-24:00 Zoe (#7)\n");
    Agenda empty = {NULL, 1};
    out = tk_output();
    agenda_print(out, &empty);
    CHECK_STR(tk_text(out), "(sin turnos)\n");
    drop(&agenda);

    agenda = sample();
    Time gap = {-1, -1};
    CHECK(agenda_first_gap(&agenda, T(8, 0), 30, &gap));
    CHECK_INT(to_minutes(gap), to_minutes(T(8, 0)));
    CHECK(agenda_first_gap(&agenda, T(8, 0), 60, &gap));
    CHECK_INT(to_minutes(gap), to_minutes(T(8, 0)));
    CHECK(agenda_first_gap(&agenda, T(8, 0), 61, &gap));
    CHECK_INT(to_minutes(gap), to_minutes(T(11, 15)));
    CHECK(agenda_first_gap(&agenda, T(9, 30), 30, &gap));
    CHECK_INT(to_minutes(gap), to_minutes(T(10, 30)));
    CHECK(agenda_first_gap(&agenda, T(10, 45), 15, &gap));
    CHECK_INT(to_minutes(gap), to_minutes(T(10, 45)));
    CHECK(agenda_first_gap(&agenda, T(10, 50), 15, &gap));
    CHECK_INT(to_minutes(gap), to_minutes(T(11, 15)));
    CHECK(agenda_first_gap(&agenda, T(23, 45), 15, &gap));
    CHECK_INT(to_minutes(gap), to_minutes(T(23, 45)));
    gap = T(1, 1);
    CHECK(!agenda_first_gap(&agenda, T(23, 50), 15, &gap));
    CHECK(!agenda_first_gap(&agenda, T(8, 0), 0, &gap));
    CHECK_INT(to_minutes(gap), 61);
    CHECK(agenda_first_gap(&empty, T(0, 0), MINUTES_PER_DAY, &gap));
    CHECK_INT(to_minutes(gap), 0);
    drop(&agenda);
    CHECK_NO_LEAKS(before);
}

TK_MAIN({"ej1 parse_time, to_minutes, from_minutes", ej1},
        {"ej2 agenda_init, agenda_add", ej2},
        {"ej3 agenda_cancel, agenda_free", ej3},
        {"ej4 agenda_print, agenda_first_gap", ej4})

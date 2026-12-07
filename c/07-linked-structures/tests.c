#include "testkit.h"
#include "exercises.h"

/* Ayudas de las pruebas: arman y liberan listas sin usar tus funciones, así
 * cada ejercicio se prueba por separado. */

static List make_list(const int values[], int n) {
    List list = {NULL};
    for (int i = n - 1; i >= 0; i--) {
        Node *node = malloc(sizeof *node);
        node->value = values[i];
        node->next = list.head;
        list.head = node;
    }
    return list;
}
#define LIST(...) \
    make_list((const int[]){__VA_ARGS__}, sizeof((const int[]){__VA_ARGS__}) / sizeof(int))

static void drop_nodes(Node *node) {
    while (node != NULL) {
        Node *next = node->next;
        free(node);
        node = next;
    }
}

/* Copia los valores de la lista a `out` (hasta 64) y devuelve cuántos hay. */
static int values_of(const Node *node, int out[64]) {
    int n = 0;
    for (; node != NULL && n < 64; node = node->next) out[n++] = node->value;
    return n;
}
#define CHECK_LIST(list, ...)                       \
    do {                                            \
        int values_[64];                            \
        int n_ = values_of((list).head, values_);   \
        CHECK_INTS(values_, n_, __VA_ARGS__);       \
    } while (0)
#define CHECK_EMPTY(list) CHECK_NULL((list).head)

static void ej1(void) {
    long before = tk_live_allocs();
    Stack s = stack_create();
    CHECK_NOT_NULL(s);
    if (s == NULL) return;
    CHECK_NULL(*s);
    CHECK(stack_push(s, 10));
    CHECK(stack_push(s, 20));
    CHECK(stack_push(s, 30));
    int out = 0;
    CHECK(stack_pop(s, &out));
    CHECK_INT(out, 30);
    CHECK(stack_pop(s, &out));
    CHECK_INT(out, 20);
    CHECK(stack_push(s, 40));
    tk_fail_alloc(0);
    CHECK(!stack_push(s, 99));
    CHECK(stack_pop(s, &out));
    CHECK_INT(out, 40);
    CHECK(stack_pop(s, &out));
    CHECK_INT(out, 10);
    out = 7;
    CHECK(!stack_pop(s, &out));
    CHECK_INT(out, 7);
    CHECK(stack_push(s, 1));
    CHECK(stack_push(s, 2));
    stack_delete(s);
    tk_fail_alloc(0);
    CHECK_NULL(stack_create());
    CHECK_NO_LEAKS(before);
}

static void ej2(void) {
    long before = tk_live_allocs();
    List list = {(Node *)1};
    list_init(&list);
    CHECK_EMPTY(list);
    CHECK_INT(list_len(&list), 0);
    CHECK(!list_find(&list, 1));
    CHECK(list_prepend(&list, 3));
    CHECK(list_prepend(&list, 2));
    CHECK(list_prepend(&list, 1));
    CHECK_LIST(list, 1, 2, 3);
    CHECK_INT(list_len(&list), 3);
    CHECK(list_find(&list, 1));
    CHECK(list_find(&list, 3));
    CHECK(!list_find(&list, 4));
    tk_fail_alloc(0);
    CHECK(!list_prepend(&list, 0));
    CHECK_LIST(list, 1, 2, 3);
    drop_nodes(list.head);
    CHECK_NO_LEAKS(before);
}

static void ej3(void) {
    long before = tk_live_allocs();
    List list = {NULL};
    CHECK(list_append(&list, 1));
    CHECK(list_append(&list, 2));
    CHECK(list_append(&list, 3));
    CHECK_LIST(list, 1, 2, 3);
    tk_fail_alloc(0);
    CHECK(!list_append(&list, 4));
    CHECK_LIST(list, 1, 2, 3);

    FILE *out = tk_output();
    list_print(out, &list);
    CHECK_STR(tk_text(out), "[1, 2, 3]\n");
    List empty = {NULL};
    out = tk_output();
    list_print(out, &empty);
    CHECK_STR(tk_text(out), "[]\n");
    List one = LIST(-5);
    out = tk_output();
    list_print(out, &one);
    CHECK_STR(tk_text(out), "[-5]\n");

    list_free(&list);
    CHECK_EMPTY(list);
    list_free(&list);
    list_free(&one);
    CHECK_EMPTY(one);
    CHECK_NO_LEAKS(before);
}

static void ej4(void) {
    long before = tk_live_allocs();
    List list = LIST(1, 2, 3, 2, 4);
    CHECK(list_delete(&list, 2));
    CHECK_LIST(list, 1, 3, 2, 4);
    CHECK(list_delete(&list, 1));
    CHECK_LIST(list, 3, 2, 4);
    CHECK(list_delete(&list, 4));
    CHECK_LIST(list, 3, 2);
    CHECK(!list_delete(&list, 9));
    CHECK_LIST(list, 3, 2);
    CHECK(list_delete(&list, 3));
    CHECK(list_delete(&list, 2));
    CHECK_EMPTY(list);
    CHECK(!list_delete(&list, 2));
    CHECK_NO_LEAKS(before);
}

static void ej5(void) {
    long before = tk_live_allocs();
    Queue q = {(Node *)1, (Node *)1};
    queue_init(&q);
    CHECK(queue_is_empty(&q));
    CHECK_INT(queue_dequeue(&q), -1);
    CHECK(queue_enqueue(&q, -1));
    CHECK(queue_enqueue(&q, 8));
    CHECK(!queue_is_empty(&q));
    CHECK_INT(queue_dequeue(&q), -1);
    CHECK_INT(queue_dequeue(&q), 8);
    CHECK(queue_is_empty(&q));
    CHECK_NULL(q.back);
    CHECK_INT(queue_dequeue(&q), -1);
    CHECK(queue_enqueue(&q, 3));
    CHECK(queue_enqueue(&q, 4));
    tk_fail_alloc(0);
    CHECK(!queue_enqueue(&q, 5));
    int out = 0;
    CHECK(queue_try_dequeue(&q, &out));
    CHECK_INT(out, 3);
    CHECK(queue_try_dequeue(&q, &out));
    CHECK_INT(out, 4);
    out = 42;
    CHECK(!queue_try_dequeue(&q, &out));
    CHECK_INT(out, 42);

    for (int i = 0; i < 5; i++) queue_enqueue(&q, i);
    queue_free(&q);
    CHECK(queue_is_empty(&q));
    CHECK_NULL(q.back);
    queue_free(&q);
    CHECK_NO_LEAKS(before);
}

static void ej6(void) {
    long before = tk_live_allocs();
    List a = LIST(5, 2, 9, 1, 5, -3);
    list_selection_sort(&a);
    CHECK_LIST(a, -3, 1, 2, 5, 5, 9);
    List b = LIST(5, 2, 9, 1, 5, -3);
    list_bubble_sort(&b);
    CHECK_LIST(b, -3, 1, 2, 5, 5, 9);
    List sorted = LIST(1, 2, 3);
    list_bubble_sort(&sorted);
    CHECK_LIST(sorted, 1, 2, 3);
    List one = LIST(7);
    list_selection_sort(&one);
    CHECK_LIST(one, 7);
    List empty = {NULL};
    list_selection_sort(&empty);
    list_bubble_sort(&empty);
    CHECK_EMPTY(empty);
    drop_nodes(a.head);
    drop_nodes(b.head);
    drop_nodes(sorted.head);
    drop_nodes(one.head);
    CHECK_NO_LEAKS(before);
}

static void ej7(void) {
    long before = tk_live_allocs();
    List list = LIST(5, 2, 9, 1, -3);
    Node *nodes[5];
    int n = 0;
    for (Node *node = list.head; node != NULL; node = node->next) nodes[n++] = node;
    long calls = tk_alloc_count();

    list_insertion_sort(&list);
    CHECK_LIST(list, -3, 1, 2, 5, 9);
    CHECK_INT(tk_alloc_count() - calls, 0);
    /* Cada nodo conserva su valor: se movieron los nodos, no los valores. */
    int original[] = {5, 2, 9, 1, -3};
    bool kept = true;
    for (int i = 0; i < 5; i++) kept = kept && nodes[i]->value == original[i];
    CHECK(kept);
    CHECK_PTR(list.head, nodes[4]);

    List repeated = LIST(2, 1, 2, 1);
    Node *first_two = repeated.head, *first_one = repeated.head->next;
    list_insertion_sort(&repeated);
    CHECK_LIST(repeated, 1, 1, 2, 2);
    CHECK_PTR(repeated.head, first_one);
    CHECK_PTR(repeated.head->next->next, first_two);

    List empty = {NULL};
    list_insertion_sort(&empty);
    CHECK_EMPTY(empty);
    drop_nodes(list.head);
    drop_nodes(repeated.head);
    CHECK_NO_LEAKS(before);
}

static void ej8(void) {
    long before = tk_live_allocs();
    List list = LIST(1, 2, 3, 4);
    Node *last = list.head->next->next->next;
    list_reverse(&list);
    CHECK_LIST(list, 4, 3, 2, 1);
    CHECK_PTR(list.head, last);
    List one = LIST(1);
    list_reverse(&one);
    CHECK_LIST(one, 1);
    List empty = {NULL};
    list_reverse(&empty);
    CHECK_EMPTY(empty);

    List values = LIST(7, 7, 1, 7, 2, 7);
    CHECK_INT(list_remove_all(&values, 7), 4);
    CHECK_LIST(values, 1, 2);
    CHECK_INT(list_remove_all(&values, 9), 0);
    CHECK_LIST(values, 1, 2);
    List all = LIST(3, 3, 3);
    CHECK_INT(list_remove_all(&all, 3), 3);
    CHECK_EMPTY(all);

    drop_nodes(list.head);
    drop_nodes(one.head);
    drop_nodes(values.head);
    CHECK_NO_LEAKS(before);
}

static void ej9(void) {
    long before = tk_live_allocs();
    List a = LIST(1, 4, 4, 9);
    List b = LIST(2, 4, 10, 12);
    Node *a_four = a.head->next, *b_four = b.head->next;
    long calls = tk_alloc_count();
    List merged = list_merge_sorted(&a, &b);
    CHECK_INT(tk_alloc_count() - calls, 0);
    CHECK_LIST(merged, 1, 2, 4, 4, 4, 9, 10, 12);
    CHECK_EMPTY(a);
    CHECK_EMPTY(b);
    Node *third = merged.head ? merged.head->next->next : NULL;
    CHECK_PTR(third, a_four);
    CHECK_PTR(third ? third->next->next : NULL, b_four);

    List empty = {NULL};
    List c = LIST(1, 2);
    List same = list_merge_sorted(&empty, &c);
    CHECK_LIST(same, 1, 2);
    CHECK_EMPTY(c);
    List none = list_merge_sorted(&empty, &c);
    CHECK_EMPTY(none);

    drop_nodes(merged.head);
    drop_nodes(same.head);
    CHECK_NO_LEAKS(before);
}

TK_MAIN({"ej1 stack_create, stack_push, stack_pop, stack_delete", ej1},
        {"ej2 list_init, list_prepend, list_len, list_find", ej2},
        {"ej3 list_append, list_print, list_free", ej3},
        {"ej4 list_delete", ej4},
        {"ej5 queue", ej5},
        {"ej6 list_selection_sort, list_bubble_sort", ej6},
        {"ej7 list_insertion_sort", ej7},
        {"ej8 list_reverse, list_remove_all", ej8},
        {"ej9 list_merge_sorted", ej9})

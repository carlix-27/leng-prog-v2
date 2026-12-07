#include "testkit.h"
#include "exercises.h"

/* Corre `function` sobre un archivo con `text` y devuelve lo que escribió. */
static const char *transform(void (*function)(FILE *, FILE *), const char *text) {
    FILE *in = tk_input(text);
    FILE *out = tk_output();
    function(in, out);
    fclose(in);
    return tk_text(out);
}

static long on_text(long (*function)(FILE *), const char *text) {
    FILE *in = tk_input(text);
    long result = function(in);
    fclose(in);
    return result;
}

static void ej1(void) {
    CHECK_INT(on_text(count_chars, "hola\n"), 5);
    CHECK_INT(on_text(count_chars, ""), 0);
    CHECK_INT(on_text(count_chars, "a\tb c\n\n"), 7);
    CHECK_INT(on_text(count_chars, "\xFF\xFF"), 2);
}

static void ej2(void) {
    CHECK_STR(transform(copy_file, "Hola\nmundo\n"), "Hola\nmundo\n");
    CHECK_STR(transform(copy_file, ""), "");
    CHECK_STR(transform(copy_file, "sin salto"), "sin salto");
    CHECK_INT(on_text(count_lines, "a\nb\n"), 2);
    CHECK_INT(on_text(count_lines, "a\nb"), 2);
    CHECK_INT(on_text(count_lines, ""), 0);
    CHECK_INT(on_text(count_lines, "\n"), 1);
    CHECK_INT(on_text(count_lines, "\n\n\n"), 3);
    CHECK_INT(on_text(count_lines, "una sola"), 1);
}

static void ej3(void) {
    long counts[3] = {9, 9, 9};
    FILE *in = tk_input("uno dos\ttres\n cuatro  cinco\n\t\n");
    count_whitespace(in, counts);
    fclose(in);
    CHECK_INT(counts[0], 3);
    CHECK_INT(counts[1], 4);
    CHECK_INT(counts[2], 2);
    in = tk_input("");
    count_whitespace(in, counts);
    fclose(in);
    CHECK_INT(counts[0] + counts[1] + counts[2], 0);
}

static void ej4(void) {
    CHECK_STR(transform(compact_spaces_file, "  sol   y mar \n"), " sol y mar \n");
    CHECK_STR(transform(compact_spaces_file, "a  b\n\n  c"), "a b\n\n c");
    CHECK_STR(transform(compact_spaces_file, "tabs\t\tquedan"), "tabs\t\tquedan");
    CHECK_STR(transform(compact_spaces_file, ""), "");
    CHECK_STR(transform(compact_spaces_file, "     "), " ");
}

static void ej5(void) {
    CHECK_STR(transform(words_per_line, "Hola mundo\nEsto es un ejemplo\nC es divertido\n"),
              "2\n4\n3\n");
    CHECK_STR(transform(words_per_line, "Hola mundo\nEsto es un ejemplo\nC es divertido"),
              "2\n4\n3\n");
    CHECK_STR(transform(words_per_line, "a\n\n  b \t c  \n"), "1\n0\n2\n");
    CHECK_STR(transform(words_per_line, ""), "");
    CHECK_STR(transform(words_per_line, "\n"), "0\n");
}

static void ej6(void) {
    const char *path = "testkit-numbers.tmp";
    int values[] = {4, -8, 15, 16, 23, 42};
    CHECK(write_numbers(path, values, 6));
    FILE *file = fopen(path, "r");
    CHECK_STR(file ? tk_text(file) : NULL, "4\n-8\n15\n16\n23\n42\n");

    int read[10] = {0};
    CHECK_INT(read_numbers(path, read, 10), 6);
    CHECK_INTS(read, 6, 4, -8, 15, 16, 23, 42);
    int few[3] = {0};
    CHECK_INT(read_numbers(path, few, 3), 3);
    CHECK_INTS(few, 3, 4, -8, 15);

    int two[] = {1, 2};
    CHECK(write_numbers(path, two, 2));
    CHECK_INT(read_numbers(path, read, 10), 2);
    remove(path);

    CHECK(!write_numbers("no-existe/numeros.txt", values, 6));
    CHECK_INT(read_numbers("no-existe/numeros.txt", read, 10), -1);
}

static void ej7(void) {
    FILE *in = tk_input("4 8 15\n16 23 42\n");
    FILE *out = tk_output();
    CHECK_INT(stats_report(in, out), 6);
    CHECK_STR(tk_text(out), "cantidad: 6\npromedio: 18.00\nmáximo: 42\nmínimo: 4\n");
    fclose(in);

    in = tk_input("-5 -1 -9 fin 100");
    out = tk_output();
    CHECK_INT(stats_report(in, out), 3);
    CHECK_STR(tk_text(out), "cantidad: 3\npromedio: -5.00\nmáximo: -1\nmínimo: -9\n");
    fclose(in);

    in = tk_input("7");
    out = tk_output();
    CHECK_INT(stats_report(in, out), 1);
    CHECK_STR(tk_text(out), "cantidad: 1\npromedio: 7.00\nmáximo: 7\nmínimo: 7\n");
    fclose(in);

    in = tk_input("nada");
    out = tk_output();
    CHECK_INT(stats_report(in, out), 0);
    CHECK_STR(tk_text(out), "sin datos\n");
    fclose(in);
}

static void ej8(void) {
    CHECK_STR(transform(word_length_histogram, "Hola, mundo! C es divertido"),
              "1 | #\n2 | #\n4 | #\n5 | #\n9 | #\n");
    CHECK_STR(transform(word_length_histogram, "la casa\tde la\nmesa -- y el sol\n"),
              "1 | #\n2 | ####\n3 | #\n4 | ##\n");
    CHECK_STR(transform(word_length_histogram,
                        "electroencefalografista no cuenta pero quince letras: "
                        "abcdefghijklmno"),
              "2 | #\n4 | #\n6 | ###\n15 | #\n");
    CHECK_STR(transform(word_length_histogram, ""), "");
    CHECK_STR(transform(word_length_histogram, " ... ?? "), "");
}

static void ej9(void) {
    char line[64];
    FILE *in = tk_input("corta\nesta es la mas larga\nmedia\n");
    CHECK_INT(longest_line(in, line, sizeof line), 20);
    CHECK_STR(line, "esta es la mas larga");
    fclose(in);

    char small[5];
    in = tk_input("corta\nesta es la mas larga\nmedia\n");
    CHECK_INT(longest_line(in, small, sizeof small), 20);
    CHECK_STR(small, "esta");
    fclose(in);

    in = tk_input("uno\ndos");
    CHECK_INT(longest_line(in, line, sizeof line), 3);
    CHECK_STR(line, "uno");
    fclose(in);

    in = tk_input("a\nbb\nla ultima sin salto");
    CHECK_INT(longest_line(in, line, sizeof line), 19);
    CHECK_STR(line, "la ultima sin salto");
    fclose(in);

    in = tk_input("\n");
    CHECK_INT(longest_line(in, line, sizeof line), 0);
    CHECK_STR(line, "");
    fclose(in);

    in = tk_input("");
    CHECK_INT(longest_line(in, line, sizeof line), -1);
    fclose(in);
}

TK_MAIN({"ej1 count_chars", ej1},
        {"ej2 copy_file, count_lines", ej2},
        {"ej3 count_whitespace", ej3},
        {"ej4 compact_spaces_file", ej4},
        {"ej5 words_per_line", ej5},
        {"ej6 write_numbers, read_numbers", ej6},
        {"ej7 stats_report", ej7},
        {"ej8 word_length_histogram", ej8},
        {"ej9 longest_line", ej9})

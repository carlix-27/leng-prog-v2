#include "testkit.h"
#include "exercises.h"

static int sign(int x) { return (x > 0) - (x < 0); }

static void ej1(void) {
    int a[] = {4, -2, 9, 0, 9, 3};
    CHECK_INT(array_max(a, 6), 9);
    CHECK_INT(array_min(a, 6), -2);
    CHECK_DBL(array_average(a, 6), 23.0 / 6);
    int one[] = {-7};
    CHECK_INT(array_max(one, 1), -7);
    CHECK_INT(array_min(one, 1), -7);
    int two[] = {1, 2};
    CHECK_DBL(array_average(two, 2), 1.5);
    int big[] = {2000000000, 2000000000};
    CHECK_DBL(array_average(big, 2), 2000000000.0);
    int negatives[] = {-5, -1, -9};
    CHECK_INT(array_max(negatives, 3), -1);
    int increasing[] = {1, 2, 3};
    CHECK_INT(array_max(increasing, 3), 3);
    CHECK_INT(array_min((int[]){3, 2, 1}, 3), 1);
}

static void ej2(void) {
    int a[] = {1, 2, 3, 4, 5};
    rotate_right(a, 5);
    CHECK_INTS(a, 5, 5, 1, 2, 3, 4);
    rotate_right(a, 5);
    CHECK_INTS(a, 5, 4, 5, 1, 2, 3);
    int one[] = {7};
    rotate_right(one, 1);
    CHECK_INTS(one, 1, 7);
    int two[] = {1, 2};
    rotate_right(two, 2);
    CHECK_INTS(two, 2, 2, 1);
    rotate_right(two, 0);
    CHECK_INTS(two, 2, 2, 1);
}

static void ej3(void) {
    CHECK_INT(my_strlen("Hello"), 5);
    CHECK_INT(my_strlen(""), 0);
    CHECK_INT(my_strlen("a b\n"), 4);
    char text[10] = "abc";
    CHECK_INT(my_strlen(text), 3);
    CHECK_INT(my_strcmp("abc", "abc"), 0);
    CHECK_INT(my_strcmp("", ""), 0);
    CHECK_INT(sign(my_strcmp("abc", "abd")), -1);
    CHECK_INT(sign(my_strcmp("abd", "abc")), 1);
    CHECK_INT(sign(my_strcmp("ab", "abc")), -1);
    CHECK_INT(sign(my_strcmp("abc", "ab")), 1);
    CHECK_INT(sign(my_strcmp("", "a")), -1);
    CHECK_INT(sign(my_strcmp("Zeta", "alfa")), -1);
    CHECK_INT(sign(my_strcmp("\xC3\xA1", "z")), 1);
}

static void ej4(void) {
    char word[] = "hola";
    reverse_string(word);
    CHECK_STR(word, "aloh");
    char pair[] = "ab";
    reverse_string(pair);
    CHECK_STR(pair, "ba");
    char odd[] = "radar!";
    reverse_string(odd);
    CHECK_STR(odd, "!radar");
    char empty[] = "";
    reverse_string(empty);
    CHECK_STR(empty, "");
    char text[] = "Hola, mundo 123";
    to_upper(text);
    CHECK_STR(text, "HOLA, MUNDO 123");
    char upper[] = "YA";
    to_upper(upper);
    CHECK_STR(upper, "YA");
}

static void ej5(void) {
    CHECK(is_palindrome("Anita lava la tina"));
    CHECK(is_palindrome("Neuquen"));
    CHECK(is_palindrome("ab a"));
    CHECK(is_palindrome(""));
    CHECK(is_palindrome("   "));
    CHECK(is_palindrome("x"));
    CHECK(!is_palindrome("hola"));
    CHECK(!is_palindrome("ab"));
    CHECK(!is_palindrome("a, a!"));
}

static void ej6(void) {
    int counts[26];
    for (int i = 0; i < 26; i++) counts[i] = 99;
    letter_frequency("Hola, Mundo!", counts);
    CHECK_INT(counts['h' - 'a'], 1);
    CHECK_INT(counts['o' - 'a'], 2);
    CHECK_INT(counts['m' - 'a'], 1);
    CHECK_INT(counts['z' - 'a'], 0);
    int total = 0;
    for (int i = 0; i < 26; i++) total += counts[i];
    CHECK_INT(total, 9);
    letter_frequency("", counts);
    CHECK_INT(counts[0], 0);
    CHECK(is_anagram("Roma", "amor"));
    CHECK(is_anagram("Listen", "Silent"));
    CHECK(is_anagram("a gentleman", "Elegant man!"));
    CHECK(!is_anagram("abc", "abd"));
    CHECK(!is_anagram("aab", "ab"));
}

static void ej7(void) {
    CHECK_INT(count_words("  Hola   mundo\n"), 2);
    CHECK_INT(count_words("Esto es un ejemplo"), 4);
    CHECK_INT(count_words("uno"), 1);
    CHECK_INT(count_words(""), 0);
    CHECK_INT(count_words(" \t\n "), 0);
    CHECK_INT(count_words("a\tb\nc"), 3);
    CHECK_INT(count_words("C es divertido!"), 3);
}

static void ej8(void) {
    int a[] = {1, 3, 5, 7, 9, 11, 13};
    for (int i = 0; i < 7; i++) {
        CHECK_INT(binary_search(a, 7, a[i]), i);
        CHECK_INT(binary_search_goto(a, 7, a[i]), i);
    }
    CHECK_INT(binary_search(a, 7, 4), -1);
    CHECK_INT(binary_search(a, 7, 0), -1);
    CHECK_INT(binary_search(a, 7, 14), -1);
    CHECK_INT(binary_search(a, 0, 1), -1);
    CHECK_INT(binary_search_goto(a, 7, 4), -1);
    CHECK_INT(binary_search_goto(a, 7, 14), -1);
    CHECK_INT(binary_search_goto(a, 0, 1), -1);
    int one[] = {5};
    CHECK_INT(binary_search(one, 1, 5), 0);
    CHECK_INT(binary_search_goto(one, 1, 6), -1);
}

static void ej9(void) {
    char text[] = "  sol   y mar ";
    CHECK_INT(compact_spaces(text), 11);
    CHECK_STR(text, " sol y mar ");
    char clean[] = "ya esta";
    CHECK_INT(compact_spaces(clean), 7);
    CHECK_STR(clean, "ya esta");
    char spaces[] = "     ";
    CHECK_INT(compact_spaces(spaces), 1);
    CHECK_STR(spaces, " ");
    char empty[] = "";
    CHECK_INT(compact_spaces(empty), 0);
    CHECK_STR(empty, "");
    char tabs[] = "a\t\tb  c";
    CHECK_INT(compact_spaces(tabs), 6);
    CHECK_STR(tabs, "a\t\tb c");
}

static void ej10(void) {
    int a[] = {1, 4, 9};
    int b[] = {2, 4, 10, 12};
    int out[7];
    merge_sorted(a, 3, b, 4, out);
    CHECK_INTS(out, 7, 1, 2, 4, 4, 9, 10, 12);
    int empty[1];
    int copy[3];
    merge_sorted(a, 3, empty, 0, copy);
    CHECK_INTS(copy, 3, 1, 4, 9);
    merge_sorted(empty, 0, a, 3, copy);
    CHECK_INTS(copy, 3, 1, 4, 9);

    int values[] = {3, 1, 3, 2, 1};
    int kept = remove_duplicates(values, 5);
    CHECK_INT(kept, 3);
    CHECK_INTS(values, kept, 3, 1, 2);
    int same[] = {7, 7, 7, 7};
    kept = remove_duplicates(same, 4);
    CHECK_INT(kept, 1);
    CHECK_INTS(same, kept, 7);
    int unique[] = {1, 2, 3};
    CHECK_INT(remove_duplicates(unique, 3), 3);
    CHECK_INTS(unique, 3, 1, 2, 3);
    CHECK_INT(remove_duplicates(unique, 0), 0);
}

TK_MAIN({"ej1 array_max, array_min, array_average", ej1},
        {"ej2 rotate_right", ej2},
        {"ej3 my_strlen, my_strcmp", ej3},
        {"ej4 reverse_string, to_upper", ej4},
        {"ej5 is_palindrome", ej5},
        {"ej6 letter_frequency, is_anagram", ej6},
        {"ej7 count_words", ej7},
        {"ej8 binary_search, binary_search_goto", ej8},
        {"ej9 compact_spaces", ej9},
        {"ej10 merge_sorted, remove_duplicates", ej10})

#include "testkit.h"
#include "exercises.h"

static void ej1(void) {
    CHECK_DBL(celsius_to_fahrenheit(0), 32);
    CHECK_DBL(celsius_to_fahrenheit(100), 212);
    CHECK_DBL(celsius_to_fahrenheit(-40), -40);
    CHECK_DBL(celsius_to_fahrenheit(37), 98.6);
    CHECK_DBL(fahrenheit_to_celsius(212), 100);
    CHECK_DBL(fahrenheit_to_celsius(50), 10);
}

static void ej2(void) {
    CHECK(is_even(4));
    CHECK(is_even(0));
    CHECK(is_even(-4));
    CHECK(!is_even(7));
    CHECK(is_odd(7));
    CHECK(is_odd(-3));
    CHECK(!is_odd(-4));
    CHECK_INT(sum_to_for(10), 55);
    CHECK_INT(sum_to_for(1), 1);
    CHECK_INT(sum_to_for(0), 0);
    CHECK_INT(sum_to_for(-5), 0);
    CHECK_INT(sum_to_for(100000), 5000050000LL);
    CHECK_INT(sum_to_while(100), 5050);
    CHECK_INT(sum_to_while(-1), 0);
    CHECK_INT(sum_to_while(100000), 5000050000LL);
}

static void ej3(void) {
    CHECK_INT(factorial(0), 1);
    CHECK_INT(factorial(1), 1);
    CHECK_INT(factorial(5), 120);
    CHECK_INT(factorial(10), 3628800);
    CHECK_INT(factorial(20), 2432902008176640000LL);
    CHECK_INT(factorial(-3), -1);
}

static void ej4(void) {
    CHECK_INT(fibonacci(0), 0);
    CHECK_INT(fibonacci(1), 1);
    CHECK_INT(fibonacci(2), 1);
    CHECK_INT(fibonacci(10), 55);
    CHECK_INT(fibonacci(50), 12586269025LL);
    CHECK_INT(fibonacci(92), 7540113804746346429LL);
    CHECK_INT(fibonacci(-1), -1);
}

static void ej5(void) {
    FILE *out = tk_output();
    celsius_table(out, 3);
    CHECK_STR(tk_text(out), "C\tF\n0.0\t32.0\n100.0\t212.0\n200.0\t392.0\n300.0\t572.0\n");

    out = tk_output();
    celsius_table(out, 4);
    CHECK_STR(tk_text(out),
              "C\tF\n0.0\t32.0\n75.0\t167.0\n150.0\t302.0\n225.0\t437.0\n300.0\t572.0\n");

    out = tk_output();
    celsius_table(out, 1);
    CHECK_STR(tk_text(out), "C\tF\n0.0\t32.0\n300.0\t572.0\n");

    out = tk_output();
    celsius_table(out, 0);
    CHECK_STR(tk_text(out), "");
}

static void ej6(void) {
    FILE *in = tk_input("4 -3 10\n7\n");
    FILE *out = tk_output();
    CHECK_INT(parity_report(in, out), 4);
    CHECK_STR(tk_text(out), "4 es par\n-3 es impar\n10 es par\n7 es impar\n");
    fclose(in);

    in = tk_input("1 2 x 3");
    out = tk_output();
    CHECK_INT(parity_report(in, out), 2);
    CHECK_STR(tk_text(out), "1 es impar\n2 es par\n");
    fclose(in);

    in = tk_input("");
    out = tk_output();
    CHECK_INT(parity_report(in, out), 0);
    CHECK_STR(tk_text(out), "");
    fclose(in);
}

static void ej7(void) {
    CHECK(is_leap_year(2024));
    CHECK(is_leap_year(2000));
    CHECK(!is_leap_year(1900));
    CHECK(!is_leap_year(2023));
    CHECK_INT(days_in_month(1, 2023), 31);
    CHECK_INT(days_in_month(2, 2023), 28);
    CHECK_INT(days_in_month(2, 2024), 29);
    CHECK_INT(days_in_month(2, 1900), 28);
    CHECK_INT(days_in_month(4, 2023), 30);
    CHECK_INT(days_in_month(7, 2023), 31);
    CHECK_INT(days_in_month(8, 2023), 31);
    CHECK_INT(days_in_month(11, 2023), 30);
    CHECK_INT(days_in_month(12, 2023), 31);
    CHECK_INT(days_in_month(0, 2023), 0);
    CHECK_INT(days_in_month(13, 2023), 0);
}

static void ej8(void) {
    CHECK_INT(gcd(48, 18), 6);
    CHECK_INT(gcd(18, 48), 6);
    CHECK_INT(gcd(-48, 18), 6);
    CHECK_INT(gcd(48, -18), 6);
    CHECK_INT(gcd(7, 0), 7);
    CHECK_INT(gcd(0, 0), 0);
    CHECK_INT(gcd(17, 5), 1);
    CHECK(!is_prime(-7));
    CHECK(!is_prime(0));
    CHECK(!is_prime(1));
    CHECK(is_prime(2));
    CHECK(is_prime(3));
    CHECK(!is_prime(4));
    CHECK(is_prime(97));
    CHECK(!is_prime(91));
    CHECK(!is_prime(1000000));
    CHECK(is_prime(2147483647));
}

static void ej9(void) {
    CHECK_INT(binomial(5, 0), 1);
    CHECK_INT(binomial(5, 5), 1);
    CHECK_INT(binomial(10, 3), 120);
    CHECK_INT(binomial(52, 5), 2598960);
    CHECK_INT(binomial(60, 30), 118264581564861424LL);
    CHECK_INT(binomial(60, 50), 75394027566LL);
    CHECK_INT(binomial(5, 6), 0);
    CHECK_INT(binomial(5, -1), 0);
}

static void ej10(void) {
    CHECK_INT(collatz_steps(1), 0);
    CHECK_INT(collatz_steps(6), 8);
    CHECK_INT(collatz_steps(27), 111);
    CHECK_INT(collatz_steps(0), -1);
    CHECK_INT(longest_collatz(1), 1);
    CHECK_INT(longest_collatz(10), 9);
    CHECK_INT(longest_collatz(100), 97);
    CHECK_INT(longest_collatz(1000), 871);
    CHECK_INT(longest_collatz(0), 0);
}

TK_MAIN({"ej1 celsius_to_fahrenheit, fahrenheit_to_celsius", ej1},
        {"ej2 is_even, is_odd, sum_to_for, sum_to_while", ej2},
        {"ej3 factorial", ej3},
        {"ej4 fibonacci", ej4},
        {"ej5 celsius_table", ej5},
        {"ej6 parity_report", ej6},
        {"ej7 is_leap_year, days_in_month", ej7},
        {"ej8 gcd, is_prime", ej8},
        {"ej9 binomial", ej9},
        {"ej10 collatz_steps, longest_collatz", ej10})

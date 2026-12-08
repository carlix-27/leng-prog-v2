#include <stdio.h>

int main(void){

    int a = 6, b = 12;
    int* p = &a;
    int** q = &p;
    **q += 4;
    *q = &b;
    (*p) -= 2;
    printf("%d %d %d\n", a, b, **q);

    return 0;
}
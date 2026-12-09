#include <stdio.h>

void mystery(int *x, int **y, int *z) {
    *x = *x + **y;
    *y = z;
    **y = *x - 5;
}


int main(){
    int a = 10;
    int b = 20;
    int c = 30;
    
    int *p1 = &a;
    int *p2 = &b;
    int **pp = &p2;

    *p1 = *(&c) + 5;
    p2 = &c;
    **pp = *p1 - 10;
    
    mystery(&b, &p1, &a);

    printf("a= %d\n", a);
    printf("b=%d\n", b);
    printf("c=%d\n", c);

    return 0;
}

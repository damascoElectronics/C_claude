/* pointers_demo.c - Demostración de punteros básicos
 * Compilar: gcc -Wall -std=c99 -o pointers_demo pointers_demo.c
 */
#include <stdio.h>

void intercambiar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void incrementar_todo(int *arr, int n, int cantidad) {
    for (int i = 0; i < n; i++) {
        *(arr + i) += cantidad;  /* Aritmética de punteros */
    }
}

int main(void) {
    printf("=== Operadores & y * ===\n");
    int x = 42;
    int *p = &x;
    printf("x = %d\n", x);
    printf("&x = %p\n", (void *)&x);
    printf("p  = %p\n", (void *)p);
    printf("*p = %d\n", *p);

    *p = 100;
    printf("Después de *p = 100, x = %d\n", x);

    printf("\n=== Intercambio por referencia ===\n");
    int a = 5, b = 10;
    printf("Antes:  a=%d, b=%d\n", a, b);
    intercambiar(&a, &b);
    printf("Después: a=%d, b=%d\n", a, b);

    printf("\n=== Aritmética de punteros ===\n");
    int arr[] = {10, 20, 30, 40, 50};
    int *ptr = arr;
    for (int i = 0; i < 5; i++) {
        printf("ptr+%d → dirección %p → valor %d\n",
               i, (void *)(ptr + i), *(ptr + i));
    }

    printf("\n=== Modificar array via puntero ===\n");
    incrementar_todo(arr, 5, 100);
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("\n=== Puntero NULL ===\n");
    int *nulo = NULL;
    printf("nulo == NULL: %s\n", (nulo == NULL) ? "true" : "false");

    return 0;
}

/* if_else.c - Demostración de sentencias if-else y switch
 * Compilar: gcc -Wall -std=c99 -o if_else if_else.c
 */
#include <stdio.h>

int main(void) {
    int n;
    printf("Ingresa un número entero: ");
    scanf("%d", &n);

    /* if - else if - else */
    printf("\n--- Clasificación ---\n");
    if (n > 0) {
        printf("%d es positivo\n", n);
    } else if (n < 0) {
        printf("%d es negativo\n", n);
    } else {
        printf("El número es cero\n");
    }

    /* Operadores lógicos */
    if (n >= 1 && n <= 100) {
        printf("%d está entre 1 y 100\n", n);
    }

    /* Ternario */
    int abs_val = (n >= 0) ? n : -n;
    printf("Valor absoluto: %d\n", abs_val);

    /* switch con día de la semana */
    int dia;
    printf("\nIngresa número de día (1=Lunes...7=Domingo): ");
    scanf("%d", &dia);

    switch (dia) {
        case 1: printf("Lunes\n");    break;
        case 2: printf("Martes\n");   break;
        case 3: printf("Miércoles\n"); break;
        case 4: printf("Jueves\n");   break;
        case 5: printf("Viernes\n");  break;
        case 6: /* fallthrough */
        case 7: printf("Fin de semana\n"); break;
        default: printf("Día inválido\n");
    }

    return 0;
}

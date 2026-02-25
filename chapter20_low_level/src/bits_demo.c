/* bits_demo.c - Operaciones bitwise y manipulación de bajo nivel
 * Compilar: gcc -Wall -std=c99 -o bits_demo bits_demo.c
 */
#include <stdio.h>
#include <string.h>

/* Flags de permisos (como en Unix) */
#define PERM_R  (1u << 0)  /* read */
#define PERM_W  (1u << 1)  /* write */
#define PERM_X  (1u << 2)  /* execute */

/* Imprime un número en binario (32 bits) */
void imprimir_bits(unsigned int n) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
        if (i % 8 == 0 && i > 0) printf(" ");
    }
}

int main(void) {
    printf("=== Operadores bitwise ===\n");
    unsigned int a = 0xA;   /* 1010 */
    unsigned int b = 0xC;   /* 1100 */
    printf("a   = %4u = 0x%X = ", a, a); imprimir_bits(a); printf("\n");
    printf("b   = %4u = 0x%X = ", b, b); imprimir_bits(b); printf("\n");
    printf("a&b = %4u = 0x%X\n", a & b, a & b);
    printf("a|b = %4u = 0x%X\n", a | b, a | b);
    printf("a^b = %4u = 0x%X\n", a ^ b, a ^ b);
    printf("a<<1= %4u = 0x%X\n", a << 1, a << 1);
    printf("a>>1= %4u = 0x%X\n", a >> 1, a >> 1);

    printf("\n=== Manipulación de bits individuales ===\n");
    unsigned int x = 0;
    printf("Inicial: "); imprimir_bits(x); printf("\n");
    x |= (1u << 3);   /* Set bit 3 */
    printf("Set  3:  "); imprimir_bits(x); printf(" = %u\n", x);
    x |= (1u << 7);   /* Set bit 7 */
    printf("Set  7:  "); imprimir_bits(x); printf(" = %u\n", x);
    x ^= (1u << 3);   /* Toggle bit 3 */
    printf("Toggle 3:"); imprimir_bits(x); printf(" = %u\n", x);
    x &= ~(1u << 7);  /* Clear bit 7 */
    printf("Clear 7: "); imprimir_bits(x); printf(" = %u\n", x);

    printf("\n=== Flags de permisos ===\n");
    unsigned int permisos = PERM_R | PERM_W;
    printf("Permisos: %u (R=%d W=%d X=%d)\n",
           permisos,
           !!(permisos & PERM_R),
           !!(permisos & PERM_W),
           !!(permisos & PERM_X));

    printf("\n=== Endianness ===\n");
    int n = 1;
    printf("%s-endian\n", (*(char *)&n == 1) ? "Little" : "Big");

    printf("\n=== Representación bytes de float ===\n");
    float f = 3.14f;
    unsigned char *bytes = (unsigned char *)&f;
    printf("%.2f → bytes (little-endian): ", f);
    for (int i = 0; i < (int)sizeof(float); i++) {
        printf("%02X ", bytes[i]);
    }
    printf("\n");

    printf("\n=== memset y memcpy ===\n");
    int arr1[5] = {1, 2, 3, 4, 5};
    int arr2[5];
    memcpy(arr2, arr1, sizeof(arr1));
    printf("Copia: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr2[i]);
    printf("\n");

    memset(arr2, 0, sizeof(arr2));
    printf("Después memset(0): ");
    for (int i = 0; i < 5; i++) printf("%d ", arr2[i]);
    printf("\n");

    return 0;
}

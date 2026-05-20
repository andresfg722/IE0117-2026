#include <stdio.h>

// Se calcula potencia, error corregido(int)
int potencia(int base, int exp) {
    int resultado = 1;

    while (exp > 0) {
        resultado = resultado * base;
        exp = exp - 1;
    }
    return resultado;
}

// Se determina si un número es par
int es_par(int n) {
    if (n % 2 == 0) {
        return 1;
    }
    return 0;
}

int main(void) {
    int base;
    int exponente;
    int resultado;

    //Se valida la base
    do {
        printf("Ingrese la base (diferente de 0): ");
        scanf("%d", &base);
        if (base == 0) {
            printf("Error: la base no puede ser 0.\n");
        }
    } while (base == 0);

    // Se valida el exponente
    do {
        printf("Ingrese el exponente (positivo): ");
        scanf("%d", &exponente);
        if (exponente < 0) {
            printf("Error: el exponente no puede ser negativo.\n");
        }
    } while (exponente < 0);

    resultado = potencia(base, exponente);

    printf("\nResultado: %d^%d = %d\n", base, exponente, resultado);

    if (es_par(resultado)) {
        printf("El resultado es par.\n");
    } else {
        printf("El resultado es impar.\n");
    }
    return 0;
}

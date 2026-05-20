#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 8

// Se cuentan los unos que posee una fila
int contar_unos_fila(int m[][SIZE], int fila) {
    int i;
    int contador = 0;

    for (i = 0; i < SIZE; i++) {
        if (m[fila][i] == 1) {
            contador++;
        }
    }
    return contador;
}

// Se cuentan los unos que posee una columna
int contar_unos_columna(int m[][SIZE], int colu) {
    int i;
    int contador = 0;

    for (i = 0; i < SIZE; i++) {
        if (m[i][colu] == 1) {
            contador++;
        }
    }
    return contador;
}

// Se determina si la matriz es identidad
int es_identidad(int m[][SIZE]) {
    int i;
    int j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {

            if (i == j) {
                if (m[i][j] != 1) {
                    return 0;
                }
            } else {
                if (m[i][j] != 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

// Se determina si se tiene una fila completa de unos
int tiene_fila_completa(int m[][SIZE]) {
    int i;

    for (i = 0; i < SIZE; i++) {
        if (contar_unos_fila(m, i) == SIZE) {
            return 1;
        }
    }
    return 0;
}

// Se determina si se tiene una columna completa de unos
int tiene_columna_completa(int m[][SIZE]) {
    int i;

    for (i = 0; i < SIZE; i++) {
        if (contar_unos_columna(m, i) == SIZE) {
            return 1;
        }
    }
    return 0;
}

// Se imprime la matriz
void imprimir_matriz(int m[][SIZE]) {
    int i;
    int j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    int i;
    int j;
    int matriz_identidad[SIZE][SIZE] = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1}
    };

    int matriz_aleatoria[SIZE][SIZE];

    srand(time(NULL));

    // Se genera matriz binaria aleatoria
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            matriz_aleatoria[i][j] = rand() % 2;
        }
    }
    printf("Matriz ingresada:\n");

    imprimir_matriz(matriz_identidad);

    printf("Es matriz identidad: ");

    // Se confirma si se tiene la matriz identidad
    if (es_identidad(matriz_identidad)) {
        printf("si\n");
    } else {
        printf("no\n");
    }
    printf("Tiene fila completa de unos: ");

    // Se confirma si se tiene una fila de unos completa
    if (tiene_fila_completa(matriz_identidad)) {
        printf("si\n");
    } else {
        printf("no\n");
    }
    printf("Tiene columna completa de unos: ");

    // Se confirma si se tiene una columna de unos completa
    if (tiene_columna_completa(matriz_identidad)) {
        printf("si\n");
    } else {
        printf("no\n");
    }
    // Para matriz aleatoria se realiza la misma verificación de matriz
    printf("\n");

    printf("Matriz aleatoria:\n");

    imprimir_matriz(matriz_aleatoria);

    printf("Es matriz identidad: ");

    if (es_identidad(matriz_aleatoria)) {
        printf("si\n");
    } else {
        printf("no\n");
    }
    printf("Tiene fila completa de unos: ");

    if (tiene_fila_completa(matriz_aleatoria)) {
        printf("si\n");
    } else {
        printf("no\n");
    }
    printf("Tiene columna completa de unos: ");

    if (tiene_columna_completa(matriz_aleatoria)) {
        printf("si\n");
    } else {
        printf("no\n");
    }

    return 0;
}

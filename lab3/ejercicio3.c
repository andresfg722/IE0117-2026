#include <stdio.h>
#include <math.h>
#define MAX_SENSORES 10

typedef enum { NORMAL, ALERTA, FALLO} EstadoSensor;

typedef struct {
    int id;
    float valor;
    EstadoSensor estado;
} Lectura;

EstadoSensor clasificar(float valor);
int contar_estado(Lectura s[], int n, EstadoSensor e);
int lectura_extrema(Lectura s[], int n);
void imprimir_estado(EstadoSensor estado);

// Valores de umbrales definidos
EstadoSensor clasificar(float valor) {

    if (valor >= 40.0 && valor <= 60.0) {
        return NORMAL;
    }
    if ((valor >= 20.0 && valor < 40.0) ||
        (valor > 60.0 && valor <= 80.0)) {
        return ALERTA;
    }
    return FALLO;
}
// Función de contar estado
int contar_estado(Lectura s[], int n, EstadoSensor e) {
    int i;
    int contador = 0;

    for (i = 0; i < n; i++) {
        if (s[i].estado == e) {
            contador++;
        }
    }
    return contador;
}
// Función de lectura extrema
int lectura_extrema(Lectura s[], int n) {
    int i;
    int indice = 0;

    float mayor_diferencia = fabs(s[0].valor - 50.0);
    for (i = 1; i < n; i++) {

        float diferencia = fabs(s[i].valor - 50.0);

        if (diferencia > mayor_diferencia) {
            mayor_diferencia = diferencia;
            indice = i;
        }
    }
    return indice;
}
// Función para imprimir estado de usuarios ID
void imprimir_estado(EstadoSensor estado) {
    switch (estado) {

        case NORMAL:
            printf("NORMAL");
            break;

        case ALERTA:
            printf("ALERTA");
            break;

        case FALLO:
            printf("FALLO");
            break;
    }
}
// Función principal
int main(void) {

    Lectura s[MAX_SENSORES];
    int i;
    int indice_extremo;

    for (i = 0; i < MAX_SENSORES; i++) {

        printf("Sensor %d\n", i + 1);
        printf("Ingrese el ID: ");
        scanf("%d", &s[i].id);
        printf("Ingrese el valor: ");
        scanf("%f", &s[i].valor);
        s[i].estado = clasificar(s[i].valor);

        printf("\n");
    }

    printf("===============================\n");
    printf("ID\tValor\t\tEstado\n");
    printf("===============================\n");

    for (i = 0; i < MAX_SENSORES; i++) {
        printf("%d\t%.2f\t\t", s[i].id, s[i].valor);
        imprimir_estado(s[i].estado);

        printf("\n");
    }

    printf("===============================\n");

    printf("\nCantidad NORMAL: %d\n", contar_estado( s, MAX_SENSORES, NORMAL));

    printf("Cantidad ALERTA: %d\n", contar_estado( s, MAX_SENSORES, ALERTA));

    printf("Cantidad FALLO: %d\n", contar_estado( s, MAX_SENSORES, FALLO));

    indice_extremo = lectura_extrema( s,MAX_SENSORES);

    printf("\nLectura mas extrema:\n");
    printf("ID: %d\n", s[indice_extremo].id);
    printf("Valor: %.2f\n", s[indice_extremo].valor);

    return 0;
}

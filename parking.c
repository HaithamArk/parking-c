#include <stdio.h>
#include <string.h>

typedef struct {
    char matricula[8]; // 7 caracteres + \0, porque podemos imprimirla como cadena.
    int hora;
    int minutos;
    float tarifa;
} vehiculo;

void menu(void) {
    printf("1: Entrar al parking.\n2: Consultar.\n3: Salir del parking.\n4: Mostrar ocupacion.\n0: salir de la app.\n");
}

void inicializa(vehiculo parking[]) {
    for (int i = 1; i < 101; i++) {
        strcpy(parking[i].matricula, "");
    }
};

int primeralibre(vehiculo parking[]) {
    for (int i = 1; i < 101; i++) {
        if (strcmp(parking[i]. matricula, "") == 0) {
            return i;
        }
    }
    return 0;
}

int validarmatricula (char matricula[]) {
    for (int i = 0; i < 4; i++) {
        if (matricula[i] < 48 || matricula[i] > 57) {
            return 0;
        }
    }

    for (int i = 4; i < 7; i++) {
        if (matricula[i] < 65 || matricula[i] > 90) {
            return 0;
        }
    }

    return 1; // valida
}

int validarhora(char hora[], int *hh, int *mm) {
    if (strlen(hora) != 5) return 0;
    if (hora[2] != ':') return 0;
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (hora[i] < '0' || hora[i] > '9') {
            return 0;
        }
    }
    
    *hh = (hora[0] - '0') * 10 + (hora[1] - '0');
    *mm = (hora[3] - '0') * 10 + (hora[4] - '0');

    if (*hh < 0 || *hh > 23 || *mm < 0 || *mm > 59) {
        return 0;
    }

    return 1;
}


int comparar_horas(int hh1, int mm1, int hh2, int mm2) { // entrada, salida
    int total1 = hh1*60 + mm1;
    int total2 = hh2*60 + mm2;
    if (total1 < total2) {
        return 1; // éxito.
    } else return 0; // fallo.
}

int buscarvehiculo(vehiculo parking[], char matricula[]) {
    for (int i = 1; i < 101; i++) {
        if (strcmp(parking[i].matricula, matricula) == 0) {
            return 0; // el vehículo existe.
        }
    }
    return 1; // el vehículo no existe.
}

int leervehiculo(vehiculo parking[], int placa) {
    char matricula[8];
    char hora[6];
    int hh, mm;
    float tarifa;

    printf("Introduce la matricula: "); scanf("%7s", matricula);

    if (validarmatricula(matricula) == 1) {
        if (buscarvehiculo(parking, matricula) == 1) {
            printf("Introduce la hora de entrada: "); scanf("%5s", hora);
            if (validarhora(hora, &hh, &mm) == 1) {
                printf("Introduce la tarifa: "); scanf("%f", &tarifa);
                if (tarifa < 0) {
                    printf("La tarifa debe ser positiva.\n");
                    return 0; //fallo.
                }
                strcpy(parking[placa].matricula, matricula);
                parking[placa].hora = hh;
                parking[placa].minutos = mm;
                parking[placa].tarifa = tarifa;
                return 1; //éxito
            } else printf("La hora no es valida.\n");
        } else printf("El vehiculo ya existe.\n");
    } else printf("La matricula no es valida.\n");

    return 0; //fallo.
}

int entrar_vehiculo(vehiculo parking[]) {
    int plaza = primeralibre(parking);
    if (plaza != 0) {
        return leervehiculo(parking, plaza); // 0 or 1.
    }

    printf("El parking esta lleno.\n");
    return 0; //fallo.
}

float calculo_coste(int hh1, int mm1, int hh2, int mm2, float tarifa) {
    int total_entrada = hh1*60 + mm1;
    int total_salida = hh2*60 + mm2;
    int estancia = total_salida - total_entrada;

    return estancia * tarifa;
}

int salida(vehiculo parking[]) {
    char matricula[8];
    printf("Introduce la matricula: "); scanf("%7s", matricula);

    if (validarmatricula(matricula) == 1) {
        if (buscarvehiculo(parking, matricula) == 0) {
            // obteniendo la hora de entrada.
            int plaza;
            for (int i = 1; i < 101; i++) {
                if (strcmp(parking[i].matricula, matricula) == 0) {
                    plaza = i;
                }
            }
            char hora_s[6];
            int hh, mm;
            printf("Introduce la hora de salida: ");scanf("%5s", hora_s);
            if (validarhora(hora_s, &hh, &mm) == 1) {
                if (comparar_horas(parking[plaza].hora, parking[plaza].minutos, hh, mm) == 1) {
                    // Calculo del coste.
                    float coste = calculo_coste(parking[plaza].hora, parking[plaza].minutos, hh, mm, parking[plaza].tarifa);
                    printf("El coste de la estancia es: %.2f euro.\n", coste);
                    strcpy(parking[plaza].matricula, "");
                    return 1; //éxito
                } else printf("La hora de salida debe ser posterior a la de entrada.\n");
            } else printf("La hora no es valida.\n");
        } else printf("El vehiculo no esta en el parking.\n");
    } else printf("La matricula no es valida.\n");

    return 0; //fallo
}

int consultar_vehiculo(vehiculo parking[]) {
    char matricula[8];
    printf("Introduce la matricula: "); scanf("%7s", matricula);
    if (validarmatricula(matricula) == 1) {
        for (int i = 1; i < 101; i++) {
            if (strcmp(parking[i].matricula, matricula) == 0) {
                printf("Su vehiculo esta en la plaza %d\n", i);
                printf("La hora de entrada es: %02d:%02d\n", parking[i].hora, parking[i].minutos);
                return 1; //éxito
            }
        }
        printf("El vehiculo no esta en el parking.\n");
    } else printf("La matricula no es valida.\n");
    return 0; //fallo.
}

void imprimirocupacion(vehiculo parking[]) {
    int mostrados = 0;
    int en_linea = 0;

    for (int i = 1; i < 101; i++) {
        if (parking[i].matricula[0] != '\0') {
            printf("%d:%s  ", i, parking[i].matricula);
            mostrados++;
            en_linea++;

            if (en_linea == 10) {
                printf("\n");
                en_linea = 0;
            }
        }
    }

    if (mostrados == 0) printf("No hay vehiculos en el parking.\n");
    else printf("\n");
}


int main(void) {
    vehiculo parking[101]; //array de la estructura vehiculo que empieza en 1.

    inicializa(parking);

    int opcion;
    do {
        do {
            menu();
            printf("Elige una opcion: "); scanf("%d", &opcion);
        } while (opcion < 0 || opcion > 4);
        switch (opcion) {
            case 0: break; // para salir.
            case 1: entrar_vehiculo(parking); break;
            case 2: consultar_vehiculo(parking); break;
            case 3: salida(parking); break;
            case 4: imprimirocupacion(parking);
        }
    } while (opcion != 0);

    return 0;
}

#include <stdio.h>      // Librería para entrada y salida estándar (printf)
#include <stdlib.h>     // Librería para funciones de utilidad general (rand, srand)
#include <pthread.h>    // Librería para manejo de hilos (pthread_create, pthread_join)
#include <unistd.h>     // Librería para funciones de control de tiempo (usleep)
#include <time.h>       // Librería para obtener la hora actual (time), usada en srand()

// Variables globales
float saldo = 100.0;

// Mutex para proteger la cuenta bancaria
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Funcion que ejecuta cada cajero
void *cajero(void *arg) {

    int id = *(int*)arg;

    int monto;

    // Definimos operación según cajero (registro 201930708)
    if(id == 1) monto = 3; // 3 deposito
    if(id == 2) monto = 2; // 0 -> 2 deposito
    if(id == 3) monto = -7; // 7 retiro
    if(id == 4) monto = -2; // 0 -> 2 retiro

    printf("Cajero %d iniciado\n", id);

    for(int i = 0; i < 20; i++) {

        pthread_mutex_lock(&mutex);

        // Uso de variable temporal
        float tmp = saldo;

        if(monto > 0) {

            tmp += monto;
            saldo = tmp;

            printf("Cajero %d deposito Q%d | Saldo: %.2f\n",
                    id, monto, saldo);

        } else {

            float retiro = -monto;

            // Verificamos que no quede saldo negativo
            if(tmp >= retiro) {

                tmp -= retiro;
                saldo = tmp;

                printf("Cajero %d retiro Q%.0f | Saldo: %.2f\n",
                        id, retiro, saldo);

            } else {

                printf("Cajero %d intento retirar Q%.0f SIN FONDOS\n",
                        id, retiro);
            }
        }

        pthread_mutex_unlock(&mutex);

        // Simula tiempo distinto entre cajeros
        usleep(100000 + rand() % 400000);
    }

    pthread_exit(NULL);
}


int main() {

    pthread_t hilos[4];
    int ids[4];

    srand(time(NULL));

    printf("============ SIMULACION BANCARIA =================\n");

    printf("Saldo inicial: Q%.2f\n\n", saldo);

    // Crear cajeros
    for(int i = 0; i < 4; i++) {
        ids[i] = i + 1;
        pthread_create(&hilos[i], NULL, cajero, &ids[i]);
    }

    // Esperar finalización
    for(int i = 0; i < 4; i++) {
        pthread_join(hilos[i], NULL);
    }

    printf("\nSaldo final de la cuenta: Q%.2f\n", saldo);

    pthread_mutex_destroy(&mutex);

    return 0;
}
#include <stdio.h>      // Librería para entrada y salida estándar (printf)
#include <stdlib.h>     // Librería para funciones de utilidad general (rand, srand)
#include <pthread.h>    // Librería para manejo de hilos (pthread_create, pthread_join)
#include <unistd.h>     // Librería para funciones de control de tiempo (usleep)
#include <time.h>       // Librería para obtener la hora actual (time), usada en srand()

// Estructura Material
typedef struct {
    char nombre[30];
    int stock;
    int capacidad;

    int total_producido;
    int total_consumido;

    int veces_sin_stock;
    int veces_lleno;
} Material;


// Variables Globales
Material materiales[3];

// Mutex para proteger la bóveda
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;


// Funcion del productor
void *productor(void *arg) {

    int id = *(int*)arg;
    Material *mat = &materiales[id];

    printf("Productor de %s iniciado\n", mat->nombre);

    for(int i = 0; i < 10; i++) {

        int cantidad = 1 + rand() % 5;

        pthread_mutex_lock(&mutex);

        // Verificamos si hay espacio disponible
        if(mat->stock + cantidad <= mat->capacidad) {

            mat->stock += cantidad;
            mat->total_producido += cantidad;

            printf("Productor %s deposito %d unidades | Stock: %d\n",
                   mat->nombre, cantidad, mat->stock);

        } else {

            mat->veces_lleno++;

            printf("BOVEDA LLENA -> No se pudo almacenar %s\n",
                   mat->nombre);
        }

        pthread_mutex_unlock(&mutex);

        usleep(300000);
    }

    pthread_exit(NULL);
}



// Funcion del consumidor
void *consumidor(void *arg) {

    int id = *(int*)arg;

    // Cada 2 consumidores pertenecen a un material
    int material_id = id / 2;

    Material *mat = &materiales[material_id];

    printf("Consumidor de %s iniciado\n", mat->nombre);

    for(int i = 0; i < 10; i++) {

        int cantidad = 1 + rand() % 4;

        pthread_mutex_lock(&mutex);

        // Verificamos si existe suficiente stock
        if(mat->stock >= cantidad) {

            mat->stock -= cantidad;
            mat->total_consumido += cantidad;

            printf("Consumidor %s retiro %d unidades | Stock: %d\n",
                   mat->nombre, cantidad, mat->stock);

        } else {

            mat->veces_sin_stock++;

            printf("SIN STOCK -> No se pudo retirar %s\n",
                   mat->nombre);
        }

        pthread_mutex_unlock(&mutex);

        usleep(400000);
    }

    pthread_exit(NULL);
}

int main() {

    pthread_t productores[3];
    pthread_t consumidores[6];

    int id_prod[3];
    int id_cons[6];

    srand(time(NULL));

    printf(" ============ SISTEMA DE BOVEDA CENTRAL =============\n");

    // Inicializamos materiales
    sprintf(materiales[0].nombre, "Trigo");
    sprintf(materiales[1].nombre, "Carne");
    sprintf(materiales[2].nombre, "Frutas/Verduras");

    // Ingreso de capacidades
    for(int i = 0; i < 3; i++) {

        printf("Ingrese capacidad maxima para %s: ",
               materiales[i].nombre);

        scanf("%d", &materiales[i].capacidad);

        materiales[i].stock = 0;
        materiales[i].total_producido = 0;
        materiales[i].total_consumido = 0;
        materiales[i].veces_lleno = 0;
        materiales[i].veces_sin_stock = 0;
    }

    printf("\nCreando productores...\n");

    // Crear productores
    for(int i = 0; i < 3; i++) {
        id_prod[i] = i;
        pthread_create(&productores[i],
                       NULL,
                       productor,
                       &id_prod[i]);
    }

    printf("Creando consumidores...\n");

    // Crear consumidores
    for(int i = 0; i < 6; i++) {
        id_cons[i] = i;
        pthread_create(&consumidores[i],
                       NULL,
                       consumidor,
                       &id_cons[i]);
    }

    // Esperar productores
    for(int i = 0; i < 3; i++)
        pthread_join(productores[i], NULL);

    // Esperar consumidores
    for(int i = 0; i < 6; i++)
        pthread_join(consumidores[i], NULL);


    // Reporte final
    printf("\n=============================\n");
    printf(" REPORTE FINAL\n");
    printf("=============================\n");

    for(int i = 0; i < 3; i++) {

        printf("\nMaterial: %s\n", materiales[i].nombre);
        printf("Total producido: %d\n",
                materiales[i].total_producido);
        printf("Total consumido: %d\n",
                materiales[i].total_consumido);
        printf("Veces sin stock: %d\n",
                materiales[i].veces_sin_stock);
        printf("Veces boveda llena: %d\n",
                materiales[i].veces_lleno);
    }

    pthread_mutex_destroy(&mutex);

    return 0;
}
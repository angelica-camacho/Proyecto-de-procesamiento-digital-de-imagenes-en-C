#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

int main(int argc, char *argv[]) {
    int num_hilos;
    int ancho = 0;
    int alto = 0;
    int canales_archivo = 0;
    int canales_rgb = 3;
    size_t total_bytes = 0;

    unsigned char *imagen_lena = NULL;
    unsigned char *salida_mx = NULL;
    unsigned char *salida_my = NULL;

    double inicio_tiempo = 0.0;
    double tiempo_mx = 0.0;
    double tiempo_my = 0.0;
// validar que se introduzcan más de 0  num d hilos para garantizar que se haga paralelización
    if (num_hilos <= 0) {
        printf("Uso: %s <num_hilos>\n", argv[0]);
        return 1;
    }

    omp_set_num_threads(num_hilos);

// cargar la imagen de lena en 3 canales rgb (red, green. blue)
    imagen_lena = stbi_load("lena.jpg", &ancho, &alto, &canales_archivo, canales_rgb);
    if (!imagen_lena) {
        printf("Error al cargar la imagen. \n");
        return 1;
    }
// asignar espacio en memoria a Mx (b) y My (c) del tamaño de la imagen
    total_bytes = (size_t)ancho * alto * canales_rgb;
    salida_mx = (unsigned char *)calloc(total_bytes, 1);
    salida_my = (unsigned char *)calloc(total_bytes, 1);
// mostrar mensaje de error en caso de no poder asignar 
    if (!salida_mx || !salida_my) {
        printf("Error al reservar memoria para Mx o My. \n");
        free(salida_mx);
        free(salida_my);
        free(imagen_lena);
        return 1;
    }
// mostrar mensaje de éxito si se logró cargar
    printf("Imagen cargada: (%dx%d, RGB) | Mx y My reservados | hilos=%d\n",
           ancho, alto, num_hilos);

/* Angie: filtro Mx (nivel de renglon) -> salida_mx 
    inicio_tiempo = omp_get_wtime();
    /* ... */
    tiempo_mx = omp_get_wtime() - inicio_tiempo;

    /* Ale: filtro My (hilo independiente por aplicacion) -> salida_my */
    inicio_tiempo = omp_get_wtime();
    /* ... */
    tiempo_my = omp_get_wtime() - inicio_tiempo;

    /* JC: reporte de tiempos */
    printf("hilos=%d | Mx=%.6f s | My=%.6f s\n", num_hilos, tiempo_mx, tiempo_my);

    free(salida_mx);
    free(salida_my);
    stbi_image_free(imagen_lena);
    return 0;
}

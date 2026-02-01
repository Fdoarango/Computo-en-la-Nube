
#include <iostream>
#include <omp.h>

#include <iomanip>   // Para configurar los decimales en la impresión

#define N 667000        // Tamaño total de los arreglos
#define chunk 1000      // Tamaño de los chunks de trabajo
#define mostrar 10      // Cuántos datos se van a imprimir

void imprimeArreglo(float *d);

int main() {
    std::cout << "\nSumando Arreglos en Paralelo!\n\n";
    float a[N], b[N], c[N];
    int i;
    double start_time, end_time;
    double tiempo_secuencial, tiempo_paralelo;

    // Inicialización de datos (Proceso Secuencial)
    for (i = 0; i < N; i++)
    {
        a[i] = i * 10;
        b[i] = (i + 3) * 3.7 ;
    }

    std::cout << "--- Comparación de Tiempos (N = " << N << ") ---" << std::endl;

    // PROCESO SECUENCIAL PARA CALCULAR C
    start_time = omp_get_wtime(); // Timestamp inicial
    for (int i = 0; i < N; i++) {
        c[i] = std::sin(a[i]) * std::exp(std::sqrt(b[i])) / std::log(a[i] + 2.0);
    }
    end_time = omp_get_wtime();   // Timestamp final
    tiempo_secuencial = end_time - start_time;
    std::cout << "Tiempo Secuencial: " << std::fixed << std::setprecision(6) << tiempo_secuencial << " segundos" << std::endl;

    int pedazos = chunk;


    // PROCESO PARALELO con Planificación (Schedule)
    start_time = omp_get_wtime(); // Timestamp inicial

    #pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)
    for (i = 0; i < N; i++)
    {
        c[i] = std::sin(a[i]) * std::exp(std::sqrt(b[i])) / std::log(a[i] + 2.0);
    }

    end_time = omp_get_wtime();   // Timestamp final
    tiempo_paralelo = end_time - start_time;
    std::cout << "Tiempo Paralelo:   " << tiempo_paralelo << " segundos" << std::endl;

    // RESULTADO EN TIEMPO DE EJECUCIÓN
    std::cout << "\nMejora de velocidad: " << tiempo_secuencial / tiempo_paralelo << "x" << std::endl;

    // Impresión de resultados
    std::cout << "\nImprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a);
    std::cout << "\nImprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b);
    std::cout << "\nImprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
    imprimeArreglo(c);

    return 0;
}

void imprimeArreglo(float *d) {
    for (int x = 0; x < mostrar; x++) {
        std::cout << d[x] << " - ";
    }
    std::cout << std::endl;
}
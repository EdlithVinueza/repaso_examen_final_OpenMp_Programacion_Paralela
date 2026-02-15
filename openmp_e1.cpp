#include "openmp_e1.h"
#include <omp.h>
#include <cmath>
#include <fmt/core.h>

void producto_externo(float*u, float*v, float*matriz_resultado, int n)
{
    //sin usar parrallel for
    #pragma omp parallel
    {
        //obtenemos el id del hilo y el numero total de hilos
        int id = omp_get_thread_num();
        int num_threads = omp_get_num_threads();
        int delta = std::ceil((float)n / num_threads);
        int fila_inicio = id * delta;
        int fila_fin = (id + 1) * delta;

        //si hay valores sobrantes
        if (fila_fin > n)
        {
            fila_fin = n;
        }

       //calculo del producto externo
        for (int i = fila_inicio; i < fila_fin; i++)
        {
            for (int j = 0; j < n; j++)
            {
                matriz_resultado[i * n + j] = u[i] * v[j];
            }
        }
    }

}

void imprimir_matriz(const std::vector<float>& matriz, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fmt::print("{:.1f} ", matriz[i * n + j]);
        }
        fmt::print("\n");
    }
}
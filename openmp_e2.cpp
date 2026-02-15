#include "openmp_e2.h"
#include <omp.h>
#include <cmath>
#include <fmt/core.h>


void multiplicar_matriz_por_vector(const double* matriz, const double* vector, double* resultado, int n)
{
    //sin paralen for
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int num_threads = omp_get_num_threads();
        int delta = std::ceil((double)n / num_threads);
        int inicio = id * delta; // Índice de inicio para este hilo
        int fin = std::min(inicio + delta, n); // Índice de fin para este hilo

        for (int i = inicio; i < fin; ++i)
        {
            resultado[i] = 0.0;
            for (int j = 0; j < n; ++j)
            {
                resultado[i] += matriz[i * n + j] * vector[j];
            }
        }
        
    }

}

void imprimir_vector(const std::vector<double>& vector) {
    for (const auto& val : vector) {
        fmt::print("{:.2f} ", val);
    }
    fmt::print("\n");
}   



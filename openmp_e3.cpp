
#include "openmp_e3.h"
#include <omp.h>
#include <cmath>
#include <fmt/core.h>
#include <vector>
#include <limits>

void buscar_indice_vector_mas_cercano(double* A, double* C, int* indices, int n){
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int num_threads = omp_get_num_threads();
        int delta = std::ceil((double)n / num_threads);
        int inicio = id * delta;
        int fin = std::min(inicio + delta, n);
        double distancia_minima = std::numeric_limits<double>::max();
        int indice_minimo = -1;
        for (int i = inicio; i < fin; ++i){
            //punto a evaluar
            double ax = A[i *3 + 0];
            double ay = A[i *3 + 1];
            double az = A[i *3 + 2];

            for (int j = 0; j < 3; ++j){
                double cx = C[j *3 + 0];
                double cy = C[j *3 + 1];
                double cz = C[j *3 + 2];

                double dx = ax - cx;
                double dy = ay - cy;
                double dz = az - cz;

                double distancia = std::sqrt(dx * dx + dy * dy + dz * dz);
                
                
                if (distancia < distancia_minima){
                    distancia_minima = distancia;
                    indice_minimo = j;
                }
            }
            indices[i] = indice_minimo;
 
        }
        
    }

}

void imprimir_vector_dos(const std::vector<int>& vector) {
    for (const auto& val : vector) {
        fmt::print("{} ", val);
    }
    fmt::print("\n");
}


/*
Dado un conjunto de n-elementos de vectores en tres dimensiones: 
 
A = {(x1,y1,z1), (x2,y2,z2),…(xn,yn,zn)} 
 
 y dado un conjunto de 3 vectores en tres dimensiones  
 
C={(a1,b1,c1), (a2,b2,c2), (a3,b3,c3)} 
 
Realizar un programa que determine, para cada vector del conjunto A, el índice del vector más 
cercano (distancia) respecto al conjunto C. 
 
1. Versión serial (CPU) 
2. Versión paralela (GPU-CUDA). Para esta implementación utilizar un grid unidimensional. 
 
A manera de ejemplo: 
 
 Generar el conjunto A con 30 elementos generados de manera aleatoria entre 1 y 10 
 Generar el conjunto C con elementos generados de manera aleatoria entre 1 y 10 
 Imprimir el resultado utilizando las 2 versiones (serial y paralela) para verificar el resultado 
obtenido.
*/
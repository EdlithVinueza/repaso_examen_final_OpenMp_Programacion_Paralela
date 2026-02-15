#include <fmt/core.h>
#include <vector>

#include "openmp_e1.h"
#include "openmp_e2.h"
#include "openmp_e3.h"



void ejercicio1_openmp(int n, std::vector<float>& u, std::vector<float>& v, std::vector<float>& matriz_resultado)
{
   
    producto_externo(u.data(), v.data(), matriz_resultado.data(), n);

    fmt::print("Matriz resultado del producto externo:\n");
    imprimir_matriz(matriz_resultado, n);
 
}

void ejercicio2_openmp(int n, std::vector<double>& matriz, std::vector<double>& vector, std::vector<double>& resultado)
{
    multiplicar_matriz_por_vector(matriz.data(), vector.data(), resultado.data(), n);       
    fmt::print("Resultado de multiplicar matriz por vector:\n");
    imprimir_vector(resultado);
   
}

void ejercicio3_openmp(int n, std::vector<double>& A, std::vector<double>& C, std::vector<int>& indices)
{
    buscar_indice_vector_mas_cercano(A.data(), C.data(), indices.data(), n);
    fmt::print("Indices de los vectores más cercanos:\n");
    imprimir_vector_dos(indices);   

}


int main()
{
    // int n = 10;
    // std::vector<float> u(n, 1.0f);
    // std::vector<float> v(n, 2.0f);
    // std::vector<float> matriz_resultado(n * n, 0.0f);

    // ejercicio1_openmp(n, u, v, matriz_resultado);

    // int n = 10;
    // std::vector<double> matriz(n * n, 1.0);
    // std::vector<double> vector(n, 2.0);
    // std::vector<double> resultado(n, 0.0);

    // ejercicio2_openmp(n, matriz, vector, resultado);

        int n = 10;
        std::vector<double> A(n * 3);
        std::vector<double> C = {1,4,7,  2,6,9,  0,8,2};
        std::vector<int> indices(n, 0);

        for (int i = 0; i < n * 3; ++i) {
            A[i] = double (i + 1); 
        }
    
        ejercicio3_openmp(n, A, C, indices);        


    
    return 0;
    
}

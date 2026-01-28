// sum2arrays.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
/*
    Solución: Suma de Arreglos en Paralelo con OpenMP
    -------------------------------------------------
    Objetivo:
      - Crear dos arreglos A y B (N elementos)
      - Calcular C = A + B usando un "parallel for" de OpenMP
      - Imprimir una parte de los arreglos para verificar resultados
      - Mostrar (de forma aproximada) qué rangos de índices procesa cada thread,
        usando schedule(static, CHUNK), similar a la idea de “dividir el trabajo”
        como en las imágenes de la actividad.

    Notas:
      - Este código está pensado para Visual Studio (Windows) con OpenMP habilitado:
        Project Properties -> C/C++ -> Language -> OpenMP Support = Yes (/openmp)
*/

#include <iostream>   // cout, endl
#include <omp.h>      // OpenMP runtime (omp_get_thread_num, omp_get_num_threads, etc.)
#include <cstdlib>    // rand, srand
#include <ctime>      // time (para semilla de números aleatorios)

#define N 1000         // Número de elementos por arreglo
#define mostrar 10     // Cuántos elementos imprimir para verificación
#define CHUNK 100      // Tamaño de bloque para schedule(static, CHUNK)

using namespace std;

// Prototipo de función: imprime los primeros "mostrar" elementos del arreglo
void imprimeArreglo(const float* d, const char* nombre);

int main()
{
    cout << "Sumando Arreglos en Paralelo (OpenMP)\n";

    // Arreglos de entrada (A, B) y arreglo resultado (C)
    float a[N], b[N], c[N];

    // 1) Llenar arreglos con valores pseudoaleatorios para ejemplificar
    //    (también podrías pedirlos al usuario, pero no es requerido).
    srand((unsigned)time(nullptr));   // Semilla basada en tiempo
    for (int i = 0; i < N; i++)
    {
        a[i] = (float)(rand() % 100); // valores 0..99
        b[i] = (float)(rand() % 100); // valores 0..99
        c[i] = 0.0f;                  // inicializar C
    }

    // 2) Mostrar parámetros del experimento (N y CHUNK)
    cout << "El numero de elementos en cada arreglo es: " << N << "\n";
    cout << "El tamano de los pedazos (CHUNK) es: " << CHUNK << "\n";

    // 3) Suma paralela de arreglos
    //    - OpenMP decide automáticamente cuántos threads usar (según el hardware/runtime)
    //    - schedule(static, CHUNK) divide las iteraciones en bloques de CHUNK
    //      y los asigna a los threads de manera estática (determinística).
#pragma omp parallel for schedule(static, CHUNK)
    for (int i = 0; i < N; i++)
    {
        // Cada iteración es independiente -> ideal para paralelizar
        c[i] = a[i] + b[i];
    }

    // 4) Verificación: imprimir una parte de los arreglos
    cout << "\nVerificacion (primeros " << mostrar << " valores)\n";
    imprimeArreglo(a, "A");
    imprimeArreglo(b, "B");
    imprimeArreglo(c, "C = A + B");

    // 5) Reporte de reparto de trabajo (aproximado por bloques)
    //    Para schedule(static, CHUNK), podemos razonar así:
    //      - Bloque k procesa índices:
    //          [k*CHUNK, min((k+1)*CHUNK - 1, N-1)]
    //      - Con T threads, el bloque k se asigna al thread (k % T)
    //
    //    Nota: Este "reporte" sirve para visualizar la idea de la actividad
    //    (diferentes threads trabajan diferentes rangos). No afecta el cálculo.
    cout << "\nReporte de reparto de trabajo (aproximado por bloques):\n";

#pragma omp parallel
    {
        int tid = omp_get_thread_num();   // ID del thread actual (0..T-1)
        int T = omp_get_num_threads();  // Número total de threads en esta región

        // Determinar el primer y último índice que este thread atendería (aprox.)
        int first = -1, last = -1;

        // Recorremos los bloques k
        for (int k = 0; k * CHUNK < N; k++)
        {
            // Si el bloque k pertenece a este thread (k % T == tid)
            if ((k % T) == tid)
            {
                int start = k * CHUNK;
                int end = start + CHUNK - 1;
                if (end >= N) end = N - 1;

                if (first == -1) first = start;
                last = end;
            }
        }

        // critical: evita que varios threads impriman al mismo tiempo y mezclen texto
#pragma omp critical
        cout << "Thread " << tid
            << " proceso indices desde " << first
            << " hasta " << last << "\n";
    }

    return 0;
}

// Imprime los primeros "mostrar" elementos del arreglo "d" y un nombre descriptivo
void imprimeArreglo(const float* d, const char* nombre)
{
    cout << nombre << ": ";
    for (int x = 0; x < mostrar; x++)
        cout << d[x] << " ";
    cout << "\n";
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

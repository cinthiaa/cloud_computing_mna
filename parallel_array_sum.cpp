/*
    Array sum example of using OpenMP in C++
    Cinthia Abigail Sanchez Silva A01281280
*/

#include <iostream>
#include <stdio.h>
// Utilidades varias
#include <algorithm>
// Librerías para generar números aleatorios
#include <cstdlib>
#include <ctime>
// Library for OpenMP
#include <omp.h>

using namespace std;

int main()
{
    int num_threads;
    int tid;
    int arr_size;

GETVAL:
    cout << "Ingrese el tamaño del arreglo de 100 a 1000: ";
    cin >> arr_size;
    if ((arr_size < 100) || (arr_size > 1000)) {
        cout << "Tamaño de arreglo no valido\n";
        goto GETVAL;
    }

    //Declaración de arreglos a usar
    int arr1[arr_size];
    int arr2[arr_size];
    int arr3[arr_size];     // Arreglo usado para guardar los resultados de las sumas (paralelo)

    // Inicializa la semilla para los números aleatorios
    srand(static_cast<unsigned>(time(nullptr)));

    // Llena ambos arreglos con valores entre 1 y 100
    for (int i = 0; i < arr_size; ++i) {
        arr1[i] = rand() % 100 + 1;
        arr2[i] = rand() % 100 + 1;
    }

    const int chunk = 20; // cantidad máxima de elementos que procesa cada hilo
    num_threads = (arr_size + chunk - 1) / chunk; // redondeo hacia arriba
    omp_set_num_threads(num_threads);

    // Suma en paralelo
    double t_par = 0;
    #pragma omp parallel default(none) shared(arr1, arr2, arr3, arr_size, chunk, t_par) private(tid)
    {
        tid = omp_get_thread_num();
        int start_idx = tid * chunk;
        int end_idx = std::min(start_idx + chunk, arr_size);

        double t0 = omp_get_wtime();
        printf("Inicia hilo # %d (indices %d-%d)\n", tid, start_idx, end_idx - 1);

        for (int i = start_idx; i < end_idx; ++i) {
            arr3[i] = arr1[i] + arr2[i];
        }

        double t1 = omp_get_wtime();
        printf("Termina hilo # %d, tardo %.6f segundos\n", tid, t1 - t0);
        //Guardamos el tiempo mas largo
        t_par = (t1-t0) > t_par ? (t1-t0): t_par;
    }

    // Mostrar un resumen del resultado combinado con sumandos para validar
    int muestra = 10;
    cout << "Primeros " << muestra << " resultados (arr1 + arr2 = arr3):\n";
    for (int i = 0; i < muestra; ++i) {
        cout << "idx " << i << ": " << arr1[i] << " + " << arr2[i]
             << " = " << arr3[i] << '\n';
    }
    cout << "Tiempo más largo en suma paralela:  " << t_par << " segundos\n";

    return 0;
}

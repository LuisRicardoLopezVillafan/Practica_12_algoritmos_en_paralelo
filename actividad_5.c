#include <stdio.h>
#include <omp.h>

int main() {
    int data[10];

    #pragma omp parallel
    {
        // Solo un hilo inicializa
        #pragma omp single
        {
            printf("Hilo %d inicializando datos...\n", omp_get_thread_num());
            for(int i=0; i<10; i++) data[i] = i * 10;
        } 

        // Todos esperan a que la inicialización termine antes de leer
        #pragma omp for
        for(int i=0; i<10; i++) {
            printf("Hilo %d leyendo dato[%d]: %d\n", omp_get_thread_num(), i, data[i]);
        }

        #pragma omp master
        {
            printf("Hilo Maestro %d reportando fin de fase.\n", omp_get_thread_num());
            // Nota: El master NO tiene barrera implícita. 
            // Si hubiera código debajo, los otros hilos no esperarían aquí.
        }
    }
    return 0;
}

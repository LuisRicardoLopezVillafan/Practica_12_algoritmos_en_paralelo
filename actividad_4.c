#include <stdio.h>
#include <omp.h>

#define N 100000

void task_a(int *arr) { for(int i=0; i<N/2; i++) arr[i] += 10; }
void task_b(int *arr) { for(int i=N/2; i<N; i++) arr[i] += 20; }

int main() {
    int arr[N];
    for(int i=0; i<N; i++) arr[i] = 0;

    printf("--- Descomposición Funcional (Sections) ---\n");
    #pragma omp parallel sections
    {
        #pragma omp section
        task_a(arr);
        #pragma omp section
        task_b(arr);
    }

    printf("--- Descomposición de Datos (For) ---\n");
    #pragma omp parallel for
    for(int i=0; i<N; i++) {
        arr[i] *= 2;
    }

    return 0;
}

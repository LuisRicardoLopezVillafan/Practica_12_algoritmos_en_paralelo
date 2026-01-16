#include <stdio.h>
#include <omp.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000

int main() {
    int *arr = malloc(N * sizeof(int));
    int max_val = 0;

    srand(time(NULL));
    for(int i=0; i<N; i++) arr[i] = rand() % 5000;

    #pragma omp parallel
    {
        int local_max = 0;
        #pragma omp for
        for(int i=0; i<N; i++) {
            if(arr[i] > local_max) local_max = arr[i];
        }

        // Double-Checked Locking para optimizar la región crítica
        if(local_max > max_val) {
            #pragma omp critical
            {
                if(local_max > max_val) max_val = local_max;
            }
        }
    }

    printf("El valor máximo encontrado es: %d\n", max_val);
    free(arr);
    return 0;
}

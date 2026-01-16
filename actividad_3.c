#include <stdio.h>
#include <omp.h>

static long num_steps = 100000000;
double step;

int main() {
    int i;
    double x, pi, sum = 0.0;
    double start_time, end_time;

    step = 1.0 / (double)num_steps;
    start_time = omp_get_wtime();

    #pragma omp parallel for private(x) reduction(+:sum)
    for (i = 0; i < num_steps; i++) {
        x = (i + 0.5) * step;
        sum = sum + 4.0 / (1.0 + x * x);
    }

    pi = step * sum;
    end_time = omp_get_wtime();

    printf("Valor de PI: %1.12f\n", pi);
    printf("Tiempo de ejecución: %f segundos\n", end_time - start_time);
    return 0;
}

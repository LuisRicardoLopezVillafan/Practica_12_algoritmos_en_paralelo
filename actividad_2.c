#include <stdio.h>
#include <omp.h>

#define N 10000

int main() {
    double a[N], b[N], dot_product = 0.0;
    for(int i=0; i<N; i++) { a[i] = 1.0; b[i] = 2.0; }

    #pragma omp parallel for reduction(+:dot_product)
    for(int i=0; i<N; i++) {
        dot_product += a[i] * b[i];
    }

    printf("Resultado Producto Punto: %.2f\n", dot_product);
    return 0;
}

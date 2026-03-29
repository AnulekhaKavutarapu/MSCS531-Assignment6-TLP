#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_N 1024

int main(int argc, char *argv[]) {
    int N = DEFAULT_N;
    int i;

    if (argc >= 2) N = atoi(argv[1]);

    printf("DAXPY (single-threaded): N=%d\n", N);

    double *x = (double *)malloc(N * sizeof(double));
    double *y = (double *)malloc(N * sizeof(double));
    double a = 2.5;

    for (i = 0; i < N; i++) {
        x[i] = (double)(i + 1);
        y[i] = (double)(i * 2);
    }

    for (i = 0; i < N; i++) {
        y[i] = a * x[i] + y[i];
    }

    printf("Verification (first 5 elements):\n");
    for (i = 0; i < 5 && i < N; i++) {
        printf("  y[%d] = %.2f\n", i, y[i]);
    }

    free(x);
    free(y);
    printf("DAXPY complete.\n");
    return 0;
}

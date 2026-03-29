#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int N = 1024;
    int start = 0;
    int end = 1024;

    if (argc >= 2) N = atoi(argv[1]);
    if (argc >= 3) start = atoi(argv[2]);
    if (argc >= 4) end = atoi(argv[3]);

    double *x = (double *)malloc(N * sizeof(double));
    double *y = (double *)malloc(N * sizeof(double));
    double a = 2.5;
    int i;

    for (i = 0; i < N; i++) {
        x[i] = (double)(i + 1);
        y[i] = (double)(i * 2);
    }

    for (i = start; i < end; i++) {
        y[i] = a * x[i] + y[i];
    }

    printf("DAXPY partition [%d-%d] of %d complete. y[%d]=%.2f\n",
           start, end, N, start, y[start]);

    free(x);
    free(y);
    return 0;
}

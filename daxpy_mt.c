#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define DEFAULT_N 1024
#define DEFAULT_THREADS 2

typedef struct {
    double *x;
    double *y;
    double a;
    int start;
    int end;
    int tid;
} thread_arg_t;

pthread_barrier_t barrier;

void *daxpy_thread(void *arg) {
    thread_arg_t *targ = (thread_arg_t *)arg;
    int i;

    pthread_barrier_wait(&barrier);

    for (i = targ->start; i < targ->end; i++) {
        targ->y[i] = targ->a * targ->x[i] + targ->y[i];
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int N = DEFAULT_N;
    int num_threads = DEFAULT_THREADS;
    int i;

    if (argc >= 2) N = atoi(argv[1]);
    if (argc >= 3) num_threads = atoi(argv[2]);

    printf("DAXPY: N=%d, Threads=%d\n", N, num_threads);

    double *x = (double *)malloc(N * sizeof(double));
    double *y = (double *)malloc(N * sizeof(double));
    double a = 2.5;

    for (i = 0; i < N; i++) {
        x[i] = (double)(i + 1);
        y[i] = (double)(i * 2);
    }

    pthread_barrier_init(&barrier, NULL, num_threads);

    pthread_t *threads = (pthread_t *)malloc(num_threads * sizeof(pthread_t));
    thread_arg_t *args = (thread_arg_t *)malloc(num_threads * sizeof(thread_arg_t));

    int chunk = N / num_threads;
    int remainder = N % num_threads;

    for (i = 0; i < num_threads; i++) {
        args[i].x = x;
        args[i].y = y;
        args[i].a = a;
        args[i].start = i * chunk + (i < remainder ? i : remainder);
        args[i].end = args[i].start + chunk + (i < remainder ? 1 : 0);
        args[i].tid = i;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, daxpy_thread, &args[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Verification (first 5 elements):\n");
    for (i = 0; i < 5 && i < N; i++) {
        printf("  y[%d] = %.2f (expected %.2f)\n", i, y[i],
               a * (double)(i + 1) + (double)(i * 2));
    }

    pthread_barrier_destroy(&barrier);
    free(x);
    free(y);
    free(threads);
    free(args);

    printf("DAXPY complete.\n");
    return 0;
}

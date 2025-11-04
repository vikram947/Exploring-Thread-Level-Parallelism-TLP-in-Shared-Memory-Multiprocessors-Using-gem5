#include <pthread.h>
#define N 1000000
#define THREADS 4

double x[N], y[N];
double a = 2.5;

void* daxpy_thread(void* arg) {
    int id = *(int*)arg;
    int chunk = N / THREADS;
    int start = id * chunk;
    int end = start + chunk;

    for (int i = start; i < end; ++i)
        y[i] = a * x[i] + y[i];

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[THREADS];
    int thread_ids[THREADS];

    for (int i = 0; i < THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, daxpy_thread, &thread_ids[i]);
    }

    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);

    return 0;
}


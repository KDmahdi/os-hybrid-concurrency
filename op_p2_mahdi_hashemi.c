#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <pthread.h>

struct Range {
    int start;
    int end;
    int index;
};

long long sum_results[3];
int fact_numbers[3] = {5, 8, 10};
long long fact_results[3];

void* partial_sum(void* arg) {
    struct Range* r = (struct Range*)arg;
    long long s = 0;
    for (int i = r->start; i <= r->end; i++) {
        s += i;
    }
    sum_results[r->index] = s;
    return NULL;
}

void* calc_factorial(void* arg) {
    int idx = *(int*)arg;
    int n = fact_numbers[idx];
    long long f = 1;
    for (int i = 1; i <= n; i++) {
        f *= i;
    }
    fact_results[idx] = f;
    return NULL;
}

void run_process_one() {
    pthread_t threads[3];
    struct Range ranges[3] = {
        {1, 33333, 0},
        {33334, 66666, 1},
        {66667, 100000, 2}
    };

    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, partial_sum, &ranges[i]);
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    long long total = sum_results[0] + sum_results[1] + sum_results[2];
    printf("Process 1 - Sum (1 to 100000): %lld\n", total);
}

void run_process_two() {
    pthread_t threads[3];
    int indices[3] = {0, 1, 2};

    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, calc_factorial, &indices[i]);
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Process 2 - Factorials: 5!=%lld, 8!=%lld, 10!=%lld\n",
           fact_results[0], fact_results[1], fact_results[2]);
}

int main() {
    struct timeval start, end;
    gettimeofday(&start, NULL);

    pid_t pid1 = fork();
    if (pid1 == 0) {
        run_process_one();
        exit(0);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        run_process_two();
        exit(0);
    }

    wait(NULL);
    wait(NULL);

    gettimeofday(&end, NULL);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("Total Execution Time: %.6f seconds\n", elapsed);

    return 0;
}
/* i7boost benchmark: integer, floating point and memory throughput.
 * Built by i7boost with: gcc -O2 -march=native -pthread bench.c -o bench
 * Usage: bench <threads> <seconds-per-test>
 * Prints one JSON object on stdout. */
#define _GNU_SOURCE
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

typedef struct { int kind; double secs; double ops; uint64_t sink; } job_t;

#define MAT 128
#define MEMBYTES (64u << 20) /* 64 MiB per thread: far beyond the 4 MiB L3 */

static void *worker(void *arg) {
    job_t *j = arg;
    double end = now() + j->secs;
    double ops = 0;
    uint64_t sink = 0;
    if (j->kind == 0) { /* integer: xorshift + mixing, branchy-free ALU work */
        uint64_t x = 88172645463325252ull ^ (uintptr_t)j;
        while (now() < end) {
            for (int i = 0; i < 1000000; i++) {
                x ^= x << 13; x ^= x >> 7; x ^= x << 17;
                sink += (x * 0x9E3779B97F4A7C15ull) >> 29;
            }
            ops += 1e6;
        }
    } else if (j->kind == 1) { /* floating point: dense matmul */
        double *a = aligned_alloc(64, sizeof(double) * MAT * MAT);
        double *b = aligned_alloc(64, sizeof(double) * MAT * MAT);
        double *c = aligned_alloc(64, sizeof(double) * MAT * MAT);
        for (int i = 0; i < MAT * MAT; i++) { a[i] = (i % 7) * 0.5; b[i] = (i % 5) * 0.25; }
        while (now() < end) {
            memset(c, 0, sizeof(double) * MAT * MAT);
            for (int i = 0; i < MAT; i++)
                for (int k = 0; k < MAT; k++) {
                    double aik = a[i * MAT + k];
                    for (int jj = 0; jj < MAT; jj++) c[i * MAT + jj] += aik * b[k * MAT + jj];
                }
            ops += 2.0 * MAT * MAT * MAT;
            sink += (uint64_t)c[MAT + 1];
        }
        free(a); free(b); free(c);
    } else { /* memory: large buffer copy */
        char *src = malloc(MEMBYTES), *dst = malloc(MEMBYTES);
        memset(src, 1, MEMBYTES); memset(dst, 0, MEMBYTES);
        while (now() < end) {
            memcpy(dst, src, MEMBYTES);
            ops += 2.0 * MEMBYTES; /* read + write */
            sink += dst[ops > 0 ? 12345 : 0];
        }
        free(src); free(dst);
    }
    j->ops = ops;
    j->sink = sink;
    return NULL;
}

static double run(int kind, int threads, double secs) {
    pthread_t t[64];
    job_t j[64];
    double t0 = now();
    for (int i = 0; i < threads; i++) {
        j[i] = (job_t){kind, secs, 0, 0};
        pthread_create(&t[i], NULL, worker, &j[i]);
    }
    double total = 0;
    for (int i = 0; i < threads; i++) { pthread_join(t[i], NULL); total += j[i].ops; }
    return total / (now() - t0);
}

int main(int argc, char **argv) {
    int threads = argc > 1 ? atoi(argv[1]) : 1;
    double secs = argc > 2 ? atof(argv[2]) : 3;
    if (threads < 1) threads = 1;
    if (threads > 64) threads = 64;
    double i = run(0, threads, secs);
    double f = run(1, threads, secs);
    double m = run(2, threads, secs);
    printf("{\"threads\":%d,\"int_mops\":%.1f,\"fp_mflops\":%.1f,\"mem_mbs\":%.1f}\n",
           threads, i / 1e6, f / 1e6, m / 1e6);
    return 0;
}

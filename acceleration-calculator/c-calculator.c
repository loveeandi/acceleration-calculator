#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>   // malloc, free, rand, srand
#include <windows.h>  // QueryPerformanceCounter

#define RUNS 30       // number of timed runs to average
#define REPS 1000     // repetitions per run, so small sizes are measurable

// External assembly function
extern long long int calculate(float i, float f, float t);

// C version of the same computation, for comparison and correctness check
__declspec(noinline) long long int calculate_c(float i, float f, float t) {
    float v0 = i * 0.2777777778f;
    float v = f * 0.2777777778f;
    return (long long int)((v - v0) / t);   // truncates, like cvttss2si
}

typedef long long int (*calc_fn)(float, float, float);

// Random float between min and max
float random_float(float min, float max) {
    return min + ((float)rand() / (float)RAND_MAX) * (max - min);
}

void fill_random(float (*matrix)[3], int n) {
    for (int i = 0; i < n; i++) {
        matrix[i][0] = random_float(0.0f, 100.0f);    // initial velocity (km/h)
        matrix[i][1] = random_float(100.0f, 300.0f);  // final velocity (km/h)
        matrix[i][2] = random_float(1.0f, 20.0f);     // time (s), never 0
    }
}

// Average time in microseconds to process all n rows once
double time_function(calc_fn fn, float (*matrix)[3], long long int* out, int n) {
    LARGE_INTEGER freq, start, end;
    double total = 0.0;
    QueryPerformanceFrequency(&freq);

    for (int run = 0; run < RUNS; run++) {
        QueryPerformanceCounter(&start);
        for (int rep = 0; rep < REPS; rep++) {
            for (int i = 0; i < n; i++) {
                out[i] = fn(matrix[i][0], matrix[i][1], matrix[i][2]);
            }
        }
        QueryPerformanceCounter(&end);
        total += (double)(end.QuadPart - start.QuadPart) * 1e6 / (double)freq.QuadPart / REPS;
    }
    return total / RUNS;
}

int run_benchmark(void) {
    int sizes[] = { 10, 100, 1000, 10000 };
    srand(12345);   // fixed seed: same data every execution

    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        float (*matrix)[3] = malloc(n * sizeof(*matrix));
        long long int* out_asm = malloc(n * sizeof(*out_asm));
        long long int* out_c = malloc(n * sizeof(*out_c));
        if (!matrix || !out_asm || !out_c) {
            printf("malloc failed\n");
            free(matrix); free(out_asm); free(out_c);
            return 1;
        }

        fill_random(matrix, n);
        double asm_time = time_function(calculate, matrix, out_asm, n);
        double c_time = time_function(calculate_c, matrix, out_c, n);

        // Correctness check (outside the timed region)
        int mismatches = 0;
        for (int i = 0; i < n; i++) {
            if (out_asm[i] != out_c[i]) mismatches++;
        }

        printf("\n=== Y = %d ===\n", n);
        for (int i = 0; i < 5; i++) {
            printf("Row %d: i=%.2f f=%.2f t=%.2f | ASM=%lld C=%lld\n",
                i + 1, matrix[i][0], matrix[i][1], matrix[i][2], out_asm[i], out_c[i]);
        }
        printf("Correctness: %s (%d mismatches out of %d)\n",
            mismatches == 0 ? "PASSED" : "FAILED", mismatches, n);
        printf("Average ASM time (%d runs): %.4f us\n", RUNS, asm_time);
        printf("Average C time   (%d runs): %.4f us\n", RUNS, c_time);

        free(matrix); free(out_asm); free(out_c);
    }
    return 0;
}

int run_manual(void) {
    int n;
    printf("How many cars: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of cars\n");
        return 1;
    }

    float (*matrix)[3] = malloc(n * sizeof(*matrix));
    if (matrix == NULL) {
        printf("malloc failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter initial velocity, final velocity, and time for car %d (i, f, t): ", i + 1);
        if (scanf("%f, %f, %f", &matrix[i][0], &matrix[i][1], &matrix[i][2]) != 3
            || matrix[i][2] <= 0) {
            printf("Invalid input. Expected: float, float, float (time > 0)\n");
            free(matrix);
            return 1;
        }
    }

    for (int i = 0; i < n; i++) {
        long long int a = calculate(matrix[i][0], matrix[i][1], matrix[i][2]);
        long long int c = calculate_c(matrix[i][0], matrix[i][1], matrix[i][2]);
        printf("Acceleration for car %d: %lld (C check: %lld, %s)\n",
            i + 1, a, c, a == c ? "OK" : "MISMATCH");
    }

    free(matrix);
    return 0;
}

int main(void) {
    int choice;
    printf("[1] Manual input\n[2] Random benchmark\nChoice: ");
    if (scanf("%d", &choice) != 1) return 1;
    if (choice == 1) return run_manual();
    if (choice == 2) return run_benchmark();
    printf("Invalid choice\n");
    return 1;
}
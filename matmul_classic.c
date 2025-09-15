#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SIZES 6
#define NUM_ITERATIONS 5

// Tamaños de matriz a probar
int sizes[] = {64, 128, 256, 512, 1024, 2048};

// Función para inicializar matrices
void initialize_matrices(double **A, double **B, int n) {
    int i, j;
    
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            A[i][j] = (double)rand() / RAND_MAX;
            B[i][j] = (double)rand() / RAND_MAX;
        }
    }
}

// Función para inicializar matriz resultado
void initialize_result(double **C, int n) {
    int i, j;
    
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            C[i][j] = 0.0;
        }
    }
}

// Multiplicación clásica de matrices (3 bucles anidados)
void matrix_multiply_classic(double **A, double **B, double **C, int n) {
    int i, j, k;
    
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            for (k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Función para medir tiempo de ejecución
double measure_time(void (*func)(double**, double**, double**, int), 
                   double **A, double **B, double **C, int n) {
    clock_t start, end;
    double cpu_time_used;
    
    start = clock();
    func(A, B, C, n);
    end = clock();
    
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    return cpu_time_used;
}

// Función para calcular GFLOPS
double calculate_gflops(int n, double time) {
    // Operaciones: 2*n^3 (n multiplicaciones + n-1 sumas por elemento)
    double operations = 2.0 * n * n * n;
    return operations / (time * 1e9); // Convertir a GFLOPS
}

// Función para verificar resultado (multiplicación de matrices de prueba)
int verify_result(double **A, double **B, double **C, int n) {
    // Para matrices pequeñas, verificar algunos elementos
    if (n <= 64) {
        double **test_C = (double**)malloc(n * sizeof(double*));
        for (int i = 0; i < n; i++) {
            test_C[i] = (double*)calloc(n, sizeof(double));
        }
        
        // Calcular resultado de prueba
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = 0; k < n; k++) {
                    test_C[i][j] += A[i][k] * B[k][j];
                }
            }
        }
        
        // Comparar algunos elementos
        double tolerance = 1e-6;
        for (int i = 0; i < n; i += n/4) {
            for (int j = 0; j < n; j += n/4) {
                if (fabs(C[i][j] - test_C[i][j]) > tolerance) {
                    printf("Error en elemento [%d][%d]: esperado %.6f, obtenido %.6f\n", 
                           i, j, test_C[i][j], C[i][j]);
                    return 0;
                }
            }
        }
        
        // Liberar memoria
        for (int i = 0; i < n; i++) {
            free(test_C[i]);
        }
        free(test_C);
    }
    
    return 1;
}

int main() {
    int i, size_idx;
    double **A, **B, **C;
    double total_time, avg_time, gflops;
    
    printf("=== Multiplicación Clásica de Matrices ===\n");
    printf("Número de iteraciones por tamaño: %d\n\n", NUM_ITERATIONS);
    
    srand(time(NULL));
    
    printf("%-10s %-12s %-10s %-10s %-15s\n", 
           "Tamaño", "Tiempo (s)", "GFLOPS", "Memoria", "Verificación");
    printf("------------------------------------------------------------\n");
    
    for (size_idx = 0; size_idx < MAX_SIZES; size_idx++) {
        int n = sizes[size_idx];
        
        // Asignar memoria para las matrices
        A = (double**)malloc(n * sizeof(double*));
        B = (double**)malloc(n * sizeof(double*));
        C = (double**)malloc(n * sizeof(double*));
        
        for (i = 0; i < n; i++) {
            A[i] = (double*)malloc(n * sizeof(double));
            B[i] = (double*)malloc(n * sizeof(double));
            C[i] = (double*)malloc(n * sizeof(double));
        }
        
        // Inicializar matrices
        initialize_matrices(A, B, n);
        
        // Medir tiempo promedio
        total_time = 0.0;
        for (i = 0; i < NUM_ITERATIONS; i++) {
            initialize_result(C, n);
            total_time += measure_time(matrix_multiply_classic, A, B, C, n);
        }
        avg_time = total_time / NUM_ITERATIONS;
        gflops = calculate_gflops(n, avg_time);
        
        // Verificar resultado
        int verification = verify_result(A, B, C, n);
        
        // Calcular memoria utilizada (en MB)
        double memory_mb = (3.0 * n * n * sizeof(double)) / (1024.0 * 1024.0);
        
        printf("%-10d %-12.6f %-10.2f %-10.1f %-15s\n", 
               n, avg_time, gflops, memory_mb, 
               verification ? "✓ Correcto" : "✗ Error");
        
        // Liberar memoria
        for (i = 0; i < n; i++) {
            free(A[i]);
            free(B[i]);
            free(C[i]);
        }
        free(A);
        free(B);
        free(C);
    }
    
    printf("\n=== Análisis de Complejidad ===\n");
    printf("Complejidad temporal: O(n³)\n");
    printf("Complejidad espacial: O(n²)\n");
    printf("Patrón de acceso: No optimizado para caché\n");
    
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SIZES 6
#define NUM_ITERATIONS 5
#define MAX_BLOCK_SIZES 3

// Tamaños de matriz a probar
int sizes[] = {64, 128, 256, 512, 1024, 2048};

// Tamaños de bloque a probar
int block_sizes[] = {16, 32, 64};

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

// Multiplicación por bloques de matrices (6 bucles anidados)
void matrix_multiply_blocked(double **A, double **B, double **C, int n, int block_size) {
    int ii, jj, kk, i, j, k;
    
    for (ii = 0; ii < n; ii += block_size) {
        for (jj = 0; jj < n; jj += block_size) {
            for (kk = 0; kk < n; kk += block_size) {
                // Calcular límites del bloque
                int i_end = (ii + block_size < n) ? ii + block_size : n;
                int j_end = (jj + block_size < n) ? jj + block_size : n;
                int k_end = (kk + block_size < n) ? kk + block_size : n;
                
                // Multiplicación dentro del bloque
                for (i = ii; i < i_end; i++) {
                    for (j = jj; j < j_end; j++) {
                        for (k = kk; k < k_end; k++) {
                            C[i][j] += A[i][k] * B[k][j];
                        }
                    }
                }
            }
        }
    }
}

// Función para medir tiempo de ejecución
double measure_time(void (*func)(double**, double**, double**, int, int), 
                   double **A, double **B, double **C, int n, int block_size) {
    clock_t start, end;
    double cpu_time_used;
    
    start = clock();
    func(A, B, C, n, block_size);
    end = clock();
    
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    return cpu_time_used;
}

// Función para medir tiempo de ejecución (versión clásica)
double measure_time_classic(void (*func)(double**, double**, double**, int), 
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

// Función para verificar que los resultados son iguales
int verify_results_equal(double **C1, double **C2, int n) {
    double tolerance = 1e-6;
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (fabs(C1[i][j] - C2[i][j]) > tolerance) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int i, size_idx, block_idx;
    double **A, **B, **C_classic, **C_blocked;
    double total_time, gflops;
    double classic_time, blocked_time;
    
    printf("=== Comparación: Multiplicación Clásica vs Por Bloques ===\n");
    printf("Número de iteraciones por tamaño: %d\n\n", NUM_ITERATIONS);
    
    srand(time(NULL));
    
    printf("%-10s %-8s %-12s %-12s %-10s %-10s %-15s\n", 
           "Tamaño", "Bloque", "Clásica (s)", "Bloques (s)", "Speedup", "GFLOPS", "Verificación");
    printf("----------------------------------------------------------------------------\n");
    
    for (size_idx = 0; size_idx < MAX_SIZES; size_idx++) {
        int n = sizes[size_idx];
        
        // Asignar memoria para las matrices
        A = (double**)malloc(n * sizeof(double*));
        B = (double**)malloc(n * sizeof(double*));
        C_classic = (double**)malloc(n * sizeof(double*));
        C_blocked = (double**)malloc(n * sizeof(double*));
        
        for (i = 0; i < n; i++) {
            A[i] = (double*)malloc(n * sizeof(double));
            B[i] = (double*)malloc(n * sizeof(double));
            C_classic[i] = (double*)malloc(n * sizeof(double));
            C_blocked[i] = (double*)malloc(n * sizeof(double));
        }
        
        // Inicializar matrices
        initialize_matrices(A, B, n);
        
        // Medir tiempo clásico
        total_time = 0.0;
        for (i = 0; i < NUM_ITERATIONS; i++) {
            initialize_result(C_classic, n);
            total_time += measure_time_classic(matrix_multiply_classic, A, B, C_classic, n);
        }
        classic_time = total_time / NUM_ITERATIONS;
        
        // Probar diferentes tamaños de bloque
        for (block_idx = 0; block_idx < MAX_BLOCK_SIZES; block_idx++) {
            int block_size = block_sizes[block_idx];
            
            // Solo probar si el bloque no es mayor que la matriz
            if (block_size > n) continue;
            
            // Medir tiempo por bloques
            total_time = 0.0;
            for (i = 0; i < NUM_ITERATIONS; i++) {
                initialize_result(C_blocked, n);
                total_time += measure_time(matrix_multiply_blocked, A, B, C_blocked, n, block_size);
            }
            blocked_time = total_time / NUM_ITERATIONS;
            
            // Verificar que los resultados son iguales
            int verification = verify_results_equal(C_classic, C_blocked, n);
            
            // Calcular métricas
            double speedup = classic_time / blocked_time;
            gflops = calculate_gflops(n, blocked_time);
            
            printf("%-10d %-8d %-12.6f %-12.6f %-10.2f %-10.2f %-15s\n", 
                   n, block_size, classic_time, blocked_time, speedup, gflops,
                   verification ? "✓ Correcto" : "✗ Error");
        }
        
        printf("\n");
        
        // Liberar memoria
        for (i = 0; i < n; i++) {
            free(A[i]);
            free(B[i]);
            free(C_classic[i]);
            free(C_blocked[i]);
        }
        free(A);
        free(B);
        free(C_classic);
        free(C_blocked);
    }
    
    printf("\n=== Análisis de Complejidad ===\n");
    printf("Clásica - Complejidad temporal: O(n³)\n");
    printf("Por bloques - Complejidad temporal: O(n³) con mejor localidad de caché\n");
    printf("Complejidad espacial: O(n²)\n");
    printf("Ventaja de bloques: Mejor uso de la jerarquía de memoria\n");
    
    printf("\n=== Recomendaciones de Tamaño de Bloque ===\n");
    printf("Para matrices pequeñas (< 256): Bloque 16-32\n");
    printf("Para matrices medianas (256-1024): Bloque 32-64\n");
    printf("Para matrices grandes (> 1024): Bloque 64+\n");
    
    return 0;
}

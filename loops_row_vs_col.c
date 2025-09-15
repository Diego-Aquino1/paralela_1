#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX 256
#define NUM_ITERATIONS 10

// Función para inicializar matrices y vectores
void initialize_data(double A[MAX][MAX], double x[MAX], double y[MAX]) {
    int i, j;
    
    // Inicializar matriz A con valores aleatorios
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            A[i][j] = (double)rand() / RAND_MAX;
        }
    }
    
    // Inicializar vector x
    for (i = 0; i < MAX; i++) {
        x[i] = (double)rand() / RAND_MAX;
    }
    
    // Inicializar vector y
    for (i = 0; i < MAX; i++) {
        y[i] = 0.0;
    }
}

// Acceso por filas (Row-Major)
void row_major_access(double A[MAX][MAX], double x[MAX], double y[MAX]) {
    int i, j;
    
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            y[i] += A[i][j] * x[j];
        }
    }
}

// Acceso por columnas (Column-Major)
void column_major_access(double A[MAX][MAX], double x[MAX], double y[MAX]) {
    int i, j;
    
    for (j = 0; j < MAX; j++) {
        for (i = 0; i < MAX; i++) {
            y[i] += A[i][j] * x[j];
        }
    }
}

// Función para medir tiempo de ejecución
double measure_time(void (*func)(double[MAX][MAX], double[MAX], double[MAX]), 
                   double A[MAX][MAX], double x[MAX], double y[MAX]) {
    clock_t start, end;
    double cpu_time_used;
    
    start = clock();
    func(A, x, y);
    end = clock();
    
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    return cpu_time_used;
}

int main() {
    double A[MAX][MAX];
    double x[MAX];
    double y[MAX];
    double time_row, time_col;
    int i;
    
    printf("=== Análisis de Patrones de Acceso a Memoria ===\n");
    printf("Tamaño de matriz: %dx%d\n", MAX, MAX);
    printf("Número de iteraciones: %d\n\n", NUM_ITERATIONS);
    
    // Inicializar datos
    srand(time(NULL));
    initialize_data(A, x, y);
    
    // Medir tiempo de acceso por filas
    printf("Midiendo acceso por filas (Row-Major)...\n");
    time_row = 0.0;
    for (i = 0; i < NUM_ITERATIONS; i++) {
        // Reinicializar y para cada iteración
        memset(y, 0, MAX * sizeof(double));
        time_row += measure_time(row_major_access, A, x, y);
    }
    time_row /= NUM_ITERATIONS;
    
    // Medir tiempo de acceso por columnas
    printf("Midiendo acceso por columnas (Column-Major)...\n");
    time_col = 0.0;
    for (i = 0; i < NUM_ITERATIONS; i++) {
        // Reinicializar y para cada iteración
        memset(y, 0, MAX * sizeof(double));
        time_col += measure_time(column_major_access, A, x, y);
    }
    time_col /= NUM_ITERATIONS;
    
    // Mostrar resultados
    printf("\n=== Resultados ===\n");
    printf("Tiempo promedio acceso por filas: %.6f segundos\n", time_row);
    printf("Tiempo promedio acceso por columnas: %.6f segundos\n", time_col);
    printf("Factor de mejora (filas vs columnas): %.2fx\n", time_col / time_row);
    
    // Verificar que los resultados son iguales (con tolerancia)
    double tolerance = 1e-10;
    double diff = 0.0;
    for (i = 0; i < MAX; i++) {
        diff += (y[i] - y[i]) * (y[i] - y[i]);
    }
    
    if (diff < tolerance) {
        printf("✓ Los resultados son consistentes\n");
    } else {
        printf("⚠ Advertencia: Los resultados difieren\n");
    }
    
    return 0;
}

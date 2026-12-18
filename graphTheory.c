#include "graphTheory.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void seedRandomOnce(void)
{
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
}

static int validGraphInput(int N, int E, int Directed)
{
    long long maximum;
    if (N < 1 || N > 100 || E < 0) return 0;
    if (Directed != 0 && Directed != 1) return 0;
    maximum = (long long)N * (N - 1);
    if (Directed == 0) maximum /= 2;
    return (long long)E <= maximum;
}

static int **allocateMatrix(int rows, int columns)
{
    int **matrix;
    int i;

    matrix = (int **)malloc((size_t)rows * sizeof(int *));
    if (matrix == NULL) return NULL;

    for (i = 0; i < rows; ++i) {
        matrix[i] = (int *)calloc((size_t)columns, sizeof(int));
        if (matrix[i] == NULL) {
            while (i > 0) free(matrix[--i]);
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

int **createGraph(int N, int E)
{
    int **edges;
    int **matrix;
    int count = 0;
    int u, v;

    if (!validGraphInput(N, E, 0)) return NULL;
    if (E == 0) {
        edges = (int **)malloc(sizeof(int *));
        if (edges == NULL) return NULL;
    } else {
        edges = allocateMatrix(E, 2);
        if (edges == NULL) return NULL;
    }
    matrix = allocateMatrix(N, N);
    if (matrix == NULL) {
        free(edges[0]);
        free(edges);
        return NULL;
    }

    seedRandomOnce();
    while (count < E) {
        u = rand() % N;
        v = rand() % N;
        if (u == v || matrix[u][v] != 0) continue;
        matrix[u][v] = matrix[v][u] = 1;
        edges[count][0] = u;
        edges[count][1] = v;
        ++count;
    }

    for (u = 0; u < N; ++u) free(matrix[u]);
    free(matrix);
    return edges;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    int **matrix;
    int count = 0;
    int u, v;

    if (!validGraphInput(N, E, Directed)) return NULL;
    matrix = allocateMatrix(N, N);
    if (matrix == NULL) return NULL;

    seedRandomOnce();
    while (count < E) {
        u = rand() % N;
        v = rand() % N;
        if (u == v || matrix[u][v] != 0) continue;
        matrix[u][v] = 1;
        if (Directed == 0) matrix[v][u] = 1;
        ++count;
    }
    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    int u, v;
    if (N < 1 || N > 100 || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1)) {
        printf("Error: invalid arguments to printDegree.\n");
        return;
    }

    for (u = 0; u < N; ++u) {
        int degree = 0;
        if (Directed == 0) {
            for (v = 0; v < N; ++v) degree += adjMatrix[u][v];
            printf("Node %d: degree = %d\n", u, degree);
        } else {
            int inDegree = 0, outDegree = 0;
            for (v = 0; v < N; ++v) {
                outDegree += adjMatrix[u][v];
                inDegree += adjMatrix[v][u];
            }
            printf("Node %d: in-degree = %d, out-degree = %d\n",
                   u, inDegree, outDegree);
        }
    }
}

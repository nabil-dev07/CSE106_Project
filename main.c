#include <stdio.h>
#include <stdlib.h>
#include "numberTheory.h"
#include "graphTheory.h"

static void freeRows(int **array, int rows)
{
    int i;
    if (array == NULL) return;
    for (i = 0; i < rows; ++i) free(array[i]);
    free(array);
}

static void testNumberTheory(void)
{
    printf("Nabil Bin Salam 2026-2-60-216");
    printf("\n=== NUMBER THEORY TESTS ===\n");
    printf("GCD(48,18) = %lld (expected 6)\n", GCD(48,18));
    printf("GCD(0,25) = %lld (expected 25)\n", GCD(0,25));
    printf("GCD(999999999999999999,999999999999999998) = %lld (expected 1)\n",
           GCD(999999999999999999LL,999999999999999998LL));

    printf("isPrime(0) = %s (expected false)\n", isPrime(0) ? "true" : "false");
    printf("isPrime(13) = %s (expected true)\n", isPrime(13) ? "true" : "false");
    printf("isPrime(100) = %s (expected false)\n", isPrime(100) ? "true" : "false");
    printf("isPrime(9999999967) = %s (expected true)\n",
           isPrime(9999999967LL) ? "true" : "false");

    printf("nPr(5,0) = %lld (expected 1)\n", nPr(5,0));
    printf("nPr(5,2) = %lld (expected 20)\n", nPr(5,2));
    printf("nPr(20,20) = %lld (expected 2432902008176640000)\n", nPr(20,20));
    printf("nPr(3,5) = %lld (expected 0)\n", nPr(3,5));
    printf("nPr(-1,2) = %lld (expected -1)\n", nPr(-1,2));

    printf("nCr(8,0) = %lld (expected 1)\n", nCr(8,0));
    printf("nCr(8,8) = %lld (expected 1)\n", nCr(8,8));
    printf("nCr(5,2) = %lld (expected 10)\n", nCr(5,2));
    printf("nCr(60,30) = %lld (expected 118264581564861424)\n", nCr(60,30));
    printf("nCr(4,-1) = %lld (expected -1)\n", nCr(4,-1));
}

static void testGraphs(void)
{
    int i, j, sum;
    int **edges, **matrix;
	
    printf("Nabil Bin Salam 2026-2-60-216");
    printf("\n=== GRAPH THEORY TESTS ===\n");
    edges = createGraph(5,4);
    if (edges == NULL) {
        printf("createGraph failed.\n");
    } else {
        printf("Random undirected edge list (N=5, E=4):\n");
        for (i = 0; i < 4; ++i)
            printf("(%d, %d)\n", edges[i][0], edges[i][1]);
        freeRows(edges,4);
    }

    matrix = createAdjacencyMatrix(5,6,0);
    if (matrix != NULL) {
        printf("\nUndirected adjacency matrix (N=5, E=6):\n");
        sum = 0;
        for (i = 0; i < 5; ++i) {
            for (j = 0; j < 5; ++j) {
                printf("%d ", matrix[i][j]);
                sum += matrix[i][j];
            }
            printf("\n");
        }
        printf("Degree output:\n");
        printDegree(5,matrix,0);
        printf("Handshaking check: degree sum = %d, 2E = 12 -> %s\n",
               sum, sum == 12 ? "PASS" : "FAIL");
        freeRows(matrix,5);
    }

    matrix = createAdjacencyMatrix(5,6,1);
    if (matrix != NULL) {
        int inSum = 0, outSum = 0;
        printf("\nDirected adjacency matrix (N=5, E=6):\n");
        for (i = 0; i < 5; ++i) {
            for (j = 0; j < 5; ++j) {
                printf("%d ", matrix[i][j]);
                outSum += matrix[i][j];
            }
            printf("\n");
        }
        printf("Degree output:\n");
        printDegree(5,matrix,1);
        for (j = 0; j < 5; ++j)
            for (i = 0; i < 5; ++i) inSum += matrix[i][j];
        printf("Directed check: in-degree sum = %d, out-degree sum = %d, E = 6 -> %s\n",
               inSum,outSum,(inSum == 6 && outSum == 6) ? "PASS" : "FAIL");
        freeRows(matrix,5);
    }

    matrix = createAdjacencyMatrix(5,11,0);
    printf("\nInvalid graph request (N=5, E=11): %s (expected NULL)\n",
           matrix == NULL ? "NULL returned" : "unexpected non-NULL");
    freeRows(matrix,5);
}

int main(void)
{
    printf("CSE106 PROJECT DEMONSTRATION - Student ID: 2026-2-60-216\n");
    testNumberTheory();
    testGraphs();
    return 0;
}

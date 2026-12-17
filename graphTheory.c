/*
 * graphTheory.c
 * ---------------------------------------------------------------
 * Course  : CSE106 - Discrete Mathematics
 * Project : Custom C Header Files for Number Theory and Graph Theory
 * Author  : Swapnil Roy (ID: 2026-2-60-475)
 *
 * Source file of the graphTheory library (bodies of the functions
 * declared in graphTheory.h). It has no main(). Only printDegree
 * prints; the other functions just return their result.
 * The random number generator is seeded by the USER's program.
 * ---------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include "graphTheory.h"

#define MAX_NODES 100

/* ---------------------------------------------------------------
 * allocTable: creates a rows x cols table of ints filled with 0.
 * It is an array of 'rows' row-pointers, each pointing to its own
 * array of 'cols' ints, so the caller can write table[i][j].
 * Returns NULL if memory runs out (and frees whatever was allocated).
 * --------------------------------------------------------------- */
static int **allocTable(int rows, int cols)
{
    int i;
    /* Allocate at least 1 pointer so that rows == 0 still gives a
     * non-NULL result (NULL is reserved for "error"). */
    int **table = (int **)calloc(rows > 0 ? rows : 1, sizeof(int *));

    if (table == NULL)
        return NULL;

    for (i = 0; i < rows; i++) {
        table[i] = (int *)calloc(cols, sizeof(int));
        if (table[i] == NULL) {         /* undo everything on failure */
            while (--i >= 0)
                free(table[i]);
            free(table);
            return NULL;
        }
    }
    return table;
}

/* ---------------------------------------------------------------
 * randomEdges: builds an E x 2 table of random distinct edges.
 * Method: list EVERY possible edge once (so no self-loops and no
 * repeats are even possible), then pick E of them using a partial
 * Fisher-Yates shuffle. This always finishes (no retry loop).
 *   Undirected: candidates are pairs u < v          -> N(N-1)/2 of them
 *   Directed  : candidates are all pairs u != v     -> N(N-1) of them
 * The caller must already have checked that the inputs are valid.
 * --------------------------------------------------------------- */
static int **randomEdges(int N, int E, int directed)
{
    int total = directed ? N * (N - 1) : N * (N - 1) / 2;
    int *candidate = (int *)malloc(total * sizeof(int));
    int **edges;
    int u, v, k, count = 0;

    if (candidate == NULL)
        return NULL;

    /* Each candidate edge is stored as the single number u * N + v. */
    for (u = 0; u < N; u++)
        for (v = 0; v < N; v++)
            if (u != v && (directed || u < v))
                candidate[count++] = u * N + v;

    edges = allocTable(E, 2);
    if (edges == NULL) {
        free(candidate);
        return NULL;
    }

    for (k = 0; k < E; k++) {
        /* choose a random position among the not-yet-chosen candidates */
        int pick = k + rand() % (total - k);
        int temp = candidate[pick];
        candidate[pick] = candidate[k];
        candidate[k] = temp;

        edges[k][0] = temp / N;
        edges[k][1] = temp % N;

        /* For an undirected edge, randomly swap the two end nodes so
         * that the smaller node is not always written first. */
        if (!directed && rand() % 2 == 1) {
            int swap = edges[k][0];
            edges[k][0] = edges[k][1];
            edges[k][1] = swap;
        }
    }

    free(candidate);
    return edges;
}

/* ---------------------------------------------------------------
 * createGraph: checks the limits, then returns random edges.
 * --------------------------------------------------------------- */
int **createGraph(int N, int E)
{
    if (N < 1 || N > MAX_NODES)
        return NULL;
    if (E < 0 || E > N * (N - 1) / 2)
        return NULL;

    return randomEdges(N, E, 0);
}

/* ---------------------------------------------------------------
 * createAdjacencyMatrix: picks E random edges, then writes them into
 * an N x N matrix of zeros. For an undirected graph both [u][v] and
 * [v][u] are set, so the matrix is symmetric.
 * --------------------------------------------------------------- */
int **createAdjacencyMatrix(int N, int E, int Directed)
{
    int **edges, **matrix;
    int i, maxEdges;

    if (N < 1 || N > MAX_NODES)
        return NULL;
    if (Directed != 0 && Directed != 1)
        return NULL;

    maxEdges = Directed ? N * (N - 1) : N * (N - 1) / 2;
    if (E < 0 || E > maxEdges)
        return NULL;

    edges = randomEdges(N, E, Directed);
    if (edges == NULL)
        return NULL;

    matrix = allocTable(N, N);
    if (matrix != NULL) {
        for (i = 0; i < E; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            matrix[u][v] = 1;
            if (!Directed)
                matrix[v][u] = 1;
        }
    }

    /* The temporary edge list is no longer needed: free it. */
    for (i = 0; i < E; i++)
        free(edges[i]);
    free(edges);

    return matrix;
}

/* ---------------------------------------------------------------
 * printDegree: undirected degree = sum of row u.
 * Directed: out-degree = sum of row u, in-degree = sum of column u.
 * --------------------------------------------------------------- */
void printDegree(int N, int **adjMatrix, int Directed)
{
    int u, v;

    if (N < 1 || N > MAX_NODES || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1)) {
        printf("Error: printDegree got invalid input "
               "(N, matrix or Directed).\n");
        return;
    }
    for (u = 0; u < N; u++) {
        if (adjMatrix[u] == NULL) {
            printf("Error: adjacency matrix row %d is NULL.\n", u);
            return;
        }
    }

    for (u = 0; u < N; u++) {
        int rowSum = 0, colSum = 0;
        for (v = 0; v < N; v++) {
            rowSum += adjMatrix[u][v];
            colSum += adjMatrix[v][u];
        }
        if (Directed)
            printf("Node %d: in-degree = %d, out-degree = %d\n",
                   u, colSum, rowSum);
        else
            printf("Node %d: degree = %d\n", u, rowSum);
    }
}

/*
 * main.c
 * ---------------------------------------------------------------
 * Course  : CSE106 - Discrete Mathematics
 * Project : Custom C Header Files for Number Theory and Graph Theory
 * Author  : Swapnil Roy (ID: 2026-2-60-475)
 *
 * Test program for the numberTheory and graphTheory libraries.
 * It is NOT part of either library.
 *
 * Usage:  ./cse106_test            run every test
 *         ./cse106_test gcd        run one group; the groups are
 *                                  gcd, prime, npr, ncr, graph,
 *                                  undirected, directed, invalid
 * The first line printed is always the student ID.
 * ---------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

/* ============================ helpers ============================ */

/* Prints a test line: the expected value, the program's value, PASS/FAIL. */
static void checkNumber(const char *call, long long expected, long long actual)
{
    printf("%-24s expected: %-19lld got: %-19lld %s\n",
           call, expected, actual, expected == actual ? "PASS" : "FAIL");
}

static void checkBool(const char *call, bool expected, bool actual)
{
    printf("%-24s expected: %-19s got: %-19s %s\n", call,
           expected ? "true" : "false", actual ? "true" : "false",
           expected == actual ? "PASS" : "FAIL");
}

/* Prints an N x N matrix. */
static void printMatrix(int N, int **m)
{
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            printf("%d ", m[i][j]);
        printf("\n");
    }
}

/* Frees a table made by createGraph / createAdjacencyMatrix. */
static void freeTable(int **table, int rows)
{
    int i;
    if (table == NULL)
        return;
    for (i = 0; i < rows; i++)
        free(table[i]);
    free(table);
}

/* Handshaking-lemma check, computed here in main.c (not in the library). */
static void checkDegrees(int N, int **m, int E, int directed)
{
    int u, v, sumIn = 0, sumOut = 0;
    for (u = 0; u < N; u++)
        for (v = 0; v < N; v++) {
            sumOut += m[u][v];      /* row sum    */
            sumIn  += m[v][u];      /* column sum */
        }

    if (directed)
        printf("Check: sum(in) = %d, sum(out) = %d, E = %d -> %s\n",
               sumIn, sumOut, E, (sumIn == E && sumOut == E) ? "PASS" : "FAIL");
    else
        printf("Check: sum(degree) = %d, 2E = %d -> %s\n",
               sumOut, 2 * E, sumOut == 2 * E ? "PASS" : "FAIL");
}

/* ======================== numberTheory tests ===================== */

static void testGCD(void)
{
    printf("\n== GCD tests ==\n");
    checkNumber("GCD(48, 18)", 6, GCD(48, 18));
    checkNumber("GCD(0, 25)", 25, GCD(0, 25));
    checkNumber("GCD(10^18, 10^18-10)", 10,
                GCD(1000000000000000000LL, 999999999999999990LL));
    checkNumber("GCD(0, 0)", 0, GCD(0, 0));
}

static void testIsPrime(void)
{
    printf("\n== isPrime tests ==\n");
    checkBool("isPrime(0)", false, isPrime(0));
    checkBool("isPrime(1)", false, isPrime(1));
    checkBool("isPrime(97)", true, isPrime(97));
    checkBool("isPrime(91)", false, isPrime(91));   /* 91 = 7 * 13 */
    checkBool("isPrime(999999999989)", true, isPrime(999999999989LL));
    checkBool("isPrime(-7)", false, isPrime(-7));
}

static void testNPr(void)
{
    printf("\n== nPr tests ==\n");
    checkNumber("nPr(5, 0)", 1, nPr(5, 0));
    checkNumber("nPr(10, 3)", 720, nPr(10, 3));
    checkNumber("nPr(20, 20)", 2432902008176640000LL, nPr(20, 20));
    checkNumber("nPr(-1, 2) [invalid]", -1, nPr(-1, 2));
    checkNumber("nPr(21, 2) [n > 20]", -1, nPr(21, 2));
    checkNumber("nPr(3, 5) [r > n]", 0, nPr(3, 5));
}

static void testNCr(void)
{
    printf("\n== nCr tests ==\n");
    checkNumber("nCr(7, 0)", 1, nCr(7, 0));
    checkNumber("nCr(10, 10)", 1, nCr(10, 10));
    checkNumber("nCr(10, 3)", 120, nCr(10, 3));
    checkNumber("nCr(60, 30)", 118264581564861424LL, nCr(60, 30));
    checkNumber("nCr(61, 2) [n > 60]", -1, nCr(61, 2));
    checkNumber("nCr(5, 7) [r > n]", 0, nCr(5, 7));
}

/* ======================== graphTheory tests ====================== */

/* Test 1: createGraph, N = 5, E = 4 -> print the edge list. */
static void testCreateGraph(void)
{
    int N = 5, E = 4, i;
    int **edges = createGraph(N, E);

    printf("\n== Test 1: createGraph(5, 4) ==\n");
    if (edges == NULL) {
        printf("createGraph returned NULL\n");
        return;
    }
    for (i = 0; i < E; i++)
        printf("Edge %d: %d - %d\n", i, edges[i][0], edges[i][1]);
    freeTable(edges, E);
}

/* Creates one random N x E matrix, prints it, its degrees and the check. */
static int **runOnce(int N, int E, int directed, int run)
{
    int **m = createAdjacencyMatrix(N, E, directed);
    if (m == NULL) {
        printf("createAdjacencyMatrix returned NULL\n");
        return NULL;
    }
    printf("-- Run %d: adjacency matrix --\n", run);
    printMatrix(N, m);
    printDegree(N, m, directed);
    checkDegrees(N, m, E, directed);
    return m;
}

/* Returns 1 if the two N x N matrices are identical. */
static int sameMatrix(int N, int **a, int **b)
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (a[i][j] != b[i][j])
                return 0;
    return 1;
}

/* Tests 2 and 3: N = 5, E = 6, run twice (directed = 0 or 1). */
static void testMatrix(int directed)
{
    int N = 5, E = 6;
    int **first, **second;

    printf("\n== Test %d: createAdjacencyMatrix(5, 6, %d) ==\n",
           directed ? 3 : 2, directed);
    first  = runOnce(N, E, directed, 1);
    second = runOnce(N, E, directed, 2);

    if (first != NULL && second != NULL)
        printf("Run 1 and Run 2 graphs are %s\n",
               sameMatrix(N, first, second) ? "THE SAME" : "DIFFERENT");

    freeTable(first, N);
    freeTable(second, N);
}

/* Test 4: invalid calls must be handled without crashing. */
static void testInvalid(void)
{
    int **g = createGraph(5, 11);               /* max is 5*4/2 = 10 */
    int **a = createAdjacencyMatrix(5, 21, 1);  /* max is 5*4   = 20 */
    int **b = createAdjacencyMatrix(0, 0, 0);   /* N must be >= 1    */

    printf("\n== Test 4: invalid calls ==\n");
    printf("createGraph(5, 11)           -> %s\n", g ? "FAIL" : "NULL (PASS)");
    printf("createAdjacencyMatrix(5,21,1) -> %s\n", a ? "FAIL" : "NULL (PASS)");
    printf("createAdjacencyMatrix(0,0,0)  -> %s\n", b ? "FAIL" : "NULL (PASS)");
    printf("printDegree(5, NULL, 0):\n");
    printDegree(5, NULL, 0);
}

/* ============================== main ============================= */

int main(int argc, char *argv[])
{
    const char *which = (argc > 1) ? argv[1] : "all";
    int all = (strcmp(which, "all") == 0);

    printf("Student ID: 2026-2-60-475 (Swapnil Roy) - CSE106 Project\n");

    srand((unsigned int)time(NULL));   /* seed ONCE, here in the user's program */

    if (all || strcmp(which, "gcd") == 0)        testGCD();
    if (all || strcmp(which, "prime") == 0)      testIsPrime();
    if (all || strcmp(which, "npr") == 0)        testNPr();
    if (all || strcmp(which, "ncr") == 0)        testNCr();
    if (all || strcmp(which, "graph") == 0)      testCreateGraph();
    if (all || strcmp(which, "undirected") == 0) testMatrix(0);
    if (all || strcmp(which, "directed") == 0)   testMatrix(1);
    if (all || strcmp(which, "invalid") == 0)    testInvalid();

    return 0;
}

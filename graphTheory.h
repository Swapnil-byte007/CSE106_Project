/*
 * graphTheory.h
 * ---------------------------------------------------------------
 * Course  : CSE106 - Discrete Mathematics
 * Project : Custom C Header Files for Number Theory and Graph Theory
 * Author  : Swapnil Roy (ID: 2026-2-60-475)
 *
 * Header file of the graphTheory library.
 * It contains function prototypes ONLY. The function bodies are in
 * graphTheory.c. Nodes are numbered 0, 1, ..., N-1.
 *
 * NOTE: the library never calls srand(). Call srand() ONCE in your
 * own program (for example srand(time(NULL))) before using it.
 * ---------------------------------------------------------------
 */

#ifndef GRAPHTHEORY_H    /* include guard */
#define GRAPHTHEORY_H

/*
 * createGraph - random simple graph returned as an edge list.
 *   Parameters : N - number of nodes, E - number of edges.
 *   Returns    : an E x 2 array (int **). Row i = {u, v}, the two end
 *                nodes of edge i. No self-loops, no repeated edges
 *                ((u,v) and (v,u) count as the same edge).
 *                Returns NULL if an input is outside the limits
 *                or if memory runs out.
 *   Limits     : 1 <= N <= 100,  0 <= E <= N(N-1)/2
 *   Memory     : the caller must free each of the E rows, then the array.
 */
int **createGraph(int N, int E);

/*
 * createAdjacencyMatrix - random simple graph as an adjacency matrix.
 *   Parameters : N - number of nodes, E - number of edges,
 *                Directed - 1 for a directed graph, 0 for undirected.
 *   Returns    : an N x N array (int **). Entry [u][v] is 1 if there is
 *                an edge from u to v, otherwise 0. No self-loops, no
 *                repeated edges; an undirected matrix is symmetric.
 *                Returns NULL if an input is outside the limits
 *                or if memory runs out.
 *   Limits     : 1 <= N <= 100, Directed is 0 or 1,
 *                0 <= E <= N(N-1)/2 (undirected) or N(N-1) (directed)
 *   Memory     : the caller must free each of the N rows, then the array.
 */
int **createAdjacencyMatrix(int N, int E, int Directed);

/*
 * printDegree - prints the degree of every node, one line per node.
 *   Undirected : "Node 0: degree = 2"
 *   Directed   : "Node 0: in-degree = 1, out-degree = 2"
 *   Parameters : N - number of nodes, adjMatrix - N x N adjacency matrix
 *                (as returned by createAdjacencyMatrix),
 *                Directed - 0 or 1.
 *   Returns    : nothing (void). Prints an error message instead if
 *                N is outside 1..100, adjMatrix is NULL or Directed
 *                is not 0 or 1.
 */
void printDegree(int N, int **adjMatrix, int Directed);

#endif /* GRAPHTHEORY_H */

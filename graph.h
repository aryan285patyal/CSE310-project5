// Aryan Patyal - 1230076772

#ifndef GRAPH_H
#define GRAPH_H

#include "data_structures.h"

typedef struct graphType{
    int numberOfVertices;
    int numberofEdges;
    vertexPointer* arrayVertexPointers;
    edgePointer* arrayAdjacenctEdgesPointers;
} graph;

typedef graph* graphpointer;

graphpointer createGraph(int n);
void destroyGraph(graphpointer graphToDestroy);

void insertDirectedEdge(graphpointer theGraph, int edgeIndex, int startVertexIndex, int endVertexIndex, double edgeWeight, int adjacencyFlag);
void insertUndirectedEdge(graphpointer theGraph, int edgeIndex, int startVertexIndex, int endVertexIndex, double edgeWeight, int adjacencyFlag);

void printAdjacencyLists(graphpointer theGraph);

#endif
// Aryan Patyal - 1230076772

#ifndef GRAPH_H
#define GRAPH_H

#include "data_structures.h"
#include "heap.h"
#include "stack.h"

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

void singlePairDijkstra(graphpointer theGraph,int dijStart,int dijTarget,heapPointer heap);

void printShortestPath(graphpointer theGraph,int dijStart,int dijTarget,stackPointer pathStack);

void singleSourceDijkstra(graphpointer theGraph,int dijStart,heapPointer heap);
void printShortestPathLength(graphpointer theGraph,int dijStart,int dijTarget);  
#endif
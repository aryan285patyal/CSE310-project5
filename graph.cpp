// Aryan Patyal - 1230076772

#include "graph.h"
#include <cstdio>
#include <cstdlib>

graphpointer createGraph(int n){
    graphpointer newGraph = (graphpointer) calloc(1, sizeof(graphType));
    
    if(!newGraph){
        printf("Falied to create new Graph");
        return nullptr;
    }

    newGraph -> numberOfVertices = n;
    newGraph -> numberofEdges = 0;
    newGraph -> arrayVertexPointers = (vertexPointer*) calloc(n+1, sizeof(vertexPointer));
    newGraph -> arrayAdjacenctEdgesPointers = (edgePointer*) calloc(n+1, sizeof(edgePointer)); 

    return newGraph;
}

void destroyGraph(graphpointer graphToDestroy){
    if(!graphToDestroy){
        printf("The graph you are trying to destry dose not exist");
        return;
    }

    // first deleting all the edges from the adjacency list
    for(int i = 1; i <= graphToDestroy->numberOfVertices; i++){
        edgePointer currentEdge = graphToDestroy -> arrayAdjacenctEdgesPointers[i];
        while(currentEdge){
            edgePointer temp = currentEdge->nextEdge;
            free(currentEdge);
            currentEdge = temp;
        }
    }

    // then freeing the adjacency list
    free(graphToDestroy-> arrayAdjacenctEdgesPointers);

    // then deleting the vertices from the vertex array
    for(int i = 1; i < graphToDestroy->numberOfVertices; i++){
        if (graphToDestroy -> arrayVertexPointers[i]){
            free(graphToDestroy->arrayVertexPointers[i]);
        }
    }

    // deleting the vertex array
    free(graphToDestroy->arrayVertexPointers);
    
    // freeing the graph
    free(graphToDestroy);
}
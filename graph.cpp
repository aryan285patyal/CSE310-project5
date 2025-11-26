// Aryan Patyal - 1230076772

#include "graph.h"
#include <cstdio>
#include <cstdlib>

/**
 * first we create a new edge object and allocate it to the memory
 * Then we allocate the properties of teh new edge with the ones form the input
 * The nextEdge pointer of the newEdge points to the *start* index of the arrayAdjacentEdgesPointers which is also a pointer
 * The *start* index of arrayAdjacentEdgesPointers has the nextEdge pointer of the newEdge in it.
 */
static void insertEdgeFront(graphpointer theGraph, int edgeIndex, int start, int end, double weight){
    edgePointer newEdge = (edgePointer) calloc(1, sizeof(edge));

    if(!newEdge){
        printf("Failed to allocate memory for the new edge in insertEdgeFront");
        return;
    }

    newEdge->index = edgeIndex;
    newEdge->start = start;
    newEdge->end = end;
    newEdge->weight = weight;
    newEdge->nextEdge = theGraph->arrayAdjacenctEdgesPointers[start];
    theGraph->arrayAdjacenctEdgesPointers[start] = newEdge;
    theGraph->numberofEdges++;

}



static void insertEdgeRear(graphpointer theGraph, int edgeIndex, int start, int end, double weight) {
    edgePointer newEdge = (edgePointer) calloc(1, sizeof(edge));
    if (!newEdge) {
        fprintf(stderr, "Failed to allocate memory for edge.\n");
        return;
    }

    newEdge->index = edgeIndex;
    newEdge->start = start;
    newEdge->end = end;
    newEdge->weight = weight;
    newEdge->nextEdge = nullptr;

    edgePointer head = theGraph->arrayAdjacenctEdgesPointers[start];
    if (!head) {
        theGraph->arrayAdjacenctEdgesPointers[start] = newEdge;
    } else {
        edgePointer curr = head;
        while (curr->nextEdge) {
            curr = curr->nextEdge;
        }
        curr->nextEdge = newEdge;
    }

    theGraph->numberofEdges++;
}



graphpointer createGraph(int n){
    graphpointer newGraph = (graphpointer) calloc(1, sizeof(graphType));
    
    if(!newGraph){
        printf("Falied to create new Graph");
        return nullptr;
    }

    newGraph->numberOfVertices = n;
    newGraph->numberofEdges = 0;

    newGraph->arrayVertexPointers = (vertexPointer*) calloc(n + 1, sizeof(vertexPointer));
    newGraph->arrayAdjacenctEdgesPointers = (edgePointer*) calloc(n + 1, sizeof(edgePointer));

    if (!newGraph->arrayVertexPointers || !newGraph->arrayAdjacenctEdgesPointers) {
        fprintf(stderr, "Failed to allocate vertex/adjacency arrays.\n");
        free(newGraph->arrayVertexPointers);
        free(newGraph->arrayAdjacenctEdgesPointers);
        free(newGraph);
        return nullptr;
    }

    for (int i = 1; i <= n; i++) {
        vertexPointer newVertex = (vertexPointer) calloc(1, sizeof(vertex));

        if (!newVertex) {
            fprintf(stderr, "Failed to allocate vertex %d.\n", i);
            for (int j = 1; j < i; j++) {
                free(newGraph->arrayVertexPointers[j]);
            }
            free(newGraph->arrayVertexPointers);
            free(newGraph->arrayAdjacenctEdgesPointers);
            free(newGraph);
            return nullptr;
        }

        newVertex->index = i;
        newVertex->state = undiscovered;
        newVertex->key = 0.0;
        newVertex->prev_index = -1;
        newVertex->position = -1;
        newGraph->arrayVertexPointers[i] = newVertex;
    }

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
    for(int i = 1; i <= graphToDestroy->numberOfVertices; i++){
        if (graphToDestroy -> arrayVertexPointers[i]){
            free(graphToDestroy->arrayVertexPointers[i]);
        }
    }

    // deleting the vertex array
    free(graphToDestroy->arrayVertexPointers);
    
    // freeing the graph
    free(graphToDestroy);
}

void insertDirectedEdge(graphpointer theGraph, int edgeIndex, int start, int end, double weight, int flag){
    //validating the input
    if(!theGraph){
        printf("The graph in which you are trying to insert the directEdge dose not exits");
        return;
    }

    if(start < 1 || start > theGraph->numberOfVertices){
        printf("the start vertex has index greated than the total number of vertices in the graph");
    }

    if(end < 1 || end > theGraph->numberOfVertices){
        printf("the end vertex has index greater than the total number of vertices in the graph");
    }

// inserting 
    if(flag == 0){
        insertEdgeFront(theGraph, edgeIndex, start, end, weight);
    }
    else if(flag == 1){
        insertEdgeRear(theGraph, edgeIndex, start, end, weight);
    }
    else{
        printf("The flag %d is invalid from insertDirectedEdge", flag);
        return;
    }
}

void insertUndirectedEdge(graphpointer theGraph, int edgeIndex, int start, int end, double weight, int flag){
    if(!theGraph){
        printf("The graph in which you are trying to insert the undirectEdge dose not exits");
        return;
    }

    if(flag == 0){
        insertEdgeFront(theGraph, edgeIndex, start, end, weight);
        insertEdgeFront(theGraph, edgeIndex, end, start, weight);
    }
    else if(flag == 1){
        insertEdgeRear(theGraph, edgeIndex, start, end, weight);
        insertEdgeRear(theGraph, edgeIndex, end, start, weight);
    }
    else{
        printf("The flag %d is invalid from insertUndirectedEdge", flag);
        return;
    }
}

void printAdjacencyLists(graphpointer g) {
    if (!g) return;

    for (int i = 1; i <= g->numberOfVertices; i++) {
        printf("ADJ[%d]:", i);

        edgePointer curr = g->arrayAdjacenctEdgesPointers[i];
        while (curr) {
            // format: -->[u v: 10.00]
            printf("-->[%d %d: %4.2lf]", curr->start, curr->end, curr->weight);
            curr = curr->nextEdge;
        }

        printf("\n");
    }
}
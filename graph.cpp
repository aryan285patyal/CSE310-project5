// Aryan Patyal - 1230076772

#include "graph.h"
#include <cstdio>
#include <cstdlib>
#include <cfloat>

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

static void runDijkstra(graphpointer theGraph, int dijStart, int dijStop, heapPointer theHeap){
    // no graph or heap
    if (!theGraph || !theHeap) return;

    // the start point is greater than numberOfVeritcesInGraph or the start is less tha 1
    int numberOfVerticesInGraph = theGraph->numberOfVertices;
    if (dijStart < 1 || dijStart > numberOfVerticesInGraph) return;

    // change the values of all the vertices in the arrayVertexPointers to the default undiscovered
    // only keepin the ID of vertex intact
    for(int indexInVertexArray = 1; indexInVertexArray <= numberOfVerticesInGraph; indexInVertexArray++){
        vertexPointer currentVertex = theGraph -> arrayVertexPointers[indexInVertexArray];

        if(!currentVertex) continue; ///////////////////////

        currentVertex->key = DBL_MAX; // setting the key to infinity
        currentVertex->prev_index = -1;
        currentVertex->state = undiscovered;
        currentVertex->position = -1;
    }

    // reseting the heap
    theHeap->current_size = 0;

    //the starting vertex initial
    vertexPointer sourceVertex = theGraph->arrayVertexPointers[dijStart]; // because the index of the start vertex will be it's id 
    if(!sourceVertex)return;
    sourceVertex->key = 0.0; // the starting vertex has distance 0- to itself

    //making the min heap wieth the vertex index(its id) as teh parmeter for the minheap
    for(int posInArrayVertex = 1; posInArrayVertex < numberOfVerticesInGraph; posInArrayVertex ++){
        vertexPointer currentVertex = theGraph->arrayVertexPointers[posInArrayVertex];
        if(currentVertex) insertHeap(theHeap, currentVertex);
    }

    // now performing Dijkstra
    while(!isHeapEmpty(theHeap)){
        vertexPointer vertexFrom = extractMin(theHeap); //getting the vertex with the smallest id
        if(!vertexFrom)break;
        if(vertexFrom->key == DBL_MAX)break; //the remaining vertexare not reachable

        vertexFrom->state = done; //////////////////////////

        // stopping early if single pair
        if(dijStop != -1 && vertexFrom->index == dijStop)break; // we have reached the target

        edgePointer edgeFromCurrentVertex = theGraph->arrayAdjacenctEdgesPointers[vertexFrom->index];
        while(edgeFromCurrentVertex){
            int NeighbourVertexIndex = edgeFromCurrentVertex->end;
            vertexPointer neighbourVertex = theGraph->arrayVertexPointers[NeighbourVertexIndex];

            if(neighbourVertex && neighbourVertex->key > vertexFrom->key + edgeFromCurrentVertex->weight){
                double newKey = vertexFrom->key + edgeFromCurrentVertex->weight;
                decreaseKey(theHeap, neighbourVertex->position, newKey);
                neighbourVertex->prev_index = vertexFrom->index;
            }
            edgeFromCurrentVertex = edgeFromCurrentVertex->nextEdge;
        }
    }
}


void singlePairDijkstra(graphpointer theGraph,int dijStart,int dijTarget,heapPointer heap) {
    if (!theGraph || !heap) return;

    int n = theGraph->numberOfVertices;
    if (dijStart < 1 || dijStart > n || dijTarget < 1 || dijTarget > n) {
        return;
    }

    runDijkstra(theGraph, dijStart, dijTarget, heap);
}

void singleSourceDijkstra(graphpointer theGraph,int dijStart,heapPointer heap) {
    if (!theGraph || !heap) return;

    runDijkstra(theGraph, dijStart, -1, heap);  // no early stop
}

void printShortestPath(graphpointer theGraph,int dijStart,int dijTarget,stackPointer pathStack) {
    if (!theGraph || !pathStack) return;

    int n = theGraph->numberOfVertices;
    if (dijStart < 1 || dijStart > n || dijTarget < 1 || dijTarget > n) {
        // main/util should flag invalid instruction; we just return
        return;
    }

    vertexPointer dest = theGraph->arrayVertexPointers[dijTarget];
    if (!dest) return;

    // Check reachability: DBL_MAX means unreachable
    if (dest->key == DBL_MAX) {
        printf("There is no path from %d to %d.\n", dijStart, dijTarget);
        return;
    }

    // Reconstruct path using prev_index chain, pushing onto stack
    int currentIndex = dijTarget;

    while (true) {
        pushStack(pathStack, currentIndex);
        if (currentIndex == dijStart) break;

        vertexPointer v = theGraph->arrayVertexPointers[currentIndex];
        if (!v || v->prev_index == -1) {
            // no valid path after all
            while (!isStackEmpty(pathStack)) {
                popStack(pathStack);
            }
            printf("There is no path from %d to %d.\n", dijStart, dijTarget);
            return;
        }
        currentIndex = v->prev_index;
    }

    printf("The shortest path from %d to %d is:\n", dijStart, dijTarget);

    int first = 1;
    while (!isStackEmpty(pathStack)) {
        int idx = popStack(pathStack);
        vertexPointer v = theGraph->arrayVertexPointers[idx];

        if (!first) {
            printf("-->");
        }
        if (v) {
            printf("[%d: %4.2lf]", v->index, v->key);
        }
        first = 0;
    }
    printf(".\n");
}

void printShortestPathLength(graphpointer theGraph,
                             int dijStart,
                             int dijTarget) {
    if (!theGraph) return;

    int n = theGraph->numberOfVertices;
    if (dijStart < 1 || dijStart > n || dijTarget < 1 || dijTarget > n) {
     /////////////////////
     //printf("")
        return;
    }

    vertexPointer dest = theGraph->arrayVertexPointers[dijTarget];
    if (!dest) return;

    if (dest->key == DBL_MAX) {
        printf("There is no path from %d to %d.\n", dijStart, dijTarget);
        return;
    }

    printf("The length of the shortest path from %d to %d is: %4.2lf.\n",
           dijStart, dijTarget, dest->key);
}
// Aryan Patyal - 1230076772

#include "main.h"
#include "data_structures.h"
#include "heap.h"
#include "stack.h"
#include "graph.h"
#include "util.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

int main(int argc, char* argv[]){
    if (argc != 4) {
        fprintf(stderr, "Usage: ./PJ5 <InputFile> <GraphType> <Flag>\n");
        return 1;
    }

    const char* inputFile = argv[1];
    const char* graphTypeStr = argv[2];
    const char* flagStr = argv[3];

    // checking flag
    int flag = -1;
    if (strcmp(flagStr, "0") == 0) {
        flag = 0;
    } else if (strcmp(flagStr, "1") == 0) {
        flag = 1;
    } else {
        fprintf(stderr, "Usage: ./PJ5 <InputFile> <GraphType> <Flag>\n");
        return 1;
    }

    bool isDirected = false;
    bool isUndirected = false;

    if (strcmp(graphTypeStr, "DirectedGraph") == 0) {
        isDirected = true;
    } else if (strcmp(graphTypeStr, "UndirectedGraph") == 0) {
        isUndirected = true;
    } else {
        fprintf(stderr, "Usage: ./PJ5 <InputFile> <GraphType> <Flag>\n");
        return 1;
    }

    // reading the file
    FILE* fp = fopen(inputFile, "r");
    if (!fp) {
        fprintf(stderr, "cannot open input file %s\n", inputFile);
        return 1;
    }

    int numberOfVertex, numberOfEdges;
    if (fscanf(fp, "%d %d", &numberOfVertex, &numberOfEdges) != 2 || numberOfEdges <= 0 || numberOfEdges < 0) {
        fprintf(stderr, "Error: invalid first line in input file.\n");
        fclose(fp);
        return 1;
    }

    // creating the graph

    graphpointer G = createGraph(numberOfVertex);
    if (!G) {
        fprintf(stderr, "Error: failed to create graph.\n");
        fclose(fp);
        return 1;
    }

    //reading and populating the edges
     for (int edgeCounter = 0; edgeCounter < numberOfEdges; edgeCounter++) {
        int edgeIndex        = 0;
        int startVertexIndex = 0;
        int endVertexIndex   = 0;
        double edgeWeight    = 0.0;

        if (fscanf(fp, "%d %d %d %lf", &edgeIndex, &startVertexIndex, &endVertexIndex, &edgeWeight) != 4) {
            fprintf(stderr, "Error: invalid edge line in input file.\n");
            destroyGraph(G);
            fclose(fp);
            return 1;
        }

        if (isDirected) {
            insertDirectedEdge(G, edgeIndex, startVertexIndex, endVertexIndex, edgeWeight, flag);
        } else if (isUndirected) {
            insertUndirectedEdge(G, edgeIndex, startVertexIndex, endVertexIndex, edgeWeight, flag);
        }
    }

    fclose(fp);

    printAdjacencyLists(G);
    destroyGraph(G);
    return 0;
}
// Aryan Patyal - 1230076772
#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

enum color {undiscovered, discovering, done};

typedef struct vertex{
    int index; // each and every vertex's unique ID
    color state;
    double key;
    int prev_index;
    int position; // position in the vertex array of the heap
} vertex;

typedef vertex* vertexPointer;

typedef struct edge{
    int index;
    int start;
    int end;
    double weight;
    edge* nextEdge;
} edge;

typedef edge* edgePointer;

#endif
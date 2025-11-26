// Aryan Patyal - 1230076772

#ifndef HEAP_H
#define HEAP_H

#include "data_structures.h"

typedef struct heapType{
    int capacity;
    int current_size;
    vertexPointer* heapsVertexArray;

}heapType;

typedef heapType* heapPointer;

heapPointer createHeap(int heapCapacity);
void destroyHeap(heapPointer heapToDestroy);
int isHeapEmpty(heapPointer heapToCheck);
void insertHeap(heapPointer heapInHeap, vertexPointer vertexToInsert);
vertexPointer extractMin(heapPointer heap);

void decreaseKey(heapPointer heap, int position, double newKey);

#endif
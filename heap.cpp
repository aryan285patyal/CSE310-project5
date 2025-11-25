// Aryan Patyal - 1230076772

#include "heap.h"
#include <cstdio>
#include <cstdlib>
using namespace std;

heapPointer createHeap(int heapCapacity){
    heapPointer NewHeap = (heapPointer) calloc(1, sizeof(heapType));

    if(!NewHeap) {
        printf("Create Heap Failed.");
        return nullptr; 
    }

    NewHeap->capacity = heapCapacity;
    NewHeap->current_size = 0; // why are we setting the size to 0 when we are making the heapArray for heapCapacity + 1 elements
    NewHeap->heapsVertexArray = (vertexPointer*) calloc(heapCapacity + 1, sizeof(vertexPointer)); // why are we using a pointer of a vertexPointer.

    return NewHeap;
}

void destroyHeap(heapPointer heapToDestroy){
    if(!heapToDestroy){
        printf("There is no heap to destryo");
        return;
    }
    free(heapToDestroy->heapsVertexArray);
    free(heapToDestroy);
}

int isHeapEmpty(heapPointer heapToCheck){
    if(!heapToCheck) return 1;
    return (heapToCheck->current_size == 0); // if heap size is == 0 then return true
}

// TODO : checking for day 1 first.
// void insertHeap(heapPointer insertInHeap, vertexPointer vertexToInsert) {
    
// }

// pELEMENT extractMin(heapPointer fromHeap) {
   
//     return nullptr;
// }

// void decreaseKey(heapPointer heap, int position, double newKey) {
    
// }

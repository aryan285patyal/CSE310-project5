// Aryan Patyal - 1230076772

#include "heap.h"
#include <cstdio>
#include <cstdlib>
using namespace std;

static void swapHeapVertices(heapPointer theHeap, int firstVertexIndex, int secondVertexIndex){
    if (!theHeap) return;
    vertexPointer firstVertex = theHeap->heapsVertexArray[firstVertexIndex];
    vertexPointer secondVertex = theHeap->heapsVertexArray[secondVertexIndex];
    theHeap->heapsVertexArray[firstVertexIndex] = secondVertex;
    theHeap->heapsVertexArray[secondVertexIndex] = firstVertex;
    if (secondVertex) secondVertex->position = firstVertexIndex;
    if (firstVertex) firstVertex->position = secondVertexIndex;
}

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




void insertHeap(heapPointer insertInHeap, vertexPointer vertexToInsert) {
    if (!insertInHeap || !vertexToInsert) {
        printf("Heap or vertex to insert does not exist");
        return;
    }

    if (insertInHeap->current_size >= insertInHeap->capacity) {
        printf("Heap is full, cannot insert");
        return;
    }

    // insert at the end
    insertInHeap->current_size++;
    int i = insertInHeap->current_size;
    insertInHeap->heapsVertexArray[i] = vertexToInsert;
    vertexToInsert->position = i;

    // bubble up
    while (i > 1) {
        int parent = i / 2;
        vertexPointer vp = insertInHeap->heapsVertexArray[parent];
        vertexPointer vi = insertInHeap->heapsVertexArray[i];

        if (!vp || !vi || vp->key <= vi->key) break;

        swapHeapVertices(insertInHeap, parent, i);
        i = parent;
    }
}

/// @brief //////////////////////////////////////////////////////
/// @param heap 
/// @return 
vertexPointer extractMin(heapPointer heap){
    if (!heap || isHeapEmpty(heap)) {
        printf("Heap is empty, cannot extractMin\n");
        return nullptr;
    }

    vertexPointer minVertex = heap->heapsVertexArray[1];
    vertexPointer last      = heap->heapsVertexArray[heap->current_size];

    heap->current_size--;

    if (heap->current_size >= 1) {
        heap->heapsVertexArray[1] = last;
        if (last) last->position = 1;

        int i = 1;
        while (true) {
            int left  = 2 * i;
            int right = left + 1;
            int smallest = i;

            if (left <= heap->current_size &&
                heap->heapsVertexArray[left]->key <
                heap->heapsVertexArray[smallest]->key) {
                smallest = left;
            }

            if (right <= heap->current_size &&
                heap->heapsVertexArray[right]->key <
                heap->heapsVertexArray[smallest]->key) {
                smallest = right;
            }

            if (smallest == i) break;

            swapHeapVertices(heap, i, smallest);
            i = smallest;
        }
    }

    if (minVertex) minVertex->position = -1;
    return minVertex;
}


void decreaseKey(heapPointer heap, int position, double newKey) {
    if (!heap) {
        printf("Heap does not exist in decreaseKey");
        return;
    }

    if (position < 1 || position > heap->current_size) {
        printf("Invalid position in decreaseKey");
        return;
    }

    vertexPointer v = heap->heapsVertexArray[position];
    if (!v) return;
    if (newKey >= v->key) return; // nothing to do, key did not decrease

    v->key = newKey;

    int i = position;
    // bubble up
    while (i > 1) {
        int parent = i / 2;
        vertexPointer vp = heap->heapsVertexArray[parent];
        vertexPointer vi = heap->heapsVertexArray[i];

        if (!vp || vp->key <= vi->key) break;

        swapHeapVertices(heap, parent, i);
        i = parent;
    }
}

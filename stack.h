// Aryan Patyal - 1230076772
#ifndef STACK_H
#define STACK_H

#include "data_structures.h"

typedef struct stackType{
    int capacity;
    int elementAtTop;
    int* data;
}stack;

typedef stack* stackPointer;

stackPointer createStack(int stackCapacity);
void destroyStack (stackPointer stackToDestroy);
int isStackEmpty(stackPointer stackToCheck);
int isStackFull(stackPointer stackToCheck);
void pushStack(stackPointer stackToPush, int valueToPush);
int popStack(stackPointer stackToPop);

#endif
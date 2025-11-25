// Aryan Patyal - 1230076772

#include "stack.h"
#include <cstdio>
#include <cstdlib>
using namespace std;

stackPointer createStack(int stackCapacity){
    stackPointer newStack = (stackPointer) calloc(1, sizeof(stackType));
    
    if(!newStack){
        printf("Failed to create new stack");
        return nullptr;
    }

    newStack -> capacity = stackCapacity;
    newStack -> elementAtTop = -1;
    newStack -> data = (int*) calloc(stackCapacity, sizeof(int));

    return newStack;
}

void destroyStack(stackPointer stackToDestroy){
    if(!stackToDestroy){
        printf("The stack which you are attempting to destroy dosent exist");
        return;
    }

    free(stackToDestroy->data);
    free(stackToDestroy);
}

int isStackEmpty(stackPointer stackToCheck){
    if(!stackToCheck) return 1;
    return(stackToCheck-> elementAtTop < 0);
}

int isStackFull(stackPointer stackToCheck){
    if(!stackToCheck){
        printf("The stack who's fullness you are checking dose not exist");
        return 0;
    }
    return (stackToCheck -> elementAtTop >= stackToCheck -> capacity -1);
}

void pushStack(stackPointer stackToPush, int valueToPush){
    if(!stackToPush){
        printf("The stack you are trying to push to dosent exist");
        return;
    }

    if(isStackFull(stackToPush)){
        printf("The stack you are trying to push to is full");
        return;
    }

    stackToPush -> elementAtTop ++;
    stackToPush -> data[stackToPush -> elementAtTop] = valueToPush;
}

int popStack(stackPointer stackToPop){
    if(!stackToPop || isStackEmpty(stackToPop)){
        printf("The stack you are trying to pop from either dose not exits or is empty");
        return -1;
    }

    int poppedValue =  stackToPop->data[stackToPop->elementAtTop];
    stackToPop->elementAtTop --;
    return poppedValue;
}
// Aryan Patyal - 123007672

#ifndef UTIL_H
#define UTIL_H

#include "data_structures.h"
#include "heap.h"
#include "stack.h"

typedef enum instructionType{eof = 0,invalid,stop,printAdj,singlePair,singleSource,printLength,printPath}instructionType;

typedef struct instruction{
    instructionType type;
    int s;
    int t;
}instruction;

// last path
typedef enum lastComputationType {lastNone = 0,lastSinglePair,lastSingleSource} lastComputationType;

void resetLastComputation();
void recordSinglePairComputation(int s, int t);
int hasAnyPathComputation();
int printPathMatchesLastComputation(int s, int t);

void recordSingleSourceComputation(int startVertex);

instruction readInstruction();

#endif
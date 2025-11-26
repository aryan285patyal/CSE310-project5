// Aryan Patyal - 1230076772

#include "util.h"

#include <cstdio>
#include <cstring>

static lastComputationType lastCompType = lastNone;
static int lastSourceVertex = -1;
static int lastTargetVertex = -1;

void resetLastComputation() {
    lastCompType = lastNone;
    lastSourceVertex = -1;
    lastTargetVertex = -1;
}

void recordSinglePairComputation(int s, int t) {
    lastCompType = lastSinglePair;
    lastSourceVertex = s;
    lastTargetVertex = t;
}

void recordSingleSourceComputation(int s) {
    lastCompType = lastSingleSource;
    lastSourceVertex = s;
    lastTargetVertex = -1;
}

int hasAnyPathComputation() {
    return lastCompType != lastNone;
}

int printPathMatchesLastComputation(int s, int t) {
    if (lastCompType == lastSinglePair) { return (s == lastSourceVertex && t == lastTargetVertex);} 
    else if (lastCompType == lastSingleSource) { return (s == lastSourceVertex);}
    return 0;
}

instruction readInstruction() {
    instruction inst;
    inst.type = invalid;
    inst.s = 0;
    inst.t = 0;

    char command[16]; //because the biggest instruction has this length of chars

    int res = scanf("%15s", command);
    if (res != 1) {
        inst.type = eof;
        return inst;
    }

    if (strcmp(command, "Stop") == 0) {
        inst.type = stop;
        fprintf(stderr, "Instruction: Stop\n");
    }

    else if (strcmp(command, "PrintADJ") == 0) {
        inst.type = printAdj;
        fprintf(stderr, "Instruction: PrintADJ\n");
    }

    else if (strcmp(command, "SinglePair") == 0) {
        int s, t;
        if (scanf("%d %d", &s, &t) == 2) {
            inst.type = singlePair;
            inst.s = s;
            inst.t = t;
            fprintf(stderr, "Instruction: SinglePair %d %d\n", s, t);
        } else {
            fprintf(stderr, "Invalid instruction.\n");
            inst.type = invalid;
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
    }

    else if (strcmp(command, "SingleSource") == 0) {
        int s;
        if (scanf("%d", &s) == 1) {
            inst.type = singleSource;
            inst.s = s;
            fprintf(stderr, "Instruction: SingleSource %d\n", s);
        } else {
            fprintf(stderr, "Invalid instruction.\n");
            inst.type = invalid;
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
    }

    else if (strcmp(command, "PrintLength") == 0) {
        int s, t;
        if (scanf("%d %d", &s, &t) == 2) {
            inst.type = printLength;
            inst.s = s;
            inst.t = t;
            fprintf(stderr, "Instruction: PrintLength %d %d\n", s, t);
        } else {
            fprintf(stderr, "Invalid instruction.\n");
            inst.type = invalid;
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
    }

    else if (strcmp(command, "PrintPath") == 0) {
        int s, t;
        if (scanf("%d %d", &s, &t) == 2) {
            inst.type = printPath;
            inst.s = s;
            inst.t = t;
            fprintf(stderr, "Instruction: PrintPath %d %d\n", s, t);
        } else {
            fprintf(stderr, "Invalid instruction.\n");
            inst.type = invalid;
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
    }

    else {
        // Unknown command
        fprintf(stderr, "Invalid instruction.\n");
        inst.type = invalid;
// cleaning buffer
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }

    return inst;
}

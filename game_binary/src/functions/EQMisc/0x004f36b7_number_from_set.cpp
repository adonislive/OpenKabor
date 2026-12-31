// Test 0x004f36b7 number_from_set - struct, s assigned first (LEA order), dst touched first (reg flip), count++ before dst++
#pragma warning(disable:4035)

#include "EQMisc.h"

int number_from_set(int valueArray, ...)   // 0x004f36b7
{
    int localArray[32];
    int val = valueArray;
    int arraySize = 0;

    if (val != -1) {
        struct { int* s; int* d; } p;
        p.s = &valueArray;
        p.d = localArray;
        while (val != -1) {
            if (arraySize >= 0x20)
                break;
            *p.d = val;
            arraySize++;
            p.d++;
            p.s++;
            val = *p.s;
        }
        if (arraySize > 0) {
            int idx;
            arraySize--;
            if (arraySize <= 0) {
                idx = 0;
            } else {
                idx = RandNbr() % (arraySize + 1);
            }
            return localArray[idx];
        }
    }
    return -1;
}

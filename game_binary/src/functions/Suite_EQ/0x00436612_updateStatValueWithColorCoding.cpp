#include "CXStr.h"

// 0x00436612 updateStatValueWithColorCoding
// Our code's name; no source names this address (Mac's Suite_EQ.o has no such function). One of the Suite_EQ module's
// free functions.
// cdecl, 7 params, returns char (AL=1)
// Calls: getComparisonColor (cdecl, 2 args, returns int)
//        CXStr_PrintString (cdecl, varargs)

extern "C" int __cdecl getComparisonColor(int currentValue, int baseValue);   // 0x004365e9


extern "C" char __cdecl updateStatValueWithColorCoding(int* statValuePtr, int currentValue, int baseValue, int cxstr, char enableColorCoding, int* colorPtr, int maxLimit)   // 0x00436612
{
    if (maxLimit != -9999 && currentValue > maxLimit) {
        currentValue = maxLimit;
    }
    ((CXStr*)((int*)cxstr))->PrintString("%d", currentValue); // 0x00578110; 0x005fb348
    if (enableColorCoding) {
        *colorPtr = getComparisonColor(currentValue, baseValue);   // 0x004365e9
    }
    *statValuePtr = currentValue;
    return 1;
}

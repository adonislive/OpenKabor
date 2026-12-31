// 0x00575ce0 CXStr::AllocRepNoLock (PPC AllocRepNoLock(long, EStringEncoding)); member function, 2 stack args (bufferSize, encodingType)
#include "CXStr.h"
#include "CXMLDataManager.h"
// Left on purpose (measured): 3 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x00809c78[];   // 0x00809c78, its own symbol
extern char g_0x00809c74;   // 0x00809c74 (the block; uses below at offsets into it)
extern int g_CXStrCache[];   // 0x0062a950

struct SizeClassEntry {
    int size;
    int* head;
};

#pragma optimize("t", on)
// 0x00575ce0
int* CXStr::AllocRepNoLock(long bufferSize, int encodingType)
{
    int* stringBuffer;
    ((CXMLDataManager*)this)->CXMLDataManager::IndexAll();   // 0x005aac00 (empty; folded)
    int sizeClassIndex = 0;
    if (0 < *(int*)g_CXStrCache) {   // 0x0062a950
        SizeClassEntry* currentSizeClass = (SizeClassEntry*)0x0062a950;
        SizeClassEntry* probe = currentSizeClass;
        int nextSize = 1;
        for (; 0 < nextSize; sizeClassIndex++, currentSizeClass = probe) {
            if (bufferSize <= currentSizeClass->size) goto found;
            probe++;
            nextSize = probe->size;
        }
        goto alloc;
    found:
        stringBuffer = currentSizeClass->head;
        if (stringBuffer != 0) {
            currentSizeClass->head = (int*)stringBuffer[5];
            stringBuffer[3] = encodingType;
            *(short*)(stringBuffer + 5) = 0;
            stringBuffer[2] = 0;
            stringBuffer[0] = 1;
            stringBuffer[4] = 0x0062a950;
            return stringBuffer;
        }
        bufferSize = currentSizeClass->size;
    }
alloc:
    if ((g_CXStrCache)[sizeClassIndex * 2] == 0) {   // 0x0062a950
        bufferSize = (bufferSize + 0x1fff) / 0x2000 * 0x2000;
    }
    if (*(int*)g_0x00809c78 == 0) {   // 0x00809c78
        stringBuffer = (int*)::operator new(bufferSize + 0x14);  // 0x005c675d
        if (stringBuffer != 0) {
            stringBuffer[3] = encodingType;
            *(short*)(stringBuffer + 5) = 0;
            stringBuffer[2] = 0;
            stringBuffer[1] = bufferSize;
            stringBuffer[0] = 1;
            stringBuffer[4] = 0x0062a950;
            return stringBuffer;
        }
    }
    *(int*)g_0x00809c78 = 1;   // 0x00809c78
    return 0;
}

/* 0x100813a0 t3dFreeMemory: frees a block from t3dAllocateMemory or t3dReallocateMemory; for NULL nothing happens. */
#include <stdlib.h>

void t3dFreeMemory(void* memory)
{
    free(memory);
}

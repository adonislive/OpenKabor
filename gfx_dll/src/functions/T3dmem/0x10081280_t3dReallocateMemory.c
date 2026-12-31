/* 0x10081280 t3dReallocateMemory: makes a block larger or smaller and gives its new place; what is added is not set to 0. NULL for more than
   100 MB or without memory; the old block is then still there. Unlike t3dAllocateMemory it goes on without memory, and only leaves the
   advice in memory.txt. */
#include "T3dmem.h"

void* t3dReallocateMemory(void* old, unsigned int size)
{
    void* p;

    if (size > 100 * 1024 * 1024) {
        stfdebug("Memory Reallocation Failed (uwNumBytesToAllocate = %d). Returning Null Pointer\n", size);
        return NULL;
    }
    p = realloc(old, size);
    if (p == NULL) {
        stfdebug("ERROR: Unable to Reallocate enough memory (unNumBytesToAllocate = %d). Returning Null Pointer\n", size);
        st_write_mem_error_textfile();
    }
    return p;
}

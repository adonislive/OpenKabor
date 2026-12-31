/* 0x10081140 t3dAllocateMemory: gives `size` bytes, all 0; NULL for more than 100 MB in one call. Without memory the program ends here: it
   leaves advice in memory.txt in the current folder, lets the device go, shows a message and exits with -43. So for 100 MB or less a
   caller never gets NULL. */
#include "T3dmem.h"

void* t3dAllocateMemory(unsigned int size)
{
    void* p;
    DWORD error;

    if (size > 100 * 1024 * 1024) {
        stfdebug("Memory Allocation Failed (dwNumBytesToAllocate = %d). Returning Null Pointer\n", size);
        return NULL;
    }
    p = calloc(size, 1);
    if (p == NULL) {
        error = GetLastError();
        stfdebug("Memory Allocation Failed (dwNumBytesToAllocate = %d). Returning Null Pointer\n", size);
        stfdebug("Last Error is %x %u\n", error, error);
        st_write_mem_error_textfile();
        t3dReleaseDevice();
        MessageBoxA(NULL, "EverQuest has run out of memory and cannot continue.\n\n"
                    "You may wish to restart EverQuest, choose the OPTIONS button and select options that will lower the amount of memory "
                    "required. (For example: disabling social animations and turning texture quality down)\n\n"
                    "For assistance with this problem, please call (858) 537-0898 or visit our website at http://www.everquest.com.",
                    "EverQuest Error", MB_OK);
        exit(-43);
    }
    return p;
}

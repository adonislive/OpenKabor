// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cd7c5 EQ_Container_Close
#include "EQ_Container.h"

unsigned char EQ_Container::Close()   // 0x004cd7c5
{
    if (isOpen == 1) {
        isOpen = 0;
        return 1;
    }
    return 0;
}

// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cd7ad EQ_Container_Open
#include "EQ_Container.h"

unsigned char EQ_Container::Open()   // 0x004cd7ad
{
    if (!isOpen) {
        isOpen = 1;
        return 1;
    }
    return 0;
}

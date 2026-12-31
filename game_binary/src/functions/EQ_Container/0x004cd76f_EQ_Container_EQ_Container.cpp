// EQ namespace - inline asm recovery from Ghidra assembly

#include "EQMisc.h"

// 0x004cd76f EQ_Container_EQ_Container
#include "EQ_Container.h"

EQ_Container::EQ_Container()   // 0x004cd76f
{
    int i;
    for (i = 0; i < 10; i++)
        items[i] = 0;
    isOpen = 0;
}

#include "EQMisc.h"

// 0x0046b6a1 EQ_Main4_~EQ_Main4
#include "EQ_Main4.h"
// 0x0046b6a1
EQ_Main4::~EQ_Main4()   // the compiler stores the vtable (0x005e7908) and calls ~EQ_Overlay 0x0046a0a8
{
}

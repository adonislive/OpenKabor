#include "EQMisc.h"

// 0x0046b021 EQ_Main10_~EQ_Main10
#include "EQ_Main10.h"
// 0x0046b021
EQ_Main10::~EQ_Main10()   // the compiler stores the vtable (0x005e7888) and calls ~EQ_Overlay 0x0046a0a8
{
}

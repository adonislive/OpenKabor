#include "EQMisc.h"

// 0x0046b325 EQ_Main8_~EQ_Main8
#include "EQ_Main8.h"
// 0x0046b325
EQ_Main8::~EQ_Main8()   // the compiler stores the vtable (0x005e78c8) and calls ~EQ_Overlay 0x0046a0a8
{
}

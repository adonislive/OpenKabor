#include "EQMisc.h"

// 0x0046b0e2 EQ_Main11_~EQ_Main11
#include "EQ_Main11.h"
// 0x0046b0e2
EQ_Main11::~EQ_Main11()   // the compiler stores the vtable (0x005e7898) and calls ~EQ_Overlay 0x0046a0a8
{
}

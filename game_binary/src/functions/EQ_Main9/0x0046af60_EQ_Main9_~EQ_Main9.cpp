#include "EQMisc.h"

// 0x0046af60 EQ_Main9_~EQ_Main9
#include "EQ_Main9.h"
// 0x0046af60
EQ_Main9::~EQ_Main9()   // the compiler stores the vtable (0x005e7878) and calls ~EQ_Overlay 0x0046a0a8
{
}

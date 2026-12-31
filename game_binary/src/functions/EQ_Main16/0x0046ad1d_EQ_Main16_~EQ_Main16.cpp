#include "EQMisc.h"

// 0x0046ad1d EQ_Main16_~EQ_Main16
#include "EQ_Main16.h"
// 0x0046ad1d
EQ_Main16::~EQ_Main16()   // the compiler stores the vtable (0x005e7848) and calls ~EQ_Overlay 0x0046a0a8
{
}

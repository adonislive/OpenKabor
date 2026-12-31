#include "EQMisc.h"

// 0x0046be28 EQ_Main3_~EQ_Main3
#include "EQ_Main3.h"
// 0x0046be28
EQ_Main3::~EQ_Main3()   // the compiler stores the vtable (0x005e7918) and calls ~EQ_Overlay 0x0046a0a8
{
}

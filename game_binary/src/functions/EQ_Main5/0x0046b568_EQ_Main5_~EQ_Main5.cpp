#include "EQMisc.h"

// 0x0046b568 EQ_Main5_~EQ_Main5
#include "EQ_Main5.h"
// 0x0046b568
EQ_Main5::~EQ_Main5()   // the compiler stores the vtable (0x005e78f8) and calls ~EQ_Overlay 0x0046a0a8
{
}

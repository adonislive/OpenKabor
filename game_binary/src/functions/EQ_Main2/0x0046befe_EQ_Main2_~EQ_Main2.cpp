#include "EQMisc.h"

// 0x0046befe EQ_Main2_~EQ_Main2
#include "EQ_Main2.h"
// 0x0046befe
EQ_Main2::~EQ_Main2()   // the compiler stores the vtable (0x005e7928) and calls ~EQ_Overlay 0x0046a0a8
{
}

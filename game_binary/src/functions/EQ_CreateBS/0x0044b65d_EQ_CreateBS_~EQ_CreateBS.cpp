#include "EQMisc.h"

// 0x0044b65d EQ_CreateBS_~EQ_CreateBS
#include "EQ_CreateBS.h"
// 0x0044b65d
EQ_CreateBS::~EQ_CreateBS()   // the compiler stores the vtable (0x005e76f8) and calls ~EQ_Overlay 0x0046a0a8
{
}

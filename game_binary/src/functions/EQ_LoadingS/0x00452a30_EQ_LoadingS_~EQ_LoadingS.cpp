#include "EQMisc.h"

// 0x00452a30 EQ_LoadingS_~EQ_LoadingS
#include "EQ_LoadingS.h"
// 0x00452a30
EQ_LoadingS::~EQ_LoadingS()   // the compiler stores the vtable (0x005e77c0) and calls ~EQ_Overlay 0x0046a0a8
{
}

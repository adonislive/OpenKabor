#include "EQMisc.h"

// 0x0044d4a9 EQ_DragItem2_~EQ_DragItem2
#include "EQ_DragItem2.h"
// 0x0044d4a9
EQ_DragItem2::~EQ_DragItem2()   // the compiler stores the vtable (0x005e7770) and calls ~EQ_Overlay 0x0046a0a8
{
}

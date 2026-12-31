#include "EQMisc.h"

// 0x0044d625 EQ_DragItem4_~EQ_DragItem4
#include "EQ_DragItem4.h"
// 0x0044d625
EQ_DragItem4::~EQ_DragItem4()   // the compiler stores the vtable (0x005e7790) and calls ~EQ_Overlay 0x0046a0a8
{
}

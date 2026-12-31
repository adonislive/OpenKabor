#include "EQMisc.h"

// 0x0044d567 EQ_DragItem3_~EQ_DragItem3
#include "EQ_DragItem3.h"
// 0x0044d567
EQ_DragItem3::~EQ_DragItem3()   // the compiler stores the vtable (0x005e7780) and calls ~EQ_Overlay 0x0046a0a8
{
}

#include "EQMisc.h"

// 0x004cba09 EQ_Columns_~EQ_Columns
#include "EQ_Columns.h"
// 0x004cba09
EQ_Columns::~EQ_Columns()   // the compiler stores the vtable (0x005e8c58) and calls ~EQ_Overlay 0x0046a0a8
{
}

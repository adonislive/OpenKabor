// COMPILE_FLAGS: /O1

#include "EQ_DragItem.h"   // the header class

// 0x0044bce6 EQ_DragItem::~EQ_DragItem
EQ_DragItem::~EQ_DragItem()
{
    DelButtons();
}

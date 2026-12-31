
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x0044bda4 EQ_DragItem_draw2
extern "C" EQ_Image* g_0x0079573c;

#include "EQ_DragItem.h"
void EQ_DragItem::draw2()   // 0x0044bda4
{
    g_0x0079573c->draw((tagRECT*)CursorRect, 1);
}

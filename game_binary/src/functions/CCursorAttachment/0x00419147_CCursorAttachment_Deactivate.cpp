#include "CCursorAttachment.h"

// 0x00419147 CCursorAttachment_Deactivate
#include "CXWnd.h"
void CCursorAttachment::Deactivate()   // 0x00419147
{
    Init(); // 0x00418aac
    Activated = 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
}

#include "CQuantityWnd.h"
#include "CCursorAttachment.h"
// CCursorAttachment - C++ recovery


// 0x00419163 CCursorAttachment_Draw
// 0x00419163 (the real virtual, so the vtable slot reaches it)
int CCursorAttachment::Draw()   // 0x00419163
{
    DrawButtonText(); // 0x00419176
    DrawQuantity(); // 0x00419261
    return 0;
}
// was here: copies of CCursorAttachment::IsOkToActivate (0x00419444) and RemoveAttachment (0x00419474) -- each has its own file
// (CCursorAttachment/), which defines the same name (duplicates); the copies spelled ?IsOkToActivate@CCursor_rm@@QAEDH@Z and
// _g_0x0063d658, which no file defines (not-in-audit unit).

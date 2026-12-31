#include "CQuantityWnd.h"
#include "CCursorAttachment.h"
// CCursorAttachment - C++ recovery


// 0x00419474 CCursorAttachment::RemoveAttachment
bool CCursorAttachment::RemoveAttachment()   // 0x00419474 (bool: MMOBUGS's list, EQClasses.h:1403; ours was char)
{
    if (Activated) {
        if (IsOkToActivate(-1)) { // 0x00419444
            Deactivate();
            return true;
        }
    }
    return false;
}

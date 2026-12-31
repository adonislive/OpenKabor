#include "CCursorAttachment.h"
#include "CQuantityWnd.h"
// CCursorAttachment - C++ recovery


// 0x00419444 CCursorAttachment::IsOkToActivate
bool CCursorAttachment::IsOkToActivate(int)   // 0x00419444 (bool: MMOBUGS's list, EQClasses.h:1402; ours was char)
{
    if (g_pQuantityWnd->Activated)   // 0x0063d658
        goto no;
    if (!Activated)
        goto yes;
    if (AttachType == 3)
        goto no;
    if (AttachType == 2)
        goto no;
yes:
    return true;
no:
    return false;
}

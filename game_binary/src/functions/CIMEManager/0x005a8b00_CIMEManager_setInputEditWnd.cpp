
// 0x005a8b00 CIMEManager::setInputEditWnd (MMOBUGS, Mac; our earlier name: disableIMEForWindow): gives the IME's output object its target edit window
#pragma optimize("t", on)
#include "CIMEManager.h"
#include "CEditWnd.h"
#include "CIMEComposition.h"
int CIMEManager::setInputEditWnd(CEditWnd* editWnd)   // 0x005a8b00
{
    if (editWnd == 0 || editWnd->Editable != 0) {
        editCtx->directToEditWnd(editWnd);   // 0x005c4440
    }
    return 0;
}
#pragma optimize("", on)

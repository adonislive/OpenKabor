
// 0x005a89f0 CIMEManager::handleImeStatusChanged (MMOBUGS; our earlier name: handlePageDown): updates the conversion status window (IMN_SETCONVERSIONMODE / IMN_SETOPENSTATUS)
#pragma optimize("t", on)


#include "CIMEManager.h"
#include "CIMEStatusBar.h"
int CIMEManager::handleImeStatusChanged()   // 0x005a89f0
{
    if (imeIsOff()) // 0x005a8b70
        return 1;
    compWnd->update(); // 0x005c3880
    return 0;
}

#include "CEditWnd.h"
#pragma optimize("t", on)



// 0x005a8920 CIMEManager::handleInputComposition (MMOBUGS, Mac; our earlier name: handleCompositionInput): handles WM_IME_COMPOSITION with its lParam
#include "CIMEManager.h"
#include "CIMEComposition.h"
int CIMEManager::handleInputComposition(long keyCode)   // 0x005a8920
{
    if (imeIsOff()) // 0x005a8b70
        return 1;
    return editCtx->addStringFromIme(keyCode); // 0x005c42a0
}
#pragma optimize("", on)

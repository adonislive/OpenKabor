#include "CEditWnd.h"

// 0x005a88f0 CIMEManager::handleAddChar (MMOBUGS, Mac; our earlier name: handleCharacterInput): handles the character of WM_CHAR / WM_IME_CHAR

#pragma optimize("t", on)



#include "CIMEManager.h"
#include "CIMEComposition.h"
int CIMEManager::handleAddChar(unsigned short character)   // 0x005a88f0
{
    if (imeIsOff()) { // 0x005a8b70
        return 1;
    }
    return editCtx->addInputChar(character); // 0x005c41a0
}

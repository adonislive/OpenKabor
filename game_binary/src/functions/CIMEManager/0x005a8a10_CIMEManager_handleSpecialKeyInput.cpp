
// 0x005a8a10 CIMEManager::handleSpecialKeyInput (ours; Mac and MMOBUGS have no such function): passes WM_KEYDOWN's editing keys to the IME's output object


#pragma optimize("t", on)
#include "CIMEManager.h"
#include "CIMEComposition.h"
int CIMEManager::handleSpecialKeyInput(int key)   // 0x005a8a10
{
    if (imeIsOff()) // 0x005a8b70
        return 1;

    switch (key) {
    case 0x0d: return editCtx->handleEnterKeyPress(); // 0x005c4310
    case 0x08: return editCtx->handleBackspaceKeyPress(); // 0x005c4340
    case 0x2e: return editCtx->handleDeleteKeyPress(); // 0x005c4360
    case 0x26: return editCtx->handleUpArrowKeyPress(); // 0x005c4380
    case 0x28: return editCtx->handleDownArrowKeyPress(); // 0x005c43a0
    case 0x25: return editCtx->handleLeftArrowKeyPress(); // 0x005c43c0
    case 0x27: return editCtx->handleRightArrowKeyPress(); // 0x005c43e0
    case 0x24: return editCtx->handleHomeKeyPress(); // 0x005c4400
    case 0x23: return editCtx->handleEndKeyPress(); // 0x005c4420
    }
    return 1;
}
#pragma optimize("", on)

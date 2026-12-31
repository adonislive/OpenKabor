#include "CContextMenuManager.h"
// 0x00417e16 CContextMenuManager_Deactivate -> jmp 0x418325 Flush

void CContextMenuManager::Deactivate()   // 0x00417e16
{
    Flush(); // 0x00418325
}

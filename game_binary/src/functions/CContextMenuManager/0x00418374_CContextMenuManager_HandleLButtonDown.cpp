
// 0x00418374 CContextMenuManager_HandleLButtonDown
#include "CContextMenuManager.h"   // the class (was a local one-member view)
// 0x00418374 (the real virtual, so the vtable slot reaches it)
int CContextMenuManager::HandleLButtonDown(int x, int y, unsigned int flags)
{
    Flush();   // 0x00418325
    return 0;
}

int CContextMenuManager::HandleRButtonDown(int x, int y, unsigned int flags)   // vtable 0x005e4b44 slot 17: the same code as HandleLButtonDown above, folded (compiler_generated.txt fold line)
{
    Flush();   // Flush 0x00418325
    return 0;
}

int CContextMenuManager::HandleWheelButtonDown(int x, int y, unsigned int flags)   // vtable 0x005e4b44 slot 21: the same code as HandleLButtonDown above, folded (compiler_generated.txt fold line)
{
    Flush();   // Flush 0x00418325
    return 0;
}

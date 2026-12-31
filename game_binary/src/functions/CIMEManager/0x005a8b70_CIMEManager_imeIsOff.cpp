#pragma optimize("t", on)
#include "CIMEManager.h"
// 0x005a8b70 CIMEManager::imeIsOff (MMOBUGS, Mac; our earlier name: IsIMECompositionActive): the state is 2
bool CIMEManager::imeIsOff() const   // 0x005a8b70
{
    return getInputState() == 2;   // 0x005a8d20
}

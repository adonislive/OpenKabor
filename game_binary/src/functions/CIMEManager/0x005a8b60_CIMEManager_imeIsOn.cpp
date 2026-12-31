#include "CIMEManager.h"
// 0x005a8b60 CIMEManager::imeIsOn (MMOBUGS; our earlier stand-in: IMEManager::IsNotComposing): the state is not 2
bool CIMEManager::imeIsOn() const   // 0x005a8b60
{
    return getInputState() != 2; // 0x005a8d20
}
// was here: copies of IMEManager::IsComposing (0x005a8b70), handleCharacterInput (0x005a88f0), handleSpecialKeyInput (0x005a8a10)
// and toggleIMEContext (0x005a8b80) -- each has its own file (CIMEManager/) and no object referenced the copies; they spelled 13 names
// no file defines (CompWnd / CEditWnd_IME / getIMEState stand-ins) (not-in-audit unit).

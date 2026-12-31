#include "COptionsWnd.h"
// 0x0042b399 COptionsWnd_ResetKeysToDefault
void default_key_bindings();   // 0x0055a83b
void __cdecl clearKeyMapFromIni(int keyBindIndex, int isAlternateBinding);   // definer's C++ declaration; 0x005254b9
#include "CDisplay.h"
void COptionsWnd::ResetKeysToDefault()   // 0x0042b399
{
    default_key_bindings();   // 0x0055a83b
    UpdateKeyboardAssignmentList(); // 0x0042b07b
    int i = 0;
    do {
        if (KeyMaps[i].category != 0) {
            clearKeyMapFromIni(i, 0);   // 0x005254b9
            clearKeyMapFromIni(i, 1);   // 0x005254b9
        }
        i++;
    } while (i < 0x100);
    g_pDisplay->KeyMapUpdated(); // 0x004a7ca5
}

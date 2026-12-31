
// 0x005a8cf0 CIMEManager::queryImeProperties (MMOBUGS; our earlier name: GetIMEConversionMode): the keyboard layout's IME properties (IGP_PROPERTY)
extern "C" __declspec(dllimport) int __stdcall GetKeyboardLayout(int);  // 0x005e32b8 IAT pointer to GetKeyboardLayout
extern "C" int __stdcall ImmGetProperty(void*, unsigned long);  // 0x005c5f4e _ImmGetProperty@8 (the new library_names.h line; IMM32.LIB linker stub)

#include "CIMEManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CIMEManager::queryImeProperties() const   // 0x005a8cf0
{
    int hkl = GetKeyboardLayout(0); // 0x005e32b8
    return ImmGetProperty((void*)hkl, 4);  // 0x005c5f4e
}

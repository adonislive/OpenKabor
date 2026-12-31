#include "UI.h"

// 0x100044c0 -- saves a macro's text
void __cdecl saveMacroText(const char *macro, const char *text)
{
    WritePrivateProfileStringA(macro, "TEXT", text, getMacroFileName(macro));
}

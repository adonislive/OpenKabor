#include "UI.h"

// 0x10004490 -- saves a macro's name
void __cdecl saveMacroName(const char *macro, const char *name)
{
    WritePrivateProfileStringA(macro, "NAME", name, getMacroFileName(macro));
}

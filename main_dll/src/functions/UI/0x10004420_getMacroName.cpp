#include "UI.h"

// 0x10004420 -- reads a macro's name, at most 20 characters
void __cdecl getMacroName(const char *macro, char *name)
{
    name[GetPrivateProfileStringA(macro, "NAME", "<Empty>", name, 0x15, getMacroFileName(macro))] = 0;
}

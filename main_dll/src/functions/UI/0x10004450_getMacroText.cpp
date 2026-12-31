#include "UI.h"

// 0x10004450 -- reads a macro's text, at most 253 characters
void __cdecl getMacroText(const char *macro, char *text)
{
    text[GetPrivateProfileStringA(macro, "TEXT", "<Not set yet>", text, 0xfe, getMacroFileName(macro))] = 0;
}

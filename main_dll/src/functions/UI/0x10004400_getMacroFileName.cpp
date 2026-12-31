#include "UI.h"

// 0x10004400 -- the file that a macro is in
const char * __cdecl getMacroFileName(const char *macro)
{
    return isMacroReserved(macro) ? ".\\gm_reserved_macros.txt" : ".\\gm_macros.txt";
}

#include <stdlib.h>
#include "UI.h"

// 0x100043e0 -- whether a macro is one of the reserved ones, 1 to 5
bool __cdecl isMacroReserved(const char *macro)
{
    int number;

    number = atoi(macro);
    if (number > 0 && number <= 5)
        return true;
    return false;
}

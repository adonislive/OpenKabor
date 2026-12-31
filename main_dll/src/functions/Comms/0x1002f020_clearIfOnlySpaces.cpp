#include "Comms.h"

// 0x1002f020 -- empties a wide text that has nothing but spaces and returns true, as for an empty one. Any other text stays as it is, with the spaces
// in front of it, and it returns false
bool __cdecl clearIfOnlySpaces(wchar_t *text)
{
    for (wchar_t *at = text; *at != 0; at++) {
        if (*at != L' ')
            return false;
    }
    *text = 0;
    return true;
}

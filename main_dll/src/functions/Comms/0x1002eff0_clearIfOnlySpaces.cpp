#include "Comms.h"

// 0x1002eff0 -- empties a text that has nothing but spaces and returns true, as for an empty one. Any other text stays as it is, with the spaces in
// front of it, and it returns false
bool __cdecl clearIfOnlySpaces(char *text)
{
    for (char *at = text; *at != 0; at++) {
        if (*at != ' ')
            return false;
    }
    *text = 0;
    return true;
}

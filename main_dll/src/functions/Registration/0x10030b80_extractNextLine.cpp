#include <ctype.h>
#include "Registration.h"

// 0x10030b80 -- returns the line after the one at *at, with a 0 put at its end, and moves *at to that end. Mistake of the DLL: it doesn't stop at the
// end of the text. The loop over the digits has no effect
wchar_t * __cdecl extractNextLine(wchar_t **at)
{
    while (**at != L'\n' && **at != L'\r' && **at != 0)
        (*at)++;
    while (**at == L'\n' || **at == L'\r' || **at == 0)
        (*at)++;
    wchar_t *end = *at;
    while (*end != L'\n' && *end != L'\r' && *end != 0)
        end++;
    *end = 0;
    wchar_t *line = *at;
    while (iswdigit(**at))
        (*at)++;
    *at = end;
    return line;
}

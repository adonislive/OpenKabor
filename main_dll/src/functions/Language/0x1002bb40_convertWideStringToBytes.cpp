#include <stdlib.h>
#include "Language.h"

// 0x1002bb40 -- turns a wide text into bytes, one for each character. Mistake of the DLL: at the first character above 0xff it stops, and the result has
// no 0 at its end; nor has it one when the text has size characters or more
char * __cdecl convertWideStringToBytes(const wchar_t *from, char *to, int size)
{
    wcstombs(to, from, size);
    return to;
}

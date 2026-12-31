#include <ctype.h>
#include <stdlib.h>
#include "Registration.h"

// 0x10030af0 -- reads the next whole number in the text at *at, and moves *at past it. Mistakes of the DLL: it doesn't stop at the end of the text, and
// more than 7 digits don't fit into its buffer
int __cdecl parseIntegerFromBuffer(wchar_t **at)
{
    wchar_t digits[8];
    int count = 0;
    while (!iswdigit(**at))
        (*at)++;
    while (iswdigit(**at)) {
        digits[count++] = **at;
        (*at)++;
    }
    digits[count] = 0;
    return _wtol(digits);
}

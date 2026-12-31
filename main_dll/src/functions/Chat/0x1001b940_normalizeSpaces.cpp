#include "Chat.h"

// 0x1001b940 -- leaves two spaces where there are more in a row. Mistake of the DLL: with an empty text it reads on past its end
void __cdecl normalizeSpaces(wchar_t *text)
{
    wchar_t *from;
    wchar_t *to;
    short spaces;

    from = text;
    to = text;
    spaces = 0;
    do {
        if (*from == L' ') {
            if (spaces < 2) {
                *to++ = *from++;
                spaces++;
            } else {
                from++;
            }
        } else {
            *to++ = *from++;
            spaces = 0;
        }
    } while (*from != 0);
    *to = 0;
}

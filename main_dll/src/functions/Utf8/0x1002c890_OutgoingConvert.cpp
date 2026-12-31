#include <string.h>
#include "Utf8.h"

// 0x1002c890 OutgoingConvert (the Mac client's name) -- turns a wide text into UTF-8, which stays until the next call
char * __cdecl OutgoingConvert(const wchar_t *text)
{
    char character[4];
    memset(out_buffer, 0, sizeof(out_buffer));   // 0x1026ccb8
    const wchar_t *from = text;   // goes along with i; with text[i] in its place the bytes differ
    for (unsigned int i = 0; i < wcslen(text); i++) {
        if (UTF8_encodeChar(*from, character) != 0)
            strcat(out_buffer, character);   // 0x1026ccb8
        from++;
    }
    return out_buffer;   // 0x1026ccb8
}

#include <wchar.h>
#include "UI.h"

// 0x100011e0 -- reads the banner's texts from the server's message: how many, then each one. Mistakes of the DLL: bannerLines has room for one text, and
// the number isn't checked; a text of 128 characters or more gets no end 0
void __cdecl banner_read(void *message)
{
    unsigned int i;

    unpack_begin(message);
    bannerLineCount = unpack_long();   // 0x1005e034
    for (i = 0; i < bannerLineCount; i++)   // 0x1005e034
        wcsncpy(bannerLines[i], IncommingConvert(unpack_string()), 0x80);   // 0x1005df10
}

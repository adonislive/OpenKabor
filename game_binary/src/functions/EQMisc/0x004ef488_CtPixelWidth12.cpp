
// 0x004ef488 CtPixelWidth12
// cdecl, 1 param (char* str)
// Calls _strlen (0x005c69d0) cdecl, 1 arg (POP ECX = cleanup)
// Uses global at 0x00809448 as int* (font width table)
// Returns pixel width sum

#include <string.h>  // strlen (the real C runtime header)
extern "C" int* g_0x00809448;  // font width table pointer

// 0x004ef488
int CtPixelWidth12(const char* text)   // 0x004ef488 (was g_0x004ef488 taking char*, now the Mac / PPC name and type)
{
    if (!text)
        return 0;

    int width = 0;
    int len = strlen(text);  // 0x005c69d0
    int i = 0;
    if (i < len) {
        do {
            width += g_0x00809448[(signed char)text[i]];
            i++;
        } while (i < len);
    }
    return width;
}

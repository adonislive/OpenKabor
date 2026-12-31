// 0x00578700 CXStr::UnicodeToUtf8 (PPC UnicodeToUtf8(const wchar_t*, char*, int), static)
// Source shape: one exit (return result). The bounds case sets result = -1 and jumps there (or eax, -1); the normal case computes
// result after the loop, as the original's instructions.
#include "CXStr.h"
#pragma optimize("t", on)

// 0x00578700
int CXStr::UnicodeToUtf8(const unsigned short* utf16Source, char* utf8Dest, int destBufferSize)
{
    if (utf16Source == 0) return -2;
    if (utf8Dest == 0) return -2;
    if (destBufferSize <= 0) return -2;

    unsigned char* currentDestPos = (unsigned char*)utf8Dest;
    unsigned char* endPtr = (unsigned char*)utf8Dest + destBufferSize - 1;
    int result;

    while (true) {
        if (currentDestPos > endPtr) {
            result = -1;
            goto done;
        }
        unsigned short currentChar = *utf16Source;
        if (currentChar == 0) {
            *currentDestPos++ = 0;
            break;
        }

        if (currentChar < 0x80) {
            *currentDestPos++ = ((unsigned char*)utf16Source)[0];
            utf16Source++;
        } else if (currentChar < 0x800) {
            unsigned int work = currentChar;
            *currentDestPos++ = (unsigned char)((work >> 6) & 0x1f) | 0xc0;
            *currentDestPos++ = (unsigned char)(((unsigned char*)utf16Source)[0] & 0x3f) | 0x80;
            utf16Source++;
        } else {
            unsigned int work = currentChar;
            *currentDestPos++ = (unsigned char)((work >> 0xc) & 0xf) | 0xe0;
            *currentDestPos++ = (unsigned char)((*utf16Source >> 6) & 0x3f) | 0x80;
            *currentDestPos++ = (unsigned char)(((unsigned char*)utf16Source)[0] & 0x3f) | 0x80;
            utf16Source++;
        }
    }
    result = (int)(currentDestPos - (unsigned char*)utf8Dest) - 1;
done:
    return result;
}

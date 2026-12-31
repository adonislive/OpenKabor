/* 0x100361c0 _t3dLexAsciiGetUserData: the bytes of a USERDATA string, two hex digits each; NULL for an odd number of digits or a
   character that is none. After a wrong digit the memory is not freed: the DLL's own mistake. Named as in the PPC client,
   hexStringToByteArray here before. */
#include <string.h>
#include "T3dparse.h"

static __inline unsigned char Hex2Dec(unsigned char c)          /* what a digit stands for; 16: not a digit. The name is the PPC client's */
{
    switch (c) {
    case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
        return c - '0';
    case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
        return c - 'a' + 10;
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
        return c - 'A' + 10;
    }
    return 16;
}

unsigned char* __cdecl _t3dLexAsciiGetUserData(T3D_PARSECONTEXT* parser, const char* text)   /* 0x100361c0 */
{
    int length = strlen(text);
    unsigned char* bytes;
    int i, j;

    if (length % 2) {
        _t3dParseError(parser, "ASCII scanner: invalid number of characters in USERDATA");
        return NULL;
    }
    bytes = (unsigned char*)t3dAllocateMemory(length / 2);
    if (!bytes) {
        _t3dParseError(parser, "out of memory");
        return NULL;
    }
    for (i = 0, j = 0; i < length; i += 2, j++) {
        unsigned char high = Hex2Dec(text[i]);
        unsigned char low = Hex2Dec(text[i + 1]);

        if (high > 15 || low > 15) {
            _t3dParseError(parser, "ASCII scanner: invalid hex character in USERDATA");
            return NULL;
        }
        bytes[j] = (high << 4) + low;
    }
    return bytes;
}

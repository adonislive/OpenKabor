/* 0x10036470 _t3dScanBinaryGetToken: the next token of a binary file: one byte, or two when the first is 128 or more. The value of
   a token that has one goes into the parser's `tokenValue`. 0 at the end, 1 for a number that is no token or when the file ends inside one.
   The numbers it gives are those of _t3dScanAsciiGetToken 0x10030500, which has the word of each; of its words from MATERIALDEFINITION
   (0x190) on it takes none. The four readers are functions of their own in the DLL, after this one: the compiler built them in here until
   its budget for that was used up, and calls them from then on. So their text counts here (the union in readBinaryInteger), and token 3
   must stand behind 0x70, else its `return 0` is not joined with the first one. Neither client has a name for three of the readers. */
#include "T3dparse.h"

extern const unsigned char _t3dWldFileStringMask[8];   /* 0x100c7418: the key of the strings */

__inline int readBinaryDataWithErrorHandling(T3D_SCANCONTEXT* scan, void* to, int size)   /* 0x10036d30 */
{
    int count = _t3dParseFileRead(scan->file, to, size);

    if (count == size)
        return 0;
    _t3dParseError(scan->parser, count == 0 ? "binary scanner: incomplete token in WLD file" : "binary scanner: read error");
    return 1;
}

__inline int readBinaryInteger(T3D_SCANCONTEXT* scan, int* to, unsigned int size)   /* 0x10036ad0 */
{
    union { char bytes[4]; int value; } u;
    unsigned char fill;

    if (readBinaryDataWithErrorHandling(scan, u.bytes, size))
        return 1;
    fill = u.bytes[size - 1] < 0 ? 0xFF : 0;
    for (; size < sizeof(u.bytes); size++)
        u.bytes[size] = (char)fill;
    *to = u.value;
    return 0;
}

__inline int _t3dScanBinaryAsciiData(T3D_SCANCONTEXT* scan, char** to, int size)   /* 0x10036b60 */
{
    unsigned char bytes[4];
    int key = 0;
    int length;
    char* at;

    if (readBinaryDataWithErrorHandling(scan, bytes, size))
        return 1;
    length = bytes[0];
    if (size > 1)
        length = (length << 8) + bytes[1];
    *to = (char*)t3dAllocateMemory(length + 1);
    if (!*to)
        return 1;
    if (readBinaryDataWithErrorHandling(scan, *to, length))
        return 1;
    at = *to;
    while (length--) {
        *at++ ^= _t3dWldFileStringMask[key++];   /* 0x100c7418 */
        key &= 7;
    }
    *at = 0;
    return 0;
}

__inline int readCountedData(T3D_SCANCONTEXT* scan, void** to, int size)   /* 0x10036c60 */
{
    unsigned char bytes[4];
    int length;

    if (readBinaryDataWithErrorHandling(scan, bytes, 4))
        return 1;
    length = bytes[0];
    if (size > 1)
        length = (length << 8) + bytes[1];
    *to = t3dAllocateMemory(length);
    if (!*to)
        return 1;
    if (readBinaryDataWithErrorHandling(scan, *to, length))
        return 1;
    return 0;
}

int __cdecl _t3dScanBinaryGetToken(T3D_SCANCONTEXT* scan)   /* 0x10036470 */
{
    unsigned char byte;
    int token;
    int count = _t3dParseFileRead(scan->file, &byte, 1);

    if (count <= 0) {
        if (count == 0)
            return 0;
        _t3dParseError(scan->parser, "binary scanner: read failed");
        return 1;
    }
    token = byte;
    if (token < 128) {
        switch (token) {
        case 0:
            break;
        case 4:       /* a name */
            if (_t3dScanBinaryAsciiData(scan, (char**)scan->parser->tokenValue, 1))
                return 1;
            return 4;
        case 8:       /* a whole number, in one byte */
            if (readBinaryInteger(scan, (int*)scan->parser->tokenValue, 1))
                return 1;
            return 10;
        case 9:       /* in two */
            if (readBinaryInteger(scan, (int*)scan->parser->tokenValue, 2))
                return 1;
            return 10;
        case 10:      /* in four */
            if (readBinaryInteger(scan, (int*)scan->parser->tokenValue, 4))
                return 1;
            return 10;
        case 12:      /* a float */
            if (readBinaryInteger(scan, (int*)scan->parser->tokenValue, 4))
                return 1;
            return 12;
        case 16:      /* a string */
            if (_t3dScanBinaryAsciiData(scan, (char**)scan->parser->tokenValue, 1))
                return 1;
            return 0x90;
        case 24:      /* the string of USERDATA */
            if (_t3dScanBinaryAsciiData(scan, (char**)scan->parser->tokenValue, 1))
                return 1;
            return 0x98;
        case 28:      /* a block of bytes; no word of a text file gives this token, and no rule of the parser takes it */
            if (readCountedData(scan, (void**)scan->parser->tokenValue, 1))
                return 1;
            return 0x9C;
        case 0x6F:    /* a render method (Renderinfo.h), in two bytes */
            if (readBinaryInteger(scan, (int*)scan->parser->tokenValue, 2))
                return 1;
            return 0x70;
        case 0x70:    /* in four */
            if (readBinaryInteger(scan, (int*)scan->parser->tokenValue, 4))
                return 1;
            return 0x70;
        case 3:       /* the end, as ENDFILE in a text file */
            return 0;
        case 0x6E:    /* USERDEFINED, a render method too */
            *(int*)scan->parser->tokenValue = 0x80000000;
            return 0x6E;
        default:
            if (token <= 0x70)
                return token;
            break;
        }
        _t3dParseError(scan->parser, "binary scanner: invalid token in WLD file");
        return 1;
    }
    if (readBinaryDataWithErrorHandling(scan, &byte, 1))
        return 1;
    token = ((token & ~128) << 8) + byte;
    switch (token) {
    case 0:
        break;
    case 0x90:   /* a string of up to 65535 characters; the lengths above are in one byte */
        if (_t3dScanBinaryAsciiData(scan, (char**)scan->parser->tokenValue, 2))
            return 1;
        return 0x90;
    case 0x98:   /* the string of USERDATA */
        if (_t3dScanBinaryAsciiData(scan, (char**)scan->parser->tokenValue, 2))
            return 1;
        return 0x98;
    case 0x9C:   /* a block of bytes */
        if (readCountedData(scan, (void**)scan->parser->tokenValue, 2))
            return 1;
        return 0x9C;
    default:
        if (token >= 128 && token <= 0x137)   /* 0x137: ENCODEDVISIBILITY */
            return token;
        break;
    }
    _t3dParseError(scan->parser, "binary scanner: invalid token in WLD file");
    return 1;
}

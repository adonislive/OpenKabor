// 0x00578560 CXStr::Utf8ToUnicode (Mac / PPC Utf8ToUnicode(const char*, wchar_t*, int), static)
// Source shape: the invalid-lead handler is written twice (the 0x40-clear arm and the trailing 4-byte / else arm), not shared by
// a goto; the compiler merges the two and keeps the first inline, as the original does.
#include "CXStr.h"
#pragma optimize("t", on)
// 0x00578560
int CXStr::Utf8ToUnicode(const char *utf8Source, unsigned short *utf16Dest, int destCapacity)
{
    unsigned char currentByte;
    unsigned char secondByte;
    unsigned char *nextByte;
    unsigned short *destPtr;
    unsigned short *end;
    int result;

    if (utf8Source == 0) { return -2; }
    if (utf16Dest == 0) { return -2; }
    if (destCapacity <= 0) { return -2; }
    destPtr = utf16Dest;
    end = utf16Dest + destCapacity + -1;
    do {
        while (1) {
            do {
                if (destPtr > end) { result = -1; goto done; }
                currentByte = *utf8Source;
                if (currentByte == 0) {
                    *destPtr = 0;
                    destPtr = destPtr + 1;
                    if (destPtr > end) { result = -1; goto done; }
                    result = ((int)destPtr - (int)utf16Dest >> 1) + -1;
                    goto done;
                }
                if ((currentByte & 0x80) != 0) goto lead;
                *destPtr = (short)(char)currentByte;
                destPtr = destPtr + 1;
                utf8Source = utf8Source + 1;
            } while (1);
lead:
            if ((currentByte & 0x40) == 0) {
                utf8Source = utf8Source + 1;
                *destPtr = 0xfffd;
                destPtr = destPtr + 1;
            }
            else break;
        }
        if ((currentByte & 0x20) == 0) {
            if ((currentByte & 0x1f) == 0) {
                utf8Source = utf8Source + 1;
                *destPtr = 0xfffd;
                destPtr = destPtr + 1;
            }
            else {
                nextByte = (unsigned char*)utf8Source + 1;
                if ((*nextByte & 0xc0) != 0x80) {
                    utf8Source = utf8Source + 1;
                    *destPtr = 0xfffd;
                    destPtr = destPtr + 1;
                }
                else {
                    destPtr = destPtr + 1;
                    *(destPtr + -1) = (short)(char)(*nextByte & 0x3f) | (short)(char)(currentByte & 0x1f) << 6;
                    utf8Source = utf8Source + 2;
                }
            }
        }
        else if ((currentByte & 0x10) == 0) {
            secondByte = utf8Source[1];
            if ((((currentByte & 0x1f) | secondByte) & 0x3f) == 0) {
                utf8Source = utf8Source + 1;
                *destPtr = 0xfffd;
                destPtr = destPtr + 1;
            }
            else if ((secondByte & 0xc0) != 0x80) {
                utf8Source = utf8Source + 1;
                *destPtr = 0xfffd;
                destPtr = destPtr + 1;
            }
            else {
                nextByte = (unsigned char*)utf8Source + 2;
                if ((*nextByte & 0xc0) != 0x80) {
                    utf8Source = utf8Source + 2;
                    *destPtr = 0xfffd;
                    destPtr = destPtr + 1;
                }
                else {
                    destPtr = destPtr + 1;
                    *(destPtr + -1) = (unsigned short)(((unsigned int)(unsigned short)(short)(char)(currentByte & 0xf) << 6 |
                                        (unsigned int)(unsigned short)(short)(char)(secondByte & 0x3f)) << 6) |
                               (short)(char)(*nextByte & 0x3f);
                    utf8Source = utf8Source + 3;
                }
            }
        }
        else {
            utf8Source = utf8Source + 1;
            *destPtr = 0xfffd;
            destPtr = destPtr + 1;
        }
    } while (1);
done:
    return result;
}
#pragma optimize("", on)

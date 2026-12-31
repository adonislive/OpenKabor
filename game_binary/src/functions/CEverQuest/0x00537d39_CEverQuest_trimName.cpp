
// 0x00537d39 CEverQuest::trimName
#include <string.h>  // memcpy (the real C runtime header)
#include <ctype.h>  // iswdigit (the real C runtime header)
int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16);   // definer's C++ declaration; 0x00555e08
void __cdecl ConvertNameToLocal(char* nameString);   // definer's C++ declaration; 0x00537b23


#pragma optimize("y", off)
#include "CEverQuest.h"
char* CEverQuest::trimName(char* rawName)   // 0x00537d39
{
    int idx = NameBufferIndex;
    char* result = NameBuffers[idx];
    NameBufferIndex = (idx + 1) % 64;
    char* dest = result;
    unsigned char* src = (unsigned char*)rawName;
    while (*src) {
        int charSize = UTF8_convertCharToUTF16((char*)src, (unsigned short*)&rawName);   // 0x00555e08
        if (!iswdigit((int)rawName) && (short)rawName != 0x23) {  // 0x005ca2c3
            if ((short)rawName == 0x5f) {
                *dest++ = ' ';
            } else {
                memcpy(dest, src, charSize);  // 0x005c6c50
                dest += charSize;
            }
        }
        src += charSize;
    }
    *dest = 0;
    ConvertNameToLocal(result);   // 0x00537b23
    return result;
}
#pragma optimize("", on)

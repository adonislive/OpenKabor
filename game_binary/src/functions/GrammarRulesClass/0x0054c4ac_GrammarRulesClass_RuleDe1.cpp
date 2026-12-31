#include <string.h>  // strcpy, strcat, memset (the real C runtime header)

// 0x0054c4ac GrammarRulesClass::RuleDe1
// A switch with case fall-through: e/E case (with prev check) falls through to s/x/z case body.

extern "C" int __cdecl UTF8_convertToUTF16(unsigned char* src, short* dst, int n);   // 0x00555e6a


#include "GrammarRulesClass.h"
void GrammarRulesClass::RuleDe1(char* output, char* input)   // 0x0054c4ac
{
    unsigned short buf[256];
    memset(buf, 0, 0x200);  // 0x005c6810
    UTF8_convertToUTF16((unsigned char*)input, (short*)buf, 256);   // 0x00555e6a

    int i = 0;
    unsigned short* p = buf;
    while (1) {
        if (*p != 0) {
            ++i;
            ++p;
            if (i < 256) continue;
            break;
        }
        --i;
        break;
    }

    int c = buf[i];
    switch (c) {
    case 'e': case 'E':
        if (i < 1) goto plain;
        if (buf[i-1] != 'c' && buf[i-1] != 'C') goto plain;
        // fall through
    case 's': case 'S':
    case 'x': case 'X':
    case 'z': case 'Z':
        strcpy(output, input);  // 0x005c63c0
        strcat(output, "'");  // 0x005c63d0; 0x0060c00c
        return;
    default:
        goto plain;
    }
plain:
    strcpy(output, input);  // 0x005c63c0
    strcat(output, "s");  // 0x005c63d0; 0x0061a340
}

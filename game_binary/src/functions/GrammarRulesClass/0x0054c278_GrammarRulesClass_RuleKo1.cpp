
// 0x0054c278 GrammarRulesClass::RuleKo1
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void __cdecl UTF8_convertToUTF16(const char*, unsigned short*, int);   // 0x00555e6a
int __cdecl GrammarRulesClass_isKoreanSyllableWithFinalConsonant(unsigned int cp);   // definer's C++ declaration; 0x0054c236

#include "GrammarRulesClass.h"
void GrammarRulesClass::RuleKo1(char* output, char* utf8str, char* withConsonant, char* withoutConsonant)   // 0x0054c278
{
    unsigned short buf[256];
    UTF8_convertToUTF16(utf8str, buf, 256);   // 0x00555e6a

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
    if (GrammarRulesClass_isKoreanSyllableWithFinalConsonant((int)buf[i]))   // 0x0054c236
        strcpy(output, withConsonant);  // 0x005c63c0
    else
        strcpy(output, withoutConsonant);  // 0x005c63c0
}

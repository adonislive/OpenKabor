// 0x0054c37f GrammarRulesClass::RuleFr1
// Switch binary-search tree: 26 vowel cases + Y/y isVowel check, default=consonant.
// Edge cases (0x55/0x75/0xdb/0xfb) + isVowel tail-merge into shared JZ at 0x488.

#include <string.h>  // strcpy, strcat, memset (the real C runtime header)
extern "C" int __cdecl UTF8_convertToUTF16(unsigned char* src, short* dst, int n);   // 0x00555e6a
char __cdecl isFrenchVowel(wchar_t character);   // definer's C++ declaration; 0x0054c2dc

#include "GrammarRulesClass.h"
void GrammarRulesClass::RuleFr1(char* dest, char* word, char* prefixA, char* prefixB)   // 0x0054c37f
{
    unsigned short wideWord[256];

    memset(wideWord, 0, 0x200);  // 0x005c6810
    UTF8_convertToUTF16((unsigned char*)word, (short*)wideWord, 0x100);   // 0x00555e6a

    switch (wideWord[0]) {
    case 0x41: case 0x45: case 0x48: case 0x49: case 0x4f: case 0x55:
    case 0x61: case 0x65: case 0x68: case 0x69: case 0x6f: case 0x75:
    case 0xc0: case 0xc2: case 0xc8: case 0xc9: case 0xca: case 0xce: case 0xdb:
    case 0xe0: case 0xe2: case 0xe8: case 0xe9: case 0xea: case 0xee: case 0xfb:
        goto vowel;
    case 0x59: case 0x79:
        if (!isFrenchVowel(*(int*)&wideWord[1])) goto vowel;   // 0x0054c2dc
        goto consonant;
    default:
        goto consonant;
    }
consonant:
    strcpy(dest, prefixB);  // 0x005c63c0
    strcat(dest, word);  // 0x005c63d0
    return;
vowel:
    strcpy(dest, prefixA);  // 0x005c63c0
    strcat(dest, word);  // 0x005c63d0
}

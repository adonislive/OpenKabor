// 0x0054c2dc isFrenchVowel
// Mac __Z13isFrenchVowelw (in its GrammarRulesClass.o; VC6's wchar_t is an unsigned short); PPC has no such name. Ours was
// GrammarRulesClass_isVowelCharacter: it tests French vowels (with their accents), for GrammarRulesClass::RuleFr1 0x0054c37f.
// __cdecl free function, MOVZX word -> int promotion (32-bit signed compares)
// nested range search, OR-chain leaves with direct return 1/return 0

#include <stddef.h>   // wchar_t (the real C runtime header)
char __cdecl isFrenchVowel(wchar_t character)   // 0x0054c2dc
{
    int c = character;
    if (c <= 0xc0) {
        if (c == 0xc0) return 1;
        if (c <= 0x61) {
            if (c == 0x61 || c == 0x41 || c == 0x45 || c == 0x49 || c == 0x4f || c == 0x55)
                return 1;
            return 0;
        }
        if (c == 0x65 || c == 0x69 || c == 0x6f || c == 0x75)
            return 1;
        return 0;
    }
    if (c <= 0xe0) {
        if (c == 0xe0 || c == 0xc2) return 1;
        if (c <= 0xc7) return 0;
        if (c <= 0xca || c == 0xce || c == 0xdb) return 1;
        return 0;
    }
    if (c == 0xe2) return 1;
    if (c <= 0xe7) return 0;
    if (c <= 0xea || c == 0xee || c == 0xfb) return 1;
    return 0;
}

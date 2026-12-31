
// 0x0054c236 GrammarRulesClass_isKoreanSyllableWithFinalConsonant
// variant: nested if with fail-at-end via else return
int __cdecl GrammarRulesClass_isKoreanSyllableWithFinalConsonant(unsigned int cp)   // 0x0054c236
{
    unsigned int base = 0xAC00;
    if (cp >= base && cp <= 0xD7A3) {
        cp -= base;
        unsigned int q = cp / 588;
        unsigned int r = cp - q * 588;
        return (int)(r % 28) > 0;
    }
    return 0;
}

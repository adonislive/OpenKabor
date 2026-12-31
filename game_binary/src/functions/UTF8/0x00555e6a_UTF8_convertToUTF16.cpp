
// 0x00555e6a UTF8_convertToUTF16 (Mac, PPC)
// C linkage, so callers' own declarations may differ: GrammarRulesClass::RuleKo1 0x0054c278's is void (const char*, unsigned short*,
// int), RuleFr1 0x0054c37f's and RuleDe1 0x0054c4ac's (unsigned char*, short*, int), UTF8_convertToCodePage 0x00555f60's void (char*, void*, int).
int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16);   // definer's C++ declaration; 0x00555e08

extern "C" int __cdecl UTF8_convertToUTF16(char* src, unsigned short* dest, int maxChars)   // 0x00555e6a
{
    int bytes;
    int count = 0;
    if (*src != 0) {
        int limit = maxChars - 1;
        while (1) {
            if (count >= limit) break;
            bytes = UTF8_convertCharToUTF16(src, dest);   // 0x00555e08
            dest += 1;
            src += bytes;
            count += 1;
            if (*src == 0) break;
        }
    }
    *dest = 0;
    return count;
}

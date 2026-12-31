
// 0x00538ef8 IsEnglishUpper (PPC IsEnglishUpper__FPc, in this slot; our earlier names isUppercaseLetter, file memcmp2_):
// 1 when the text starts with a one-byte character A-Z
extern "C" int __cdecl UTF8_charSize(const char* str);   // 0x00555a2a

int __cdecl IsEnglishUpper(char* str)   // 0x00538ef8
{
    if (UTF8_charSize(str) == 1) {   // 0x00555a2a
        char c = *str;
        if (c >= 'A' && c <= 'Z') return 1;
    }
    return 0;
}

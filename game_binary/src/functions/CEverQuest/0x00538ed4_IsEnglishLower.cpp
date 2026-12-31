
// 0x00538ed4 IsEnglishLower (PPC IsEnglishLower__FPc, in this slot; our earlier names isLowercaseLetter, file memcmp):
// 1 when the text starts with a one-byte character a-z
extern "C" int __cdecl UTF8_charSize(const char* str);   // 0x00555a2a

int __cdecl IsEnglishLower(char* str)   // 0x00538ed4
{
    if (UTF8_charSize(str) == 1) {   // 0x00555a2a
        char c = *str;
        if (c >= 'a' && c <= 'z') return 1;
    }
    return 0;
}

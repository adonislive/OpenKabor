
// 0x00555afb UTF8_characterAt (Mac, PPC; our earlier file name advanceUTF8StringByCharCount)
// Source shape: an address-escape keeps the utf8String parameter out of a register.

extern "C" int __cdecl UTF8_charSize(char*);   // 0x00555a2a

#pragma optimize("y", off)
extern "C" char* __cdecl UTF8_characterAt(char* utf8String, int charCount)   // 0x00555afb
{
    while (charCount != 0) {
        if (*utf8String == 0) break;
        utf8String += UTF8_charSize(utf8String + (int)((char*)&utf8String - (char*)&utf8String));   // 0x00555a2a
        --charCount;
    }
    if (charCount == 0) return utf8String;
    return 0;
}
#pragma optimize("", on)


// 0x00555a94 UTF8_valid (Mac, PPC; our earlier file name isValidUTF8String)
// __cdecl, 1 param (no RET N, free function)
// Loops through string, calling UTF8_charValid 0x00555a46 on each position
// Returns 1 if valid, 0 if invalid

extern "C" int __cdecl UTF8_charValid(char* str);  // 0x00555a46

extern "C" int __cdecl UTF8_valid(char* str)   // 0x00555a94
{
    while (*str) {
        int len = UTF8_charValid(str);   // 0x00555a46
        if (!len)
            return 0;
        str += len;
    }
    return 1;
}

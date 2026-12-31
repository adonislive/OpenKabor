
// 0x00550bb5 Swizzle_EQ_Spell (Mac, PPC; our earlier file name swapEndianness32_Swizzle_EQ_Spell): puts the four bytes at p in the order 1, 3, 0, 2
extern "C" int __cdecl Swizzle_EQ_Spell(char* p)   // 0x00550bb5
{
    char temp[4];
    char* src = p;
    char* dst = temp;
    int count = 4;
    do {
        *dst++ = *src++;
    } while (--count);
    p[0] = temp[1];
    p[1] = temp[3];
    p[2] = temp[0];
    p[3] = temp[2];
    return 1;
}

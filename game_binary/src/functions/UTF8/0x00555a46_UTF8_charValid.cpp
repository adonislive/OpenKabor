
// 0x00555a46 UTF8_charValid (PPC; our earlier name validateUTF8Character): the size of one well-formed UTF8 character, else 0

extern "C" int __cdecl UTF8_charSize(char*);   // 0x00555a2a

extern "C" int __cdecl UTF8_charValid(char* str)   // 0x00555a46
{
    int charSize = UTF8_charSize(str);   // 0x00555a2a
    if (!charSize)
        goto bad;
    if (charSize == 1)
        goto good;

    {
        unsigned char first = *str;
        if ((first & 0xC0) != 0xC0)
            goto bad;

        int shift = 7 - charSize;
        int mask = 1 << shift;
        if (first & mask)
            goto bad;

        for (int i = 1; i < charSize; i++) {
            if ((str[i] & 0xC0) != 0x80)
                goto bad;
        }
    }

good:
    return charSize;
bad:
    return 0;
}

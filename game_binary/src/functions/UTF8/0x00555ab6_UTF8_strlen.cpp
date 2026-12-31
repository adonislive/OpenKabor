
// 0x00555ab6 UTF8_strlen (Mac, PPC; our earlier file name countUTF8Characters)
extern "C" int __cdecl UTF8_charSize(char*); // 0x00555a2a; UTF8_charSize

extern "C" int __cdecl UTF8_strlen(char* str)   // 0x00555ab6
{
    int count = 0;
    while (*str) {
        int size = UTF8_charSize(str);   // 0x00555a2a
        str += size;
        count++;
    }
    return count;
}

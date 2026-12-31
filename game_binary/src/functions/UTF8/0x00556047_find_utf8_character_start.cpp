
// 0x00556047 find_utf8_character_start (ours; Mac, PPC UTF8_AlignLeft, a note: ours says plainly that it steps back over
// continuation bytes to the character's first byte)
int __cdecl find_utf8_character_start(char* p)   // 0x00556047
{
    while ((*p & 0x80) != 0 && (*p & 0x40) == 0) {
        p--;
    }
    return (int)p;
}

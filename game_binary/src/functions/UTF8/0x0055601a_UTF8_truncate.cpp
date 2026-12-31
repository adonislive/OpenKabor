
// 0x0055601a UTF8_truncate (Mac, PPC)
int __cdecl find_utf8_character_start(char* p);   // definer's C++ declaration; 0x00556047

// Source shape: a for loop, not a do-while.
char* __cdecl UTF8_truncate(char* str, int maxLen)   // 0x0055601a
{
    char* end = str + maxLen;
    char* current;
    for (current = str; current < end; current++) {
        if (*current == 0) break;
    }
    if (current == end) {
        char* boundary = (char*)find_utf8_character_start(current);   // 0x00556047 (it returns int, its definer's type; cast)
        *boundary = 0;
    }
    return str;
}

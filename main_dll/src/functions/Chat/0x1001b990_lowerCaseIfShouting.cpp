#include "Chat.h"

// 0x1001b990 -- turns a line into small letters when at least half of its characters, spaces and signs included, are capitals. Mistake of the DLL:
// isupper gets wide characters, and for one above 255 it reads past the end of its table
void __cdecl lowerCaseIfShouting(wchar_t *text)
{
    wchar_t *character;
    int capitals;
    int others;

    capitals = 0;
    others = 0;
    character = text;
    while (*character != 0) {
        if (isupper(*character++))
            capitals++;
        else
            others++;
    }
    if (capitals >= others)
        wcslwr(text);
}

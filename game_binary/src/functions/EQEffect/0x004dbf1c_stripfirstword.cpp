// 0x004dbf1c stripfirstword
#include <string.h>  // strlen (the real C runtime header)
extern "C" int UTF8_isdigit(const char* s, int n);   // 0x00556124; UTF8_isdigit
int __cdecl find_utf8_character_start(char* p);         // find_utf8_character_start -- the definer's C++ declaration; 0x00556047

#pragma optimize("y", off)

int __cdecl stripfirstword(char* text)   // 0x004dbf1c
{
    int done;
    int isDigit;
    unsigned int len;
    char* charStart;
    unsigned int i;
    unsigned int spacePos;
    unsigned int j;

    i = 0;
    done = 0;
    if (*text == '[' && UTF8_isdigit(text + 1, 0))   // 0x00556124
        return 0;
    len = strlen(text);  // 0x005c69d0
    if (len < 4)
        return 0;

    spacePos = 0xffffffff;
    do {
        if (text[i] == ' ') {
            spacePos = i;
            done = 1;
        }
        else if (text[i] == '_') {
            text[i] = ' ';
        }
        i = i + 1;
        if (i >= len) {
            done = 1;
        }
    } while (!done);
    if (2 < (int)spacePos) {
        charStart = (char*)find_utf8_character_start((char*)(text + (spacePos - 2)));   // 0x00556047 (the definer's types, cast)
        isDigit = UTF8_isdigit(charStart, 0);   // 0x00556124
        if (isDigit != 0) {
            for (j = spacePos - 2; j < len - 2; j = j + 1) {
                text[j] = text[j + 2];
            }
            text[len - 2] = '\0';
        }
    }
    return 1;
}

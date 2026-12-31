#include <stdlib.h>
#include <string.h>
#include "ConfigFile.h"

// 0x1002ba20 -- takes out the spaces that 0x1002b6a0 left in place of an entry. Mistake of the DLL: it begins at the first space of the file, moves
// only as much text as there were spaces, and can write past the end of the text, so that other entries are cut off or lost
void ConfigFile::cleanupConfigBuffer()
{
    char *at = text;

    while (at != text + size) {
        if (*at != ' ') {
            at++;
            continue;
        }
        char *to = at;
        char *from = at;
        while (*from != '[' && from != text + size)
            from++;
        if (from == text + size) {
            while (at != from)
                *at++ = 0;
            break;
        }
        at = from;
        for (; to != at; to++, from++) {
            *to = *from;
            *from = 0;
        }
        at = to;   // it is there already; without this line the bytes differ
    }
    size = strlen(text);
    newText = (char *)malloc(size + 1);
    memset(newText, 0, size + 1);
    strcpy(newText, text);
    free(text);
    text = newText;
}

#include <stdio.h>
#include "Login.h"

// 0x10022570 -- reads the name of the last login from equname.txt. Returns false and an empty name when there is none. Mistake of the DLL: when none
// of the file's first 20 bytes is 0, the text has no end
bool __cdecl loadLastLoginName(char *name)
{
    char fileText[0x14];
    FILE *file;
    int length;

    file = fopen("equname.txt", "r");
    if (file) {
        fread(fileText, sizeof(fileText), 1, file);
        fclose(file);
        length = strlen(fileText);
        if (length > 0 && length < 0x14) {
            strcpy(name, fileText);
            return true;
        }
    }
    strcpy(name, emptyText);   // 0x1005e130
    return false;
}

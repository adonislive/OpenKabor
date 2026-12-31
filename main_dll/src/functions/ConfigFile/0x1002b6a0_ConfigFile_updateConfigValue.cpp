#include <stdlib.h>
#include <string.h>
#include "ConfigFile.h"

// 0x1002b6a0 -- changes the number after a key, or adds the key, and writes eqfecfg.cfg, whatever file this object has. Always returns 0.
// Mistake of the DLL: a change damages the other entries (0x1002ba20), which does no harm as long as [LANGUAGE] is the only one
int ConfigFile::updateConfigValue(const char *key, int value)
{
    char number[0x40];
    char line[0x400];
    char *found = findConfigKeyValue(key);
    if (found == 0) {
        memset(number, 0, sizeof(number));
        memset(line, 0, sizeof(line));
        strcat(line, key);
        strcat(line, "{ ");
        strcat(line, _itoa(value, number, 10));
        strcat(line, " }\n");
        size += strlen(line);
        newText = (char *)malloc(size + 1);
        memset(newText, 0, size + 1);
        strcpy(newText, text);
        strcat(newText, line);
        free(text);
        text = newText;
        fclose(file);
        file = fopen("eqfecfg.cfg", "w");
        fwrite(text, 1, size, file);
    }
    else if (value != getConfigValue(key)) {
        while (*found != '[')
            found--;
        *found = ' ';   // the loop does the same once more; without this line the bytes differ
        while (*found != '}')
            *found++ = ' ';
        *found = ' ';
        cleanupConfigBuffer();
        updateConfigValue(key, value);
    }
    return 0;
}

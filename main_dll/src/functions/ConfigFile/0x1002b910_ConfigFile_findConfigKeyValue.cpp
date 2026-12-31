#include <string.h>
#include "ConfigFile.h"

// 0x1002b910 -- the place after the "{" that follows a key, past the spaces and line ends there; 0 when there is none
char *ConfigFile::findConfigKeyValue(const char *key)
{
    if (file == 0)
        return 0;
    char *found = strstr(text, key);
    if (found == 0)
        return 0;
    found = strchr(found, '{');
    if (found == 0)
        return 0;
    do
        found++;
    while (*found == '\n' || *found == '\r' || *found == ' ');
    return found;
}

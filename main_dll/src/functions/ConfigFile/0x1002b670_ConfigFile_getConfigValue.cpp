#include "ConfigFile.h"

// 0x1002b670 -- the number after a key such as "[LANGUAGE]", -1 when the key isn't there
int ConfigFile::getConfigValue(const char *key)
{
    char *found = findConfigKeyValue(key);
    if (found != 0)
        return parseConfigValue(found);
    return -1;
}

#include "ConfigFile.h"

// 0x1002b620 -- the text in quotation marks after a key such as "[X]"; it stays until the next call of IncommingConvert. 0 when the key isn't there.
// Mistakes of the DLL: for a key without such a text it returns what stood on the stack; and a text of 0x80 characters or more in the file runs over
// value
const wchar_t *ConfigFile::getConfigText(const char *key)
{
    char value[0x80];
    char *found = findConfigKeyValue(key);
    if (found != 0) {
        ExtractConfigString(found, value);
        return IncommingConvert(value);
    }
    return 0;
}

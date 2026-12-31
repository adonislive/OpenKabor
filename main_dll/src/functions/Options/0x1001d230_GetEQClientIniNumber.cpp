#include <stdlib.h>
#include "Options.h"

// 0x1001d230 -- reads a number from eqclient.ini. A missing key is written with defaultValue, if there is one
int __cdecl GetEQClientIniNumber(const char *section, const char *key, const char *defaultValue)
{
    char text[0x100];
    int result = 0;

    GetPrivateProfileStringA(section, key, "*NULL*", text, 0x20, ".\\eqclient.ini");
    if (text[0] == '*') {
        if (defaultValue) {
            WritePrivateProfileStringA(section, key, defaultValue, ".\\eqclient.ini");
            result = atoi(defaultValue);
        }
    } else {
        result = atoi(text);
    }
    return result;
}
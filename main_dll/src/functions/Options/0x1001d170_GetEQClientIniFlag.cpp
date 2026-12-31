#include "Options.h"

// 0x1001d170 -- reads a flag from eqclient.ini: 1 for a value that begins with T, t or 1. A missing key is written with defaultValue, if there
// is one. The same as eqgame's GetEQClientIniFlag (0x0055b947)
int __cdecl GetEQClientIniFlag(const char *section, const char *key, const char *defaultValue)
{
    char text[0x100];
    int result = 0;

    GetPrivateProfileStringA(section, key, "*NULL*", text, 0x20, ".\\eqclient.ini");
    if (text[0] == '*') {
        if (defaultValue) {
            if (*defaultValue == 'T' || *defaultValue == 't' || *defaultValue == '1')
                result = 1;
            WritePrivateProfileStringA(section, key, defaultValue, ".\\eqclient.ini");
        }
    } else if (text[0] == 'T' || text[0] == 't' || text[0] == '1') {
        result = 1;
    } else {
        result = 0;   // it is 0 already, but the bytes need the second store
    }
    return result;
}
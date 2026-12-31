#include "Options.h"

// 0x1001d210 -- writes a key of eqclient.ini
void __cdecl SetEQClientIniValue(const char *section, const char *key, const char *value)
{
    WritePrivateProfileStringA(section, key, value, ".\\eqclient.ini");
}
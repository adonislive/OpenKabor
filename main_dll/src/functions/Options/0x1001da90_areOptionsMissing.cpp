#include "Options.h"

// 0x1001da90 -- 1 when eqclient.ini has no choice of models yet. It looks at one of the keys only
int __cdecl areOptionsMissing(int memory)   // memory is not used
{
    char setting[0x40];

    memset(setting, 0, sizeof(setting));
    GetPrivateProfileStringA("Defaults", "UseLuclinWoodElfFemale", "*NULL*", setting, sizeof(setting), ".\\eqclient.ini");
    if (strcmp("TRUE", setting) != 0 && strcmp("FALSE", setting) != 0)
        return 1;
    return 0;
}

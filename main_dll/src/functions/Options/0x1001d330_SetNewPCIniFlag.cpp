#include <stdio.h>
#include "Options.h"

// 0x1001d330 -- writes to eqclient.ini whether a race has its new model: TRUE for 1, else FALSE. Returns value
int __cdecl SetNewPCIniFlag(int race, int female, int value)
{
    char key[0x100];

    if (female == 0)
        sprintf(key, "UseLuclin%sMale", GetIniRaceName(race));
    else
        sprintf(key, "UseLuclin%sFemale", GetIniRaceName(race));
    if (value == 1)
        WritePrivateProfileStringA("Defaults", key, "TRUE", ".\\eqclient.ini");
    else
        WritePrivateProfileStringA("Defaults", key, "FALSE", ".\\eqclient.ini");
    return value;
}
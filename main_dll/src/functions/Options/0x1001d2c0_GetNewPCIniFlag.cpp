#include <stdio.h>
#include "Options.h"

// 0x1001d2c0 -- reads from eqclient.ini whether a race has its new model from Luclin (it doesn't set anything). A missing key is written with
// defaultValue. The same as eqgame's GetNewPCIniFlag (0x004a42a3)
int __cdecl GetNewPCIniFlag(int race, int female, const char *defaultValue)
{
    char key[0x100];

    if (female == 0)
        sprintf(key, "UseLuclin%sMale", GetIniRaceName(race));
    else
        sprintf(key, "UseLuclin%sFemale", GetIniRaceName(race));
    return GetEQClientIniFlag("Defaults", key, defaultValue);
}
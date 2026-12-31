#include <string.h>
#include "Language.h"
#include "ConfigFile.h"

// 0x1002c550 -- a file's name in the player's language, made as in 0x1002c470
const char * __cdecl getLocalizedFileName(const char *name)
{
    memset(localizedFileName, 0, sizeof(localizedFileName));   // 0x1022c94c
    switch (getConfigFileReader(true, "eqfecfg.cfg")->language) {
    case LANGUAGE_FRENCH:
        if (isLanguageAvailable(LANGUAGE_FRENCH))
            strcpy(localizedFileName, "fr_");   // 0x1022c94c
        break;
    case LANGUAGE_GERMAN:
        if (isLanguageAvailable(LANGUAGE_GERMAN))
            strcpy(localizedFileName, "de_");   // 0x1022c94c
        break;
    case LANGUAGE_JAPANESE:
        if (isLanguageAvailable(LANGUAGE_JAPANESE))
            strcpy(localizedFileName, "ja_");   // 0x1022c94c
        break;
    case LANGUAGE_KOREAN:
        if (isLanguageAvailable(LANGUAGE_KOREAN))
            strcpy(localizedFileName, "ko_");   // 0x1022c94c
        break;
    }
    strcat(localizedFileName, name);   // 0x1022c94c
    return localizedFileName;   // 0x1022c94c
}

#include <string.h>
#include <wchar.h>
#include "Language.h"
#include "ConfigFile.h"

// 0x1002c470 -- a picture's name in the player's language, with fr_, de_, ja_ or ko_ in front; without it for English or when files are missing. The
// name stays until the next call
const wchar_t * __cdecl getLocalizedImageName(const wchar_t *name)
{
    memset(localizedImageName, 0, sizeof(localizedImageName));   // 0x1022b760
    switch (getConfigFileReader(true, "eqfecfg.cfg")->language) {
    case LANGUAGE_FRENCH:
        if (isLanguageAvailable(LANGUAGE_FRENCH))
            wcscpy(localizedImageName, L"fr_");   // 0x1022b760
        break;
    case LANGUAGE_GERMAN:
        if (isLanguageAvailable(LANGUAGE_GERMAN))
            wcscpy(localizedImageName, L"de_");   // 0x1022b760
        break;
    case LANGUAGE_JAPANESE:
        if (isLanguageAvailable(LANGUAGE_JAPANESE))
            wcscpy(localizedImageName, L"ja_");   // 0x1022b760
        break;
    case LANGUAGE_KOREAN:
        if (isLanguageAvailable(LANGUAGE_KOREAN))
            wcscpy(localizedImageName, L"ko_");   // 0x1022b760
        break;
    }
    wcscat(localizedImageName, name);   // 0x1022b760
    return localizedImageName;   // 0x1022b760
}

#include "Options.h"

// 0x1001cb70 -- how many languages have their files there
int __cdecl countAvailableLanguages()
{
    int count;
    int i;

    count = 0;
    for (i = 0; i < LANGUAGE_COUNT; i++) {
        if (isLanguageAvailable(GetLanguageFromNumber(i)))
            count++;
    }
    return count;
}
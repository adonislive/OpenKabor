#include "Options.h"
#include "Language.h"

// 0x1001cb30 -- the LANGUAGE_ word for a language's name, English for an unknown one
int __cdecl getLanguageFromName(const wchar_t *name)
{
    int i;

    for (i = 0; i < LANGUAGE_COUNT; i++) {
        if (wcscmp(name, languageNames[i]) == 0)   // 0x10067614
            return GetLanguageFromNumber(i);
    }
    return LANGUAGE_ENGLISH;
}
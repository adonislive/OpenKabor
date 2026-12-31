#include "Comms.h"
#include "Language.h"

// 0x1002df30 GetLanguageFromNumber (the Mac client's name) -- the number that a language has in eqfecfg.cfg (1, 2, 4, 8, 16), by its place, 0
// to 4, in the DLL's list of languages; 1 for any other place
int __cdecl GetLanguageFromNumber(int index)
{
    switch (index) {
    case 0:
        return LANGUAGE_ENGLISH;
    case 2:   // in front of 1: the bytes need this order
        return LANGUAGE_GERMAN;
    case 1:
        return LANGUAGE_FRENCH;
    case 3:
        return LANGUAGE_JAPANESE;
    case 4:
        return LANGUAGE_KOREAN;
    }
    return LANGUAGE_ENGLISH;
}

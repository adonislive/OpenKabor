
// 0x00435f22 GetLocaleIndex
// Our code's name; no source names this address. It returns g_LocaleIndex; the file's old name
// (getHealthRegenModifier_doublecheckthis) was a guess. One of the Suite_EQ module's free functions.
#include "EQMisc.h"   // g_LocaleIndex
extern "C" int g_0x00799770;   // g_LocaleIndex (EQMisc.h)

int __cdecl GetLocaleIndex(void) {   // 0x00435f22
    return g_LocaleIndex;
}

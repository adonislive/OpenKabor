// News.h -- the screens that show a text file: license, news (0x10026120..0x10026c38). The names are ours.
#ifndef NEWS_H
#define NEWS_H

#include "UI.h"
#include "Text.h"

#include "LocalizedText.h"

bool __cdecl displayTextFile(const char *name, const wchar_t *text, const wchar_t *image);
bool __cdecl displayLicenseFile(const char *name, const wchar_t *text, const wchar_t *image);
bool __cdecl displayLicenseAgreements();
bool __cdecl displayTextFileConnected(const char *name, const wchar_t *text, const wchar_t *image, int unused);
bool __cdecl checkAndDisplayNewsUpdates();

// outside this module
const char * __cdecl getLocalizedFileName(const char *name);
wchar_t * __cdecl IncommingConvert(const char *text);
void __cdecl freeMemoryIfNotNull(void *memory);
wchar_t * __cdecl loadTextFileAsWideString(const char *name);

#endif

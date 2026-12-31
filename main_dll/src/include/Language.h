// Language.h -- languages and text encoding (0x1002bb40..0x1002c692). The names are ours.
#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <stddef.h>

// the languages' numbers; eqfecfg.cfg has the chosen one as [LANGUAGE]. Which number is which language shows in the pack files that 0x1002bb60 looks
// for
#define LANGUAGE_ENGLISH 1              // its files have nothing in front of their names, those of the others:
#define LANGUAGE_FRENCH 2               // fr_
#define LANGUAGE_GERMAN 4               // de_
#define LANGUAGE_JAPANESE 8             // ja_
#define LANGUAGE_KOREAN 16              // ko_

char * __cdecl convertWideStringToBytes(const wchar_t *from, char *to, int size);
bool __cdecl isLanguageAvailable(int language);
const wchar_t * __cdecl getLocalizedImageName(const wchar_t *name);
const char * __cdecl getLocalizedFileName(const char *name);

extern wchar_t localizedImageName[0x20];  // 0x1022b760: the text that getLocalizedImageName returns: a picture's name with the language in front
extern char localizedFileName[0x20];      // 0x1022c94c: the text that getLocalizedFileName returns: a file's name with the language in front

#endif

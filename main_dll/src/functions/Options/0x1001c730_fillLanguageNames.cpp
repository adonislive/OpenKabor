#include "Options.h"

// 0x1001c730 -- fills in the languages' names. The memset clears only half of their room
void __cdecl fillLanguageNames()
{
    short i;

    memset(languageNameTexts, 0, LANGUAGE_COUNT * 0x20);   // 0x10067460
    wcscpy(languageNameTexts[0], L"English");   // 0x10067460
    wcscpy(languageNameTexts[1], L"Fran\x00e7" L"ais");   // 0x10067460
    wcscpy(languageNameTexts[2], L"Deutsch");   // 0x10067460
    wcscpy(languageNameTexts[3], L"Japanese");   // 0x10067460
    wcscpy(languageNameTexts[4], L"Korean");   // 0x10067460
    for (i = 0; i < LANGUAGE_COUNT; i++)
        languageNames[i] = languageNameTexts[i];   // 0x10067614, 0x10067460
}
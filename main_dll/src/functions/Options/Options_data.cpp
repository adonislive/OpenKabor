// COMPILE_FLAGS: /O2
// Options: the zero-filled variables from 0x100633e4 to 0x1006797c. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "Options.h"
#include "UI.h"
#include "LocalizedText.h"
#include "Text.h"

#pragma bss_seg(".datz$100633e4")
UIScrollbar *languageScrollbar;         // 0x100633e4 (our name): the language list's scrollbar
#pragma bss_seg(".datz$100633e8")
wchar_t adapterDescriptionTexts[32][0x100]; // 0x100633e8 (our name): the room for the texts of adapterDescriptions
#pragma bss_seg(".datz$100673e8")
UIScrollbar *adapterScrollbar;          // 0x100673e8 (our name): the adapter list's scrollbar
#pragma bss_seg(".datz$100673ec")
int modelMemory[OPTION_MODELS];         // 0x100673ec (our name): the memory each new model needs, in KB; [HUM] to [KEF] in luclindefaults.txt
#pragma bss_seg(".datz$10067460")
wchar_t languageNameTexts[LANGUAGE_COUNT][0x20]; // 0x10067460 (our name): the room for the texts of languageNames
#pragma bss_seg(".datz$100675a0")
int modelAnimationMemory[OPTION_MODELS]; // 0x100675a0 (our name): what each model needs more with social animations, in KB; [HUMA] to [KEFA]
#pragma bss_seg(".datz$10067614")
const wchar_t *languageNames[LANGUAGE_COUNT]; // 0x10067614 (our name): the languages' names, by the number that GetLanguageFromNumber takes
#pragma bss_seg(".datz$10067628")
UIScrollableList *languageList;         // 0x10067628 (our name): the list in the language dialog
#pragma bss_seg(".datz$1006762c")
int gameOptions[OPTION_COUNT];          // 0x1006762c (our name): the options of eqclient.ini, by the OPTION_ words
#pragma bss_seg(".datz$100676cc")
char raceName[0x18];                    // 0x100676cc (our name): the name that GetIniRaceName returns
#pragma bss_seg(".datz$100676e4")
UIScrollableList *adapterList;          // 0x100676e4 (our name): the list in the display adapter dialog
#pragma bss_seg(".datz$100676e8")
wchar_t savedAdapter[0x100];            // 0x100676e8 (our name): the adapter's description in eqdevice.txt
#pragma bss_seg(".datz$100678e8")
const wchar_t *adapterDescriptions[0x20]; // 0x100678e8 (our name): the display adapters' descriptions
#pragma bss_seg(".datz$10067968")
int chosenAdapter;                      // 0x10067968 (our name): the number of the chosen display adapter
#pragma bss_seg(".datz$1006796c")
short adapterCount;                     // 0x1006796c (our name): how many display adapters there are, at most 6
#pragma bss_seg(".datz$10067970")
int neededMemory;                       // 0x10067970 (our name): the memory the chosen options need, in MB
#pragma bss_seg(".datz$10067974")
int soundMemory;                        // 0x10067974 (our name): the memory for sound, in KB; [SOUND] in luclindefaults.txt
#pragma bss_seg(".datz$10067978")
int mipMapMemory;                       // 0x10067978 (our name): the memory for mip mapping, in KB; [MIPMAP]
#pragma bss_seg(".datz$1006797c")
int baseMemory;                         // 0x1006797c (our name): the memory for everything else, in KB; [BASE]
#pragma bss_seg()

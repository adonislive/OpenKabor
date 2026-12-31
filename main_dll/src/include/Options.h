// Options.h -- the screens for display adapter, language, models and graphics, and the files they keep the choices in: eqdevice.txt,
// eqfecfg.cfg and eqclient.ini (0x1001c6c0..0x10020a37). The names are ours, except the RACE_ words, GetIniRaceName, GetEQClientIniFlag and
// GetNewPCIniFlag, which are those of eqgame.
#ifndef OPTIONS_H
#define OPTIONS_H

#include "UI.h"
#include "LocalizedText.h"

// The options of eqclient.ini: their places in gameOptions, and in the rows of digits [64MB] to [512MB] of luclindefaults.txt. The first
// 29 are models: 1 for the new one from Luclin (UseLuclinHumanMale ...), 0 for the old one
#define OPTION_HUMAN_MALE 0
#define OPTION_HUMAN_FEMALE 1
#define OPTION_BARBARIAN_MALE 2
#define OPTION_BARBARIAN_FEMALE 3
#define OPTION_ERUDITE_MALE 4
#define OPTION_ERUDITE_FEMALE 5
#define OPTION_WOOD_ELF_MALE 6
#define OPTION_WOOD_ELF_FEMALE 7
#define OPTION_HIGH_ELF_MALE 8
#define OPTION_HIGH_ELF_FEMALE 9
#define OPTION_DARK_ELF_MALE 10
#define OPTION_DARK_ELF_FEMALE 11
#define OPTION_HALF_ELF_MALE 12
#define OPTION_HALF_ELF_FEMALE 13
#define OPTION_DWARF_MALE 14
#define OPTION_DWARF_FEMALE 15
#define OPTION_TROLL_MALE 16
#define OPTION_TROLL_FEMALE 17
#define OPTION_OGRE_MALE 18
#define OPTION_OGRE_FEMALE 19
#define OPTION_HALFLING_MALE 20
#define OPTION_HALFLING_FEMALE 21
#define OPTION_GNOME_MALE 22
#define OPTION_GNOME_FEMALE 23
#define OPTION_IKSAR_MALE 24
#define OPTION_IKSAR_FEMALE 25
#define OPTION_ELEMENTALS 26            // horses and elementals
#define OPTION_VAH_SHIR_MALE 27
#define OPTION_VAH_SHIR_FEMALE 28
#define OPTION_MODELS 29                // how many of them are models
#define OPTION_TEXTURE_COMPRESSION 29   // UseD3DTextureCompression
#define OPTION_SOUND 30
#define OPTION_MIP_MAPPING 31
#define OPTION_DYNAMIC_LIGHTS 32        // ShowDynamicLights
#define OPTION_SOCIAL_ANIMATIONS 33     // LoadSocialAnimations
#define OPTION_VIDEO_MODE 34            // a VIDEOMODE_ word
#define OPTION_TEXTURE_QUALITY 35       // a TEXTURES_ word
#define OPTION_TEXTURE_CACHE 36         // eqgfx_dx8.dll's texcache.txc
#define OPTION_COUNT 40                 // nothing uses the last three

// The values of OPTION_VIDEO_MODE, width and height; the names are ours
#define VIDEOMODE_640_480 0             // not on Windows XP
#define VIDEOMODE_800_600 1
#define VIDEOMODE_1024_768 2
#define VIDEOMODE_1280_1024 3
#define VIDEOMODE_1600_1200 4

// The values of OPTION_TEXTURE_QUALITY; the names are ours, after the list's texts
#define TEXTURES_HIGH 1
#define TEXTURES_MEDIUM 2
#define TEXTURES_LOW 3

#define LANGUAGE_COUNT 5                // the languages of the language dialog; GetLanguageFromNumber takes 0 to 4

// The races with new models; the words are those of eqgame (EQ_Character.h)
#define RACE_HUMAN 1
#define RACE_BARBARIAN 2
#define RACE_ERUDITE 3
#define RACE_WOOD_ELF 4
#define RACE_HIGH_ELF 5
#define RACE_DARK_ELF 6
#define RACE_HALF_ELF 7
#define RACE_DWARF 8
#define RACE_TROLL 9
#define RACE_OGRE 10
#define RACE_HALFLING 11
#define RACE_GNOME 12
#define RACE_IKSAR 128
#define RACE_VAH_SHIR 130

struct GraphicsAdapters {               // the first part of the record from eqgame.exe (DllMain.h)
    char names[16][0x40];               // +0x00: their descriptions
    int count;                          // +0x400
};

extern UIScrollbar *languageScrollbar;                  // 0x100633e4: the language list's scrollbar
extern wchar_t adapterDescriptionTexts[32][0x100];      // 0x100633e8: the room for the texts of adapterDescriptions
extern UIScrollbar *adapterScrollbar;                   // 0x100673e8: the adapter list's scrollbar
extern int modelMemory[OPTION_MODELS];                  // 0x100673ec: the memory each new model needs, in KB; [HUM] to [KEF] in luclindefaults.txt
extern wchar_t languageNameTexts[LANGUAGE_COUNT][0x20]; // 0x10067460: the room for the texts of languageNames
extern int modelAnimationMemory[OPTION_MODELS];         // 0x100675a0: what each model needs more with social animations, in KB; [HUMA] to [KEFA]
extern const wchar_t *languageNames[LANGUAGE_COUNT];    // 0x10067614: the languages' names, by the number that GetLanguageFromNumber takes
extern UIScrollableList *languageList;                  // 0x10067628: the list in the language dialog
extern int gameOptions[OPTION_COUNT];                   // 0x1006762c: the options of eqclient.ini, by the OPTION_ words
extern char raceName[0x18];                             // 0x100676cc: the name that GetIniRaceName returns
extern UIScrollableList *adapterList;                   // 0x100676e4: the list in the display adapter dialog
extern wchar_t savedAdapter[0x100];                     // 0x100676e8: the adapter's description in eqdevice.txt
extern short adapterCount;                              // 0x1006796c: how many display adapters there are, at most 6
extern int neededMemory;                                // 0x10067970: the memory the chosen options need, in MB
extern int soundMemory;                                 // 0x10067974: the memory for sound, in KB; [SOUND] in luclindefaults.txt
extern int mipMapMemory;                                // 0x10067978: the memory for mip mapping, in KB; [MIPMAP]
extern int baseMemory;                                  // 0x1006797c: the memory for everything else, in KB; [BASE]

void __cdecl copyAdapterDescriptions(GraphicsAdapters *adapters);
void __cdecl fillLanguageNames();
void __cdecl fillLanguageList();
void __cdecl fillAdapterList();
short __cdecl showAdapterDialog();
int __cdecl getLanguageFromName(const wchar_t *name);
int __cdecl countAvailableLanguages();
short __cdecl showLanguageDialog();
bool __cdecl loadSavedAdapter();
char * __cdecl GetIniRaceName(int race);
int __cdecl GetEQClientIniFlag(const char *section, const char *key, const char *defaultValue);
void __cdecl SetEQClientIniValue(const char *section, const char *key, const char *value);
int __cdecl GetEQClientIniNumber(const char *section, const char *key, const char *defaultValue);
int __cdecl GetNewPCIniFlag(int race, int female, const char *defaultValue);
int __cdecl SetNewPCIniFlag(int race, int female, int value);
int __cdecl loadDefaultOptions(int memory, int *settings);
int __cdecl areOptionsMissing(int memory);
int __cdecl loadOptions(int memory);
void __cdecl saveOptions();
int __cdecl getSystemMemoryInMegabytes();
int __cdecl displayModelOptionsScreen(int limit);
bool __cdecl isWindowsXP();
int __cdecl displayGraphicsOptionsScreen();
short __cdecl displayOptionsScreens(bool fromLuclinScreen);

// outside this module
bool __cdecl isLanguageAvailable(int language);
wchar_t * __cdecl IncommingConvert(const char *text);
int __cdecl GetLanguageFromNumber(int index);

#endif

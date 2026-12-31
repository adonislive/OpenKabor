// COMPILE_FLAGS: /O2
/* worldcache's data; the section name gives each zero-filled one its address; data_names.csv has the first of the others. */
#include "texcache.h"

HANDLE g_hTextureCacheFile = INVALID_HANDLE_VALUE;      /* 0x100f59d0: the open cache file */
unsigned int g_iTextureCacheFlags = 9;                  /* 0x100f59d4: flags (texcache.h) */
int g_bTextureCacheFirstTime = 1;                       /* 0x100f59d8: 1 until the settings have been compared */
TextureCacheSetting g_TextureCacheSettings[37] = {      /* 0x100f59e0: those that decide what is in the cache; the last is empty */
    { "Defaults", "UseLuclinHumanMale", 0, 0 },
    { "Defaults", "UseLuclinHumanFemale", 0, 0 },
    { "Defaults", "UseLuclinEruditeMale", 0, 0 },
    { "Defaults", "UseLuclinEruditeFemale", 0, 0 },
    { "Defaults", "UseLuclinBarbarianMale", 0, 0 },
    { "Defaults", "UseLuclinBarbarianFemale", 0, 0 },
    { "Defaults", "UseLuclinWoodElfMale", 0, 0 },
    { "Defaults", "UseLuclinWoodElfFemale", 0, 0 },
    { "Defaults", "UseLuclinHighElfMale", 0, 0 },
    { "Defaults", "UseLuclinHighElfFemale", 0, 0 },
    { "Defaults", "UseLuclinDarkElfMale", 0, 0 },
    { "Defaults", "UseLuclinDarkElfFemale", 0, 0 },
    { "Defaults", "UseLuclinHalfElfMale", 0, 0 },
    { "Defaults", "UseLuclinHalfElfFemale", 0, 0 },
    { "Defaults", "UseLuclinDwarfMale", 0, 0 },
    { "Defaults", "UseLuclinDwarfFemale", 0, 0 },
    { "Defaults", "UseLuclinTrollMale", 0, 0 },
    { "Defaults", "UseLuclinTrollFemale", 0, 0 },
    { "Defaults", "UseLuclinOgreMale", 0, 0 },
    { "Defaults", "UseLuclinOgreFemale", 0, 0 },
    { "Defaults", "UseLuclinHalflingMale", 0, 0 },
    { "Defaults", "UseLuclinHalflingFemale", 0, 0 },
    { "Defaults", "UseLuclinGnomeMale", 0, 0 },
    { "Defaults", "UseLuclinGnomeFemale", 0, 0 },
    { "Defaults", "UseLuclinIksarMale", 0, 0 },
    { "Defaults", "UseLuclinIksarFemale", 0, 0 },
    { "Defaults", "UseLuclinVahShirMale", 0, 0 },
    { "Defaults", "UseLuclinVahShirFemale", 0, 0 },
    { "Defaults", "UseLuclinElementals", 0, 0 },
    { "Defaults", "LoadArmor17", 0, 0 },
    { "Defaults", "LoadArmor18", 0, 0 },
    { "Defaults", "LoadArmor19", 0, 0 },
    { "Defaults", "LoadArmor20", 0, 0 },
    { "Defaults", "LoadArmor21", 0, 0 },
    { "Defaults", "LoadArmor22", 0, 0 },
    { "Defaults", "LoadArmor23", 0, 0 },
};

#pragma bss_seg()

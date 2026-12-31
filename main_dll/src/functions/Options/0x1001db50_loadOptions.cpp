#include <stdlib.h>
#include "Options.h"

// 0x1001db50 -- fills gameOptions with what eqclient.ini has; when it has no choice of models yet, with what is right for this much memory. Returns
// how many of the new models are advised at most. Mistakes of the DLL: "TRUE1" for two of the races, which counts as TRUE; and the female Vah Shir's
// option is the default for both
int __cdecl loadOptions(int memory)
{
    char number[4];
    int missing;
    int limit;

    memset(number, 0, sizeof(number));
    missing = areOptionsMissing(memory);
    limit = loadDefaultOptions(memory, gameOptions);   // 0x1006762c
    if (missing == 0) {
        gameOptions[OPTION_HUMAN_MALE] = GetNewPCIniFlag(RACE_HUMAN, 0, gameOptions[OPTION_HUMAN_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_HUMAN_FEMALE] = GetNewPCIniFlag(RACE_HUMAN, 1, gameOptions[OPTION_HUMAN_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_BARBARIAN_MALE] = GetNewPCIniFlag(RACE_BARBARIAN, 0, gameOptions[OPTION_BARBARIAN_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_BARBARIAN_FEMALE] = GetNewPCIniFlag(RACE_BARBARIAN, 1,   // 0x1006762c
            gameOptions[OPTION_BARBARIAN_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_ERUDITE_MALE] = GetNewPCIniFlag(RACE_ERUDITE, 0, gameOptions[OPTION_ERUDITE_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_ERUDITE_FEMALE] = GetNewPCIniFlag(RACE_ERUDITE, 1, gameOptions[OPTION_ERUDITE_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_WOOD_ELF_MALE] = GetNewPCIniFlag(RACE_WOOD_ELF, 0, gameOptions[OPTION_WOOD_ELF_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_WOOD_ELF_FEMALE] = GetNewPCIniFlag(RACE_WOOD_ELF, 1, gameOptions[OPTION_WOOD_ELF_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_HIGH_ELF_MALE] = GetNewPCIniFlag(RACE_HIGH_ELF, 0, gameOptions[OPTION_HIGH_ELF_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_HIGH_ELF_FEMALE] = GetNewPCIniFlag(RACE_HIGH_ELF, 1, gameOptions[OPTION_HIGH_ELF_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_DARK_ELF_MALE] = GetNewPCIniFlag(RACE_DARK_ELF, 0, gameOptions[OPTION_DARK_ELF_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_DARK_ELF_FEMALE] = GetNewPCIniFlag(RACE_DARK_ELF, 1, gameOptions[OPTION_DARK_ELF_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_HALF_ELF_MALE] = GetNewPCIniFlag(RACE_HALF_ELF, 0, gameOptions[OPTION_HALF_ELF_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_HALF_ELF_FEMALE] = GetNewPCIniFlag(RACE_HALF_ELF, 1, gameOptions[OPTION_HALF_ELF_FEMALE] ? "TRUE1" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_DWARF_MALE] = GetNewPCIniFlag(RACE_DWARF, 0, gameOptions[OPTION_DWARF_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_DWARF_FEMALE] = GetNewPCIniFlag(RACE_DWARF, 1, gameOptions[OPTION_DWARF_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_TROLL_MALE] = GetNewPCIniFlag(RACE_TROLL, 0, gameOptions[OPTION_TROLL_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_TROLL_FEMALE] = GetNewPCIniFlag(RACE_TROLL, 1, gameOptions[OPTION_TROLL_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_OGRE_MALE] = GetNewPCIniFlag(RACE_OGRE, 0, gameOptions[OPTION_OGRE_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_OGRE_FEMALE] = GetNewPCIniFlag(RACE_OGRE, 1, gameOptions[OPTION_OGRE_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_HALFLING_MALE] = GetNewPCIniFlag(RACE_HALFLING, 0, gameOptions[OPTION_HALFLING_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_HALFLING_FEMALE] = GetNewPCIniFlag(RACE_HALFLING, 1, gameOptions[OPTION_HALFLING_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_GNOME_MALE] = GetNewPCIniFlag(RACE_GNOME, 0, gameOptions[OPTION_GNOME_MALE] ? "TRUE1" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_GNOME_FEMALE] = GetNewPCIniFlag(RACE_GNOME, 1, gameOptions[OPTION_GNOME_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_IKSAR_MALE] = GetNewPCIniFlag(RACE_IKSAR, 0, gameOptions[OPTION_IKSAR_MALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_IKSAR_FEMALE] = GetNewPCIniFlag(RACE_IKSAR, 1, gameOptions[OPTION_IKSAR_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_ELEMENTALS] = GetEQClientIniFlag("Defaults", "UseLuclinElementals",   // 0x1006762c
            gameOptions[OPTION_ELEMENTALS] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_VAH_SHIR_MALE] = GetNewPCIniFlag(RACE_VAH_SHIR, 0, gameOptions[OPTION_VAH_SHIR_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_VAH_SHIR_FEMALE] = GetNewPCIniFlag(RACE_VAH_SHIR, 1, gameOptions[OPTION_VAH_SHIR_FEMALE] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_TEXTURE_COMPRESSION] = GetEQClientIniFlag("Defaults", "UseD3DTextureCompression",   // 0x1006762c
            gameOptions[OPTION_TEXTURE_COMPRESSION] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_SOUND] = GetEQClientIniFlag("Defaults", "Sound", gameOptions[OPTION_SOUND] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_MIP_MAPPING] = GetEQClientIniFlag("Defaults", "MipMapping", gameOptions[OPTION_MIP_MAPPING] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_DYNAMIC_LIGHTS] = GetEQClientIniFlag("Defaults", "ShowDynamicLights",   // 0x1006762c
            gameOptions[OPTION_DYNAMIC_LIGHTS] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_SOCIAL_ANIMATIONS] = GetEQClientIniFlag("Defaults", "LoadSocialAnimations",   // 0x1006762c
            gameOptions[OPTION_SOCIAL_ANIMATIONS] ? "TRUE" : "FALSE");   // 0x1006762c
        gameOptions[OPTION_VIDEO_MODE] = GetEQClientIniNumber("Defaults", "VideoMode", _itoa(gameOptions[OPTION_VIDEO_MODE], number, 10));   // 0x1006762c
        if (gameOptions[OPTION_VIDEO_MODE] < 0)   // 0x1006762c
            gameOptions[OPTION_VIDEO_MODE] = VIDEOMODE_800_600;   // 0x1006762c
        gameOptions[OPTION_TEXTURE_QUALITY] = GetEQClientIniNumber("Defaults", "TextureQuality",   // 0x1006762c
            _itoa(gameOptions[OPTION_TEXTURE_QUALITY], number, 10));   // 0x1006762c
        gameOptions[OPTION_TEXTURE_CACHE] = GetEQClientIniFlag("Defaults", "TextureCache",   // 0x1006762c
            gameOptions[OPTION_TEXTURE_CACHE] ? "TRUE" : "FALSE");   // 0x1006762c
    }
    return limit;
}

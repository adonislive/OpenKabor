#include <stdlib.h>
#include "Options.h"

// 0x1001e130 -- writes gameOptions to eqclient.ini, the size of the screen also as width and height. Mistake of the DLL: a TextureQuality of more than
// three digits in eqclient.ini runs over number
void __cdecl saveOptions()
{
    char number[4];

    memset(number, 0, sizeof(number));
    gameOptions[OPTION_HUMAN_MALE] = SetNewPCIniFlag(RACE_HUMAN, 0, gameOptions[OPTION_HUMAN_MALE]);   // 0x1006762c
    gameOptions[OPTION_HUMAN_FEMALE] = SetNewPCIniFlag(RACE_HUMAN, 1, gameOptions[OPTION_HUMAN_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_BARBARIAN_MALE] = SetNewPCIniFlag(RACE_BARBARIAN, 0, gameOptions[OPTION_BARBARIAN_MALE]);   // 0x1006762c
    gameOptions[OPTION_BARBARIAN_FEMALE] = SetNewPCIniFlag(RACE_BARBARIAN, 1, gameOptions[OPTION_BARBARIAN_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_ERUDITE_MALE] = SetNewPCIniFlag(RACE_ERUDITE, 0, gameOptions[OPTION_ERUDITE_MALE]);   // 0x1006762c
    gameOptions[OPTION_ERUDITE_FEMALE] = SetNewPCIniFlag(RACE_ERUDITE, 1, gameOptions[OPTION_ERUDITE_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_WOOD_ELF_MALE] = SetNewPCIniFlag(RACE_WOOD_ELF, 0, gameOptions[OPTION_WOOD_ELF_MALE]);   // 0x1006762c
    gameOptions[OPTION_WOOD_ELF_FEMALE] = SetNewPCIniFlag(RACE_WOOD_ELF, 1, gameOptions[OPTION_WOOD_ELF_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_HIGH_ELF_MALE] = SetNewPCIniFlag(RACE_HIGH_ELF, 0, gameOptions[OPTION_HIGH_ELF_MALE]);   // 0x1006762c
    gameOptions[OPTION_HIGH_ELF_FEMALE] = SetNewPCIniFlag(RACE_HIGH_ELF, 1, gameOptions[OPTION_HIGH_ELF_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_DARK_ELF_MALE] = SetNewPCIniFlag(RACE_DARK_ELF, 0, gameOptions[OPTION_DARK_ELF_MALE]);   // 0x1006762c
    gameOptions[OPTION_DARK_ELF_FEMALE] = SetNewPCIniFlag(RACE_DARK_ELF, 1, gameOptions[OPTION_DARK_ELF_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_HALF_ELF_MALE] = SetNewPCIniFlag(RACE_HALF_ELF, 0, gameOptions[OPTION_HALF_ELF_MALE]);   // 0x1006762c
    gameOptions[OPTION_HALF_ELF_FEMALE] = SetNewPCIniFlag(RACE_HALF_ELF, 1, gameOptions[OPTION_HALF_ELF_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_DWARF_MALE] = SetNewPCIniFlag(RACE_DWARF, 0, gameOptions[OPTION_DWARF_MALE]);   // 0x1006762c
    gameOptions[OPTION_DWARF_FEMALE] = SetNewPCIniFlag(RACE_DWARF, 1, gameOptions[OPTION_DWARF_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_TROLL_MALE] = SetNewPCIniFlag(RACE_TROLL, 0, gameOptions[OPTION_TROLL_MALE]);   // 0x1006762c
    gameOptions[OPTION_TROLL_FEMALE] = SetNewPCIniFlag(RACE_TROLL, 1, gameOptions[OPTION_TROLL_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_OGRE_MALE] = SetNewPCIniFlag(RACE_OGRE, 0, gameOptions[OPTION_OGRE_MALE]);   // 0x1006762c
    gameOptions[OPTION_OGRE_FEMALE] = SetNewPCIniFlag(RACE_OGRE, 1, gameOptions[OPTION_OGRE_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_HALFLING_MALE] = SetNewPCIniFlag(RACE_HALFLING, 0, gameOptions[OPTION_HALFLING_MALE]);   // 0x1006762c
    gameOptions[OPTION_HALFLING_FEMALE] = SetNewPCIniFlag(RACE_HALFLING, 1, gameOptions[OPTION_HALFLING_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_GNOME_MALE] = SetNewPCIniFlag(RACE_GNOME, 0, gameOptions[OPTION_GNOME_MALE]);   // 0x1006762c
    gameOptions[OPTION_GNOME_FEMALE] = SetNewPCIniFlag(RACE_GNOME, 1, gameOptions[OPTION_GNOME_FEMALE]);   // 0x1006762c
    gameOptions[OPTION_IKSAR_MALE] = SetNewPCIniFlag(RACE_IKSAR, 0, gameOptions[OPTION_IKSAR_MALE]);   // 0x1006762c
    gameOptions[OPTION_IKSAR_FEMALE] = SetNewPCIniFlag(RACE_IKSAR, 1, gameOptions[OPTION_IKSAR_FEMALE]);   // 0x1006762c
    SetEQClientIniValue("Defaults", "UseLuclinElementals", gameOptions[OPTION_ELEMENTALS] ? "TRUE" : "FALSE");   // 0x1006762c
    gameOptions[OPTION_VAH_SHIR_MALE] = SetNewPCIniFlag(RACE_VAH_SHIR, 0, gameOptions[OPTION_VAH_SHIR_MALE]);   // 0x1006762c
    gameOptions[OPTION_VAH_SHIR_FEMALE] = SetNewPCIniFlag(RACE_VAH_SHIR, 1, gameOptions[OPTION_VAH_SHIR_FEMALE]);   // 0x1006762c
    SetEQClientIniValue("Defaults", "UseD3DTextureCompression", gameOptions[OPTION_TEXTURE_COMPRESSION] ? "TRUE" : "FALSE");   // 0x1006762c
    SetEQClientIniValue("Defaults", "Sound", gameOptions[OPTION_SOUND] ? "TRUE" : "0");   // 0x1006762c  "0" counts as FALSE
    SetEQClientIniValue("Defaults", "MipMapping", gameOptions[OPTION_MIP_MAPPING] ? "TRUE" : "FALSE");   // 0x1006762c
    SetEQClientIniValue("Defaults", "ShowDynamicLights", gameOptions[OPTION_DYNAMIC_LIGHTS] ? "TRUE" : "FALSE");   // 0x1006762c
    SetEQClientIniValue("Defaults", "LoadSocialAnimations", gameOptions[OPTION_SOCIAL_ANIMATIONS] ? "TRUE" : "FALSE");   // 0x1006762c
    if (gameOptions[OPTION_VIDEO_MODE] < 0)   // 0x1006762c
        gameOptions[OPTION_VIDEO_MODE] = VIDEOMODE_800_600;   // 0x1006762c
    switch (gameOptions[OPTION_VIDEO_MODE]) {   // 0x1006762c
    case VIDEOMODE_640_480:
        SetEQClientIniValue("VideoMode", "Width", "640");
        SetEQClientIniValue("VideoMode", "Height", "480");
        SetEQClientIniValue("Defaults", "VideoMode", "0");
        break;
    case VIDEOMODE_1024_768:
        SetEQClientIniValue("VideoMode", "Width", "1024");
        SetEQClientIniValue("VideoMode", "Height", "768");
        SetEQClientIniValue("Defaults", "VideoMode", "2");
        break;
    case VIDEOMODE_1280_1024:
        SetEQClientIniValue("VideoMode", "Width", "1280");
        SetEQClientIniValue("VideoMode", "Height", "1024");
        SetEQClientIniValue("Defaults", "VideoMode", "3");
        break;
    case VIDEOMODE_1600_1200:
        SetEQClientIniValue("VideoMode", "Width", "1600");
        SetEQClientIniValue("VideoMode", "Height", "1200");
        SetEQClientIniValue("Defaults", "VideoMode", "4");
        break;
    case VIDEOMODE_800_600:
    default:
        SetEQClientIniValue("VideoMode", "Width", "800");
        SetEQClientIniValue("VideoMode", "Height", "600");
        SetEQClientIniValue("Defaults", "VideoMode", "1");
        break;
    }
    SetEQClientIniValue("Defaults", "TextureQuality", _itoa(gameOptions[OPTION_TEXTURE_QUALITY], number, 10));   // 0x1006762c
    SetEQClientIniValue("Defaults", "TextureCache", gameOptions[OPTION_TEXTURE_CACHE] ? "TRUE" : "FALSE");   // 0x1006762c
}

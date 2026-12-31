#include "Options.h"

// 0x1001d3c0 -- reads from luclindefaults.txt which options are right for this much memory (in MB), and what each of them needs. Returns how many of
// the new models are advised at most. Mistakes of the DLL: without the file, or its line for this much memory, it sets only two options and returns
// 2, and 0x1001fc80 takes what stood on the stack for the others' recommendations; below 120 MB the keys for 64 MB are overwritten by those for 128
// MB
int __cdecl loadDefaultOptions(int memory, int *settings)
{
    char key[0x10];
    char numberKey[0x20];
    const wchar_t *text;
    int value;
    int limit;
    short i;

    memset(key, 0, sizeof(key));
    memset(numberKey, 0, sizeof(numberKey));
    if (memory < 120) {   // each limit is a little under the size in the next key
        strcpy(key, "[64MB]");
        strcpy(numberKey, "[64MB number]");
    }
    if (memory < 250) {
        strcpy(key, "[128MB]");
        strcpy(numberKey, "[128MB number]");
    } else if (memory < 380) {
        strcpy(key, "[256MB]");
        strcpy(numberKey, "[256MB number]");
    } else if (memory < 510) {
        strcpy(key, "[384MB]");
        strcpy(numberKey, "[384MB number]");
    } else {
        strcpy(key, "[512MB]");
        strcpy(numberKey, "[512MB number]");
    }
    ConfigFile reader(".\\luclindefaults.txt", 1);
    text = reader.getConfigText(key);
    if (text == 0) {
        settings[OPTION_HUMAN_MALE] = 0;
        settings[OPTION_TEXTURE_QUALITY] = TEXTURES_MEDIUM;
        return 2;
    }
    for (i = 0; i < OPTION_COUNT; i++) {
        value = text[i] - L'0';
        if (value < 0)
            value = 0;
        settings[i] = value;
    }
    limit = reader.getConfigValue(numberKey);
    soundMemory = reader.getConfigValue("[SOUND]");   // 0x10067974
    mipMapMemory = reader.getConfigValue("[MIPMAP]");   // 0x10067978
    baseMemory = reader.getConfigValue("[BASE]");   // 0x1006797c
    modelMemory[OPTION_HUMAN_MALE] = reader.getConfigValue("[HUM]");   // 0x100673ec
    modelAnimationMemory[OPTION_HUMAN_MALE] = reader.getConfigValue("[HUMA]");   // 0x100675a0
    modelMemory[OPTION_HUMAN_FEMALE] = reader.getConfigValue("[HUF]");   // 0x100673ec
    modelAnimationMemory[OPTION_HUMAN_FEMALE] = reader.getConfigValue("[HUFA]");   // 0x100675a0
    modelMemory[OPTION_BARBARIAN_MALE] = reader.getConfigValue("[BAM]");   // 0x100673ec
    modelAnimationMemory[OPTION_BARBARIAN_MALE] = reader.getConfigValue("[BAMA]");   // 0x100675a0
    modelMemory[OPTION_BARBARIAN_FEMALE] = reader.getConfigValue("[BAF]");   // 0x100673ec
    modelAnimationMemory[OPTION_BARBARIAN_FEMALE] = reader.getConfigValue("[BAFA]");   // 0x100675a0
    modelMemory[OPTION_ERUDITE_MALE] = reader.getConfigValue("[ERM]");   // 0x100673ec
    modelAnimationMemory[OPTION_ERUDITE_MALE] = reader.getConfigValue("[ERMA]");   // 0x100675a0
    modelMemory[OPTION_ERUDITE_FEMALE] = reader.getConfigValue("[ERF]");   // 0x100673ec
    modelAnimationMemory[OPTION_ERUDITE_FEMALE] = reader.getConfigValue("[ERFA]");   // 0x100675a0
    modelMemory[OPTION_WOOD_ELF_MALE] = reader.getConfigValue("[ELM]");   // 0x100673ec
    modelAnimationMemory[OPTION_WOOD_ELF_MALE] = reader.getConfigValue("[ELMA]");   // 0x100675a0
    modelMemory[OPTION_WOOD_ELF_FEMALE] = reader.getConfigValue("[ELF]");   // 0x100673ec
    modelAnimationMemory[OPTION_WOOD_ELF_FEMALE] = reader.getConfigValue("[ELFA]");   // 0x100675a0
    modelMemory[OPTION_HIGH_ELF_MALE] = reader.getConfigValue("[HIM]");   // 0x100673ec
    modelAnimationMemory[OPTION_HIGH_ELF_MALE] = reader.getConfigValue("[HIMA]");   // 0x100675a0
    modelMemory[OPTION_HIGH_ELF_FEMALE] = reader.getConfigValue("[HIF]");   // 0x100673ec
    modelAnimationMemory[OPTION_HIGH_ELF_FEMALE] = reader.getConfigValue("[HIFA]");   // 0x100675a0
    modelMemory[OPTION_DARK_ELF_MALE] = reader.getConfigValue("[DAM]");   // 0x100673ec
    modelAnimationMemory[OPTION_DARK_ELF_MALE] = reader.getConfigValue("[DAMA]");   // 0x100675a0
    modelMemory[OPTION_DARK_ELF_FEMALE] = reader.getConfigValue("[DAF]");   // 0x100673ec
    modelAnimationMemory[OPTION_DARK_ELF_FEMALE] = reader.getConfigValue("[DAFA]");   // 0x100675a0
    modelMemory[OPTION_HALF_ELF_MALE] = reader.getConfigValue("[HAM]");   // 0x100673ec
    modelAnimationMemory[OPTION_HALF_ELF_MALE] = reader.getConfigValue("[HAMA]");   // 0x100675a0
    modelMemory[OPTION_HALF_ELF_FEMALE] = reader.getConfigValue("[HAF]");   // 0x100673ec
    modelAnimationMemory[OPTION_HALF_ELF_FEMALE] = reader.getConfigValue("[HAFA]");   // 0x100675a0
    modelMemory[OPTION_DWARF_MALE] = reader.getConfigValue("[DWM]");   // 0x100673ec
    modelAnimationMemory[OPTION_DWARF_MALE] = reader.getConfigValue("[DWMA]");   // 0x100675a0
    modelMemory[OPTION_DWARF_FEMALE] = reader.getConfigValue("[DWF]");   // 0x100673ec
    modelAnimationMemory[OPTION_DWARF_FEMALE] = reader.getConfigValue("[DWFA]");   // 0x100675a0
    modelMemory[OPTION_TROLL_MALE] = reader.getConfigValue("[TRM]");   // 0x100673ec
    modelAnimationMemory[OPTION_TROLL_MALE] = reader.getConfigValue("[TRMA]");   // 0x100675a0
    modelMemory[OPTION_TROLL_FEMALE] = reader.getConfigValue("[TRF]");   // 0x100673ec
    modelAnimationMemory[OPTION_TROLL_FEMALE] = reader.getConfigValue("[TRFA]");   // 0x100675a0
    modelMemory[OPTION_OGRE_MALE] = reader.getConfigValue("[OGM]");   // 0x100673ec
    modelAnimationMemory[OPTION_OGRE_MALE] = reader.getConfigValue("[OGMA]");   // 0x100675a0
    modelMemory[OPTION_OGRE_FEMALE] = reader.getConfigValue("[OGF]");   // 0x100673ec
    modelAnimationMemory[OPTION_OGRE_FEMALE] = reader.getConfigValue("[OGFA]");   // 0x100675a0
    modelMemory[OPTION_HALFLING_MALE] = reader.getConfigValue("[HOM]");   // 0x100673ec
    modelAnimationMemory[OPTION_HALFLING_MALE] = reader.getConfigValue("[HOMA]");   // 0x100675a0
    modelMemory[OPTION_HALFLING_FEMALE] = reader.getConfigValue("[HOF]");   // 0x100673ec
    modelAnimationMemory[OPTION_HALFLING_FEMALE] = reader.getConfigValue("[HOFA]");   // 0x100675a0
    modelMemory[OPTION_GNOME_MALE] = reader.getConfigValue("[GNM]");   // 0x100673ec
    modelAnimationMemory[OPTION_GNOME_MALE] = reader.getConfigValue("[GNMA]");   // 0x100675a0
    modelMemory[OPTION_GNOME_FEMALE] = reader.getConfigValue("[GNF]");   // 0x100673ec
    modelAnimationMemory[OPTION_GNOME_FEMALE] = reader.getConfigValue("[GNFA]");   // 0x100675a0
    modelMemory[OPTION_IKSAR_MALE] = reader.getConfigValue("[IKM]");   // 0x100673ec
    modelAnimationMemory[OPTION_IKSAR_MALE] = reader.getConfigValue("[IKMA]");   // 0x100675a0
    modelMemory[OPTION_IKSAR_FEMALE] = reader.getConfigValue("[IKF]");   // 0x100673ec
    modelAnimationMemory[OPTION_IKSAR_FEMALE] = reader.getConfigValue("[IKFA]");   // 0x100675a0
    modelMemory[OPTION_ELEMENTALS] = reader.getConfigValue("[HORSE]");   // 0x100673ec
    modelAnimationMemory[OPTION_ELEMENTALS] = reader.getConfigValue("[HORSE]");   // 0x100675a0  the same key again: the DLL has no "[HORSEA]"
    modelMemory[OPTION_VAH_SHIR_MALE] = reader.getConfigValue("[KEM]");   // 0x100673ec
    modelAnimationMemory[OPTION_VAH_SHIR_MALE] = reader.getConfigValue("[KEMA]");   // 0x100675a0
    modelMemory[OPTION_VAH_SHIR_FEMALE] = reader.getConfigValue("[KEF]");   // 0x100673ec
    modelAnimationMemory[OPTION_VAH_SHIR_FEMALE] = reader.getConfigValue("[KEFA]");   // 0x100675a0
    return limit;
}

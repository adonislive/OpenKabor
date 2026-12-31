// 0x00548faf CEverQuest::initCustom
// Array indexing, not hand-walked pointers: c2 makes the induction variables itself, so the constant-base rebase declines
// and the counted loop lands on the primary walk, leaving the state store [esi+edx+0x7d0278] un-folded.
#include <string.h>  // strcpy (the real C runtime header)
#include "EQMisc.h"   // EQSOCIAL, g_Socials
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)


#include "StringTable.h"


#include "CEverQuest.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x007d0264[];   // 0x007d0264
extern "C" char g_0x007f69f8[];   // 0x007f69f8 (the block; uses below at offsets into it)
extern "C" char g_0x007f67f8[];   // 0x007f67f8 (the block; uses below at offsets into it)
void CEverQuest::initCustom()   // 0x00548faf
{
    int zero = 0;

    // Phase 1: index everything off constant bases, let c2 synthesize all IVs
    int group = 0;
    do {
        int social = 0;
        do {
            g_Socials[group * 12 + social].Name[0] = (char)zero;
            g_Socials[group * 12 + social].Color = (char)zero;
            char* socialTextPtr = g_Socials[group * 12 + social].Line[0];
            int textLineCounter = 5;
            do {
                *socialTextPtr = (char)zero;
                socialTextPtr += 0x100;
                textLineCounter--;
            } while (textLineCounter != 0);
            g_SocialDirty[group][social] = (char)zero;
            social++;
        } while (social < 12);
        group++;
    } while (group < 10);

    // Phase 2: index everything by page*10+slot, let c2 synthesize IVs
    int page = 0;
    do {
        int slot = 0;
        do {
            ((g_0x007f67f8 + 106))[(page * 10 + slot) * 4] = (char)zero;   // 0x007f6862; block + offset on purpose (measured): from its containing piece g_0x007f67fc this function's code changes
            *(short*)((g_0x007f67f8 + 108) + (page * 10 + slot) * 4) |= (short)0xffff;   // 0x007f6864; block + offset on purpose (measured): as its own symbol (g_0x007f6864) this function's code changes
            ((g_0x007f67f8 + 5))[page * 10 + slot] = (char)zero;   // 0x007f67fd; block + offset on purpose (measured): from its containing piece g_0x007f67fc this function's code changes
            slot++;
        } while (slot < 10);
        page++;
    } while (page < 10);

    // Phase 3: ability list (2 dwords) + keybinds (3 dwords)
    // g_DoAbilityList (short[4], 0x007D0264) and g_AbilityList (short[6], 0x007D026C) set to -1. Left on purpose (measured): g_AbilityList
    // by address; from their names (declared as their arrays) c2 interleaves the two inline fills differently. g_DoAbilityList by its definition's name (g_0x007d0264, below) measured the same; g_AbilityList by its definition's name changes the code (staged compare).
    memset((void*)g_0x007d0264, -1, 8);    // g_DoAbilityList; 0x007d0264
    memset((void*)0x7d026c, -1, 12);   // g_AbilityList

    // Phase 4: 12 social slots (0x7f69fa write hoisted into both branches -> emitted after cmp)
    if (g_Socials[0].Name[0] == (char)zero) {
        *(char*)(g_0x007f69f8 + 2) = (char)zero;   // 0x007f69fa
        strcpy(  // 0x005c63c0
            g_Socials[0].Name, (const char*)(int)g_pStringTable->getString(STR_AFK_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[0].Line[0], (const char*)(int)g_pStringTable->getString(STR_AFK_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[0].Color = (char)zero;
    } else {
        *(char*)(g_0x007f69f8 + 2) = (char)zero;   // 0x007f69fa
    }
    if (g_Socials[1].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[1].Name, (const char*)(int)g_pStringTable->getString(STR_ANON_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[1].Line[0], (const char*)(int)g_pStringTable->getString(STR_ANON_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[1].Color = (char)zero;
    }
    if (g_Socials[2].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[2].Name, (const char*)(int)g_pStringTable->getString(STR_SPLIT, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[2].Line[0], (const char*)(int)g_pStringTable->getString(STR_AUTOSPLIT, 0)); // 0x007f9490; 0x00550efe
        g_Socials[2].Color = (char)zero;
    }
    if (g_Socials[3].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[3].Name, (const char*)(int)g_pStringTable->getString(STR_BUG_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[3].Line[0], (const char*)(int)g_pStringTable->getString(STR_BUG_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[3].Color = (char)zero;
    }
    if (g_Socials[4].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[4].Name, (const char*)(int)g_pStringTable->getString(STR_CONSIDER_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[4].Line[0], (const char*)(int)g_pStringTable->getString(STR_CON, 0)); // 0x007f9490; 0x00550efe
        g_Socials[4].Color = (char)zero;
    }
    if (g_Socials[5].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[5].Name, (const char*)(int)g_pStringTable->getString(STR_DUEL_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[5].Line[0], (const char*)(int)g_pStringTable->getString(STR_DUEL_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[5].Color = (char)zero;
    }
    if (g_Socials[6].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[6].Name, (const char*)(int)g_pStringTable->getString(STR_FEEDBACK_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[6].Line[0], (const char*)(int)g_pStringTable->getString(STR_FEEDBACK_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[6].Color = (char)zero;
    }
    if (g_Socials[7].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[7].Name, (const char*)(int)g_pStringTable->getString(STR_HAIL_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[7].Line[0], (const char*)(int)g_pStringTable->getString(STR_HAIL_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[7].Color = (char)zero;
    }
    if (g_Socials[8].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[8].Name, (const char*)(int)g_pStringTable->getString(STR_PLAYED_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[8].Line[0], (const char*)(int)g_pStringTable->getString(STR_PLAYED_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[8].Color = (char)zero;
    }
    if (g_Socials[9].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[9].Name, (const char*)(int)g_pStringTable->getString(STR_TIME_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[9].Line[0], (const char*)(int)g_pStringTable->getString(STR_TIME_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[9].Color = (char)zero;
    }
    if (g_Socials[10].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[10].Name, (const char*)(int)g_pStringTable->getString(STR_GM_LIST, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[10].Line[0], (const char*)(int)g_pStringTable->getString(STR_WHO_ALL_GM, 0)); // 0x007f9490; 0x00550efe
        g_Socials[10].Color = (char)zero;
    }
    if (g_Socials[11].Name[0] == (char)zero) {
        strcpy(  // 0x005c63c0
            g_Socials[11].Name, (const char*)(int)g_pStringTable->getString(STR_WAVE_SOCIAL_NAME, 0)); // 0x007f9490; 0x00550efe
        strcpy(  // 0x005c63c0
            g_Socials[11].Line[0], (const char*)(int)g_pStringTable->getString(STR_WAVE_SOCIAL_LINE, 0)); // 0x007f9490; 0x00550efe
        g_Socials[11].Color = (char)zero;
    }
}


// 0x004fff53 setLOD
// /loadlod and /lod commands - toggles Level of Detail


#include "StringTable.h"


#include "CEverQuest.h"

#include "EQGfx_Dx8.h"   // s3dSetDynamicLOD

extern "C" void __cdecl setLOD(int enabled)   // 0x004fff53
{
    if (enabled) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_LEVEL_OF_DETAIL_ON, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        s3dSetDynamicLOD(1, 1.0f, 100.0f);   // 0x007f986c
    } else {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_LEVEL_OF_DETAIL_OFF, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        s3dSetDynamicLOD(0, 1.0f, 100.0f);   // 0x007f986c
    }
}

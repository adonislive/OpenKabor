#include "EQPlayer.h"
// 0x00520a70 EQPlayer_InitializeIDArray (PPC, in this slot; MMOBUGS EQClasses.h:5733; our earlier name memset_EQP_IDArray)
#include <string.h>  // memset (the real C runtime header)

void EQPlayer::InitializeIDArray()   // 0x00520a70
{
    ((void (__cdecl *)(int,int,int))memset)((int)g_EntityArray, 0, 0x4e20);  // 0x005c6810; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
}

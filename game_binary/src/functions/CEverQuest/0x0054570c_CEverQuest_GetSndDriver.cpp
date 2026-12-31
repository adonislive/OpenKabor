// 0x0054570c CEverQuest::GetSndDriver

#include "StringTable.h"

#include "CEverQuest.h"
void CEverQuest::GetSndDriver()   // 0x0054570c
{
    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_SOUND_CARD_INFO_WRITTEN_TO_ADRIVER, 0)), 4, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
}

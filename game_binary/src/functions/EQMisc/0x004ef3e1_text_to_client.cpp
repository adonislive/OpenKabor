#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x004ef3e1 text_to_client
#include "CEverQuest.h"
void __cdecl text_to_client(EQ_Character* entity, char* msg, int color) {   // 0x004ef3e1 (Mac's and PPC's EQ_Character*; ours was void*)
    g_pEverQuest->dsp_chat(msg, color, 1); // 0x00537f99
}

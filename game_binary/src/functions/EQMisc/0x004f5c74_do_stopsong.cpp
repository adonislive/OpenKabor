#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQMisc.h"

// 0x004f5c74 /stopsong
#include "EQ_Character.h"
class EQPlayer;   // Mac / PPC parameter type of do_stopsong
// 0x004f5c74
void do_stopsong(EQPlayer* entity, char*) {
    EQ_PC* chr = g_pCharInfo;
    if ((char)(chr)->Class == CLASS_BARD) { chr->StopSpellCast2(0); } // 0x004cb4e8
}

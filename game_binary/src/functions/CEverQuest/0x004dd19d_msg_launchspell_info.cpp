#include "CDisplay.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "CCastSpellWnd.h"
#include "CSpellBookWnd.h"
#include "AltAdvManager.h"
// 0x004dd19d msg_launchspell_info  __cdecl(int actionType, int spellSlot, int spellId)
// switch dispatch; decrement uses (g>0); is_new_ui!=0 -> window call (fall-through), else classic UI.

extern "C" unsigned char g_0x008092d8;   // is_new_ui
#include "EQ_Main.h"

extern "C" bool __cdecl IsValidSpellIndex(int spellId);                      // 0x004d79ea; IsValidSpellIndex
extern "C" void __cdecl orderedStringExpansion(char* buf, const char* tmpl, char** args, int len, int x); // 0x004f7ea2; orderedStringExpansion


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI

int __cdecl msg_launchspell_info(int actionType, int spellSlot, int spellId)   // 0x004dd19d
{
    char  messageBuffer[1024];
    char* spellName[4];
    EQ_Spell* spellDataPtr;

    switch (actionType) {
    case -1:
        if (g_WaitingForServerAck > 0) g_WaitingForServerAck = g_WaitingForServerAck - 1;
        else g_WaitingForServerAck = 0;
        break;
    case 0:
        if (g_WaitingForServerAck > 0) g_WaitingForServerAck = g_WaitingForServerAck - 1;
        else g_WaitingForServerAck = 0;
        if (g_bNewUI != 0) {
            g_pSpellBookWnd->FinishScribing(spellSlot, spellId); // 0x0043501f
        } else {
            g_pCharInfo->SpellBook[spellSlot] = (short)spellId;
            if (spellId < 0 || spellId >= 0xfa0)
                spellDataPtr = g_pSpellManager->DefaultSpell;
            else
                spellDataPtr = g_pSpellManager->Spells[spellId];
            spellName[0] = spellDataPtr->Name;
            orderedStringExpansion(messageBuffer,   // 0x004f7ea2
                         g_pStringTable->getString(STR_YOU_HAVE_FINISHED_SCRIBING, 0), // 0x007f9490; 0x00550efe
                         spellName, -1, 0);
            g_pEverQuest->dsp_chat(messageBuffer, 0x108, 1); // 0x00537f99
            g_pEQMain->CursorObject = 0;
            g_pEQMain->NeedsRedraw = 1;
        }
        break;
    case 1:
        if (g_WaitingForServerAck > 0) g_WaitingForServerAck = g_WaitingForServerAck - 1;
        else g_WaitingForServerAck = 0;
        if (g_bNewUI != 0) {
            g_pSpellBookWnd->FinishMemorizing(spellSlot, spellId); // 0x00434b38
        } else {
            g_pCharInfo->MemorizedSpell[spellSlot] = (short)spellId;
            if (spellId < 0 || spellId >= 0xfa0)
                spellDataPtr = g_pSpellManager->DefaultSpell;
            else
                spellDataPtr = g_pSpellManager->Spells[spellId];
            spellName[0] = spellDataPtr->Name;
            orderedStringExpansion(messageBuffer,   // 0x004f7ea2
                         g_pStringTable->getString(STR_YOU_HAVE_FINISHED_MEMORIZING, 0), // 0x007f9490; 0x00550efe
                         spellName, -1, 0);
            g_pEverQuest->dsp_chat(messageBuffer, 0x108, 1); // 0x00537f99
            if (spellId < 0 || spellId >= 0xfa0)
                spellDataPtr = g_pSpellManager->DefaultSpell;
            else
                spellDataPtr = g_pSpellManager->Spells[spellId];
            g_pSelf->ActorInfo->RecastTimeout[spellSlot] =
                g_pDisplay->GameTimeMs + 0x3e8 + spellDataPtr->RecastTime;
            g_pEQMain->SpellGemState[spellSlot] = 4;
            g_pEQMain->CursorObject = 0;
            g_pEQMain->CastingGem = (short)0xffff;
            g_pEQMain->NeedsRedraw = 1;
        }
        break;
    case 2:
        if (g_WaitingForServerAck > 0) g_WaitingForServerAck = g_WaitingForServerAck - 1;
        else g_WaitingForServerAck = 0;
        if (g_bNewUI != 0) {
            g_pCastSpellWnd->ForgetMemorizedSpell(spellSlot); // 0x0040a662
        } else {
            g_pEQMain->SpellGemState[spellSlot] = 1;
            g_pEQMain->CastingGem = (short)spellSlot;
            g_pEQMain->NeedsRedraw = 1;
        }
        break;
    case 3:
        if (g_pSelf != 0 && (spellSlot < 8 || spellSlot == 9)) {
            if (IsValidSpellIndex(spellId)) {   // 0x004d79ea
                if (spellId < 0 || spellId >= 0xfa0)
                    spellDataPtr = g_pSpellManager->DefaultSpell;
                else
                    spellDataPtr = g_pSpellManager->Spells[spellId];
                if (spellDataPtr != 0) {
                    int baseRecastTime = spellDataPtr->RecastTime;
                    if (spellSlot == 9)
                        baseRecastTime = g_pAltAdvManager->CalculateLoHHarmTouchReuseTimer(g_pCharInfo, baseRecastTime); // 0x004b7952
                    g_pSelf->ActorInfo->RecastTimeout[spellSlot] =
                        g_pDisplay->GameTimeMs + baseRecastTime;
                    if (spellSlot < 8) {
                        g_pSelf->ActorInfo->CastingSpellGemNumber |= 0xff;
                        if ((char)g_pCharInfo->Class == CLASS_BARD)
                            g_pSelf->ActorInfo->FizzleTimeout =
                                g_pDisplay->GameTimeMs;
                        else
                            g_pSelf->ActorInfo->FizzleTimeout =
                                g_pDisplay->GameTimeMs + spellDataPtr->FizzleTime;
                    }
                }
            }
        }
        break;
    }
    return 1;
}

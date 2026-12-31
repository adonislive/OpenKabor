#include "EQ_Spell.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "SpellManager.h"
#include "EQPlayer.h"
extern "C" unsigned char g_0x007ce458[];   // container of the data around 0x007ce458
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x004cb510 EQ_Character_StopSpellCast

extern "C" int g_0x007d0258;   // g_characterStatusEffect
extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (take address)
extern "C" char  g_0x00798560;   // passed_solo (EQMisc.h)

extern "C" bool  IsValidSpellIndex(int idx);                       // 0x004d79ea; IsValidSpellIndex (cdecl)
extern "C" void  send_message(void*, int, char*, int, int);   // 0x0054e51a; send_message/OpCode (cdecl)


#include "StringTable.h"

#include "CEverQuest.h"

struct SpellTextPacket {   // message 0x41D3: Packets.h's spellTextMsg with room for the text (spellTextMsg's text is variable-length); spellTextMsg's field names
    short spawn_id;
    char  text[514];
};

#include "EQ_Character.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_filter_bardsongs
// 0x004cb510

void EQ_Character::StopSpellCast(char showInterruptMessage, short spellId)
{
    int isBardSpell = 1;
    char chatMessage[128];
    char interruptMessage[128];
    SpellTextPacket pkt;

    EQ_Spell* spellData;

    if (SpawnInfo == 0) return;
    if ((int)SpawnInfo->ActorInfo == 0) return;

    int spellIndex = spellId;
    if (IsValidSpellIndex(spellIndex)) {   // 0x004d79ea
        if (spellIndex < 0 || spellIndex >= 4000)
            spellData = g_pSpellManager->DefaultSpell;
        else
            spellData = g_pSpellManager->Spells[spellIndex];
    } else {
        spellData = 0;
    }

    if (BardCastBard(spellData, Class) == 0) {
        isBardSpell = 0;
        if (g_WaitingForNPC > 0) g_WaitingForNPC = g_WaitingForNPC - 1;
        else g_WaitingForNPC = 0;
        if (g_WaitingForServerAck > 0) g_WaitingForServerAck = g_WaitingForServerAck - 1;
        else g_WaitingForServerAck = 0;
        if (Class == CLASS_BARD) {
            EQPMInfo* q = SpawnInfo->ActorInfo;
            if ((int)(q)->CastingSpellCastTime != 0) {
                q->CastingSpellId |= 0xffff;
                SpawnInfo->ActorInfo->CastingSpellGemNumber = 0;
            }
            SpawnInfo->ActorInfo->CastingTimeout = 0;
            SpawnInfo->ActorInfo->CastingSpellCastTime = 0;
            return;
        }
    }

    if (spellData != 0) {
        if (showInterruptMessage == 0 && passed_solo == 0 && passed_tutorial == 0) {
            send_message(&g_world, OP_ManaChange, 0, 0, 1);   // 0x0054e51a
        }
        (*(short*)((unsigned char*)&g_0x007ce458 + 0x2)) |= 0xffff;   // was g_0x007ce45a, left by address on purpose: written only (CastSpell stores the casting spell's SpellType, StopSpellCast and StartWorldDisplay reset it); nothing in our code reads it, so it has no name
        SpawnInfo->ActorInfo->CastingSpellId |= 0xffff;
        SpawnInfo->ActorInfo->CastingSpellGemNumber = 0;
        SpawnInfo->ActorInfo->CastingTimeout = 0;
        if (isBardSpell) {
            short* memSpell = &MemorizedSpell[0];
            int gem = 0;
            do {
                if (IsValidSpellIndex((int)*memSpell)) {   // 0x004d79ea
                    int t = *memSpell;
                    EQ_Spell* dp;
                    if (t < 0 || t >= 4000)
                        dp = g_pSpellManager->DefaultSpell;
                    else
                        dp = g_pSpellManager->Spells[t];
                    if (dp == 0 || (unsigned int)dp->RecastTime <= 0)
                        SpawnInfo->ActorInfo->RecastTimeout[gem] = 0;
                } else {
                    SpawnInfo->ActorInfo->RecastTimeout[gem] = 0;
                }
                memSpell++;
                gem++;
            } while (gem < 8);
            SpawnInfo->ActorInfo->FizzleTimeout = 0;
            char* songMsg;
            if (showInterruptMessage == 1)
                songMsg = g_pStringTable->getString(STR_SONG_ENDS_ABRUPTLY, 0); // 0x007f9490; 0x00550efe
            else
                songMsg = g_pStringTable->getString(STR_SONG_ENDS, 0); // 0x007f9490; 0x00550efe
            sprintf(chatMessage, songMsg);  // 0x005c5f6c
            if (g_filter_bardsongs != 3)
                g_pEverQuest->dsp_chat(chatMessage, 0x108, 1); // 0x00537f99
        } else if (showInterruptMessage == 1) {
            sprintf(interruptMessage,  // 0x005c5f6c
                g_pStringTable->getString(STR_INTERRUPT_SPELL_OTHER, 0), // 0x007f9490; 0x00550efe
                g_pEverQuest->stripName(Name)); // 0x00537e4b
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_INTERRUPT_SPELL, 0), 0x121, 1); // 0x007f9490; 0x00550efe
            strcpy(pkt.text, interruptMessage);  // 0x005c63c0
            pkt.spawn_id = (short)g_pSelf->SpawnId;
            int msgLen = strlen(pkt.text);  // 0x005c69d0
            send_message(&g_world, OP_SpellTextMessage, (char*)&pkt, msgLen + 6, 1);   // 0x0054e51a
        }
    }
}

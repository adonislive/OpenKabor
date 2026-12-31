#include "CAAWnd.h"
#include "Packets.h"   // aaList, message 0x4215
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004e33eb msg_update_alt_abils
// PPC names it, msg_update_alt_abils(connection_t*, unsigned long, char*, unsigned long): PPC's names run in our code's
// order, reversed, and this one sits between msg_handle_bazaar 0x004e34b4 and msg_change_form 0x004e33c0. Ours was
// msg_respond_aa, the message's name (0x4215, RespondAA); PPC's says what it does: it sets each ability and its
// Trainable flag, then updates the AA window.
// v2: fix is_new_ui address, use thiscall for CAAWnd::Update

extern "C" unsigned char g_0x008092d8;  // is_new_ui (BOOL/byte)

struct connection_t;   // rdplib.h
void __cdecl msg_update_alt_abils(connection_t* connection, unsigned long opcode, char* data, unsigned long dataLen)   // 0x004e33eb; message 0x4215
{
    aaList* msg = (aaList*)data;   // the message's record
    if (g_pCharInfo == 0) goto check_ui;
    if (g_pCharInfo->SpawnInfo == 0) goto check_ui;
    if ((int)((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo == 0) goto check_ui;

    {
        int i = 0;
        do {
            unsigned char* dst = (unsigned char*)((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo;
            ((EQPMInfo*)dst)->AltAdvAbilities[i] = msg->ability[i];
            if (g_pAltAdvManager->CanTrainAbility(g_pCharInfo, i)) { // 0x004b812a
                g_pAltAdvManager->Abilities[(short)i]->Trainable = 1;
            }
            i++;
        } while (i < 0xe3);
    }

check_ui:
    if (g_bNewUI != 0) {
        CAAWnd* w = g_pAAWnd;
        if (w != 0) {
            w->Update();
        }
    }
}

#include "EqSoundManager.h"
#include "Packets.h"   // req_guildmaster, message 0x409C; eq_exception, 0x4148 out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
extern int g_0x0063beb0; // oldScreenMode
#include "CTrainWnd.h"
// 0x004de70a msg_req_guildmaster

#include "CDisplay.h"
#include "EQ_PC.h"
#include "EQ_Main.h"
#include "EQMisc.h"   // g_ScreenMode

extern "C" {
    EQPlayer* g_EntityArray[];     // 0x0078c47c; EQP_IDArray
    // each "extern" line below that names a data file is defined there
    extern unsigned char g_0x008092d8;       // is_new_ui (CEverQuest_data.cpp)
    extern int g_0x007d0258;       // g_characterStatusEffect (CEverQuest_data.cpp)
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)
#pragma bss_seg(".datz$0063d5f4")
extern "C" { CTrainWnd* g_0x0063d5f4; }   // 0x0063d5f4 zero-fill: placed by its section name
#pragma bss_seg()

    void __cdecl send_message(int world, int opcode, char* data, int len, int flag);  // 0x0054e51a
    int  __cdecl checkLang(EQ_PC* charInfo, int index);  // 0x004ef555
}

void __cdecl msg_req_guildmaster(unsigned char messageType, unsigned char opCode, req_guildmaster* msg)   // 0x004de70a; message 0x409C
{
    int zero = 0;
    req_guildmaster* req = msg;
    unsigned short guildmasterId = req->guildmaster;
    EQPlayer* targetEntity;
    if (guildmasterId > 0 && guildmasterId < 5000)
        targetEntity = g_EntityArray[guildmasterId];
    else
        targetEntity = (EQPlayer*)zero;
    if (targetEntity == (EQPlayer*)zero)
        return;

    eq_exception errorPacket;

    if (g_bNewUI != 0) {
        if (req->ok == 0) {
            int hp;
            if (g_WaitingForNPC > zero)
                hp = g_WaitingForNPC - 1;
            else
                hp = zero;
            g_WaitingForNPC = hp;
            if (hp != zero) {
                errorPacket.oldNum = 0xfffffffc;
                errorPacket.newNum = hp;
                errorPacket.msg = 9;
                send_message((int)&g_world, OP_ClientError, (char*)&errorPacket, 0x5c, 1);   // 0x0054e51a
            }
            g_WaitingForNPC = zero;
            return;
        }
        if (g_pTrainWnd == 0) {   // 0x0063d5f4
            g_pGMSpawn = targetEntity;
            return;
        }
        g_pGMSpawn = targetEntity;
        g_pTrainWnd->SetGMData(req->skill,   // 0x0063d5f4; 0x0043ad3d
                                   req->lang,
                                   req->greed);
        g_pTrainWnd->Activate(); // 0x0063d5f4; 0x0043a210
        return;
    }

    if (g_pGMSpawn != 0)
        return;
    if (g_pEQMain == 0)
        return;
    if (req->ok == 0) {
        int hp;
        if (g_WaitingForNPC > zero)
            hp = g_WaitingForNPC - 1;
        else
            hp = zero;
        g_WaitingForNPC = hp;
        if (hp != zero) {
            errorPacket.oldNum = 0xfffffffc;
            errorPacket.newNum = hp;
            errorPacket.msg = 9;
            send_message((int)&g_world, OP_ClientError, (char*)&errorPacket, 0x5c, 1);   // 0x0054e51a
        }
        g_WaitingForNPC = zero;
        goto L_end;
    }

    {
    g_pEqSoundManager->SetMusicSelection(7, 1); // 0x004d54c1
    if (g_ScreenMode == 2) {
        g_0x0063beb0 = 2;
        g_ScreenMode = 1;
        if (g_pEQMain != 0)
            g_pEQMain->NeedsRedraw = 1;
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
    }
    g_pGMSpawn = targetEntity;
    g_pEQMain->PriceRate = req->greed;
    g_pEQMain->PreviousScreen = g_pEQMain->CurrentScreen;
    g_pEQMain->Deactivate();   // vtable slot 2
    int language;
    short skillVal;
    int arrayBase = 0x63e7e;
    int loopIndex = 0;
    g_pEQMain->CurrentScreen = 6;
    do {
        g_pEQMain->GmTeachableSkills[loopIndex] = -1;
        g_pEQMain->GuildmasterSkills[loopIndex] = 0;
        loopIndex++;
    } while (loopIndex < 0x64);
    int languageSlot = 0;
    do {
        g_pEQMain->GuildmasterLanguages[languageSlot] = 0;
        languageSlot++;
    } while (languageSlot < 0x20);
    int count = 0;
    languageSlot = 0;
    int slotIdx = 0;
    do {
        if (languageSlot == 0x48) goto L_next;
        {
            skillVal = req->skill[languageSlot];
            if (skillVal > 0xfc) goto L_byte;
            if (skillVal <= 0) goto L_byte;
            if (g_pCharInfo->Skills[languageSlot] == 0xff) goto L_byte;
            if (languageSlot == 0x21) goto L_byte;
            if (languageSlot == 0xf) goto L_byte;
            count = count + 1;
            g_pEQMain->GmTeachableSkills[slotIdx] = (short)languageSlot;
            slotIdx = slotIdx + 1;
        }
L_byte:
        g_pEQMain->GuildmasterSkills[languageSlot] = (char)req->skill[languageSlot];
L_next:
        languageSlot++;
    } while (languageSlot < 0x4a);
    language = 0;
    int langIdx = count;
    do {
        int hasLanguage = checkLang(g_pCharInfo, language);   // 0x004ef555
        if (hasLanguage == 0)
            req->lang[language] &= (char)hasLanguage;
        if (req->lang[language] > 0) {
            count = count + 1;
            g_pEQMain->GmTeachableSkills[langIdx] = (short)(language + 100);
            langIdx = langIdx + 1;
        }
        g_pEQMain->GuildmasterLanguages[language] = (char)req->lang[language];
        language++;
    } while (language < 0x18);
    g_pEQMain->GmTeachableCount = count;
    g_pEQMain->Activate();   // vtable slot 1
    }
L_end: ;
}

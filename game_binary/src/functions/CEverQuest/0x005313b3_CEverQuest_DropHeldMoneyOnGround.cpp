#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "Packets.h"   // the constants this file now names
#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
// 0x005313b3 CEverQuest::DropHeldMoneyOnGround(int)
// member fn (ECX=this), RET 4 (1 stack param), SEH (__EH_prolog from new EQMoneyList w/ dtor)
#include "EQMoneyList.h"

#include "CDisplay.h"
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int   strcpy(char* dst, const char* src);              // 0x005c63c0
extern "C" int   sprintf(char* buf, const char* fmt, ...);        // 0x005c5f6c
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
extern "C" void  send_message(void* world, int op, void* buf, int len, int flag);  // 0x0054e51a; send_message





#pragma optimize("y", off)
#include "CEverQuest.h"
extern "C" char strings_IsNotInAGuild[];   // 0x00612668 (the block; uses below at offsets into it)
void CEverQuest::DropHeldMoneyOnGround(int p1)   // 0x005313b3
{
    EQMoneyList* money = new EQMoneyList;  // EQMoneyList ctor 0x0050394e

    money->posX = g_pSelf->Y;
    money->posY = g_pSelf->X;
    money->posZ = g_pSelf->Z;
    money->platinum = 0;
    money->gold = 0;
    money->silver = 0;
    money->copper = 0;

    if (g_pDisplay->CursorMoneyType == 1 && g_pCharInfo->CursorPlatinum > 0) money->platinum = g_pCharInfo->CursorPlatinum;
    else if (g_pDisplay->CursorMoneyType == 2 && g_pCharInfo->CursorGold > 0) money->gold = g_pCharInfo->CursorGold;
    else if (g_pDisplay->CursorMoneyType == 3 && g_pCharInfo->CursorSilver > 0) money->silver = g_pCharInfo->CursorSilver;
    else if (g_pDisplay->CursorMoneyType == 4 && g_pCharInfo->CursorCopper > 0) money->copper = g_pCharInfo->CursorCopper;

    money->totalCoins = money->platinum + money->gold + money->silver + money->copper;

    char msgbuf[256];
    if (money->platinum > 0) {
        strcpy(money->actorDefName, strings_IsNotInAGuild + 548);   // 0x0061288c
        sprintf(msgbuf, strings_IsNotInAGuild + 504, money->platinum);   // 0x00612860
    } else if (money->gold > 0) {
        strcpy(money->actorDefName, strings_IsNotInAGuild + 488);   // 0x00612850
        sprintf(msgbuf, strings_IsNotInAGuild + 448, money->gold);   // 0x00612828
    } else if (money->silver > 0) {
        strcpy(money->actorDefName, strings_IsNotInAGuild + 432);   // 0x00612818
        sprintf(msgbuf, strings_IsNotInAGuild + 388, money->silver);   // 0x006127ec
    } else if (money->copper > 0) {
        strcpy(money->actorDefName, strings_IsNotInAGuild + 372);   // 0x006127dc
        sprintf(msgbuf, strings_IsNotInAGuild + 328, money->copper);   // 0x006127b0
    } else {
        strcpy(money->actorDefName, strings_IsNotInAGuild + 548);   // 0x0061288c
        sprintf(msgbuf, strings_IsNotInAGuild + 288);   // 0x00612788
    }

    money->actorInstance = ((g_pDisplay)->*(int (CDisplay::*)(const char*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(money->actorDefName,   // 0x004b0120 (the caller's float arguments kept)
        money->posX, money->posY, money->posZ, money->heading, money->pitch, 0.0f, 1, 1);

    g_pCharInfo->CursorPlatinum = 0;
    g_pCharInfo->CursorGold = 0;
    g_pCharInfo->CursorSilver = 0;
    g_pCharInfo->CursorCopper = 0;

    if (passed_solo == 0 && passed_tutorial == 0) {
        EQTRACE(strings_IsNotInAGuild + 252, money->platinum);   // 0x00402314; 0x00612764
        send_message((void*)&g_world, OP_DropCoins, money, 0x70, 1);   // 0x0054e51a
    }

    delete money;  // ~EQMoneyList 0x005039c6

    if (p1 != 0)
        dsp_chat(msgbuf, 0xf, 1);

    g_pDisplay->CursorMoneyType = 0;
}
#pragma optimize("y", on)

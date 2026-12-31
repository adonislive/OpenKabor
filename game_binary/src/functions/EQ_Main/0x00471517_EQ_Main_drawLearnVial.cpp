#include "CDisplay.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x00471517 EQ_Main_drawLearnVial
// thiscall, this=ESI, void return

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char* g_0x0079597c;       // vial CImage

extern "C" void __cdecl send_message(int world, int opcode, void* buf, int size, int last);   // 0x0054e51a
extern "C" __declspec(dllimport) int __stdcall SetRect(void* rect, int left, int top, int right, int bottom);  // 0x005e32b0 SetRect
extern int g_0x0063b36c;         // last draw time
extern "C" int g_0x007d0254;  // action in progress counter

#include "EQ_Main.h"
#include "EQMisc.h"   // g_WaitingForServerAck
struct CImage_lv {
};



void EQ_Main::drawLearnVial()   // 0x00471517
{
    short slot = LearningSpellId;
    if (slot == -1)
        return;

    int spellData = slot;
    EQ_Spell* spell;
    if (spellData < 0 || spellData >= 4000)
        spell = g_pSpellManager->DefaultSpell;
    else
        spell = g_pSpellManager->Spells[spellData];

    short memTime = ((unsigned short)spell->ClassLevel[g_pCharInfo->Class]
                   - (unsigned short)g_pCharInfo->Level + 5) * 100;
    if (memTime < 100)
        memTime = 100;

    int timer = g_pDisplay->GameTimeMs;
    if ((unsigned int)(timer - g_0x0063b36c) > (unsigned int)(int)memTime) {
        g_0x0063b36c = timer;
        LearnCountdown -= 1;
    }

    short countdown = LearnCountdown;
    if (countdown == 0) {
        g_WaitingForServerAck++;
        launchSpellInfo mem;   // message 0x4182
        mem.type = 0;
        mem.slot = LearnSlot;
        mem.spell = LearningSpellId;
        send_message((int)&g_world, OP_MemorizeSpell, &mem, sizeof(mem), 1);   // 0x0054e51a
        LearnCountdown = 0;
        LearningSpellId = -1;
        Unknown6327C = 0;
        g_0x0063b36c = 0;
        LearnSlot = -1;
    } else {
        SetRect(g_0x0079597c + 4, 0xc, 0x143, countdown + 0xc, 0x14d); // 0x005e32b0
        int idx = CurrentScreen;
        int* imgData = ScreenRects[idx][385];
        ((EQ_Image*)(((CImage_lv*)g_0x0079597c)))->draw((tagRECT*)(imgData), 1);
    }
}

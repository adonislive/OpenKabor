#include "EQ_Bag.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Requestor.h"
#include "EQ_Book.h"
#include "EQ_ItemData.h"
#include "EqSoundManager.h"
// Left on purpose (measured): the (int)g_pDisplay->GameTimeMs reads in this function keep the game time signed, as this
// function's code has it: CDisplay.h types GameTimeMs unsigned int (its other readers), and read unsigned this function compiles differently.
#include "CDisplay.h"
#include "EQ_Item.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
// CharInfo cosmetic pass: the character reads are fields -- g_pCharInfo->X. Four sites keep the int arithmetic
// g_0x007f94e8 + 0xNNN (the cursor-slot read passed to build_token_string_PARAM 0x2f12, the SpellBook[300 + ACH] test, the two bank-slot
// reads for action codes 0xAA..0xB1): the field form changes bytes there (measured), so their offset is the constant EQ_OFFSET(cls, field).
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
extern "C" unsigned char g_0x00798570[];   // container of the data around 0x00798570
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
extern "C" unsigned char g_0x007f6b64[];   // container of the data around 0x007f6b64
extern "C" unsigned char g_0x007f6868[];   // container of the data around 0x007f6868
extern "C" unsigned char g_0x007f64f8[];   // container of the data around 0x007f64f8
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x007f66f8[];   // container of the data around 0x007f66f8
#include <string.h>  // strlen, strcpy, strcmp, memcpy, _stricmp (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // _itoa (the real C runtime header)
extern int g_0x00605438; // best guess: CurrentSocial
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
extern int g_0x00798624; // best guess: g_rightClickProcessed
extern int g_0x00798628;
extern int g_0x007989e4; // best guess: g_trackingUpdateTimer
extern int g_0x007989e8; // best guess: g_trackingTimeout
extern int g_0x007989ec; // best guess: g_lastTrackingUpdateTime
extern int g_0x00798a2c[];
extern int g_0x00798ad0; // best guess: AnonBoolean
extern int g_0x00798ad4; // best guess: g_shadowsEnabled
extern int g_0x00798ad8; // best guess: g_textureQuality
extern int g_0x00798adc; // best guess: g_useMipMapping
extern int g_0x00798ae0;
extern int g_0x00798ae4; // best guess: g_particleDetailLevel
extern int g_0x00798ae8; // best guess: LevelofDetail
extern int g_0x00798aec; // best guess: g_distortionEffectsEnabled
extern int g_0x00798af0; // best guess: g_targetWindowStyle
extern int g_0x00798af8; // best guess: ShowNPCNamesGUIButtonBoolean
extern int g_0x00798b0c; // best guess: cam_mod_current_sensitivity
extern int g_0x00798b10; // best guess: g_useTrilinearFiltering
extern int g_0x00798b14; // best guess: g_useAnisotropicFiltering
extern int g_0x00798b18; // best guess: g_useVertexShaders
extern int g_0x00798b1c; // best guess: g_usePixelShaders
extern int g_0x00799738; // best guess: KeyMods
extern int g_0x00799784; // best guess: g_campExitCode
extern int g_0x007cf264; // best guess: g_videoMode
// Left on purpose (measured): g_0x007d0074[v] is g_DoAbilityList[v - 0xF8] (v 0xF8 to 0xFB), read through this biased
// symbol inside g_IgnoreList (0x007D0264 - 0xF8 * 2). Either list alone reads by name with the same code, but with both
// g_AbilityList[a - 0xF0] (below) and g_DoAbilityList[v - 0xF8] read by name, c2 picks another register for a short read at +0xB2
// (18 bytes differ), also with this declaration kept or the two list declarations moved here.
extern short g_0x007d0074[];   // g_DoAbilityList biased by 0xF8
extern "C" int g_0x007d0254;  // best guess: g_actionInProgress
extern int g_0x00809434; // best guess: inputTextLength
extern int g_0x00809438; // best guess: inputTextPointer
#include "EQ_Main.h"
#include "EQWorldData.h"
// 0x00476f70 EQ_Main_ProcessButton - dense switch dispatcher monster
// member fn, ECX=this=ESI, RET 8, params (short buttonId, short actionCode)
// EBX=zero cache, EDI=const-2 cache (early). 4 inline switch jump-tables.
// STATUS: pre-switch dispatch region (0x476f70-0x4774ef) translated.
//         switch bodies (0x4774f6+ .. 0x47d97a) are STUBBED -> goto far labels.
//         bytes stay ~0% until full body present (whole-fn regalloc). Multi-session.

#include "EQPlayer.h"
#define G798628L (*(int*)0x00798628)   // literal-address reads (mint no web); left on purpose (measured): as (g_0x00798628) ProcessButton is 173 bytes shorter
#define ACH (*(short*)((char*)pbid + 4))
#define ACW (*(int*)((char*)pbid + 4))
#define ACB (*(char*)((char*)pbid + 4))
extern "C" int g_0x007d0258;
extern "C" char  g_0x00798734;
extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World object (pass &)

extern "C" int   g_0x00798b04;
extern "C" int   g_0x00798afc;
extern "C" int   g_0x00798b00;
extern "C" char  g_0x0079856c;
#include "EQMisc.h"   // EQSOCIAL, g_Socials; EqGetTime 0x004f35e0
extern "C" char  g_0x007cd844;
extern "C" short g_0x007d0264[4];
extern "C" char  g_0x007f67f8;
extern "C" char  g_0x007f62f8[];
extern "C" char  g_0x007f62e8[];
extern "C" short g_0x007d026c[6];
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration; 0x0054050c
extern "C" char  g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" char  g_0x0062ffe0[];
extern "C" char  g_0x007985e8;
extern "C" int   g_0x00798b28;
extern "C" float g_0x005e6208;
extern "C" float g_0x00799660;
// g_0x005e6204: read as 0.1f (data placement: the literal sits at 0x005e6204)
extern "C" char  g_0x005fb6b4[];
extern "C" void __cdecl setLOD(int lod);                           // 0x004fff53; setLOD
extern "C" __declspec(dllimport) int __stdcall
    WritePrivateProfileStringA(const char*, const char*, const char*, const char*);
extern "C" double g_0x005e7950;
// g_0x005e6200: read as the literal 0.01f (data placement: the literal sits at 0x005e6200)
extern "C" float g_0x00798acc;
extern "C" void __cdecl do_fastdrop(EQPlayer* charInfo, char* text);   // 0x004f9222

#include "EQ_Overlay.h"

extern "C" char* g_0x007f950c;
void __cdecl AutoInventory(EQ_PC* charInfo, EQ_Item** cursorPtr, short contextData);   // definer's C++ declaration; 0x004f0eeb
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
#include "EQBBoard.h"   // g_pBBoardList
extern "C" EQBBoard* g_0x007f94b0;
extern "C" void* __cdecl memset(void* d, int c, unsigned int n);
#include "EQ_HSlider.h"
#include "EQ_HSlider2.h"
struct EQBBoard_l {   // definer's declaration (0x0049c1c7_EQBBoard__EQBBoard.cpp)
    ~EQBBoard_l();   // 0x0049c1c7
};
struct BBPost_pb {              // @ [ebp-0x5e4]; message 0x410C: Packets.h's dopostMsg with room for a 0x400-byte body
                                // (dopostMsg's body is variable-length, so it can't be the local); dopostMsg's field names
    short source;               // 0x00
    char  time[0x10];           // 0x02
    char  author[0x40];         // 0x12
    unsigned short language;    // 0x52
    char  subject[0x40];        // 0x54
    short type;                 // 0x94
    char  body[0x400];          // 0x96
};
void __cdecl doSort(short sortCriterion);   // definer's C++ declaration; 0x0054e5de
extern "C" __declspec(dllimport) int __stdcall CopyRect(void* dst, const void* src);
#include "SkillManager.h"
extern "C" char  g_0x00806154[];
union  NBuf_pb  { char s[0x20]; int align_; };
#include "Packets.h"
extern "C" loot_msg g_0x0063b358;
#include "EQ_Equipment.h"
#include "EQ_Container.h"
// 4B @ [ebp-0x60]: message 0x40DA (trade accepted) is Packets.h's _readyTrade (PPC's name, Mac's table; band2.m4a below), read by msg_ready_trade 0x004e75e4


#include "StringTable.h"
   // getString
// 0x7f69f6 physically sits INSIDE the 0x7f6542 table at +0x4b4.  In the three
// ladders that STORE through that table the original re-reads the class index
// after every store (movsx byte ptr [0x7f69f6] x11 vs x6 when it is a separate
// symbol) -- spelling it as a table element there lets those stores kill the
// cached load, exactly as the original does.  Deliberately NOT used at the
// non-storing ladder or at the dec/inc sites, which already match.
#define HOTKEY_PAGE (((char*)g_HotButtonSlotsByAction)[0x4b4])   // g_HotkeyPage (0x007f69f6) read through the action-indexed base on purpose: spelled g_HotkeyPage this function shrinks 217 bytes (measured)


#include "CEverQuest.h"


extern "C" void  __cdecl send_message(void*, int, void*, int, int);       // 0x0054e51a; send_message

int IsPlaying();   // the definer's declaration (?IsPlaying@@YAHXZ, 0x00485184)

// B / W / D: this-relative char / short / int at a byte offset. The fields above are by name; these macros stay only for
// the uses whose typed forms change the code here (measured, 0 of 4 each): the constant-index elements
// TradeMyMoney[n] (D(0x6325c..68)), Unknown98B64[n] (D(0x98b64..70)), HouseBankMoney[n] values and &D(0xe8 / 0xec / 0xf0),
// ScrollThumbRects[0] (D(0x63300)), the CopyRect destination ScreenRects[CurrentScreen][6]; and the biased indexes
// (D(ACH * 4 + 0xb4), D(actionCode * 4 - 0x1e4), D(actionCode * 4 + 0x62d64 / 0x62d6c), D(itemListIndex * 4)), kept as written.
// The plain this + N reads below are the same case and name their field in a trailing comment: SpellGemState, TrackRows,
// SkillList, ItemList, HouseBankItems, TradeTargetItems and TradeMyItems at a biased index, the TrackList clear walker and
// q314[2] (each measured: arr[i - K], (arr - K)[i] and the named walker starts compile to other bytes).
#define B(o)  (*(char*)((char*)this+(o)))
#define W(o)  (*(short*)((char*)this+(o)))
#define D(o)  (*(int*)((char*)this+(o)))

struct PB16 { short v; };   // 2-byte aggregate: not a plain short register candidate
struct Band_pb  { launchSpellInfo m3b; spellSwap m8; NBuf_pb nbuf; };
struct Band2_pb { _readyTrade m4a; CancelTrade_Struct m4b; };
struct Band3_pb { retHouseMoney m16; MBEraseRequest_Struct m10; };
#pragma optimize("y", off)   // keep EBP frame (original is an EBP-frame fn)
#include "EQ_Note.h"
#include "EQ_Character.h"
#include "EQPMInfo.h"
// Left on purpose (measured): 22 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
// 0x00476f70
void EQ_Main::ProcessButton(short buttonId, short actionCode)   // vtable 0x005e7938 slot 0 (EQ_Main.h)
{
    moveMoney moneyMsg;
    MBRetrieveMessages_Struct m4c;
    EQ_Item** q;
    int  ii;
    retHouseItem houseItemMsg;
    Band3_pb band3;
    Band2_pb band2;
    MBModifyRequest_Struct m6;   // message 0x4109: this post's text
    loot_msg lootMsg;
    spawnAppearance appearanceMsg;
    Band_pb band;
    moveItem moveMsg;
    char tbuf[0x80];
    char pbuf[0x10];
    BBPost_pb sb2;
    int zero = 0;
    int ka; int kb2; int kb3; int kl;
    short* pbid = (short*)((char*)&sb2 + 0x5ec);
    union { int (__cdecl* f)(); int (EQ_Main::*m)(); } ub;   // 0x00485184: the definer's free function IsPlaying, called with this in ECX as before (function level, as rows 85-88)
    ub.f = &::IsPlaying;   // 0x00485184
    int* hp;
    char mode;
    int  m2;
    int  coin;
    int  idx;
    short sidx;
    int  mv;   // fresh literal re-read after an RMW, so the ++ stays a memory inc
    int  nb;
    int  cc;
    int* slot;
    int* hsSlot;
    int  hsOff;
    int  achv;
    int  item;
    int  item8;
    int  sel; int s3;
    int  mvA;
    int  mvB;
    EQ_Bag* ov;
    int  accv;
    int  itemListIndex;
    int  bv;
    int  fl;
    EQ_Spell* spellPtr;
    unsigned char lvl;
    char lv;
    CDisplay* dsp;
    SpellManager* cbA;
    SpellManager* cbB;
    int  spellId;
    short e90;
    short e90b;
    int  v;
    int  jj;
    int  fnd;
    int  bsz;
    int  ac0cf;
    short* p16;
    short lang;
    int* pp;
    int  kk;
    EQBBoard* q2;
    int  rv;
    char av;
    EQ_Container* wA;
    EQ_Container* wB;
    int  pov;
    EQ_Container* pitm;
    EQ_Container* pitA;
    EQ_Bag* pgv;

    PB16 bid; bid.v = buttonId;
    HelpHoverFrames = 0;
    NeedsRedraw = 1;
    LastButtonId = bid.v;
    LastActionCode = actionCode;
    memset(&moneyMsg, zero, sizeof(moneyMsg));  // 0x005c6810

    if (g_ScreenMode == 2) {
        (this->*(void (EQ_Main::*)(short, short))(void (EQ_Main::*)(int, int))&EQ_Main::ProcessButton)(buttonId, actionCode);   // 0x00471a6a (the (int, int) overload selected, then re-typed)
        return;
    }

    // 0x476fd3
    if (MouseIsDown != 0 && G798628L == 0 && buttonId == 0) {
        PressedAction = actionCode;
        ReleasedAction |= 0xffff;
        if (actionCode == 0x6c) { TrackScrollDragging = 1; return; }
    }

    // 0x477010
    {
        char st = CurrentScreen;
        if ((int)buttonId == 2) { if (st > 3 && st != 5) goto L_478519; } else { if (st > 3 && st != 5) goto L_478519; }
    }

    // 0x477022
    if (MouseIsDown != 0 && G798628L == 0) {
    if (buttonId == 0) goto L_47d912b;
    if (g_0x00798624 == 0) return;
    if (buttonId != 1) return;

    if (actionCode >= 0xc8 && actionCode <= 0xd1) {
        // 0x47706f
        int cls = g_HotkeyPage;   // 0x007f69f6
        int k = actionCode + cls * 10;
        char type = ((char*)g_HotButtonSlotsByAction)[k * 4];   // 0x007f6542
        if (type == 5) {
            short id = *(short*)&((char*)g_HotButtonSlotsByAction)[k * 4 + 2];   // 0x007f6542
            int v = (int)g_pCharInfo->Inventory[id];
            if (v == 0) goto L_4770ec;
            g_pItemData->Item = (EQ_Item*)v;
        } else {
            if (type != 7) goto L_4770ec;
            short id = *(short*)&((char*)g_HotButtonSlotsByAction)[k * 4 + 2];   // 0x007f6542
            short w = g_pCharInfo->MemorizedSpell[id];
            if (w == (short)0xffff) goto L_4770ec;
            g_pItemData->ItemSlot = w;
        }
        g_pItemData->Activate();   // 0x4770e1
    }

L_4770ec:
    if (actionCode >= 0xd4 && actionCode <= 0xdb) {
        short w = g_pCharInfo->SpellBook[300 + actionCode];
        if (w != (short)0xffff) {
            g_pItemData->ItemSlot = w;
            g_pItemData->Activate();
        }
    }

    // 0x47712c
    if (CurrentScreen != 5) goto L_47d912b;
    if (g_0x00798624 == 0) goto L_47d912b;
    if (actionCode >= 0x16 && actionCode <= 0x1d) {
        int v = (int)g_pCharInfo->Inventory[actionCode];
        if (v != 0) {
            g_pItemData->Item = (EQ_Item*)v;
            g_pItemData->Activate();
        }
    }

    // 0x47717f
    if (g_0x00798624 == 0) goto L_47d912b;
    if (actionCode < 0x2b || actionCode > 0x34) goto L_47d912b;
    {
        short idx = (short)(SpellbookPage * 10 + actionCode - 0x2b);
        SpellbookSlotIndex = idx;
        if (idx > 0xfa) goto L_47d912b;
        short w = g_pCharInfo->SpellBook[idx];
        if (w == (short)0xffff) goto L_47d912b;
        g_pItemData->ItemSlot = w;
        g_pItemData->Activate();
    }
    goto L_47d912b;
    }
    goto L_4771fa;

L_4771fa:
    nb = G798628L;
    if (buttonId == 1) {
        if (actionCode >= 0xc8 && actionCode <= 0xd1)
            (this)->doHotButtonRightClick(actionCode); // 0x00495404
    }
    // 0x477223
    if (buttonId == 0) {
    if (g_0x00798628 != 0) {
        switch (actionCode) {
        case 0xdc: g_CursorHotButtonType = 6; g_CursorHotButtonIndex = 6;   goto L_47c404;   // 0x007f69f2; 0x007f69f4
        case 0xdd: g_CursorHotButtonType = 6; g_CursorHotButtonIndex = 7;   goto L_47c404;   // 0x007f69f2; 0x007f69f4
        case 0xde: g_CursorHotButtonType = 6; g_CursorHotButtonIndex = 9;   goto L_47c404;   // 0x007f69f2; 0x007f69f4
        case 0xdf: g_CursorHotButtonType = 6; g_CursorHotButtonIndex = 0xa; goto L_47c404;   // 0x007f69f2; 0x007f69f4
        case 0xe0: g_CursorHotButtonType = 6; g_CursorHotButtonIndex = 8;   goto L_47c404;   // 0x007f69f2; 0x007f69f4
        case 0xe1: g_CursorHotButtonType = 6; g_CursorHotButtonIndex = 0xb; goto L_47c404;   // 0x007f69f2; 0x007f69f4
        }
    }
    goto L_4772d5;

L_4772d5:
    if (actionCode >= 0xc8 && actionCode <= 0xd1) {
        if (g_0x00798628 != 0) {
        char type = ((char*)g_HotButtonSlotsByAction)[(actionCode + HOTKEY_PAGE * 10) * 4];   // 0x007f6542
        if (type == 0) return;
        g_CursorHotButtonType = type;   // 0x007f69f2
        g_CursorHotButtonIndex = *(short*)&((char*)g_HotButtonSlotsByAction)[(actionCode + HOTKEY_PAGE * 10) * 4 + 2];   // 0x007F6542; 0x007f69f4
        g_pDisplay->CursorHasHotButton= 1;
        ((char*)g_HotButtonSlotsByAction)[(actionCode + HOTKEY_PAGE * 10) * 4] = 0;   // 0x007f6542
        *(short*)&((char*)g_HotButtonSlotsByAction)[(actionCode + HOTKEY_PAGE * 10) * 4 + 2] = 0;   // 0x007f6542
        ((char*)g_HotButtonDirtyByAction)[actionCode + HOTKEY_PAGE * 10] = 1;   // 0x007f6735
        return;
        }
        goto L_47736e;
    }
    goto L_4774a7;

L_47736e:
    if (g_pDisplay->CursorHasHotButton== 0) goto L_4774d6;
    {
        int k4 = (actionCode + (*(char*)((char*)g_0x007f69f4 + 2)) * 10) * 4;   // 0x007f69f6
        char oldType = ((char*)g_HotButtonSlotsByAction)[k4];   // 0x007f6542
        short oldId = *(short*)&((char*)g_HotButtonSlotsByAction)[k4 + 2];   // 0x007f6542
        ((char*)g_HotButtonSlotsByAction)[k4] = g_CursorHotButtonType;   // 0x007f69f2; 0x007f6542
        *(short*)&((char*)g_HotButtonSlotsByAction)[(actionCode + (*(char*)0x7f69f6) * 10) * 4 + 2]   // 0x007f6542
            = g_CursorHotButtonIndex;                                  // 0x007f69f4
        { char* fp = &((char*)g_HotButtonDirtyByAction)[actionCode + (*(char*)0x7f69f6) * 10]; *fp = 1; }   // 0x007F6735
        g_CursorHotButtonType = oldType;   // 0x007f69f2
        g_CursorHotButtonIndex = oldId;   // 0x007f69f4
        if (oldType == 0)
            g_pDisplay->CursorHasHotButton= 0;
    }
    // 0x4773f0
    g_pEverQuest->saveCustom(); // 0x00548348
    return;
    }
    goto L_477400;

L_477400:
    if (buttonId != 1) goto L_47749a;
    // 0x47740b
    if (g_0x00798624 != 0) goto L_478149;
    if (actionCode < 0xd4 || actionCode > 0xdb) goto L_478149;
    {
        short* entry = &g_pCharInfo->SpellBook[300 + actionCode];
        if (*entry == (short)0xffff) goto L_47814f;
        if (*(int*)0x7d0254 != 0) goto L_47814f;   // g_WaitingForServerAck (0x007D0254) by address, left on purpose (measured): read by name, as the next line writes it, this function compiles to other code (123 bytes shorter)
        g_WaitingForServerAck = 1;
        band.m3b.slot = actionCode - 0xd4;
        band.m3b.spell = *entry;
        band.m3b.type = 2;
        send_message(&g_world, OP_MemorizeSpell, &band.m3b, sizeof(band.m3b), 1);   // 0x0054e51a
    }

L_47749a:
    if (buttonId != 0) goto L_478142;
    // 0x4774a7
L_4774a7:
    if (g_0x00798628 != 0 && actionCode >= 0xd4 && actionCode <= 0xdb) {
        g_CursorHotButtonIndex = (short)(actionCode - 0xd4);   // 0x007f69f4
        g_CursorHotButtonType = 7;   // 0x007f69f2
        goto L_47c404;
    }

L_4774d6:
    {
        sel = actionCode;
        switch (sel) {
        case 0xdc:   // 0x4774f6
            if (g_ScreenMode == 2) {
                g_0x0063beb0 = 2;
                g_ScreenMode = 1;
                g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
            }
            PreviousScreen = CurrentScreen;
            this->Deactivate();
            CurrentScreen = 0xc;
            goto L_47d584;

        case 0xdd:   // 0x47753e
            if (g_pEQMain->CurrentScreen >= 4) goto L_dd_msg;
            this->Deactivate();
            goto L_478380;

        case 0xde:   // 0x47756a
            if (CurrentScreen == 5) {
                SpellbookOpenTime = 0;
                g_pControlledPlayer->ChangeStance(0x64); // 0x0050be3c
                if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                    g_0x0063beb0 = 2;
                    g_ScreenMode = 1;
                    g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
                }
                this->Deactivate();
                CursorObject = 0;
                if (g_pCharInfo->Inventory[0] == 0)
                    g_pDisplay->CursorHasItem = 0;
                Meditating = 0;
                ReturnScreen = 0;
                MemorizingSpellId = -1;
                LearningSpellId = -1;
                CurrentScreen = 4;
                LastActionCode |= 0xffff;
                PressedAction |= 0xffff;
                ReleasedAction |= 0xffff;
                NeedsRedraw = 1;
                goto L_47d584;
            }
            // 0x477627
            this->Deactivate();
            ReturnScreen = CurrentScreen;
            CurrentScreen = 4;
            LastActionCode |= 0xffff;
            PressedAction |= 0xffff;
            ReleasedAction |= 0xffff;
            ShowCharacterDoll = 1;
            goto L_47d584;

        case 0xdf: goto L_47c0f1;   // jump-table entry 7 -> 0x47c0f1

        case 0xe0:   // 0x477668
            g_pDisplay->ToggleView(); // 0x004adc80
            goto L_477851;

        case 0xc8: case 0xc9: case 0xca: case 0xcb: case 0xcc:
        case 0xcd: case 0xce: case 0xcf: case 0xd0: case 0xd1:   // 0x477678
            if (g_pDisplay->CursorHasHotButton != 0) {
                ((char*)g_HotButtonSlotsByAction)[(actionCode + g_HotkeyPage * 10) * 4] = g_CursorHotButtonType;   // 0x007F6542; 0x007f69f2; 0x007f69f6
                *(short*)&((char*)g_HotButtonSlotsByAction)[(actionCode + (*(char*)0x7f69f6) * 10) * 4 + 2]   // 0x007f6542
                    = g_CursorHotButtonIndex;   // 0x007f69f4
                ((char*)g_HotButtonDirtyByAction)[actionCode + HOTKEY_PAGE * 10] = 1;   // 0x007f6735
                g_pDisplay->CursorHasHotButton = 0;
                g_CursorHotButtonIndex |= 0xffff;   // 0x007f69f4
                g_CursorHotButtonType = 0;   // 0x007f69f2
                g_pEverQuest->saveCustom(); // 0x00548348
                goto L_477851;
            }
            // 0x4776f0 doHotButton
            this->doHotButton(ACW, 1);
            goto L_477851;

        case 0xd4: case 0xd5: case 0xd6: case 0xd7:
        case 0xd8: case 0xd9: case 0xda: case 0xdb:   // 0x477701
            if (((int*)((char*)this + 0xac8))[actionCode] == 0   // = SpellGemState[actionCode - 0xd4]; raw on purpose (the named form measured other bytes)
                && g_pSelf->ActorInfo->CastingSpellId == -1) {
                unsigned short spell =
                    (unsigned short)g_pCharInfo->SpellBook[300 + actionCode];
                if (spell == 0xffff) goto L_477857;
                if (CursorObject != 0) goto L_477857;
                if (g_WaitingForServerAck != 0) goto L_477857;
                if (g_WaitingForNPC != 0) goto L_477857;
                if ((g_pCharInfo->*(char (EQ_Character::*)(char, unsigned short, int, int))&EQ_Character::CastSpell)(   // 0x004c483b (re-typed)
                        (char)(ACB + 0x2c), spell, zero, -1)) {
                    int* p = SpellGemState;
                    int n = 8;
                    do {
                        if (*p == 0) *p = 1;
                        *(int*)((char*)p + 0x20) = 0;   // = SpellGemRecastReady[i]; raw on purpose (measured): SpellGemState[i] / SpellGemRecastReady[i] and two int* walkers each compile to other bytes
                        p++;
                    } while (--n);
                }
                goto L_477851;
            }
            // 0x477798
            if ((this->*ub.m)()) {
                g_pCharInfo->StopSpellCast2(zero); // 0x004cb4e8
                goto L_477851;
            }
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_SPELL_NOT_RECOVERED, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe
            goto L_477851;

        case 0xfc:   // 0x4777da
            if (g_pSelf != 0) g_pTarget = (EQPlayer*)(int)g_pSelf;
            goto L_477851;

        case 0xd2:   // 0x4777ea
            if (--g_HotkeyPage < 0) g_HotkeyPage = 9;   // 0x007f69f6
            goto L_477851;

        case 0xd3:   // 0x4777fb
            if (++g_HotkeyPage > 9) g_HotkeyPage = 0;   // 0x007f69f6
            goto L_477851;

        case 0xe1:   // 0x477812
            g_0x00798734 ^= 1;
            goto L_477851;

        case 0xfe: case 0xff: case 0x100: case 0x101: case 0x102:   // 0x47781b
            {
                int idx = actionCode - 0xfe;
                if (g_GroupNames[idx][0] != 0) {   // 0x007912b5
                    int v = (int)g_GroupMembers[idx];
                    if (v != 0) g_pTarget = (EQPlayer*)v;
                    g_pSelf->ActorInfo->GroupIndex = idx;
                }
            }
            goto L_477851;

        default:   // e2..fb, fd -> 0x477851
            goto L_477851;
        }
    }


// ===== forward far-target STUBS (translate in later sessions) =====
L_47850e:   goto L_478519;   // 0x47850e -> 0x478519
L_477851:   // 0x477851 = SWITCH2 entry (actionCodes 0x67-0xa9, gated by flag m98b7c)
L_477857:
    mode = MenuPage;
    if (mode == 0) goto L_4781a2;
    {
        switch (sel) {
        case 0x67:   // 0x47787f
            this->Deactivate();  MenuPage = 2;  goto L_47d584;
        case 0x68:   // 0x477892
            this->Deactivate();  MenuPage = 3;  goto L_47d584;
        case 0x69:   // 0x4778a5
            this->Deactivate();  MenuPage = 4;  goto L_47d584;
        case 0x6a:   // 0x4778b8
            this->Deactivate();  MenuPage = 5;  goto L_47d584;
        case 0x6b:   // 0x4778cb
            this->Deactivate();  MenuPage = 6;  goto L_47d584;

        case 0x86:   // 0x4778de
            if (mode != 2) goto L_4781a2;
            if (g_FastItemDestroy != 0) {   // 0x00798b1c
                g_FastItemDestroy = 0;   // 0x00798b1c
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_FAST_ITEM_DESTROY_IS_OFF, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe
            } else {
                g_FastItemDestroy = 1;   // 0x00798b1c
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_FAST_ITEM_DESTROY_IS_ON, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe
                goto L_4782b6;
            }
            goto L_4782b6;

        case 0x87:   // 0x47792d
            if (mode != 2) goto L_4781a2;
            if (++g_PlayerTrade > 2) g_PlayerTrade = 0;   // 0x00798ad8
            goto L_4782b6;

        case 0x88:   // 0x477953
            if (mode != 2) goto L_4781a2;
            g_AnonymousState = (g_AnonymousState == 0);   // 0x00798ad0
            g_pSelf->AnonymousState = g_AnonymousState;   // 0x00798ad0
            if (g_pSelf->AnonymousState != 0)
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_ARE_NOW_ANONYMOUS_OPTION, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            else
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_ANONYMOUS_OPTION, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            appearanceMsg.type = 0x15;
            appearanceMsg.spawn_id = (short)g_pSelf->SpawnId;
            appearanceMsg.value = g_pSelf->AnonymousState;
            send_message((void*)&g_world, OP_SpawnAppearance, &appearanceMsg, sizeof(appearanceMsg), 1);   // 0x0054e51a
            g_pCharInfo->AnonymousState = (char)g_pSelf->AnonymousState;
            g_0x00799784 = 5;
            g_pEverQuest->SavePC(zero, 1, 0x12); // 0x00535eca
            goto L_4782b6;

        case 0x89:   // 0x477a1e
            if (mode != 2) goto L_4781a2;
            g_0x00798ad4 ^= 1;
            goto L_4782b6;

        case 0x8a:   // 0x477a32
            if (mode != 2) goto L_4781a2;
            if (g_SoundRealism > 0) --g_SoundRealism;   // 0x00798b04
            g_pEqSoundManager->SetEffectsLevel( // 0x004d6071
                (float)((double)(g_SoundRealism * 0x64 / 0x14) * g_0x005e7950));   // 0x00798b04
            goto L_4782b6;

        case 0x8b:   // 0x477a72
            if (mode != 2) goto L_4781a2;
            if (g_SoundRealism < 0x14) ++g_SoundRealism;   // 0x00798b04
            g_pEqSoundManager->SetEffectsLevel( // 0x004d6071
                (float)((double)(g_SoundRealism * 0x64 / 0x14) * g_0x005e7950));   // 0x00798b04
            goto L_4782b6;

        case 0x8d:   // 0x477a9b
            if (mode != 2) goto L_4781a2;
            if (g_MusicVolume > 0) --g_MusicVolume;   // 0x00798afc
            g_pEqSoundManager->SetMusicVolume( // 0x004d60cc
                (float)((double)(g_MusicVolume * 0x64 / 0x14) * *(float*)0x005e6200));   // 0x00798afc
            goto L_4782b6;

        case 0x8e:   // 0x477adb
            if (mode != 2) goto L_4781a2;
            if (g_MusicVolume < 0x14) ++g_MusicVolume;   // 0x00798afc
            g_pEqSoundManager->SetMusicVolume( // 0x004d60cc
                (float)((double)(g_MusicVolume * 0x64 / 0x14) * *(float*)0x005e6200));   // 0x00798afc
            goto L_4782b6;

        case 0x90:   // 0x477b04
            if (mode != 2) goto L_4781a2;
            if (g_SoundVolume > 0) --g_SoundVolume;   // 0x00798b00
            g_pEqSoundManager->SetWaveVolume( // 0x004d60a9
                (float)((double)(g_SoundVolume * 0x64 / 0x14) * *(float*)0x005e6200));   // 0x00798b00
            goto L_4782b6;

        case 0x91:   // 0x477b44
            if (mode != 2) goto L_4781a2;
            if (g_SoundVolume < 0x14) ++g_SoundVolume;   // 0x00798b00
            g_pEqSoundManager->SetWaveVolume( // 0x004d60a9
                (float)((double)(g_SoundVolume * 0x64 / 0x14) * *(float*)0x005e6200));   // 0x00798b00
            goto L_4782b6;

        case 0x93:   // 0x477b6d
            if (mode != 2) goto L_4781a2;
            g_GuildInvites ^= 1;   // 0x00798adc
            goto L_4782b6;

        case 0x94:   // 0x477b81
            if (mode != 2) goto L_4781a2;
            g_pCharInfo->IsAutoSplitEnabled = (g_pCharInfo->IsAutoSplitEnabled == 0);
            if (g_pCharInfo->IsAutoSplitEnabled != 0)
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_WILL_NOW_AUTOMATICALLY_SPLIT_MONEY_OPTION, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            else
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_WILL_NO_LONGER_SPLIT_MONEY_OPTION, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            g_pEverQuest->ToggleAutoSplit(); // 0x005376af
            goto L_4782b6;

        case 0x95:   // 0x477be0
            if (mode != 2) goto L_4781a2;
            if (g_FastDrop == -1)
                do_fastdrop(g_pSelf, "off");   // 0x004f9222; 0x005fb3a0
            else if (g_FastDrop == 0)
                do_fastdrop(g_pSelf, "on");   // 0x004f9222; 0x006016e4
            else
                do_fastdrop(g_pSelf, "never");   // 0x004f9222; 0x006016dc
            goto L_47819c;

        case 0x96:   // 0x477c1b
            if (mode != 3) goto L_4782b6;
            g_Gamma = g_Gamma - 1.0f;   // 0x00798acc
            if (g_Gamma < 0.0f) g_Gamma = 0.0f;   // 0x00798acc
            g_pDisplay->SetGammaCorrection( // 0x004a94f5
                g_Gamma * 0.25f + 0.5f);   // 0x00798acc
            goto L_4782b6;

        case 0x97:   // 0x477c6a
            if (mode != 3) goto L_4782b6;
            g_Gamma = g_Gamma + 1.0f;   // 0x00798acc
            if (g_Gamma > 8.0f) g_Gamma = 8.0f;   // 0x00798acc
            g_pDisplay->SetGammaCorrection( // 0x004a94f5
                g_Gamma * 0.25f + 0.5f);   // 0x00798acc
            goto L_4782b6;

        case 0x99:   // 0x477c99
            if (mode != 3) goto L_4782b6;
            ++g_Sky;                              // 0x00798ae0
            if ((*(int*)0x798ae0) > 2)
                g_Sky = 0;                      // 0x00798ae0
            mv = *(int*)0x798ae0;
            switch (mv) {
            case 0:
                g_pDisplay->SkyMode = 0;
                goto L_4782b6;
            case 2:
                g_pDisplay->SkyMode = g_ZoneInfo.SkyType;   // 0x0079895E
                g_pDisplay->SetSkyLayer(1); // 0x004b17fa
                goto L_4782b6;
            case 1:
                g_pDisplay->SkyMode = g_ZoneInfo.SkyType;   // 0x0079895E
                g_pDisplay->SetSkyLayer(zero); // 0x004b17fa
                goto L_4782b6;
            }
            goto L_4782b6;

        case 0x9a:   // 0x477d07
            if (mode != 3) goto L_4782b6;
            if (++g_ParticleDensity > 3) g_ParticleDensity = 0;   // 0x00798ae4
            g_pDisplay->SetPCloudDensity(g_ParticleDensity); // 0x00798ae4; 0x004a9507
            goto L_4782b6;

        case 0x9d:   // 0x477d3a
            if (mode != 3) goto L_4781a2;
            g_PCNames ^= 1;
            if (g_PCNames != 0) g_pDisplay->TurnCharacterNameSpritesOn(); // 0x004b143b
            else                   g_pDisplay->TurnCharacterNameSpritesOff(); // 0x004b1471
            goto L_4782b6;

        case 0x9e:   // 0x477d65
            if (mode != 3) goto L_4781a2;
            g_0x00798af8 ^= 1;
            if (g_0x00798af8 != 0) g_pDisplay->TurnNPCNameSpritesOff(); // 0x004b14a4
            else                   g_pDisplay->TurnNPCNameSpritesOn(); // 0x004b14da
            goto L_4782b6;

        case 0x9f:   // 0x477d90
            if (mode != 3) goto L_4781a2;
            {
                int oldMode = g_VideoMode;   // 0x007cf264
                if (g_0x00799738 != 0) --g_VideoMode;   // 0x007cf264
                else                   ++g_VideoMode;   // 0x007cf264
                NeedsRedraw = 1;
                if (g_VideoMode == 1) {   // 0x007cf264
                    if (g_pDisplay->SupportsVidMode(1)) { // 0x004acac4
                        if (oldMode != 1) {
                            if (g_0x00798af0 == 0) g_ScreenMode = 2;
                            g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
                        }
                    } else {
                        ++g_VideoMode;   // 0x007cf264
                    }
                }
                if (g_VideoMode == 2) {   // 0x007cf264
                    if (g_pDisplay->SupportsVidMode(2)) { // 0x004acac4
                        if (oldMode != 2) {
                            if (g_0x00798af0 == 0) g_ScreenMode = 2;
                            g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
                        }
                    } else {
                        ++g_VideoMode;   // 0x007cf264
                    }
                }
                if (g_VideoMode == 3) {   // 0x007cf264
                    if (g_pDisplay->SupportsVidMode(3)) { // 0x004acac4
                        if (oldMode != 3) {
                            if (g_0x00798af0 == 0) g_ScreenMode = 2;
                            g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
                        }
                    } else {
                        ++g_VideoMode;   // 0x007cf264
                    }
                }
                if (g_VideoMode == 4) {   // 0x007cf264
                    if (g_pDisplay->SupportsVidMode(4)) { // 0x004acac4
                        if (oldMode != 4) {
                            if (g_0x00798af0 == 0) g_ScreenMode = 2;
                            g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
                        }
                    } else {
                        ++g_0x00798aec;
                    }
                }
                if (g_VideoMode > 4) g_VideoMode = 0;   // 0x007cf264
                if (g_VideoMode < 0) g_VideoMode = 0;   // 0x007cf264
                if (g_VideoMode == 0) {   // 0x007cf264
                    if (oldMode == 1 || oldMode == 2 || oldMode == 3 || oldMode == 4)
                        g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
                }
                sprintf(pbuf, "%d", g_VideoMode);  // 0x007cf264; 0x005c5f6c; 0x005fb348
                WritePrivateProfileStringA(g_0x005fb6b4, "VideoMode",  // 0x005fea54
                                           pbuf, ".\\eqclient.ini");   // 0x005fb6d8
            }
            goto L_4782b6;

        case 0xa0:   // 0x477f4c
            if (mode != 3) goto L_4781a2;
            g_0x00798af0 = (g_0x00798af0 == 0);
            g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
            goto L_4782b6;

        case 0xa1:   // 0x477f75
            if (mode != 3) goto L_4781a2;
            if (g_LevelOfDetail != 0) { g_LevelOfDetail = 0; setLOD(zero); }   // 0x004fff53; 0x00798ae8
            else                   { g_LevelOfDetail = 1; setLOD(1); }   // 0x004fff53; 0x00798ae8
            g_pEverQuest->saveOptions();
            goto L_47819c;

        case 0xa3:   // 0x477fa2
            if (mode != 7) goto L_4781a2;
            if (g_ClipPlane > 0) --g_ClipPlane;   // 0x00798b28
            g_0x00799660 = (float)g_ClipPlane * g_0x005e6208;   // 0x00798b28; F1: fild+fmul, not fld+fimul
            if (g_0x00799660 < (0.1f)) g_0x00799660 = (0.1f);
            g_pEverQuest->saveOptions(); // 0x0053698a
            g_pEverQuest->saveOptions2(); // 0x00536b25
            goto L_47819c;

        case 0xa4:   // 0x477fdf
            if (mode != 7) goto L_4781a2;
            if (g_ClipPlane < 0x14) ++g_ClipPlane;   // 0x00798b28
            g_0x00799660 = (float)g_ClipPlane * g_0x005e6208;   // 0x00798b28; F1: fild+fmul, not fld+fimul
            if (g_0x00799660 > 4.0f) g_0x00799660 = 4.0f;   // 0x005e44d8
            g_pEverQuest->saveOptions(); // 0x0053698a
            g_pEverQuest->saveOptions2(); // 0x00536b25
            goto L_47819c;

        case 0x72:   // 0x478040
            if (mode != 8) goto L_4781eb;
            if (++g_filter_pcspells >= 3) g_filter_pcspells = 0;
            goto L_478129;

        case 0x73:   // 0x478066
            if (mode != 8) goto L_4781eb;
            if (++g_filter_npcspells >= 2) g_filter_npcspells = 0;
            goto L_478129;

        case 0x74:   // 0x47808c
            if (mode != 8) goto L_4781eb;
            if (++g_filter_bardsongs >= 4) g_filter_bardsongs = 0;
            goto L_478129;

        case 0x75:   // 0x4780af
            if (mode != 8) goto L_4781eb;
            g_filter_dmgshields ^= 1;
            if (g_filter_dmgshields != 0)
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_WILL_NO_LONGER_SEE_A, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            else {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_WILL_NOW_SEE_A_MESSAGE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
                goto L_478129;
            }
            goto L_478129;

        case 0x76:   // 0x4780ed
            if (mode != 8) goto L_4781eb;
            if (++g_filter_criticalspells >= 3) g_filter_criticalspells = 0;
            goto L_478129;

        case 0x77:   // 0x47810c
            if (mode != 8) goto L_4781eb;
            if (++g_filter_criticalmelee >= 3) g_filter_criticalmelee = 0;
L_478129:   // 0x478129
    g_pEverQuest->saveOptions2(); // 0x00536b25
L_478134:   // 0x478134
    g_pEverQuest->send_update_filters(); // 0x00536c36
L_478142:   // 0x478142
    if ((*pbid) == 1) {
L_478149:   // 0x478149
L_47814f:   // 0x47814f
    if (MenuPage != 5) goto L_478519;
    if (ACH < 0x7d) goto L_478519;
    if (ACH > 0x85) goto L_47850e;
    KeymapEditIndex = (char)(MenuSubPage * 9 + ACB - 0x7c);
    KeymapEditAlternate = 1;
    }
    // 0x478192
    if (buttonId != 0) goto L_478519;
    goto L_47819c;

L_47819c:   // 0x47819c
        default:
L_4781a2:   // 0x4781a2 (index-table entry 45: 6c,6d,71,7c,8c,8f,92,98,9b,9c,bagSlotCode)
    if (TrackSelectionOpen != 0) {
    {
        int a = actionCode;
        if (a != 0x50) goto L_c51;
        goto L_478440;
L_c51:
        if (a != 0x51) goto L_c52;
        goto L_478408;
L_c52:
        if (a <= 0x51) goto L_47850e;
        if (a > 0x65) goto L_47850e;
        TrackSelectedIndex = ((int*)((char*)this + 0x63070))[a];   // = TrackRows[a - 0x52]; raw on purpose (the named form measured other bytes)
    }
    }
    goto L_478519;

        case 0x78: case 0x79: case 0x7a: case 0x7b:
L_4781eb:   // 0x4781eb (cases 78-7b)
    if (mode != 6) goto L_478134;
    g_0x00798a2c[actionCode] ^= 1;
    g_pEverQuest->saveOptions(); // 0x0053698a
    goto L_478134;

        case 0x7d: case 0x7e: case 0x7f: case 0x80: case 0x81:
        case 0x82: case 0x83: case 0x84: case 0x85:   // 0x478212
            if (mode != 5) goto L_4781a2;
            KeymapEditIndex = (char)(MenuSubPage * 9 + (char)actionCode - 0x7c);
            KeymapEditAlternate = zero;
            goto L_47819c;

        case 0xa6:   // 0x478236
            if (mode == 4) {
                if ((*(int*)0x798b0c) < 8) ++g_MouseSensitivity;   // 0x00798b0c
                g_mouse_sensitivity = *(short*)0x798b0c;   // 0x0079858a; orig: mov ax, word ptr [0x798b0c]
            }
            goto L_4782b6;

        case 0xa5:   // 0x478257
            if (mode == 4) {
                if ((*(int*)0x798b0c) > 1) --g_MouseSensitivity;   // 0x00798b0c
                g_mouse_sensitivity = *(short*)0x798b0c;   // 0x0079858a; orig: mov ax, word ptr [0x798b0c]
            }
            goto L_4782b6;

        case 0xa7:   // 0x47826c
            if (mode == 4) {
                g_InvertYAxis ^= 1;   // 0x00798b10
                g_mouse_y_invert = (char)g_InvertYAxis;   // 0x007985e8; 0x00798b10
            }
            goto L_4782b6;

        case 0xa8:   // 0x478283
            if (mode == 4) {
                g_LookSpring = (g_LookSpring == 0);   // 0x00798b14
            }
            goto L_4782b6;

        case 0xa9:   // 0x478299
            if (mode == 4) {
                g_MouseLook = (g_MouseLook == 0);   // 0x00798b18
                g_MouseLookEnabled = (char)g_MouseLook;   // 0x00798b18; 0x00798571
                goto L_4782b6;
            }
            goto L_4781a2;

        case 0x6e:   // 0x4782c6
            if (mode == 1) {
                this->Deactivate();
                MenuPage = 0;
                this->Activate();
                g_pEverQuest->saveOptions(); // 0x0053698a
                if (g_0x0063beb0 != 2) return;
                if (CurrentScreen == 5) return;
L_478305:
                g_ScreenMode = 2;
                goto L_47d96e;
            }
            if (mode == 7) {
                this->Deactivate();
                MenuPage = 3;
                goto L_4783c4;
            }
            if (mode == 8) {
                this->Deactivate();
                MenuPage = 6;
                this->Activate();
                g_pEverQuest->saveOptions2(); // 0x00536b25
                return;
            }
            goto L_478363;

        case 0x6f:   // 0x47834f
            if (mode == 3) {
                this->Deactivate();
                MenuPage = 1;
                goto L_4783c4;
            }
            goto L_478363;

        case 0x70:   // 0x47839e
            if (mode == 3) {
                this->Deactivate();
                MenuPage = 7;
                goto L_4783c4;
            }
            if (mode == 6) {
                this->Deactivate();
                MenuPage = 8;
                goto L_4783c4;
            }
            goto L_4783db;



        }
    }

L_4782b6:   // 0x4782b6 shared switch2 tail
    g_pEverQuest->saveOptions(); // 0x0053698a
    goto L_47819c;

L_478363:   // 0x478363
    *(int*)&pbid[2] = (unsigned char)mode;
    this->Deactivate();
    if (MenuSubPage == 0) {
L_478380:   // 0x478380  -- label INSIDE the braces so it keeps a fall-through
        MenuPage = 1;
        goto L_47d584;
    }
    MenuSubPage = MenuSubPage - 1;
    MenuPage = *(char*)&pbid[2];
    goto L_47d584;

L_4783c4:   // 0x4783c4
    this->Activate();
    g_pEverQuest->saveOptions(); // 0x0053698a
    return;

L_4783db:   // 0x4783db
    {
        int m = MenuPage;
        this->Deactivate();
        if (MenuSubPage >= 0xe) goto L_47d584;
        MenuSubPage = MenuSubPage + 1;
        MenuPage = (char)m;
        { int dk = zero; if (dk != zero) goto L_478134; }
    }
    goto L_47d584;

L_478408:   // 0x478408
    if (g_SkillInUse == SKILL_TRACKING) g_SkillInUse |= 0xffff;   // 0x007989e2
    {
        char* p = (char*)this + 0x5f32c;   // = walks TrackList[i].Distance: p - 4 is Entity, p + 4 Index, p + 8 Flags; raw on purpose (the named form measured other bytes)
        int n = 0x3e8;
        do {
            *(int*)(p - 4) = zero;
            *(int*)p = 0xbf800000;
            *(int*)(p + 4) |= 0xffffffff;
            *(int*)(p + 8) = zero;
            p += 0x10;
        } while (--n);
    }
    goto L_4784f5;

L_478440:   // 0x478440
    if ((int)TrackList[TrackSelectedIndex].Entity == 0) goto L_4784d4;
    g_SkillInUse = 0x35;   // 0x007989e2
    g_pTrackingHiddenTarget = (EQPlayer*)(int)TrackList[TrackSelectedIndex].Entity;
    g_0x007989e4 = EqGetTime();
    g_0x007989e8 = g_0x007989e4 + 0x57e40;
    g_0x007989ec = zero;
    build_token_string_PARAM((char*)(tbuf), (int)(STR_YOU_BEGIN_TRACKING), (char*)(g_pEverQuest->trimName(g_pTrackingHiddenTarget->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
    g_pEverQuest->dsp_chat(tbuf, 0x10e, 1); // 0x00537f99
L_4784d4:   // 0x4784d4
    {
        char* p = (char*)this + 0x5f32c;   // = walks TrackList[i].Distance: p - 4 is Entity, p + 4 Index, p + 8 Flags; raw on purpose (the named form measured other bytes)
        int n = 0x3e8;
        do {
            *(int*)(p - 4) = zero;
            *(int*)p = 0xbf800000;
            *(int*)(p + 4) |= 0xffffffff;
            *(int*)(p + 8) = zero;
            p += 0x10;
        } while (--n);
    }
L_4784f5:   // 0x4784f5
    this->Deactivate();
    CurrentScreen = 0;
    this->Activate();
    goto L_478519;

L_478519:   // 0x478519
    if (CurrentScreen == 0) {
    if (buttonId != 0) return;
    { short ac = actionCode;
    if (G798628L != 0 && ac >= 0xe6 && ac <= 0xeb) {
        g_CursorHotButtonType = 6;   // 0x007f69f2
        sidx = ac - 0xe6;
        goto L_47c3fe;
    } }
    // 0x478559
    switch (actionCode) {
    case 0xe3:
        goto L_478572;
    case 0xe4:
        goto L_478c65;
    case 0xe5:
        goto L_478826;
    case 0xe6:
        if (passed_solo != 0) return;
        g_pEverQuest->Who(g_0x0062ffe0); // 0x0052f614
        return;
    case 0xe7:
        if (g_InvitePending != 0) g_pEverQuest->AcceptGroupInvite(); // 0x0053069c
        else                   g_pEverQuest->Invite(); // 0x005302c1
        return;
    case 0xe8: g_pEverQuest->Disband(); return; // 0x00530829
    case 0xe9: g_pEverQuest->Camp(); return; // 0x00530c7b
    case 0xea: g_pEverQuest->Sit(); return; // 0x00530bd1
    case 0xeb: g_RunMode ^= 1; return;   // 0x0079856d
    }
    return;
    }
    goto L_478604;

L_478604:   // 0x478604
    if (CurrentScreen == 1) {
    if (buttonId == 0) {
    if (G798628L != 0 && actionCode >= 0xf0 && actionCode <= 0xf5) {
        g_CursorHotButtonType = 3;   // 0x007f69f2
        g_CursorHotButtonIndex = (short)(actionCode - 0xf0);   // 0x007f69f4
        goto L_47c404;
    }
    // 0x47864b
    v = actionCode;
    if (v == 0xe3) goto L_478c65;
    if (v == 0xe4) goto L_47875f;
    if (v == 0xe5) goto L_478826;
    if (v > 0xef) {
    if (v > 0xf5) {
        if (v == 0x163) {
            PickingAbilitySkill = zero;
            this->Deactivate();
            CurrentScreen = 1;
            this->Activate();
            if (g_0x0063beb0 != 2) return;
            g_ScreenMode = 2;
            goto L_478ab4;
        }
        goto L_47870e;
    }
    if (g_AbilityList[actionCode - 0xf0] == -1) {
    this->Deactivate();
    PickingAbilitySkill = 1;
    PickSlot = (short)(actionCode - 0xf0);
    CurrentScreen = 1;
    goto L_47d584;
    }
    // 0x4786fb
    g_pCharInfo->UseSkill((char)g_AbilityList[actionCode - 0xf0], g_pTarget); // 0x004bdf2f
    return;

L_47868f:   // 0x47868f
    this->Deactivate();
    CurrentScreen = 1;
L_47869d:   // 0x47869d
    this->Activate();
    if (g_0x0063beb0 != 2) return;      // S17.4: a named local FOLDS -- two literal
    g_ScreenMode = 2;
    goto L_478ab4;
    }

L_47870e:   // 0x47870e
    if (PickingAbilitySkill == 0) return;
    if (actionCode < 0x145) return;
    if (actionCode > 0x162) return;
    PickingAbilitySkill = zero;
    g_AbilityList[PickSlot] = *(short*)((char*)this + 0x63a64 + actionCode * 2);   // = SkillList[actionCode - 0x145]; raw on purpose (the named form measured other bytes)
    g_pEverQuest->saveCustom(); // 0x00548348
    { int dk = zero; if (dk != zero) goto L_47875f; }
    goto L_47868f;

L_47875f:   // 0x47875f
    this->Deactivate();
    CurrentScreen = 0;
    goto L_478c73;
    }
    goto L_478771;

L_478771:   // 0x478771
    if (buttonId != 1) return;
    if (ACH < 0xf0) return;
    if (ACH > 0xf5) return;
L_4786cf:
    this->Deactivate();
    PickingAbilitySkill = 1;
    PickSlot = (short)(actionCode - 0xf0);
    CurrentScreen = 1;
    goto L_47d584;
    }
    goto L_478799;

L_478799:   // 0x478799
    if (CurrentScreen == 2) {
    if (buttonId == 0) {
    if (G798628L != 0) {
        if (actionCode == 0xf6 || actionCode == 0xf7) {
            g_CursorHotButtonType = 1;   // 0x007f69f2
            sidx = actionCode - 0xf6;
            goto L_47c3fe;
        }
        if (actionCode >= 0xf8 && actionCode <= 0xfb) {
            g_CursorHotButtonType = 2;   // 0x007f69f2
            sidx = actionCode - 0xf8;
            goto L_47c3fe;
        }
    }
    // 0x4787fe
    {
        v = actionCode;
        if (v <= 0xf6) {
        if (v != 0xf6) {
        switch (v) {
        case 0xe3: goto L_s2e3;
        case 0xe4: this->Deactivate(); CurrentScreen = 0; goto L_478c73;
        case 0xe5:
L_478826:   // 0x478826
            this->Deactivate();
            CurrentScreen = 3;
            goto L_478c73;
        }
        goto L_478905;
        }

L_478839:   // 0x478839
        ExecuteCmd(8, 1, zero);   // 0x0054050c
        goto L_478905;
        }
    }

L_47884b:   // 0x47884b
    if (v != 0xf7) {
    if (v <= 0xf7) goto L_478905;
    if (v > 0xfb) {
        if (v != 0x163) goto L_478905;
        this->Deactivate();
        PickingCombatSkill = zero;
        CurrentScreen = 2;
        { this->Activate(); if (g_0x0063beb0 != 2) return; g_ScreenMode = 2; goto L_478ab4; }
    }
    goto L_47888b;

L_47c3fe:   // 0x47c3fe
    g_CursorHotButtonIndex = sidx;   // 0x007f69f4
L_47c404:
    g_pDisplay->CursorHasHotButton= 1;
    goto Lret;

L_47888b:   // 0x47888b
    if (g_0x007d0074[v] == -1) {
        this->Deactivate();               // so the lea'd pointer is live across it and must take callee-saved EDI,
        PickingCombatSkill = 1;
        PickSlot = (short)(actionCode - 0xf8);
        CurrentScreen = 2;
        this->Activate();
        goto L_478905;
    }
    // 0x4788d3
    g_pCharInfo->UseSkill((char)g_0x007d0074[v], g_pTarget); // 0x004bdf2f; g_DoAbilityList[v - 0xf8] (the label at the declaration)
    goto L_478905;
    }
    goto L_4788e3;

L_4788e3:   // 0x4788e3
    if (g_PrimaryAttackReady != 0) {   // 0x007cd844
        g_PrimaryAttackReady = 0;   // 0x007cd844
        g_pSelf->DoAttack(0xb, zero, g_pTarget); // 0x0050a0f8
    }
L_478905:   // 0x478905
    if (PickingCombatSkill == 0) return;
    if (actionCode < 0x145) return;
    if (actionCode > 0x162) return;
    PickingCombatSkill = zero;
    g_DoAbilityList[PickSlot] = *(short*)((char*)this + 0x63a64 + actionCode * 2);   // = SkillList[actionCode - 0x145]; raw on purpose (the named form measured other bytes)
    g_pEverQuest->saveCustom(); // 0x00548348
    this->Deactivate();
    CurrentScreen = 2;
    this->Activate();
    if (g_0x0063beb0 != 2) return;
    g_ScreenMode = 2;
    goto L_478ab4;
    }
    goto L_478984;

L_478984:   // 0x478984
    if (buttonId != 1) return;
    if (actionCode < 0xf8) return;
    if (actionCode > 0xfb) return;
    this->Deactivate();
    PickingCombatSkill = 1;
    PickSlot = (short)(actionCode - 0xf8);
    CurrentScreen = 2;
    goto L_47d584;
    }
    goto L_4789d3;

L_4789d3:   // 0x4789d3
    if (CurrentScreen == 3) {
    if (buttonId == 0) {
    if (G798628L != 0) {
        int ac = ACW; ac |= zero;
        if ((short)ac >= 0x39 && (short)ac <= 0x44) {
            g_CursorHotButtonType = 4;   // 0x007f69f2
            g_CursorHotButtonIndex = (short)(ACW + g_SocialPage * 12 - 0x39);   // 0x007f67f9; 0x007f69f4
            goto L_47c404;
        }
    }
    // 0x478a17
    {
        v = ACH;
        if (v <= 0x4d) {
        if (v != 0x4d) {
            if (v < 0x39) return;
            if (v > 0x44) {
                if (v != 0x45) {
                    if (v != 0x46) {
                        if (v <= 0x46) return;
                        if (v > 0x4b) {
                            if (v != 0x4c) return;
                        // 0x478a62
                        Unknown5F2E0 = zero;
                        g_SocialEditLine |= 0xff;   // 0x007f67fc
                        SocialEditOpen = zero;
                        this->Deactivate();
                        CurrentScreen = 3;
    L_478a83:   // 0x478a83
        LastActionCode |= 0xffff;
        PressedAction |= 0xffff;
        ReleasedAction |= 0xffff;
        this->Activate();
        if (g_0x0063beb0 != 2) return;
        g_ScreenMode = 2;
    L_478ab4:   // 0x478ab4
        g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
        PreviousScreen = 0;
        return;
                        }
                        goto L_478acb;
                    }
                    goto L_478afe;
                }
                goto L_478b1c;
            }
            goto L_478b3b;
        }
        goto L_478b66;
        }
    }
    goto L_478c0c;

L_478acb:   // 0x478acb
    g_SocialEditLine = (char)(actionCode - 0x47);   // 0x007f67fc
    g_0x00809434 = zero;
    g_0x00809438 = zero;
    strcpy(&g_EditSocial.Line[0][g_SocialEditLine * 0x100], g_0x0062ffe0);  // 0x007F62F8; 0x007f67fc; 0x005c63c0
    goto Lret;

L_478afe:   // 0x478afe
    if (++g_EditSocial.Color > 0x13) g_EditSocial.Color = 0;   // 0x007f67f8
    return;

L_478b1c:   // 0x478b1c
    g_SocialEditLine = 5;   // 0x007f67fc
    g_0x00809434 = zero;
    g_0x00809438 = zero;
    strcpy(g_EditSocial.Name, g_0x0062ffe0);  // 0x007F62E8; 0x005c63c0
    goto Lret;

L_478b3b:   // 0x478b3b
    if (g_CurrentSocial != -1) return;   // 0x00605438
    g_CurrentSocial = (v + g_SocialPage * 12) * 8 - 0x1c8;   // 0x00605438; 0x007f67f9
    return;

L_478b66:   // 0x478b66
    cc = g_EditHotButtonId;   // 0x007f67fa
    memcpy(&g_Socials[cc % 12 + cc / 12 * 12],  // 0x005c6c50
                 &g_EditSocial, sizeof(EQSOCIAL));   // 0x007F62E8
    cc = g_EditHotButtonId;   // 0x007f67fa
    g_SocialDirty[cc / 12][cc % 12] = 1;
    Unknown5F2E0 = zero;
    SocialEditOpen = zero;
    g_SocialEditLine |= 0xff;   // 0x007f67fc
    g_pEverQuest->saveCustom(); // 0x00548348
    this->Deactivate();
    CurrentScreen = 3;
    LastActionCode |= 0xffff;
    PressedAction |= 0xffff;
    ReleasedAction |= 0xffff;
    { this->Activate(); if (g_0x0063beb0 != 2) return; g_ScreenMode = 2; goto L_478ab4; }

L_478c0c:   // 0x478c0c
    {
        int w; w = v;
        switch (w) {
        case 0x4e: goto L_478cc6;
        case 0x4f: goto L_478ca8;
        case 0xe3: goto L_478c90;
        case 0xe4: goto L_478c52;
        case 0xe5:
            Unknown5F2E0 = zero;
            g_SocialEditLine |= 0xff;   // 0x007f67fc
            SocialEditOpen = zero;
            this->Deactivate();
            CurrentScreen = 0;
            goto L_478a83;
        }
        return;
    }

L_478c52:   // 0x478c52
    Unknown5F2E0 = zero;
    g_SocialEditLine |= 0xff;   // 0x007f67fc
    SocialEditOpen = zero;
L_478c65:   // 0x478c65 (case 0xe4)
    this->Deactivate();
    CurrentScreen = 2;
L_478c73:   // 0x478c73
    LastActionCode |= 0xffff;
    PressedAction |= 0xffff;
    ReleasedAction |= 0xffff;
    { int dk = zero; if (dk != zero) goto L_478a83; }
    goto L_47d584;

L_478c90:   // 0x478c90
    Unknown5F2E0 = zero;
    g_SocialEditLine |= 0xff;   // 0x007f67fc
    SocialEditOpen = zero;
    this->Deactivate();
    CurrentScreen = 1;
    LastActionCode |= 0xffff;
    PressedAction |= 0xffff;
    ReleasedAction |= 0xffff;
    goto L_47d584;
L_s2e3: this->Deactivate(); CurrentScreen = 1; LastActionCode |= 0xffff; PressedAction |= 0xffff; ReleasedAction |= 0xffff; goto L_47d584;
L_478572:   // 0x478572 (case 0xe3)
    this->Deactivate();
    CurrentScreen = 1;
    LastActionCode |= 0xffff; PressedAction |= 0xffff; ReleasedAction |= 0xffff; goto L_47d584;

L_478ca8:   // 0x478ca8
    if (++g_SocialPage > 9) g_SocialPage = 0;   // 0x007f67f9
    return;

L_478cc6:   // 0x478cc6
    if (--g_SocialPage >= 0) return;   // 0x007f67f9
    g_SocialPage = 9;   // 0x007f67f9
    }
    goto L_478cd9;

L_478cd9:   // 0x478cd9
    if (buttonId != 1) return;
    if (ACH < 0x39) return;
    if (ACH > 0x44) return;
    g_0x0079856c = 0;
    g_pEverQuest->TextIORedrawPending = 1;
    g_EditHotButtonId = (short)(actionCode + g_SocialPage * 12 - 0x39);   // 0x007f67f9, 0x007f67fa
    cc = g_EditHotButtonId;   // 0x007f67fa
    memcpy(&g_EditSocial,  // 0x007F62E8; 0x005c6c50
                 &g_Socials[cc % 12 + cc / 12 * 12], sizeof(EQSOCIAL));
    g_SocialEditLine |= 0xff;   // 0x007f67fc
    this->Deactivate();
    CurrentScreen = 3;
    LastActionCode |= 0xffff;
    PressedAction |= 0xffff;
    ReleasedAction |= 0xffff;
    SocialEditOpen = 1;
    goto L_47d584;
    }
    goto L_478d97;

L_478d97:   // 0x478d97
    if (CurrentScreen == 4) {
    if (MouseIsDown != 0 && G798628L == 0) {

    if (g_0x00798624 != 0 && buttonId == 1) {
    // 0x478dce
    if (LootOpen != 0 && ACH >= 0x113 && ACH <= 0x122) {
        int v = *(int*)((char*)this + 0x62ec4 + (actionCode + ItemListPage * 2) * 4);   // = ItemList[actionCode + ItemListPage * 2 - 0x113]; raw on purpose (the named form measured other bytes)
        if (v != 0) {
            g_pItemData->Item = (EQ_Item*)v;
            g_pItemData->Activate();
        }
    }
    // 0x478e1c
    if (MerchantOpen != 0 && actionCode >= 0x104 && actionCode <= 0x10f) {
        int v = *(int*)((char*)this + (actionCode + ItemListPage * 2 + 0x18bc0) * 4);   // = ItemList[actionCode + ItemListPage * 2 - 0x104]; raw on purpose (the named form measured other bytes)
        if (v != 0) {
            g_pItemData->Item = (EQ_Item*)v;
            g_pItemData->Activate();
        }
    }
    // 0x478e6a
    if (BankOpen != 0 && actionCode >= 0xaa && actionCode <= 0xb1) {
        int v;
        if (HouseBankOpen != 0)
            v = *(int*)((char*)this + actionCode * 4 - 0x1e4);   // = HouseBankItems[actionCode - 0xaa]; raw on purpose (the named form measured other bytes)
        else
            v = *(int*)((char*)g_pCharInfo + actionCode * 4 + (EQ_OFFSET(EQ_PC, InventoryBankItem) - 0xAA * 4));
        if (v != 0) {
            g_pItemData->Item = (EQ_Item*)v;
            g_pItemData->Activate();
        }
    }
    // 0x478ebd
    if (actionCode >= 1 && actionCode <= 0x1d) {
        if (InspectActive != 0) {
            if (actionCode >= 0x16) return;
            g_pItemData->InspectSlot = ACH;
            g_pItemData->Activate();
            return;
        }
        // 0x478efb
        {
            int v = (int)g_pCharInfo->Inventory[actionCode];
            if (v != 0) {
                g_pItemData->Item = (EQ_Item*)v;
                g_pItemData->Activate();
            }
        }
    }
    // 0x478f1f
    if (TradeOpen == 0) return;
    if (g_pTradeTarget == 0) return;
    if (actionCode >= 0x12c && actionCode <= 0x133) {
        int v = *(int*)((char*)this + 0x62d6c + actionCode * 4);   // = TradeTargetItems[actionCode - 0x12c]; raw on purpose (the named form measured other bytes)
        if (v != 0) {
            g_pItemData->Item = (EQ_Item*)v;
            g_pItemData->Activate();
        }
    }
    // 0x478f6d
    if (actionCode < 0x136) return;
    if (actionCode > 0x13d) return;
    {
        int v = *(int*)((char*)this + 0x62d64 + actionCode * 4);   // = TradeMyItems[actionCode - 0x136]; raw on purpose (the named form measured other bytes)
        if (v == 0) return;
        g_pItemData->Item = (EQ_Item*)v;
    }
L_478eee:   // 0x478eee -> 0x47d588
    g_pItemData->Activate();
    return;
    }

L_478fa8:   // 0x478fa8 -- fall-out of the inverted-guard brace (WINNING SHAPE #4)
    if (buttonId != 0) return;
    PressedAction = actionCode;
    ReleasedAction |= 0xffff;
    if (actionCode != 0x2a) return;
    if (MerchantOpen != 0) return;
    if (LootOpen != 0) return;
    if (BankOpen != 0) return;
    if (SkillsSubScreen == 0) return;
    goto L_47d124;
    }
    goto L_479003;
L_47cf53:
    g_pEverQuest->dsp_chat(tbuf, 0xf, 1); // 0x00537f99
    goto Lret;
L_47cc23:
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTED_SCRIBING_SPELL, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    goto Lret;


L_479003:   // 0x479003
    if (g_WaitingForServerAck != 0) goto Lret;
    {
    // wnd inlined: the original re-tests TradeOpen at each site
        int* q314;
        int w314;
        q314 = &TradeOpen;
        w314 = *q314;
        if (w314 == 0) goto L_47906b;
        if (TradeAcceptedSelf == 0) goto L_47902d;
        if (TradeAcceptedOther != 0) goto Lret;
L_47902d: w314 |= zero;
        if (w314 == 0) goto L_47906b;
        if (q314[2] == 0) goto L_47905b;   // = q314[2] is TradeAcceptedSelf; raw on purpose (the named form measured other bytes)
        if (actionCode != 0x144) {
        goto L_479041;
L_dd_msg:   // case 0xdd's message arm, parked AFTER the 0x2f09 copy on purpose
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_THE_OPTIONS_MENU_MAY_ONLY_BE, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
        goto Lret;
        }
L_47905b:
        w314 = *q314;
        if (w314 == 0) goto L_47906b;
        if (TradeInputEnabled == 0) goto Lret;
    }
L_47906b:
    if (MerchantOpen != 0 && MerchantReady == 0) goto Lret;
    if (LootOpen != 0 && LootReady == 0) goto Lret;
    if (G798628L == 0) {
    if (buttonId == 0 && actionCode == 0x27) goto L_4790d1;
    if (buttonId != 1) goto L_479572;
    if (actionCode == 0x38) goto L_4790d1;
    if (actionCode == 0x20) goto L_4790d1;
    goto L_47914a;
    }
    goto L_47913f;
L_4790d1:
    if (g_pBook->Active != 0 && DetailedInventoryOpen == 0) goto Lret;
    DetailedInventoryOpen ^= 1;
    if (DetailedInventoryOpen != 0) {
        D(0x98b64) = 1; D(0x98b6c) = 1; D(0x98b70) = 1; D(0x98b68) = 1;
    } else {
        D(0x98b64) = 0; D(0x98b6c) = 0; D(0x98b70) = 0; D(0x98b68) = 0;
    }
    this->Deactivate();
    ShowCharacterDoll = 1;
    CurrentScreen = 4;
    goto L_47d584;

L_47913f:
    if (buttonId == 1) {
L_47914a:
    if (g_0x00798624 != 0) goto L_47b155;
    if (BankOpen == 0) goto L_4793a0;
    if (ACH < 0xaa || ACH > 0xb1) goto L_4793a0;
    if (HouseBankOpen != 0) {
    wA = (EQ_Container*)(D(actionCode * 4 - 0x1e4));
    if (wA == 0) goto L_4793a0;
    if (wA->Type != 1) goto L_4793a0;
    if (wA->isOpen == 1) {
    if (g_pBag1->IsActive() == 0) goto L_4791f4; // 0x0049cdab
    if ((int)g_pBag1->Container == (int)wA) {
        pov = (int)wA; pov |= zero;
    L_4791d3:
        ((EQ_Container*)pov)->isOpen = 0;
        g_pBag1->Deactivate();
        pgv = g_pBag1;
    L_4791e9:
        pgv->Container = 0;
        goto L_47938e;
    }
    goto L_4791f4;

L_4791f4:
    if (g_pBag2->IsActive() == 0) goto L_47938e; // 0x0049cdab
    if ((int)g_pBag2->Container != (int)wA) goto L_47938e;
    pov = (int)wA;
    ((EQ_Container*)pov)->isOpen = 0; g_pBag2->Deactivate(); goto L_d2297c;
    }
    goto L_479222;

L_479222:
    if (g_pBag1->IsActive() == 0) { pov = (int)wA; goto L_4792ec; } // 0x0049cdab
    goto L_479233;
L_479233:
    if (g_pBag2->IsActive() != 0) goto L_47938e; // 0x0049cdab
    pov = (int)wA;
    goto L_479342;
    }
    goto L_47924e;

L_47924e:
    wB = (EQ_Container*)(*(int*)((char*)g_pCharInfo + actionCode * 4 + (EQ_OFFSET(EQ_PC, InventoryBankItem) - 0xAA * 4)));
    if (wB == 0) goto L_4793a0;
    if (wB->Type != 1) goto L_4793a0;
    if (wB->isOpen == 1) {
        if (g_pBag1->IsActive() == 0) goto L_47929c; // 0x0049cdab
        if ((int)g_pBag1->Container == (int)wB) {
        pov = (int)wB; pov |= zero;
        ((EQ_Container*)pov)->isOpen = 0;
        g_pBag1->Deactivate();
        pgv = g_pBag1;
        pgv->Container = 0;
        goto L_47938e; } goto L_47929c;
    L_47929c:
        if (g_pBag2->IsActive() == 0) goto L_47938e; // 0x0049cdab
        if ((int)g_pBag2->Container != (int)wB) goto L_47938e;
        pov = (int)wB;
    L_4792c5:
        ((EQ_Container*)pov)->isOpen = 0;
        g_pBag2->Deactivate();
    L_d2297c:
        pgv = g_pBag2;
        pgv->Container = 0;
        goto L_47938e;
    }
    goto L_4792e0;

L_4792e0:
    if (g_pBag1->IsActive() == 0) { pov = (int)wB; goto L_4792ec; } // 0x0049cdab
    goto L_479330;
L_4792ec:
    ((EQ_Container*)pov)->isOpen = 1;
    g_pBag1->Container = (EQ_Container*)pov;
    { int bagSlotCode = ACH; if (bagSlotCode != bagSlotCode) g_pBag1->InventorySlot = (short)bagSlotCode; g_pBag1->Activate(bagSlotCode - 0xa2); } g_pBag1->InventorySlot = (short)(actionCode - 0xaa);   // 0x0043d728; e7 ft5: bagSlotCode second use in a self-compare dead edge BEFORE the call (no slot across the call)
    pgv = g_pBag1;
    goto L_479384;
L_479330:
    if (g_pBag2->IsActive() != 0) goto L_47938e; // 0x0049cdab
    pov = (int)wB;
L_479342:
    ((EQ_Container*)pov)->isOpen = 1;
    g_pBag2->Container = (EQ_Container*)pov;
    { int bagSlotCode = ACH; if (bagSlotCode != bagSlotCode) g_pBag2->InventorySlot = (short)bagSlotCode; g_pBag2->Activate(bagSlotCode - 0xa2); } g_pBag2->InventorySlot = (short)(actionCode - 0xaa);   // 0x0043d728; e7 ft5
    pgv = g_pBag2;
L_479384:
    pgv->BankBag = 1;
L_47938e:
    if (g_0x00798624 != 0) goto L_47b155;
L_4793a0:
    if (actionCode < 0x16 || actionCode > 0x1d) goto L_47b155;
    if (InspectActive != 0) goto L_47b155;
    {
        pitA = (EQ_Container*)(g_pCharInfo->Inventory[actionCode]);
        if (pitA == 0) goto L_4794fe;
        if (pitA->Type != 1) goto L_4794fe;
        if (pitA->isOpen == 1) {
            if (g_pBag1->IsActive() != 0 && // 0x0049cdab
                (int)g_pBag1->Container == (int)pitA) {
                pov = (int)pitA;
                ((EQ_Container*)pov)->isOpen = 0;
                g_pBag1->Deactivate();
                pgv = g_pBag1;
                goto L_47946c;
            }
            if (g_pBag2->IsActive() == 0) goto L_4794fe; // 0x0049cdab
            if ((int)g_pBag2->Container != (int)pitA) goto L_4794fe;
            pov = (int)pitA;
            ((EQ_Container*)pov)->isOpen = 0;
            g_pBag2->Deactivate();
            pgv = g_pBag2;
        L_47946c:
            pgv->Container = 0;
            goto L_4794fe;
        }
        if (g_pBag1->IsActive() == 0) { // 0x0049cdab
            pov = (int)pitA;
            ((EQ_Container*)pov)->isOpen = 1;
            g_pBag1->Container = (EQ_Container*)pov;
            { int bagSlotCodeB = ACH; if (bagSlotCodeB != bagSlotCodeB) g_pBag1->InventorySlot = (short)bagSlotCodeB; g_pBag1->Activate(bagSlotCodeB - 0x16); }   // 0x0043d728
            pgv = g_pBag1;
            goto L_4794ed;
        }
        if (g_pBag2->IsActive() != 0) goto L_4794fe; // 0x0049cdab
        pov = (int)pitA;
        ((EQ_Container*)pov)->isOpen = 1;
        g_pBag2->Container = (EQ_Container*)pov;
        { int bagSlotCodeB = ACH; if (bagSlotCodeB != bagSlotCodeB) g_pBag2->InventorySlot = (short)bagSlotCodeB; g_pBag2->Activate(bagSlotCodeB - 0x16); }   // 0x0043d728
        pgv = g_pBag2;
    L_4794ed:
        pgv->InventorySlot = actionCode;
    }
L_4794fe:
    {
        pitA = (EQ_Container*)(g_pCharInfo->Inventory[actionCode]);
        if (pitA == 0) goto L_47b155;
        if (pitA->Type != 2) goto L_47b155;
        if (g_pBook->Active != 0) {
            if (g_pBook->IsActive() == 0) goto L_47b14f; // 0x0049cdab
            if ((int)g_pBook->Item != (int)pitA) goto L_47b14f;
            g_pBook->Deactivate();
            goto L_47b14f;
        }
        g_pBook->Item = (EQ_Note*)pitA;
        g_pBook->Item->SendTextRequestMsg(); // 0x004ce45d
    }
    }
    goto L_479572;

L_479572:   // 0x479572
    if (buttonId != 0) goto L_47b155;
    if (actionCode != 0x20) goto L_4796c9;
    if (g_pDisplay->CursorMoneyType!= 0) {
    // 0x479595
    moneyMsg.from = 0;
    moneyMsg.to = 1;
    if (g_pCharInfo->CursorPlatinum > 0) {
        moneyMsg.typeFrom = 3;
        moneyMsg.amt = g_pCharInfo->CursorPlatinum;
        g_pCharInfo->Platinum += g_pCharInfo->CursorPlatinum;
    } else if (g_pCharInfo->CursorGold > 0) {
        moneyMsg.typeFrom = 2;
        moneyMsg.amt = g_pCharInfo->CursorGold;
        g_pCharInfo->Gold += g_pCharInfo->CursorGold;
    } else if (g_pCharInfo->CursorSilver > 0) {
        moneyMsg.typeFrom = 1;
        moneyMsg.amt = g_pCharInfo->CursorSilver;
        g_pCharInfo->Silver += g_pCharInfo->CursorSilver;
    } else if (g_pCharInfo->CursorCopper > 0) {
        moneyMsg.typeFrom = 0;
        moneyMsg.amt = g_pCharInfo->CursorCopper;
        g_pCharInfo->Copper += g_pCharInfo->CursorCopper;
    }
    // 0x479626
    moneyMsg.typeTo = moneyMsg.typeFrom;
    if (moneyMsg.amt <= 0) goto L_4796c9;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    g_pCharInfo->CursorPlatinum = 0;
    g_pCharInfo->CursorGold = 0;
    g_pCharInfo->CursorSilver = 0;
    g_pCharInfo->CursorCopper = 0;
    g_pDisplay->CursorMoneyType= 0;
    goto L_4796c9;
    }
    goto L_479687;

L_479687:   // 0x479687
    if (g_pCharInfo->Inventory[0] != 0)
        g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
    // 0x4796a6
    AutoInventory(g_pCharInfo, g_pCharInfo->Inventory, 0);   // 0x004f0eeb
    if (g_pCharInfo->Inventory[0] == 0) goto Lret;

L_4796c9:   // 0x4796c9
    {
        int a = ACH;
        dsp = g_pDisplay;
        switch (a) {
    case 0x1e:  // 0x4796f5
        this->Deactivate();
        CurrentScreen = 4;
        if (SkillsSubScreen == 0) SkillsSubScreen = 1;
        goto L_47972f;
    case 0x1f:  // 0x479715
        this->Deactivate();
        CurrentScreen = 4;
        if (SkillsSubScreen != 0) SkillsSubScreen = 0;
        goto L_47972f;
    case 0x21: goto L_47973b;
    case 0x22: goto L_4798fe;
    case 0x28: goto L_479a14;
    case 0x29: goto L_479a62;   // the reference order, not the case value order
    case 0x23: goto L_479aca;
    case 0x24: goto L_47a045;
    case 0x25: goto L_47a141;
    case 0x26: goto L_47a212;
    case 0x20:
    case 0x27: goto L_47b155;
    case 0x66: goto L_47a00d;
    case 0xaa: case 0xab: case 0xac: case 0xad:
    case 0xae: case 0xaf: case 0xb0: case 0xb1: goto L_47a9e9;
    case 0xb4: goto L_47a76a;
    case 0xb5: goto L_47a5fd;
    case 0xb6: goto L_47a4a1;
    case 0xb7: goto L_47a2fa;
    case 0xb8: goto L_47a0cf_b8;
    case 0x110: case 0x123: goto L_47b0e0;
    case 0x111: case 0x124: goto L_47b10b;
    case 0x112: goto L_47b102;
    case 0x143: goto L_47b081;
    case 0x144: goto L_47b01a;
        }
        goto L_47b155;
    }
    goto L_47a0cf;

L_47972f:   // 0x47972f
    this->Activate();
    goto L_47b14f;

L_47973b:   // 0x47973b (case 0x21)
    if (g_FastItemDestroy == 0) {   // 0x00798b1c
    {
        int item = (int)g_pCharInfo->Inventory[0];
        if (item != 0) {
            build_token_string_PARAM(g_pRequestor->Message, (int)(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT_TO), ((EQ_Item*)item)->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        } else {
            if (g_pDisplay->CursorMoneyType== 0) goto L_47b155;
            strcpy(g_pRequestor->Message,  // 0x005c63c0
                         g_pStringTable->getString(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT, (bool*)(zero))); // 0x007f9490; 0x00550efe
        }
    }
    // 0x4797a1
    g_pRequestor->RequestType = 5;
    g_pRequestor->Activate();
    g_pRequestor->ExpireTime = (int)g_pDisplay->GameTimeMs+ 0x2710;
    goto L_47b14f;
    }
    goto L_4797d9;

L_4797d9:   // 0x4797d9
    if (g_pCharInfo->Inventory[0] != 0) {
        moveMsg.to = -1;
        moveMsg.from = 0;
        moveMsg.qty = 0;
        send_message((void*)&g_world, OP_MoveItem, &moveMsg, sizeof(moveMsg), 1);   // 0x0054e51a
        g_pDisplay->CursorHasItem= 0;
        ::operator delete(((void*)g_pCharInfo->Inventory[0]));  // 0x005c63b3
        g_pCharInfo->Inventory[0] = 0;
        goto L_47b14f;
    }
    goto L_479839;

L_479839:   // 0x479839
    if (g_pDisplay->CursorMoneyType== 0) goto L_47b155;
    moneyMsg.to = -1;
                 // writes of this SAME object -- one struct, three contiguous fields, not moveMsg
    moneyMsg.from = 0;
    {
        int* amt = &g_pCharInfo->CursorPlatinum;
        if (*amt > 0) moneyMsg.typeFrom = 3;
        else {
            amt = &g_pCharInfo->CursorGold;
            if (*amt > 0) moneyMsg.typeFrom = 2;
            else {
                amt = &g_pCharInfo->CursorSilver;
                if (*amt > 0) moneyMsg.typeFrom = 1;
                else {
                    amt = &g_pCharInfo->CursorCopper;
                    if (*amt <= 0) goto L_4798a0;
                    moneyMsg.typeFrom = 0;
                }
            }
        }
        moneyMsg.amt = *amt;
    }
L_4798a0:
    if (moneyMsg.amt <= 0) goto L_47b155;
    moneyMsg.typeTo = moneyMsg.typeFrom;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    g_pDisplay->CursorMoneyType= 0;
    g_pCharInfo->CursorPlatinum = 0;
    g_pCharInfo->CursorGold = 0;
    g_pCharInfo->CursorSilver = 0;
    g_pCharInfo->CursorCopper = 0;
    goto L_47b14f;

L_4798fe:   // 0x4798fe (case 0x22)
    if (InspectActive != 0) {
        if (g_0x0063beb0 == 2) {
            g_ScreenMode = 2;
            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            PreviousScreen = 0;
        }
        // 0x47992b
        this->Deactivate();
        CurrentScreen = PreviousScreen;
        goto L_47d584;
    }
    goto L_479943;

L_479943:   // 0x479943
    if (BankOpen != 0) {
        if (HouseBankOpen != 0) {
        g_pEqSoundManager->SetMusicSelection(3, 0); // 0x004d54c1
        this->ClearHouseBank(); // 0x00494e20
        goto Lret;
        }
    L_47996d:
        g_pEverQuest->LeaveBankMode(1); // 0x00528c88
        goto Lret;
    }
    goto L_47997f;

L_47997f:
    if (MerchantOpen != 0 && g_pMerchant != 0) { this->ClearItems(); goto Lret; } // 0x0047f0bb
    if (LootOpen != 0 && g_pCorpse != 0) { this->ClearLoot(); goto Lret; } // 0x0047f279
    if (TradeOpen != 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_CANCEL_OR_COMPLETE_THE, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        goto Lret;
    }
    // 0x4799ce
    this->Deactivate();
    CurrentScreen = ReturnScreen;
    LastActionCode |= 0xffff;
    PressedAction |= 0xffff;
    ReleasedAction |= 0xffff;
    this->Activate();
    if (g_0x0063beb0 != 2) goto Lret;
    g_ScreenMode = 2;
    goto L_47d96e;

L_479a62:   // 0x479a62 (case 0x29)
    if (MerchantOpen != 0) goto L_47b155;
    if (LootOpen != 0) goto L_47b155;
    if (BankOpen != 0) goto L_47b155;
    if (SkillsSubScreen == 0) goto L_47b155;
    if ((int)SkillListTop >= SkillListCount - 6) goto L_47b155;
    SkillListTop = (short)(SkillListTop + 1);
    this->UpdateScrollbarPosition(1); // 0x0047e235
    goto L_47b14f;

L_479a14:   // 0x479a14 (case 0x28)
    if (MerchantOpen != 0) goto L_47b155;
    if (LootOpen != 0) goto L_47b155;
    if (BankOpen != 0) goto L_47b155;
    if (SkillsSubScreen == 0) goto L_47b155;
    if (SkillListTop <= 0) goto L_47b155;
    SkillListTop = (short)(SkillListTop - 1);
    this->UpdateScrollbarPosition(-1); // 0x0047e235
    goto L_47b14f;

L_479aca:   // 0x479aca (case 0x23)
    if (dsp->CursorMoneyType != 0) {
    moneyMsg.from = 0;
    moneyMsg.to = 1;
    if (BankOpen == 0) goto L_479cdf;
    if (HouseBankOpen != 0) goto L_479cdf;
    lv = dsp->CursorMoneyType;
    if (lv != 1) goto L_479aca_n1;
L_479e5f:   // 0x479e5f
    if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a929;
    g_pCharInfo->Platinum += g_pCharInfo->CursorPlatinum;
    { int dk = zero; if (dk != zero) goto L_479e78; }
    goto L_47a7fc;
L_479aca_n1:
    if (lv == 2) {
        if (g_pCharInfo->CursorGold <= 0) goto L_47a929;
        moneyMsg.amt = g_pCharInfo->CursorGold;
        g_pCharInfo->Platinum += g_pCharInfo->CursorGold / 10;
        goto L_47a84d;
    }
    if (lv == 3) {
        if (g_pCharInfo->CursorSilver <= 0) goto L_47a929;
        moneyMsg.amt = g_pCharInfo->CursorSilver;
        g_pCharInfo->Platinum += g_pCharInfo->CursorSilver / 100;
        goto L_47a89c;
    }
    if (lv != 4) goto L_47a929;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a929;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->Platinum += g_pCharInfo->CursorCopper / 1000;
    goto L_47a8e9;
    }
    goto L_479b94;

L_47a9c2:
    if (g_pCharInfo->BankPlatinum <= 0) goto L_47b155;
    g_pHSlider->Activate(&g_pCharInfo->BankPlatinum, 1, 2);   // 0x00497c62
    goto L_47b155;
L_47a993:   // 0x47a993
    if (HouseBankOpen != 0) {
    if (D(0xe4) <= 0) goto L_47b155;
    g_pHSlider->HouseBankMove = 1;
    g_pHSlider->Activate(HouseBankMoney, 1, 7);   // 0x00497c62
    goto L_47b155;
    }
    goto L_47a9c2;

L_47a045:   // 0x479bbf (case 0x24)
    if (dsp->CursorMoneyType != 0) {
    moneyMsg.from = 0;
    moneyMsg.to = 1;
    if (BankOpen != 0 && HouseBankOpen == 0) {
    lv = dsp->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a929;
        g_pCharInfo->Gold += g_pCharInfo->CursorPlatinum * 10;
        moneyMsg.amt = g_pCharInfo->CursorPlatinum;
        g_pCharInfo->CursorPlatinum = 0;
        moneyMsg.typeFrom = 3;
        moneyMsg.typeTo = 2;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1); goto L_47a929;   // 0x0054e51a
    }
    if (lv == 2) goto L_479e78;
    if (lv == 3) {
        if (g_pCharInfo->CursorSilver <= 0) goto L_47a929;
        moneyMsg.amt = g_pCharInfo->CursorSilver;
        g_pCharInfo->Gold += g_pCharInfo->CursorSilver / 10;
L_479c62:   // 0x479c62
        g_pCharInfo->CursorSilver = g_pCharInfo->CursorSilver % 10;
        moneyMsg.typeFrom = 1;
        moneyMsg.typeTo = 2;
        goto L_47a8be;
    }
    if (lv != 4) goto L_47a929;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a929;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->Gold += g_pCharInfo->CursorCopper / 100;
L_479cb7:   // 0x479cb7
    g_pCharInfo->CursorCopper = g_pCharInfo->CursorCopper % 100;
    moneyMsg.typeFrom = 0;
    moneyMsg.typeTo = 2;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    goto L_47a929;
    }
    goto L_479cdf;
    }
    goto L_479d36;

L_479cdf:   // 0x479cdf
    lv = dsp->CursorMoneyType;
    if (lv == 1) goto L_479e5f;
    if (lv == 2) goto L_479e78;
    if (lv == 3) goto L_479ea4;
    if (lv != 4) goto L_47a929;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a929;
    g_pCharInfo->Copper += g_pCharInfo->CursorCopper;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->CursorCopper = 0;
    moneyMsg.typeFrom = 0;
    moneyMsg.typeTo = 0;
    { int dk = zero; if (dk != zero) goto L_479d36; }
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1); goto L_47a929;   // 0x0054e51a


L_47a141:   // 0x479d63 (case 0x25)
    if (dsp->CursorMoneyType != 0) {
    moneyMsg.from = 0;
    moneyMsg.to = 1;
    if (BankOpen != 0 && HouseBankOpen == 0) {
    lv = dsp->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a929;
        g_pCharInfo->Silver += g_pCharInfo->CursorPlatinum * 100;
L_479dad:   // 0x479dad
        moneyMsg.amt = g_pCharInfo->CursorPlatinum;
        g_pCharInfo->CursorPlatinum = 0;
        moneyMsg.typeFrom = 3;
        moneyMsg.typeTo = 1;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
        goto L_47a929;
    }
    if (lv == 2) {
        if (g_pCharInfo->CursorGold <= 0) goto L_47a929;
        g_pCharInfo->Silver += g_pCharInfo->CursorGold * 10;
L_479deb:   // 0x479deb
        moneyMsg.amt = g_pCharInfo->CursorGold;
        g_pCharInfo->CursorGold = 0;
        moneyMsg.typeFrom = 2;
        moneyMsg.typeTo = 1;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
        goto L_47a929;
    }
    if (lv == 3) goto L_479ea4;
    if (lv != 4) goto L_47a929;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a929;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->Silver += g_pCharInfo->CursorCopper / 10;
    { int dk = zero; if (dk != zero) goto L_479e5f; }
L_479e3c:   // 0x479e3c
    g_pCharInfo->CursorCopper = g_pCharInfo->CursorCopper % 10;
    moneyMsg.typeFrom = 0;
    moneyMsg.typeTo = 1;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a; mov [ebp-0xc],eax
    goto L_47a929;
    }
    lv = dsp->CursorMoneyType;
    if (lv == 1) goto L_479e5f;
    if (lv == 2) goto L_479e78;
    if (lv == 3) goto L_479ea4;
    if (lv != 4) goto L_47a929;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a929;
    g_pCharInfo->Copper += g_pCharInfo->CursorCopper;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->CursorCopper = 0;
    moneyMsg.typeFrom = 0;
    moneyMsg.typeTo = 0;
    { int dk = zero; if (dk != zero) goto L_479e5f; if (dk != zero) goto L_479e78; if (dk != zero) goto L_479ea4; }
    goto L_47a816;


L_479e78:   // 0x479e78
    if (g_pCharInfo->CursorGold <= 0) goto L_47a929;
    g_pCharInfo->Gold += g_pCharInfo->CursorGold;
    { int dk = zero; if (dk != zero) goto L_479ea4; }
L_479e8c:   // 0x479e8c
    moneyMsg.amt = g_pCharInfo->CursorGold;
    g_pCharInfo->CursorGold = 0;
    coin = 2;
    moneyMsg.typeFrom = coin; moneyMsg.typeTo = coin; send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1); goto L_47a929;   // 0x0054e51a


L_479ea4:   // 0x479ea4
    if (g_pCharInfo->CursorSilver <= 0) goto L_47a929;
    g_pCharInfo->Silver += g_pCharInfo->CursorSilver;
L_479eb8:   // 0x479eb8
    moneyMsg.amt = g_pCharInfo->CursorSilver;
    g_pCharInfo->CursorSilver = 0;
    moneyMsg.typeFrom = 1;
    moneyMsg.typeTo = 1;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    goto L_47a929;
    }
    goto L_479ed8;


L_47a212:   // 0x479f05 (case 0x26)
    if (dsp->CursorMoneyType != 0) {
    moneyMsg.from = 0;
    moneyMsg.to = 1;
    if (BankOpen != 0 && HouseBankOpen == 0) {
    lv = dsp->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a0c7;
        g_pCharInfo->Copper += g_pCharInfo->CursorPlatinum * 1000;
        goto L_47a3a5;
    }
    if (lv == 2) {
        if (g_pCharInfo->CursorGold <= 0) goto L_47a0c7;
        g_pCharInfo->Copper += g_pCharInfo->CursorGold * 100;
        goto L_47a3dd;
    }
    if (lv != 3) goto L_47a080;
    if (g_pCharInfo->CursorSilver <= 0) goto L_47a0c7;
    g_pCharInfo->Copper += g_pCharInfo->CursorSilver * 10;
    goto L_47a417;
    }
    goto L_cj;
    }
    goto L_479fe0;

L_cj:
    lv = dsp->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_c7_1;
        g_pCharInfo->Platinum += g_pCharInfo->CursorPlatinum;
        goto L_47a03f;
    }
    { int dk = zero; if (dk != zero) goto L_479fe0; }
    goto L_479f9c;

L_479f9c:   // 0x479f9c
    if (lv != 2) {
    if (lv != 3) goto L_47a080;
    goto L_lv3u;
L_lv3u:
    if (g_pCharInfo->CursorSilver <= 0) goto L_47a0c7;
    g_pCharInfo->Silver += g_pCharInfo->CursorSilver;
    moneyMsg.amt = g_pCharInfo->CursorSilver;
    g_pCharInfo->CursorSilver = 0;
    moneyMsg.typeFrom = 1;
    moneyMsg.typeTo = 1;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    goto L_47a0c7;


L_47a00d:   // 0x47a00d (actionCode == 0x66)
    if (dsp->CursorMoneyType == 0) goto L_47b155;
    moneyMsg.from = 0;
    moneyMsg.to = 1;
L_47a020:
    lv = dsp->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_c7_2;
        g_pCharInfo->Platinum += g_pCharInfo->CursorPlatinum;
        goto L_47a03f;
    }
    goto L_c2a;

L_c2a:
    if (lv != 2) {
        if (lv != 3) goto L_47a080;
        goto L_lv3u;
    }
    goto L_47a054;

L_47a7fc:   // 0x47a7fc
    moneyMsg.amt = g_pCharInfo->CursorPlatinum;
    g_pCharInfo->CursorPlatinum = 0;
    coin = 3;
L_47a80f:
    moneyMsg.typeFrom = coin;
    moneyMsg.typeTo = coin;
L_47a818:
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a; 44c853f2: literal mints no web -- kills the sole `mov edi,0x7952fc`
L_47a929:
    (*(CDisplay**)0x007f9510)->CursorMoneyType = 0;   // left on purpose (measured): literal-address dsp load at the join, kept OUT of the guards' dsp web
L_47a931:
    if (g_pCharInfo->CursorPlatinum > 0) {
        g_pDisplay->CursorMoneyType= 1;
        goto L_47b14f;
    }
    if (g_pCharInfo->CursorGold > 0) {
        g_pDisplay->CursorMoneyType= 2;
        goto L_47b14f;
    }
    if (g_pCharInfo->CursorSilver > 0) {
        g_pDisplay->CursorMoneyType= 3;
        goto L_47b14f;
    }
    if (g_pCharInfo->CursorCopper <= 0) goto L_47b155;
    g_pDisplay->CursorMoneyType= 4;
    goto L_47b14f;

L_47a03f:   // 0x47a03f
    moneyMsg.amt = g_pCharInfo->CursorPlatinum;
    g_pCharInfo->CursorPlatinum = 0;
    moneyMsg.typeFrom = 3;
    moneyMsg.typeTo = 3;
    goto L_47a0ad;
    }
    goto L_47a054;
    do {
    if (lv == 0x55) {
L_479fe0:   // 0x479fe0
    if (g_pCharInfo->Copper <= 0) goto L_47b155;
    if (g_pEQMain->MerchantOpen != 0) goto L_47b155;
    g_pHSlider->Activate(&g_pCharInfo->Copper, 4, 1);
    goto L_47b14f;
    }

L_47a054:   // 0x47a054
    if (g_pCharInfo->CursorGold <= 0) goto L_47a0c7;
    g_pCharInfo->Gold += g_pCharInfo->CursorGold;
    moneyMsg.amt = g_pCharInfo->CursorGold;
    g_pCharInfo->CursorGold = 0;
    moneyMsg.typeFrom = 2;
    moneyMsg.typeTo = 2;
    { int dk = zero; if (dk != zero) goto L_47a080; }
    goto L_47a0ad;

L_47a080:   // 0x47a080
    if (dsp->CursorMoneyType != 4) goto L_47a0c7;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a0c7;
    g_pCharInfo->Copper += g_pCharInfo->CursorCopper;
L_47a094:
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->CursorCopper = 0;
    moneyMsg.typeFrom = 0;
L_47a0a8:
    moneyMsg.typeTo = 0;
L_47a0ad:
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
L_47a0c7:
    g_pDisplay->CursorMoneyType= 0;
    { int dk = zero; if (dk != zero) goto L_c7_1; }
    { int dk = zero; if (dk != zero) goto L_c7_2; }
    goto L_47a931;
L_c7_1:
    g_pDisplay->CursorMoneyType= 0;
    goto L_47a931;
L_c7_2:
    g_pDisplay->CursorMoneyType= 0;
    goto L_47a931;

L_47a0cf:   // 0x47a0cf
    ac0cf = actionCode;
    if (ac0cf <= 0x110) {
    if (ac0cf == 0x110) goto L_47b0e0;
    if (ac0cf < 0xaa) goto L_47b155;
    if (ac0cf > 0xb1) {
    if (ac0cf != 0xb4) {
    if (ac0cf != 0xb5) {
    if (ac0cf != 0xb6) {
    if (ac0cf != 0xb7) {
    if (ac0cf != 0xb8) goto L_47b155;
L_47a0cf_b8:   // case 0xb8's body, labelled so the folded switch can reach it
    if (HouseBankOpen != 0) goto L_47b155;
    if (g_pDisplay->CursorMoneyType!= 0) {
    moneyMsg.from = 0;
    moneyMsg.to = 2;
    lv = g_pDisplay->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a228;
        g_pCharInfo->BankPlatinum += g_pCharInfo->CursorPlatinum;
        moneyMsg.amt = g_pCharInfo->CursorPlatinum;
        g_pCharInfo->CursorPlatinum = 0;
        moneyMsg.typeFrom = 3;
        moneyMsg.typeTo = 3;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
        goto L_47a228;
    }
    if (lv == 2) {
        if (g_pCharInfo->CursorGold <= 0) goto L_47a228;
        g_pCharInfo->BankGold += g_pCharInfo->CursorGold;
        moneyMsg.amt = g_pCharInfo->CursorGold;
        g_pCharInfo->CursorGold = 0;
        moneyMsg.typeFrom = 2;
        moneyMsg.typeTo = 2;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
        goto L_47a228;
    }
    if (lv == 3) {
        if (g_pCharInfo->CursorSilver <= 0) goto L_47a228;
        g_pCharInfo->BankSilver += g_pCharInfo->CursorSilver;
        moneyMsg.amt = g_pCharInfo->CursorSilver;
        g_pCharInfo->CursorSilver = 0;
        moneyMsg.typeFrom = 1;
        moneyMsg.typeTo = 1;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
        goto L_47a228;
    }
    if (lv != 4) goto L_47a228;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a228;
    g_pCharInfo->BankCopper += g_pCharInfo->CursorCopper;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->CursorCopper = 0;
    moneyMsg.typeFrom = 0;
    moneyMsg.typeTo = 0;
L_47a20e:
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
L_47a228:
    g_pDisplay->CursorMoneyType= 0;
    if (g_pCharInfo->CursorPlatinum > 0) {
        g_pDisplay->CursorMoneyType= 1;
        goto L_47a2d1;
    }
    if (g_pCharInfo->CursorGold > 0) {
        g_pDisplay->CursorMoneyType= 2;
        goto L_47a2d1;
    }
    if (g_pCharInfo->CursorSilver > 0) {
        g_pDisplay->CursorMoneyType= 3;
        goto L_47a2d1;
    }
    if (g_pCharInfo->CursorCopper > 0) {
        g_pDisplay->CursorMoneyType= 4;
        goto L_47a2d1;
    }
    goto L_47a2d7;
    }
    goto L_47a280;

L_47a280:   // 0x47a280
    if (g_pCharInfo->Inventory[0] != 0) {
    {
        item = -1;
        ka = 0;
        int* p = (int*)(g_pCharInfo)->InventoryBankItem;
        do {
            if ((short)item < 0 && *p == 0) item = ka;
            ka++;
            p++;
        } while ((short)ka < 8);
        if ((short)item < 0) goto L_47a2d7;
        g_pEQMain->MoveItem(0, (short)item + 0x7d0, 0, 1); // 0x0047db86
    }
L_47a2d1:
L_47a2d7:
    if (g_pCharInfo->Inventory[0] != 0) goto L_47a2ec;
    }
    goto L_47a2df;

L_47a2df:
    g_pDisplay->CursorHasItem= 0;
    { int dk = zero; if (dk != zero) goto L_47a2ec; }
    goto L_47b14f;
L_47a2ec:
    g_pDisplay->CursorHasItem= 1;
    goto L_47b14f;
    }
    goto L_47a2fa;

L_47a2fa:   // 0x47a2fa
    if (g_pDisplay->CursorMoneyType!= 0) {
    if (HouseBankOpen != 0) goto L_47a2fa_f0;

L_47a37a:   // 0x47a37a
    moneyMsg.from = 0;
    moneyMsg.to = 2;
    lv = g_pDisplay->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a0c7;
        g_pCharInfo->BankCopper += g_pCharInfo->CursorPlatinum * 1000;
L_47a3a5:
        moneyMsg.amt = g_pCharInfo->CursorPlatinum;
        g_pCharInfo->CursorPlatinum = 0;
        moneyMsg.typeFrom = 3;
        goto L_47a0a8;
    }
    if (lv == 2) {
        if (g_pCharInfo->CursorGold <= 0) goto L_47a0c7;
        g_pCharInfo->BankCopper += g_pCharInfo->CursorGold * 100;
L_47a3dd:
        moneyMsg.amt = g_pCharInfo->CursorGold;
        g_pCharInfo->CursorGold = 0;
        moneyMsg.typeFrom = 2;
        goto L_47a0a8;
    }
    if (lv == 3) {
        if (g_pCharInfo->CursorSilver <= 0) goto L_47a0c7;
        g_pCharInfo->BankCopper += g_pCharInfo->CursorSilver * 10;
L_47a417:
        moneyMsg.amt = g_pCharInfo->CursorSilver;
        g_pCharInfo->CursorSilver = 0;
        moneyMsg.typeTo = 0;
        moneyMsg.typeFrom = 1;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a; mov [ebp-0xc],ebx; mov [ebp-0x10],eax; jmp 0x479fda (lv==3 body's cross-jumped push eax)
        { int dk = zero; if (dk != zero) goto L_lv3u; }
        goto L_47a0c7;
    }
    if (lv != 4) goto L_47a0c7;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a0c7;
    g_pCharInfo->BankCopper += g_pCharInfo->CursorCopper;
    goto L_47a094;

L_47b081:   // 0x47b081
    if (TradeOpen == 0) goto L_47b766;
    if (g_pTradeTarget == 0) goto L_47b155;
    if (TradeAcceptedSelf != 0) goto L_47b155;
    TradeAcceptedSelf = 1;
    band2.m4a.flag = (char)TradeAcceptedSelf;
    band2.m4a.id = (short)g_pTradeTarget->SpawnId;
    send_message((void*)&g_world, OP_TradeAcceptClick, &band2.m4a, 4, 1);   // 0x0054e51a
    goto L_47b14f;

    }

L_47a457:   // 0x47a457
    if (HouseBankOpen != 0) {
    if (D(0xf0) <= 0) goto L_47b155;
    g_pHSlider->HouseBankMove = 1;
    g_pHSlider->Activate(&D(0xf0), 4, 7);
    goto L_47b14f;
    }
L_47a488:
    if (g_pCharInfo->BankCopper <= 0) goto L_47b155;
    g_pHSlider->Activate(&g_pCharInfo->BankCopper, 4, 2);
    goto L_47b14f;
    }
    goto L_47a4a1;

L_47a4a1:   // 0x47a4a1  (actionCode 0xb6)
    if (g_pDisplay->CursorMoneyType!= 0) {
    if (HouseBankOpen != 0) goto L_47a4a1_ec;

L_47a511:   // 0x47a511
    moneyMsg.from = 0;
    moneyMsg.to = 2;
    lv = g_pDisplay->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a929;
        g_pCharInfo->BankSilver += g_pCharInfo->CursorPlatinum * 100;
        { int dk = zero; if (dk != zero) goto L_47a094; }
        goto L_479dad;
    }
    if (lv == 2) {
        if (g_pCharInfo->CursorGold <= 0) goto L_47a929;
        g_pCharInfo->BankSilver += g_pCharInfo->CursorGold * 10;
        goto L_479deb;
    }
    if (lv == 3) {
        if (g_pCharInfo->CursorSilver <= 0) goto L_47a929;
        g_pCharInfo->BankSilver += g_pCharInfo->CursorSilver;
        goto L_479eb8;
    }
    if (lv != 4) goto L_47a929;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a929;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->BankSilver += g_pCharInfo->CursorCopper / 10;
    { int dk = zero; if (dk != zero) goto L_479eb8; if (dk != zero) goto L_479deb; if (dk != zero) goto L_479dad; }
    goto L_479e3c;
    }
    goto L_47a5b3;

L_47a5b3:   // 0x47a5b3
    if (HouseBankOpen != 0) {
    if (D(0xec) <= 0) goto L_47b155;
    g_pHSlider->HouseBankMove = 1;
    g_pHSlider->Activate(&D(0xec), 3, 7);   // 0x00497c62
    goto L_47b14f;
    }
L_47a5e4:   // 0x47a5e4
    if (g_pCharInfo->BankSilver <= 0) goto L_47b155;
    g_pHSlider->Activate(&g_pCharInfo->BankSilver, 3, 2);   // 0x00497c62
    goto L_47b14f;

L_47a4a1_ec:
    if (g_pDisplay->CursorMoneyType!= 3) goto L_47b155;
    if (g_pCharInfo->CursorSilver <= 0) goto L_47b155;
    D(0xec) += g_pCharInfo->CursorSilver;
    g_pCharInfo->CursorSilver = 0;
    g_pDisplay->CursorMoneyType= 0;
    band3.m16.id = (short)g_pSelf->SpawnId;
    band3.m16.sernbr = *(short*)(g_0x007f950c + 0x62);
    band3.m16.type = 2;
    accv = D(0xec);
    band3.m16.qty = accv; send_message((void*)&g_world, OP_HouseMoney, &band3.m16, sizeof(band3.m16), 1); goto L_47b14f;   // 0x0054e51a; x41a: own copy
    }
    goto L_47a5fd;

L_47a5fd:   // 0x47a5fd  (actionCode 0xb5)
    if (g_pDisplay->CursorMoneyType!= 0) {
    if (HouseBankOpen != 0) goto L_47a5fd_e8;

L_47a670:   // 0x47a670
    moneyMsg.from = 0;
    moneyMsg.to = 2;
    lv = g_pDisplay->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a929;
        g_pCharInfo->BankGold += g_pCharInfo->CursorPlatinum * 10;
        moneyMsg.amt = g_pCharInfo->CursorPlatinum;
        g_pCharInfo->CursorPlatinum = 0;
        moneyMsg.typeFrom = 3;
        moneyMsg.typeTo = 2;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1); goto L_47a929;   // 0x0054e51a
    }
    if (lv == 2) {
        if (g_pCharInfo->CursorGold <= 0) goto L_47a929;
        g_pCharInfo->BankGold += g_pCharInfo->CursorGold;
        goto L_479e8c;
    }
    if (lv == 3) {
        if (g_pCharInfo->CursorSilver <= 0) goto L_47a929;
        moneyMsg.amt = g_pCharInfo->CursorSilver;
        g_pCharInfo->BankGold += g_pCharInfo->CursorSilver / 10;
        { int dk = zero; if (dk != zero) goto L_479e8c; }
        goto L_479c62;
    }
    if (lv != 4) goto L_47a929;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a929;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->BankGold += g_pCharInfo->CursorCopper / 100;
    { int dk = zero; if (dk != zero) goto L_479c62; if (dk != zero) goto L_479e3c; }
    goto L_479cb7;
    }
    goto L_47a720;

L_47a720:   // 0x47a720
    if (HouseBankOpen != 0) {
    if (D(0xe8) <= 0) goto L_47b155;
    g_pHSlider->HouseBankMove = 1;
    g_pHSlider->Activate(&D(0xe8), 2, 7);   // 0x00497c62
    goto L_47b14f;
    }
L_47a751:   // 0x47a751
    if (g_pCharInfo->BankGold <= 0) goto L_47b155;
    g_pHSlider->Activate(&g_pCharInfo->BankGold, 2, 2);   // 0x00497c62
    goto L_47b14f;

L_47a5fd_e8:
    if (g_pDisplay->CursorMoneyType!= 2) goto L_47b155;
    if (g_pCharInfo->CursorGold <= 0) goto L_47b155;
    D(0xe8) += g_pCharInfo->CursorGold;
    g_pCharInfo->CursorGold = 0;
    g_pDisplay->CursorMoneyType= 0;
    band3.m16.id = (short)g_pSelf->SpawnId;
    band3.m16.sernbr = *(short*)(g_0x007f950c + 0x62);
    band3.m16.type = 1;
    band3.m16.qty = D(0xe8);
    send_message((void*)&g_world, OP_HouseMoney, &band3.m16, sizeof(band3.m16), 1);   // 0x0054e51a
    goto L_47b14f;
    }
    goto L_47a76a;

L_47a76a:   // 0x47a76a  (actionCode 0xb4)
    if (g_pDisplay->CursorMoneyType!= 0) {
    if (HouseBankOpen != 0) goto L_47a76a_e4;


L_47a7d6:   // 0x47a7d6
    moneyMsg.from = 0;
    moneyMsg.to = 2;
    lv = g_pDisplay->CursorMoneyType;
    if (lv == 1) {
        if (g_pCharInfo->CursorPlatinum <= 0) goto L_47a929;
        g_pCharInfo->BankPlatinum += g_pCharInfo->CursorPlatinum;
        goto L_47a7fc;
    }
    if (lv == 2) {
        if (g_pCharInfo->CursorGold <= 0) goto L_47a929;
        moneyMsg.amt = g_pCharInfo->CursorGold;
        g_pCharInfo->BankPlatinum += g_pCharInfo->CursorGold / 10;
        goto L_47a84d;
    }
    if (lv == 3) {
        if (g_pCharInfo->CursorSilver <= 0) goto L_47a929;
        moneyMsg.amt = g_pCharInfo->CursorSilver;
        g_pCharInfo->BankPlatinum += g_pCharInfo->CursorSilver / 100;
        goto L_47a89c;
    }
    if (lv != 4) goto L_47a929;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47a929;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    g_pCharInfo->BankPlatinum += g_pCharInfo->CursorCopper / 1000;
    goto L_47a8e9;

L_47a76a_e4:
    if (g_pDisplay->CursorMoneyType!= 1) goto L_47b155;
    if (g_pCharInfo->CursorPlatinum <= 0) goto L_47b155;
    D(0xe4) += g_pCharInfo->CursorPlatinum;
    g_pCharInfo->CursorPlatinum = 0;
    g_pDisplay->CursorMoneyType= 0;
    band3.m16.id = (short)g_pSelf->SpawnId;
    band3.m16.sernbr = *(short*)(g_0x007f950c + 0x62);
    band3.m16.type = 0;
    accv = D(0xe4);
    band3.m16.qty = accv; send_message((void*)&g_world, OP_HouseMoney, &band3.m16, sizeof(band3.m16), 1); goto L_47b14f;   // 0x0054e51a; x41a: own copy
    }
    goto L_47a993;
L_47a2fa_f0:
    if (g_pDisplay->CursorMoneyType!= 4) goto L_47b155;
    if (g_pCharInfo->CursorCopper <= 0) goto L_47b155;
    D(0xf0) += g_pCharInfo->CursorCopper;
    g_pCharInfo->CursorCopper = 0;
    g_pDisplay->CursorMoneyType= 0;
    band3.m16.id = (short)g_pSelf->SpawnId;
    band3.m16.sernbr = *(short*)(g_0x007f950c + 0x62);
    band3.m16.type = 3;
    accv = D(0xf0);
    band3.m16.qty = accv; send_message((void*)&g_world, OP_HouseMoney, &band3.m16, sizeof(band3.m16), 1); goto L_47b14f;   // 0x0054e51a
    }
    goto L_47a9e9;

L_47a9e9:   // 0x47a9e9  (actionCodes 0xaa..0xb1)
    if (g_pDisplay->CursorMoneyType!= 0) goto L_47b155;
    ACW -= 0xaa;
    if (HouseBankOpen != 0) {
    if (g_pCharInfo->Inventory[0] == 0) {
    v = ACH;
    item = (int)HouseBankItems[v];
    slot = (int*)&HouseBankItems[v];
    if (item == 0) goto Lret;
    if (IsStackable((EQ_Item*)item) != 0) {
    // 0x47aa38
    g_pHSlider2->HouseBankMove = 1;
    g_pHSlider2->HouseBankSlot = actionCode;
    (g_pHSlider2->*(void (EQ_HSlider2::*)(void*, int))&EQ_HSlider2::Activate)(slot, v);   // 0x004986ac (re-typed)
    goto Lret;
    }

L_47aa69:   // 0x47aa69
    houseItemMsg.id = (short)g_pSelf->SpawnId;
    houseItemMsg.sernbr = *(short*)(g_0x007f950c + 0x62);
    houseItemMsg.recnum |= 0xffff;
    houseItemMsg.slot = ACH;
    houseItemMsg.value = 0;
    send_message((void*)&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
    g_pCharInfo->Inventory[0] = (EQ_Item*)(*slot);
    *slot = 0;
    item = (int)g_pCharInfo->Inventory[0];
    if (((EQ_Item*)item)->Type != 1) goto L_47ae87;
    if (((EQ_Container*)item)->Close() == 0) goto L_47ae87;   // Close 0x004cd7c5
    if (item == (int)g_pBag1->Container) {
        g_pBag1->Deactivate();
        g_pBag1->Container = 0;
        goto L_47ae87;
    }
    if (item == (int)g_pBag2->Container) {
        g_pBag2->Deactivate();
        g_pBag2->Container = 0;
        goto L_47ae87;
    }
    EQTRACE("trying to close something other than bag1 or bag2\n");   // 0x00402314; 0x00601640
    goto L_47ae87;
    }
    goto L_47ab33;

L_47ab33:   // 0x47ab33
    if (CanDrop((EQ_Item*)((EQ_Item*)(g_pCharInfo->Inventory[0])), (int)(1)) == 0) goto Lret;
    // item8 holds &HouseBankItems[actionCode] on purpose (EQ_Main check 2, measured): it is one symbol with the item pointer it holds further down (item8 = Inventory[0]); a separate EQ_Item** slot measured other bytes.
    item8 = (int)&HouseBankItems[actionCode];
    { short combineSlot = actionCode + 0x1f40;
    if (SwapCombine(g_pCharInfo->Inventory, (EQ_Item**)((int*)item8), (short)(0), combineSlot) == 0)
        goto L_47ab78; }
    goto L_47adfa;
L_47ab78:
    // 0x47ab78
    if (*(int*)item8 == 0) {
    houseItemMsg.id = (short)g_pSelf->SpawnId;
    houseItemMsg.sernbr = *(short*)(g_0x007f950c + 0x62);
    houseItemMsg.recnum = g_pCharInfo->Inventory[0]->ID;
    houseItemMsg.slot = ACH;
    houseItemMsg.value = g_pCharInfo->Inventory[0]->Cost;
    houseItemMsg.type = g_pCharInfo->Inventory[0]->Type;
    if (houseItemMsg.type == 0)
        memcpy(&houseItemMsg.affect, &((EQ_Equipment*)g_pCharInfo->Inventory[0])->EffectBuffType, 10);  // 0x005c6c50
    // 0x47abfa
    send_message((void*)&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
    if (houseItemMsg.type == 1) {
        // 0x47ac20
        kb2 = 0;
        EQ_Item** p = ((EQ_Container*)g_pCharInfo->Inventory[0])->items;
        do {
            houseItemMsg.value = 0;
            houseItemMsg.slot = (short)((actionCode * 5 + 0xf) * 2 + kb2);
            if (*p == 0) {
                houseItemMsg.recnum |= 0xffff;
            } else {
                houseItemMsg.recnum = (*p)->ID;
                houseItemMsg.type = (*p)->Type;
                houseItemMsg.value = (*p)->Cost;
                if (houseItemMsg.type == 0)
                    memcpy(&houseItemMsg.affect, &((EQ_Equipment*)*p)->EffectBuffType, 10);  // 0x005c6c50
            }
            send_message((void*)&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
            kb2++;
            p++;
        } while ((short)kb2 < 8);
        *(int*)item8 = (int)g_pCharInfo->Inventory[0];   // written in BOTH arms of the houseItemMsg.type test: the two copies cross-jump back into the one 0x47acc0 tail (zero bytes) and count +1 home-ref weight for item8
    } else
    // 0x47acc0
    *(int*)item8 = (int)g_pCharInfo->Inventory[0];
    g_pCharInfo->Inventory[0] = 0;
    goto L_47ae87;
    }
    houseItemMsg.id = (short)g_pSelf->SpawnId;
    houseItemMsg.sernbr = *(short*)(g_0x007f950c + 0x62);
    houseItemMsg.recnum = g_pCharInfo->Inventory[0]->ID;
    houseItemMsg.slot = ACH;
    goto L_47ace0;

L_47ace0:   // 0x47ace0
    houseItemMsg.type = g_pCharInfo->Inventory[0]->Type;
    houseItemMsg.value = g_pCharInfo->Inventory[0]->Cost;
    if (houseItemMsg.type == 0)
        memcpy(&houseItemMsg.affect, &((EQ_Equipment*)g_pCharInfo->Inventory[0])->EffectBuffType, 10);  // 0x005c6c50
    // 0x47ad1a
    send_message((void*)&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
    if (houseItemMsg.type == 1) {
        // 0x47ad40
        kb3 = 0;
        EQ_Item** p = ((EQ_Container*)g_pCharInfo->Inventory[0])->items;
        do {
            houseItemMsg.value = 0;
            houseItemMsg.slot = (short)((actionCode * 5 + 0xf) * 2 + kb3);
            if (*p == 0) {
                houseItemMsg.recnum |= 0xffff;
            } else {
                houseItemMsg.recnum = (*p)->ID;
                houseItemMsg.type = (*p)->Type;
                houseItemMsg.value = (*p)->Cost;
                if (houseItemMsg.type == 0)
                    memcpy(&houseItemMsg.affect, &((EQ_Equipment*)*p)->EffectBuffType, 10);  // 0x005c6c50
            }
            send_message((void*)&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
            kb3++;
            p++;
        } while ((short)kb3 < 8);
    }
    // 0x47ade0
    item = (int)g_pCharInfo->Inventory[0];
    g_pCharInfo->Inventory[0] = (EQ_Item*)(*(int*)item8);
    *(int*)item8 = item;
    goto L_47ae87;

L_47adfa:   // 0x47adfa
    houseItemMsg.id = (short)(*(EQPlayer**)0x7f94cc)->SpawnId;   // g_pSelf: the literal read is kept on purpose, the symbol moved bytes here (measured)   // literal address -> the original re-reads at +0x3e8a
    houseItemMsg.sernbr = *(short*)((*(char**)0x7f950c) + 0x62);
    houseItemMsg.slot = ACH;
    houseItemMsg.value = 0;
    if (*(int*)item8 == 0) {
        houseItemMsg.recnum |= 0xffff;
    } else {
        houseItemMsg.recnum = ((EQ_Item*)*(int*)item8)->ID;
        houseItemMsg.type = ((EQ_Item*)*(int*)item8)->Type;
        houseItemMsg.value = ((EQ_Item*)*(int*)item8)->Cost;
        if (houseItemMsg.type == 0)
            memcpy(&houseItemMsg.affect, &((EQ_Equipment*)*(int*)item8)->EffectBuffType, 10);  // 0x005c6c50
    }
    // 0x47ae6d
    send_message((void*)&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
L_47ae87:   // 0x47ae87
    if (g_pCharInfo->Inventory[0] != 0) { g_pDisplay->CursorHasItem= 1; goto Lret; }
    g_pDisplay->CursorHasItem= 0;
    goto Lret;
    }
    goto L_47aea6;

L_47aea6:   // 0x47aea6
    if (g_pCharInfo->Inventory[0] == 0) {
    achv = ACH;
    hsOff = achv * 4 + EQ_OFFSET(EQ_PC, InventoryBankItem);
    if (*(int*)((char*)g_pCharInfo + hsOff) == 0) goto Lret;
    if (IsStackable((EQ_Item*)(*(int*)((char*)g_pCharInfo + hsOff))) != 0) {   // 0x004f0bd4
        if (hsOff > 0) { (g_pHSlider2->*(void (EQ_HSlider2::*)(void*, int))&EQ_HSlider2::Activate)((int*)((char*)g_pCharInfo + hsOff), achv + 0x7d0); goto Lret; } else { (g_pHSlider2->*(void (EQ_HSlider2::*)(void*, int))&EQ_HSlider2::Activate)((int*)((char*)g_pCharInfo + hsOff), achv + 0x7d0); goto Lret; }
    }
    // 0x47aee6
    item = *(int*)((char*)g_pCharInfo + hsOff);
    if (((EQ_Item*)item)->Type != 1) goto L_47af4f;
    if (g_pBag1->Active != 0 &&
        item == (int)g_pBag1->Container) {
        ((EQ_Container*)item)->isOpen = 0;
        g_pBag1->Deactivate();
        ov = g_pBag1;
        goto L_47af49;
    }
    if (g_pBag2->Active == 0) goto L_47af4f;
    if (item != (int)g_pBag2->Container) goto L_47af4f;
    ((EQ_Container*)item)->isOpen = 0;
    g_pBag2->Deactivate();
    ov = g_pBag2;
L_47af49:
    ov->Container = 0;
L_47af4f:   // 0x47af4f
    goto L_47af4fm;   // e7 k1a
    }
    goto L_47af6b;

L_47af6b:   // 0x47af6b
    achv = ACH;
    item = (int)g_pCharInfo->InventoryBankItem[achv];
    if (item == 0) goto L_47afdb;
    if (((EQ_Item*)item)->Type != 1) goto L_47afdb;
    if (g_pBag1->Active != 0 &&
        item == (int)g_pBag1->Container) {
        ((EQ_Container*)item)->isOpen = 0;
        g_pBag1->Deactivate();
        ov = g_pBag1;
        goto L_47afd5;
    }
    if (g_pBag2->Active == 0) goto L_47afdb;
    if (item != (int)g_pBag2->Container) goto L_47afdb;
    ((EQ_Container*)item)->isOpen = 0;
    g_pBag2->Deactivate();
    ov = g_pBag2;
L_47afd5:
    ov->Container = 0;
L_47afdb:   // 0x47afdb
    g_pEQMain->MoveItem(0, achv + 0x7d0, 1, 1); // 0x0047db86
    if (g_pCharInfo->Inventory[0] != 0) { g_pDisplay->CursorHasItem= 1; goto Lret; } g_pDisplay->CursorHasItem= 0; goto Lret;
    }
    goto L_47afec;
    } while (0);
    goto L_47b14f;

L_47af4fm:
    g_pEQMain->MoveItem(achv + 0x7d0, 0, 1, 1);
    if (g_pCharInfo->Inventory[0] != 0) { g_pDisplay->CursorHasItem= 1; goto Lret; }
    g_pDisplay->CursorHasItem= 0;
    goto Lret;

L_47afec:   // 0x47afec  (actionCode > 0x110)
    switch (actionCode) {
    case 0x111: goto L_47b10b;
    case 0x112: goto L_47b102;
    case 0x123: goto L_47b0e0;
    case 0x124: goto L_47b10b;
    case 0x143: goto L_47b081;
    case 0x144: break;
    default:    goto L_47b155;
    }
L_47b01a:   // 0x47b01a -- case 0x144's body, labelled so the folded switch can reach it
    if (TradeOpen == 0) goto L_47b766;
    if (g_pTradeTarget == 0) goto L_47b155;
    if (TradeAcceptedOther + TradeAcceptedSelf >= 2) goto L_47b155;
    g_pEQMain->TradeInputEnabled = 0;
    band2.m4b.fromid = (short)g_pTradeTarget->SpawnId;
    band2.m4b.action = (short)g_pSelf->SpawnId;
    send_message((void*)&g_world, OP_CancelTrade, &band2.m4b, sizeof(band2.m4b), 1);   // 0x0054e51a
    goto L_47b14f;

L_47b102:   // 0x47b102  (actionCode == 0x112)
    this->Btn_Merc_Buy_Sell(); // 0x00471660
    goto L_47b14f;

L_47b10b:   // 0x47b10b  (actionCode == 0x111 / 0x124)
    if (MerchantOpen == 0 && LootOpen == 0) goto L_47b155;
    // 0x47b11b
    ItemListPage++;
    if (MerchantOpen != 0) {
        if (ItemListPage > 9) ItemListPage = 9;
        goto L_47b14f;
    }
    goto L_47b13c;

L_47b13c:   // 0x47b13c
    if (LootOpen == 0) goto L_47b14f;
    if (ItemListPage > 7) ItemListPage = 7;
    goto L_47b14f;
L_47b0e0:   // 0x47b0e0  (actionCode == 0x110 / 0x123)
    if (MerchantOpen == 0 && LootOpen == 0) goto L_47b155;
    // 0x47b0f0
    if (--ItemListPage < 0) ItemListPage = 0;
    goto L_47b14f;
L_47a816:   goto L_47a818;          // 0x47a816 = PUSH 1 shim into the 0x47a818 send
L_47a84d:   // 0x47a84d
    g_pCharInfo->CursorGold = g_pCharInfo->CursorGold % 10;
    moneyMsg.typeFrom = 2;

    moneyMsg.typeTo = 3;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    goto L_47a929;
L_47a89c:   // 0x47a89c
    g_pCharInfo->CursorSilver = g_pCharInfo->CursorSilver % 100;
    moneyMsg.typeFrom = 1;
    moneyMsg.typeTo = 3;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    goto L_47a929;
L_47a8be:   // 0x47a8be
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    goto L_47a929;
L_47a8e9:   // 0x47a8e9
    g_pCharInfo->CursorCopper = g_pCharInfo->CursorCopper % 1000;
    moneyMsg.typeFrom = 0;
L_47a907:
    moneyMsg.typeTo = 3;
L_47a910:
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    goto L_47a929;
L_47a90e:   goto L_47a910;
L_479b94:   // 0x479b94
    if (g_pCharInfo->Platinum <= 0) goto L_47b155;
    if (g_pEQMain->MerchantOpen != 0) goto L_47b155;
    g_pHSlider->Activate(&g_pCharInfo->Platinum, 1, 1);
    goto L_47b14f;
L_479d36:   // 0x479d36
    if (g_pCharInfo->Gold <= 0) goto L_47b155;
    if (g_pEQMain->MerchantOpen != 0) goto L_47b155;
    g_pHSlider->Activate(&g_pCharInfo->Gold, 2, 1);
    goto L_47b14f;
L_479ed8:   // 0x479ed8
    if (g_pCharInfo->Silver <= 0) goto L_47b155;
    if (g_pEQMain->MerchantOpen != 0) goto L_47b155;
    g_pHSlider->Activate(&g_pCharInfo->Silver, 3, 1);   // 0x00497c62
    goto L_47b14f;
L_47b14f:   // 0x47b14f
L_47b155:   // 0x47b155 (also cases 0x20 / 0x27)
    if (TradeOpen == 0) goto L_47b766;
    if (g_pTradeTarget == 0) goto L_47b766;
    if (buttonId == 1) {
    if (g_0x00798624 != 0) goto L_47b766;
    if (actionCode < 0x12c || actionCode > 0x133) goto L_47b2fb;
    pitm = (EQ_Container*)(D(actionCode * 4 + 0x62d6c));
    if (pitm == 0) goto L_47b2fb;
    if (pitm->Type != 1) goto L_47b2fb;
    if (pitm->isOpen == 1) {
    if (g_pBag1->IsActive() != 0 && // 0x0049cdab
        (int)g_pBag1->Container == (int)pitm) {
        pitm->isOpen = 0;
        g_pBag1->Deactivate();
        g_pBag1->Container = 0;
        goto L_47b2e9;
    }
    if (g_pBag2->IsActive() == 0) goto L_47b2e9; // 0x0049cdab
    if ((int)g_pBag2->Container != (int)pitm) goto L_47b2e9;
    pitm->isOpen = 0;
    g_pBag2->Deactivate();
    g_pBag2->Container = 0;
    goto L_47b2e9;
    }
    goto L_47b24b;

L_47b24b:   // 0x47b24b  Overlay OPEN, base 0x12c
    if (g_pBag1->IsActive() == 0) { // 0x0049cdab
    pitm->isOpen = 1;
    g_pBag1->Container = pitm;
    g_pBag1->Activate(-1);   // 0x0043d728
    g_pBag1->InventorySlot = (short)(actionCode - 0x12c);
    ov = g_pBag1;
    goto L_47b2df; }
    goto L_47b293;
L_47b293:   // 0x47b293
    if (g_pBag2->IsActive() != 0) goto L_47b2e9; // 0x0049cdab
    pitm->isOpen = 1;
    g_pBag2->Container = pitm;
    g_pBag2->Activate(-1);   // 0x0043d728
    g_pBag2->InventorySlot = (short)(actionCode - 0x12c);
    ov = g_pBag2;
L_47b2df:   // 0x47b2df
    ov->TradeTargetBag = 1;
L_47b2e9:   // 0x47b2e9
    if (g_0x00798624 != 0) goto L_47b766;

L_47b2fb:   // 0x47b2fb
    if (actionCode < 0x136 || actionCode > 0x13d) goto L_47b766;
    pitm = (EQ_Container*)(D(actionCode * 4 + 0x62d64));
    if (pitm == 0) goto L_47b766;
    if (pitm->Type != 1) goto L_47b766;
    if (pitm->isOpen == 1) {
    if (g_pBag1->IsActive() != 0) { // 0x0049cdab
        if ((int)g_pBag1->Container == (int)pitm) {
            pitm->isOpen = 0;
            g_pBag1->Deactivate();
            g_pBag1->Container = 0;
            goto L_47b760;
        } pov = (int)pitm; pov += zero;
    }
    else { pov = (int)pitm; pov |= zero; }
    if (g_pBag2->IsActive() == 0) goto L_47b760; // 0x0049cdab
    if ((int)g_pBag2->Container != pov) goto L_47b760;
    ((EQ_Container*)pov)->isOpen = 0;
    g_pBag2->Deactivate();
    g_pBag2->Container = 0;
    goto L_47b760;
    }
    goto L_47b3be;

L_47b3be:   // 0x47b3be  Overlay OPEN, base 0x136
    if (g_pBag1->IsActive() == 0) { // 0x0049cdab
    pitm->isOpen = 1;
    g_pBag1->Container = pitm;
    g_pBag1->Activate(-1);   // 0x0043d728
    g_pBag1->InventorySlot = (short)(actionCode - 0x136);
    g_pBag1->TradeMyBag = 1;
    goto L_47b760; }
    goto L_47b413;
L_47b413:   // 0x47b413
    if (g_pBag2->IsActive() != 0) goto L_47b760; // 0x0049cdab
    pitm->isOpen = 1;
    g_pBag2->Container = pitm;
    g_pBag2->Activate(-1);   // 0x0043d728
    g_pBag2->InventorySlot = (short)(actionCode - 0x136);
    g_pBag2->TradeMyBag = 1;
    }
    goto L_47b473;

L_47b473:   // 0x47b473
    if (*pbid != 0) goto L_47b766;
    if (actionCode < 0x13e || actionCode > 0x142) goto L_47b669;
    TradeAcceptedSelf = 0;
    TradeAcceptedOther = 0;
    if (g_pDisplay->CursorMoneyType!= 0) {
    moneyMsg.from = 0;
    moneyMsg.to = 3;
    if (g_pCharInfo->CursorPlatinum > 0) {
        moneyMsg.typeFrom = 3;
        moneyMsg.typeTo = 3;
        moneyMsg.amt = g_pCharInfo->CursorPlatinum;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
        D(0x6325c) += g_pCharInfo->CursorPlatinum;
        g_pCharInfo->CursorPlatinum = 0;
        g_pDisplay->CursorMoneyType= 0;
    }
    // 0x47b51e
    if (g_pCharInfo->CursorGold > 0) {
        moneyMsg.typeFrom = 2;
        moneyMsg.typeTo = 2;
        moneyMsg.amt = g_pCharInfo->CursorGold;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
        D(0x63260) += g_pCharInfo->CursorGold;
        g_pCharInfo->CursorGold = 0;
        g_pDisplay->CursorMoneyType= 0;
    }
    // 0x47b57a
    if (g_pCharInfo->CursorSilver > 0) {
        moneyMsg.typeFrom = 1;
        moneyMsg.typeTo = 1;
        moneyMsg.amt = g_pCharInfo->CursorSilver;
        send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
        D(0x63264) += g_pCharInfo->CursorSilver;
        g_pCharInfo->CursorSilver = 0;
        g_pDisplay->CursorMoneyType= 0;
    }
    // 0x47b5d5
    if (g_pCharInfo->CursorCopper <= 0) goto L_47b669;
    moneyMsg.typeFrom = 0;
    moneyMsg.typeTo = 0;
    moneyMsg.amt = g_pCharInfo->CursorCopper;
    send_message((void*)&g_world, OP_MoveCoin, &moneyMsg, sizeof(moneyMsg), 1);   // 0x0054e51a
    D(0x63268) += g_pCharInfo->CursorCopper;
    g_pCharInfo->CursorCopper = 0;
    g_pDisplay->CursorMoneyType= 0;
    goto L_47b663;
    }
    goto L_47b62e;

L_47b62e:   // 0x47b62e
    if (g_pDisplay->CursorHasItem!= 0) goto L_47b663;
    v = actionCode;
    if (v < 0x13e || v > 0x141) goto L_47b663;
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_CANCEL_OR_COMPLETE_THE, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
L_47b663:   // 0x47b663
L_47b669:   // 0x47b669
    if (actionCode < 0x136 || actionCode > 0x13d) goto L_47b766;
    if (g_pDisplay->CursorMoneyType!= 0) goto L_47b766;
    TradeAcceptedSelf = 0;
    TradeAcceptedOther = 0;
    if (g_pCharInfo->Inventory[0] == 0) {
    if (D(actionCode * 4 + 0x62d64) != 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_CANCEL_OR_COMPLETE_THE, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        goto L_47b760;
    }
    goto L_47b6dd;
L_47b6f6:
    g_pDisplay->CursorHasItem= 0;
    goto L_47b760;
    }
L_47b6fb:   // 0x47b6fb
    if (g_pTradeTarget != 0 && g_pTradeTarget->Type == 1) goto L_47b71b;
    if (CanDrop((EQ_Item*)((EQ_Item*)(g_pCharInfo->Inventory[0])), (int)(1)) == 0) goto L_47b760;
L_47b71b:   // 0x47b71b
    if (D(actionCode * 4 + 0x62d64) != 0) { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_CANCEL_OR_COMPLETE_THE, (bool*)(zero)), 0xf, 1); goto L_47b760; }   // 0x007f9490; 0x00550efe; 0x00537f99
    TradeAcceptedSelf = 0;
    TradeAcceptedOther = 0;
    g_pEQMain->MoveItem(0, actionCode + 0xa82, 1, 1); // 0x0047db86
    if (g_pCharInfo->Inventory[0] == 0) { g_pDisplay->CursorHasItem= 0; goto L_47b760; }
    g_pDisplay->CursorHasItem= 1;
    goto L_47b760;
L_47b6dd:   // 0x47b6dd
    TradeAcceptedSelf = 0;
    TradeAcceptedOther = 0;
    g_pEQMain->MoveItem(actionCode + 0xa82, 0, 1, 1); // 0x0047db86
    if (g_pCharInfo->Inventory[0] != 0) { g_pDisplay->CursorHasItem= 1; goto L_47b766; }
    goto L_47b6f6;
L_47b760:   // 0x47b760
L_47b766:   // 0x47b766
    if (pitm != 0) { if (MerchantOpen == 0) goto L_47ba13; } else { if (MerchantOpen == 0) goto L_47ba13; }
    if (buttonId != 0) goto L_47ba40;
    if (actionCode > 0x1d) goto L_47ba97;
    if (G798628L != 0) goto L_47ba19;
    if (g_pCharInfo->Inventory[actionCode] == 0) goto L_47ba19;
    SelectedItem = &g_pCharInfo->Inventory[actionCode];
    SelectedItemIndex = (short)(ACH + 0x64);   // D-64
    strcpy(band.nbuf.s, g_pCharInfo->Inventory[actionCode]->Name);  // 0x005c63c0
    item = (int)g_pCharInfo->Inventory[actionCode];
    if (((EQ_Item*)item)->Type == 0) goto L_47b7e9;
    goto L_47b83c;
L_47b7e9:
    if (IsStackable((EQ_Item*)item) != 0)
        build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_PER), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(((EQ_Item*)(g_pCharInfo)->Inventory[actionCode])
                ->ValueSSell(g_pEQMain->PriceRate, 1)), (char*)(band.nbuf.s), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
    else
        build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_FOR), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(((EQ_Item*)(g_pCharInfo)->Inventory[actionCode])
                ->ValueSSell(g_pEQMain->PriceRate, 1)), (char*)(band.nbuf.s), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
    goto L_47b88b;

L_47b83c:   // 0x47b83c
    if (((EQ_Item*)item)->Type == 2) {
L_47b861:   // 0x47b861
    build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_FOR), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(((EQ_Item*)item)->ValueSSell(g_pEQMain->PriceRate, 1)), (char*)(band.nbuf.s), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
L_47b88b:   // 0x47b88b
    g_pEverQuest->dsp_chat(tbuf, 0x113, 1); // 0x00537f99
    goto L_47ba19;
    }

L_47b8b2:   // 0x47b8b2
    if (((EQ_Item*)item)->Type != 1) goto L_47ba19;
    kl = 0;
    if (((EQ_Container*)item)->Capacity >  0) {
L_47b8cc:   // 0x47b8cc
    q = &((EQ_Container*)item)->items[(short)kl];
    if (*q == 0) goto L_47b994;
    strcpy(band.nbuf.s, (*q)->Name);  // 0x005c63c0
    if (IsStackable(*q) != 0) {
        build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_PER), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)((*q)->ValueSSell(g_pEQMain->PriceRate, 1)), (char*)(band.nbuf.s), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
        g_pEverQuest->dsp_chat(tbuf, 0x113, 1);
    } else {
        build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_FOR), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)((*q)->ValueSSell(g_pEQMain->PriceRate, 1)), (char*)(band.nbuf.s), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
        g_pEverQuest->dsp_chat(tbuf, 0x113, 1);
    }
L_47b994:   // 0x47b994
    kl++;
    if ((short)kl < (short)((EQ_Container*)item)->Capacity) goto L_47b8cc;
    }
    goto L_47b9ac;

L_47b9ac:   // 0x47b9ac
    build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_FOR), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(((EQ_Item*)(g_pCharInfo)->Inventory[actionCode])
            ->ValueSSell(g_pEQMain->PriceRate, 1)), g_pCharInfo->Inventory[actionCode]->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
    g_pEverQuest->dsp_chat(tbuf, 0x113, 1); // 0x00537f99

L_47ba13:   // 0x47ba13
    if (buttonId == 0) {
L_47ba19:   // 0x47ba19
    if (actionCode > 0x1d) goto L_47ba97;
    if (G798628L == 0) goto L_47ba97;
    if (InspectActive != 0) goto L_47ba97;
    g_CursorHotButtonType = 5;   // 0x007f69f2
    g_CursorHotButtonIndex = ACH;   // 0x007f69f4
    goto L_47c404;
    }

L_47ba40:   // 0x47ba40
    if (buttonId != 1) goto L_47ba97;
    if (actionCode > 0x1d) goto L_47ba97;
    if (InspectActive != 0) goto L_47ba97;
    if (LootOpen != 0) goto L_47ba97;
    if (MerchantOpen != 0) goto L_47bd41;
    item = (int)g_pCharInfo->Inventory[actionCode];
    if (item == 0) goto L_47ba97;
    if (((EQ_Item*)item)->Type != 0) goto L_47ba97;
    item = (int)g_pCharInfo->Inventory[actionCode];
    if (item == 0) goto L_47ba97;
    this->DoDrinkEatPoison((EQ_Equipment*)((void*)(item)), (EQ_Item*)item, actionCode); // 0x00485653

L_47ba97:   // 0x47ba97
    if (MerchantOpen != 0) goto L_47bd41;
    if (buttonId != 0) goto L_47bd35;
    if (actionCode > 0x1d) goto L_47bd35;
    if (InspectActive != 0) goto L_47bd35;
    if (g_pDisplay->CursorMoneyType!= 0) goto Lret;
    if (g_pCharInfo->Inventory[0] == 0) {
    // 0x47bae0
    item = (int)g_pCharInfo->Inventory[actionCode];
    if (item == 0) goto L_47bd35;
    if (IsStackable((EQ_Item*)item) != 0) {   // 0x004f0bd4
        // 0x47bb01
        g_pHSlider2->Activate(   // 0x004986ac
            &g_pCharInfo->Inventory[actionCode], ACH);
        goto L_47bd2f;
    }
    // 0x47bb1e
    item = (int)g_pCharInfo->Inventory[actionCode];
    if (((EQ_Item*)item)->Type != 1) goto L_47bb8e;
    if (g_pBag1->Active != 0 &&
        item == (int)g_pBag1->Container) {
        ((EQ_Container*)item)->isOpen = 0;
        g_pBag1->Deactivate();
        ov = g_pBag1;
        goto L_47bb83;
    }
    if (g_pBag2->Active == 0) goto L_47bb8e;
    if (item != (int)g_pBag2->Container) goto L_47bb8e;
    ((EQ_Container*)item)->isOpen = 0;
    g_pBag2->Deactivate();
    ov = g_pBag2;
L_47bb83:   // 0x47bb83
    ov->Container = 0;
L_47bb8e:   // 0x47bb8e
    g_pDisplay->HandleMaterial(g_pCharInfo, actionCode, // 0x004a28b0
        (EQ_Equipment*)g_pCharInfo->Inventory[0],
        (EQ_Equipment*)g_pCharInfo->Inventory[actionCode]);
    g_pEqSoundManager->WavePlay(0x92, (void*)(zero)); // 0x004d518b
    g_pEQMain->MoveItem(ACH, 0, 1, 1);
    goto L_47bcf4;
    }
    goto L_47bbd1;

L_47bbd1:   // 0x47bbd1
    if (CanItemEquipInSlot(g_pCharInfo, (unsigned int)((int)g_pCharInfo->Inventory[0]->EquipableSlots), (short)(ACH), (EQ_Item*)(g_pCharInfo->Inventory[0])) == 0) goto L_47bd14;
    if (actionCode < 0x16 &&
        g_pCharInfo->can_use_item(g_pCharInfo->Inventory[0]) == 0) { // 0x004bb8e8
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOUR_CLASS_DEITY_AND_OR_RACE_MAY_NOT_EQUIP_THAT_ITEM_EQMAIN, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    goto L_47bd14;
    }

L_47bc2e:   // 0x47bc2e
    item = (int)g_pCharInfo->Inventory[actionCode];
    if (item == 0) goto L_47bcb0;
    if (((EQ_Item*)item)->Type != 1) goto L_47bcb0;
    if (g_pBag1->Active != 0 &&
        item == (int)g_pBag1->Container) {
        ((EQ_Container*)item)->isOpen = 0;
        g_pBag1->Deactivate();
        ov = g_pBag1;
        goto L_47bca5;
    }
    if (g_pBag2->Active == 0) goto L_47bcb0;
    if (item != (int)g_pBag2->Container) goto L_47bcb0;
    ((EQ_Container*)item)->isOpen = 0;
    g_pBag2->Deactivate();
    ov = g_pBag2;
L_47bca5:   // 0x47bca5
    ov->Container = 0;
L_47bcb0:   // 0x47bcb0
    g_pDisplay->HandleMaterial(g_pCharInfo, actionCode, // 0x004a28b0
        (EQ_Equipment*)g_pCharInfo->Inventory[0],
        (EQ_Equipment*)g_pCharInfo->Inventory[actionCode]);
    g_pEqSoundManager->WavePlay(0x92, (void*)(zero)); // 0x004d518b
    g_pEQMain->MoveItem(0, actionCode, 1, 1); // 0x0047db86
    if (g_pCharInfo->Inventory[actionCode] == 0) {
        g_pDisplay->DoItemSlot(g_pSelf, actionCode); // 0x004a9c8a
        UpdateLight(g_pCharInfo);
        if (g_pCharInfo->Inventory[0] == 0) {
            g_pDisplay->CursorHasItem= 0;
        } else {
            g_pDisplay->CursorHasItem= 1;
        }
        goto L_47bd2f;
    } else {
        g_pDisplay->DoItemSlot(g_pSelf, actionCode); // 0x004a9c8a
        UpdateLight(g_pCharInfo);
        if (g_pCharInfo->Inventory[0] == 0) {
            g_pDisplay->CursorHasItem= 0;
        } else {
            g_pDisplay->CursorHasItem= 1;
        }
        goto L_47bd2f;
    }
L_47bcf4:   // 0x47bcf4
    g_pDisplay->DoItemSlot(g_pSelf, actionCode); // 0x004a9c8a
    UpdateLight(g_pCharInfo);
L_47bd14:   // 0x47bd14
    if (g_pCharInfo->Inventory[0] == 0) {
        g_pDisplay->CursorHasItem= 0;
    } else {
        g_pDisplay->CursorHasItem= 1;
    }
L_47bd2f:   // 0x47bd2f
L_47bd35:   // 0x47bd35
    if (MerchantOpen == 0) goto L_47bebf;
L_47bd41:   // 0x47bd41
    if (G798628L != 0) goto L_47bebf;
    if (buttonId != 0) goto L_47bebf;
    if (actionCode < 0x104 || actionCode > 0x10f) goto L_47bebf;
    // 0x47bd6f
    itemListIndex = (short)ACW + ItemListPage * 2 + 0x18bc0;
    if (D(itemListIndex * 4) == 0) goto L_47bebf;
    SelectedItem = (EQ_Item**)&D(itemListIndex * 4);
    SelectedItemIndex = (short)(actionCode + ItemListPage * 2 - 0x104);
    strcpy(band.nbuf.s, (char*)(int)ItemList[SelectedItemIndex]);  // 0x005c63c0
    bv = (int)((EQ_Item*)(int)ItemList[SelectedItemIndex])
             ->ValueSBuy(g_pEQMain->PriceRate, 1);   // ValueSBuy 0x004cdcaa
    item = (int)ItemList[SelectedItemIndex];
    if (((EQ_Item*)item)->Type == 0) {
    if (((EQ_Equipment*)item)->Skill == 0x27) {
        rv = (int)((EQ_Item*)item)->ValueSRent();
        build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_THATLL_BE_FOR_THE_AND), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(bv), (char*)(band.nbuf.s), (char*)(rv), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
        goto L_47be91;
    }
    goto L_47be38;

L_47be38:   // 0x47be38
    if (IsStackable((EQ_Item*)item) == 0) {   // 0x004f0bd4
        build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_THATLL_BE_FOR_THE), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(bv), (char*)(band.nbuf.s), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
        goto L_47be91;
    }
    build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_THATLL_BE_PER), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(bv), (char*)(band.nbuf.s), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
    goto L_47be91;
    } else {
L_47be6b:   // 0x47be6b
        build_token_string_PARAM((char*)(tbuf), (int)(STR_TELLS_YOU_THATLL_BE_FOR_THE), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(bv), (char*)(band.nbuf.s), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
    }
    goto L_47be91;
L_47d788:   // 0x47d788
    for (kk = 0; kk < 0x14; kk++) BoardEntries[kk] = 0;
    BoardTopIndex = 0;
    BoardPostIsMine = 0;
    BoardEntryCount = 0;
    BoardSelectedIndex = 0;
    BoardRequestPending = 1;
    av = (char)BoardCategory;
L_47d7bd:   // 0x47d7bd
    {
        m4c.category = (char)(av - 9);
L_47d7c6:
        m4c.entityID = (short)g_pSelf->SpawnId;
        send_message((void*)&g_world, OP_MBRetrievalRequest, &m4c, sizeof(m4c), 1);   // 0x0054e51a
    }
    goto Lret;


L_47be91:   // 0x47be91
    g_pEverQuest->dsp_chat(tbuf, 0x113, 1); // 0x00537f99
L_47bebf:   // 0x47bebf
    if (LootOpen == 0) goto Lret;
    if (LootReady == 0) goto Lret;
    if (g_pDisplay->CursorMoneyType!= 0) goto Lret;
    if (g_pCharInfo->Inventory[0] != 0) goto Lret;
    if (actionCode < 0x113 || actionCode > 0x122) goto Lret;
    if (buttonId != 0 && buttonId != 1) goto Lret;
    if (g_0x00798624 != 0) goto Lret;
    // 0x47bf27
    itemListIndex = (short)(actionCode + ItemListPage * 2 - 0x113);
    q = &ItemList[itemListIndex];   // EQ_Main's slot array holds item pointers as int
    if (*q == 0) goto Lret;
L_47bf4d: fl = 1;
    if (g_LootNoDrop > 2 || g_LootNoDrop < 0) g_LootNoDrop = 0;
    // 0x47bf65
    lootMsg.target = (short)g_pCorpse->SpawnId;
    lootMsg.me = (short)g_pSelf->SpawnId;
    lootMsg.slot = LootSlots[itemListIndex];
    lootMsg.autoInven = 0;
    if (buttonId == 1) lootMsg.autoInven = 1;
    // 0x47bf9f
    if (CanDrop(*q, (int)(0)) != 0) goto L_47bfcf;
    if (g_LootNoDrop == 2) goto L_47bfcf;
    if (g_LootNoDrop == 0) goto L_47bfcc;
    if (g_pCharInfo->can_use_item(*q) != 0) goto L_47bfcf; // 0x004bb8e8
L_47bfcc:   // 0x47bfcc
    fl = 0;
L_47bfcf:   // 0x47bfcf
    if (_stricmp(g_pSelf->Name,  // 0x005ca3d0
                     g_pEverQuest->stripName(g_pCorpse->Name)) == 0) fl = 1; // 0x00537e4b
    if (fl != 0) {
        LootReady = 0;
        g_WaitingForServerAck++;
        send_message((void*)&g_world, OP_LootItem, &lootMsg, sizeof(lootMsg), 1);   // 0x0054e51a
        goto Lret;
    }
    goto L_47c01e;

L_47c01e:   // 0x47c01e
    g_0x0063b358 = lootMsg;
    strcpy(g_pRequestor->Message, g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WISH_TO_LOOT, (bool*)(zero)));  // 0x007f9490; 0x005c63c0; 0x00550efe
    g_pRequestor->RequestType = 0x16;
    g_pRequestor->Activate();
    g_pRequestor->ExpireTime = (int)g_pDisplay->GameTimeMs+ 0x4e20;
    goto Lret;
    }
    goto L_47c085;
L_47c085:   // 0x47c085  (status == 5 tail)
    if (CurrentScreen == 5) {
    if (MouseIsDown != 0 && G798628L == 0) goto Lret;
    // 0x47c0a1
    item = (int)g_pCharInfo->Inventory[0];
    if (item == 0) goto L_47c0cd;
    if (((EQ_Item*)item)->Type != 0) goto L_47c0cd;
    if (((EQ_Equipment*)item)->IsScroll() != 0) CursorObject = 1;   // IsScroll 0x004cd9e7
L_47c0cd:   // 0x47c0cd
    if (buttonId == 0) {
    switch (actionCode) {
    case 0x35: goto L_47c187;
    case 0x36: goto L_47c130;
    case 0x37: goto L_47c113;
    case 0x38: break;
    default:   goto L_47c3b7;
    }
L_47c0f1:   // 0x47c0f1 (case 0x38; also switch1 case 0xdf)
    ReturnScreen = CurrentScreen;
    SpellbookOpenTime = (int)g_pDisplay->GameTimeMs;
    goto Lret;

L_47c113:   // 0x47c113
    if (g_pCharInfo->HasSkill(SKILL_MEDITATE) != 0) { // 0x004b9f08
        Meditating ^= 1;
        goto L_47c17c;
    }
    goto L_47c128;

L_47c128:   // 0x47c128
    Meditating = 0;
    goto L_47c17c;

L_47c130:   // 0x47c130
    if (SpellbookTurnTime != 0) goto L_47c3b7;
    if (SpellbookPage >= 0x18) goto L_47c3b7;
    SpellbookTurnTime = (int)g_pDisplay->GameTimeMs;
    SpellbookPage++;
    SpellbookTurnForward = 1;
    this->SetSpellPageButtons(SpellbookPage); // 0x0048a21d
    goto L_47c17c;

L_47c187:   // 0x47c187
    if (SpellbookTurnTime != 0) goto L_47c3b7;
    if (SpellbookPage <= 0) goto L_47c3b7;
    SpellbookTurnTime = (int)g_pDisplay->GameTimeMs;
    SpellbookPage--;
    SpellbookTurnForward = 0;
    this->SetSpellPageButtons(SpellbookPage); // 0x0048a21d
    }
    goto L_47c1d4;

L_47c1d4:   // 0x47c1d4
    if (buttonId == 1) {
    s3 = ACW; s3 |= zero; if ((short)s3 < 0x16 || (short)s3 > 0x1d) goto L_47c412;
    if (LearningSpellId != -1) { short* learningIdPtr = &LearningSpellId; *learningIdPtr |= 0xffff; goto L_47cc1a; }
    if (MemorizingSpellId != -1) { short* memorizingIdPtr = &MemorizingSpellId; *memorizingIdPtr |= 0xffff; goto L_47cc45; }
    goto L_47c225;

L_47c225:   // 0x47c225
    item = (int)g_pCharInfo->Inventory[(short)s3];
    if (item == 0) goto L_47c289;
    if (((EQ_Item*)item)->Type != 2) goto L_47c289;
    if (g_0x00798624 != 0) goto L_47c289;
    // 0x47c244
    if (g_pBook->Active != 0) {
        if (g_pBook->IsActive() == 0) goto L_47c289; // 0x0049cdab
        if ((int)g_pBook->Item != item) goto L_47c289;
        g_pBook->Deactivate();
    } else {
        g_pBook->Item = (EQ_Note*)item;
        g_pBook->Item->SendTextRequestMsg(); // 0x004ce45d
    }
L_47c289:   // 0x47c289
    item = (int)g_pCharInfo->Inventory[(short)s3];
    if (item == 0) goto Lret;
    if (((EQ_Item*)item)->Type != 1) goto Lret;
    if (g_0x00798624 != 0) goto Lret;
    if (((EQ_Container*)item)->isOpen == 1) {
    if (g_pBag1->IsActive() != 0 && // 0x0049cdab
        (int)g_pBag1->Container == item) {
        ((EQ_Container*)item)->isOpen = 0;
        g_pBag1->Deactivate();
        ov = g_pBag1;
        goto L_47c328;
    }
    if (g_pBag2->IsActive() == 0) goto Lret; // 0x0049cdab
    if ((int)g_pBag2->Container != item) goto Lret;
    ((EQ_Container*)item)->isOpen = 0;
    g_pBag2->Deactivate();
    ov = g_pBag2;
L_47c328:   // 0x47c328
    ov->Container = 0;
    goto Lret;
    }
    goto L_47c333;

L_47c333:   // 0x47c333
    if (g_pBag1->IsActive() == 0) {
        ((EQ_Container*)item)->isOpen = 1;
        g_pBag1->Container = (EQ_Container*)item;
        g_pBag1->Activate((short)s3 - 0x16);   // 0x0043d728
        ov = g_pBag1;
L_47c362:   // 0x47c362
        ov->InventorySlot = actionCode;
        goto Lret; }
L_47c372:   // 0x47c372
    if (g_pBag2->IsActive() != 0) goto Lret; // 0x0049cdab
    ((EQ_Container*)item)->isOpen = 1;
    g_pBag2->Container = (EQ_Container*)item;
    g_pBag2->Activate((short)s3 - 0x16);   // 0x0043d728
    ov = g_pBag2;
    ov->InventorySlot = actionCode; goto Lret;   // C-1 fallback: join duplicated per arm (cross-jumped back)
    }
    goto L_47c3ad;

L_47c3ad:   // 0x47c3ad
    if (buttonId != 0) goto Lret;
    while (1) {
L_47c3b7:   // 0x47c3b7
    if (G798628L == 0) goto L_47c4e4;
    sel = ACW; sel |= zero;
    if ((short)sel >= 0xd4 && (short)sel <= 0xdb) {
        g_CursorHotButtonType = 7;   // 0x007f69f2
        sidx = sel - 0xd4;
        goto L_47c3fe;
L_47c17c:
        continue;
    }
    // 0x47c3e0
    if ((short)sel < 0x16) goto L_47c6ec;   // e7 dd8
    if (actionCode > 0x1d) goto L_47c4e4;
    g_CursorHotButtonType = 5;   // 0x007f69f2
    sidx = actionCode;
    goto L_47c3fe;
    }

    while (1) {
L_47c412:   // 0x47c412
    if ((short)s3 < 0x2b || (short)s3 > 0x34) goto Lret;
    if (LearningSpellId != -1) {
        LearningSpellId = -1;
        Unknown6327C = 0;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTED_SCRIBING_SPELL, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        goto Lret;
    }
    if (MemorizingSpellId != -1) {
        MemorizingSpellId = -1;
        Unknown6327E = 0;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTING_MEMORIZATION_OF_SPELL, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        CursorObject = 0;
        goto L_47cc7c;
    }
    // 0x47c463
    if (SelectedSpellbookSlot == -1) {
        SelectedSpellbookSlot = ACH + SpellbookPage * 10 - 0x2b;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_RIGHT_CLICK_ON_ANOTHER_SCRIBE_SLOT, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        goto Lret;
    }
    if (SelectedSpellbookSlot < 0) goto Lret;
    band.m8.slotA = SelectedSpellbookSlot;
    band.m8.slotB = ACH + SpellbookPage * 10 - 0x2b;
    send_message((void*)&g_world, OP_SwapSpell, &band.m8, sizeof(band.m8), 1);   // 0x0054e51a
    SelectedSpellbookSlot = -2;
    goto Lret;
    }
L_47c4e4:   // 0x47c4e4
    if (actionCode < 0x16) goto L_47c6ec;
    if (actionCode > 0x1d) goto L_47c6ec;
    SelectedSpellbookSlot = -1;
    if (LearningSpellId != -1) { short* pb9 = &LearningSpellId; *pb9 |= 0xffff; goto L_47cc1a; }
    { short* pb8 = &MemorizingSpellId; if (*pb8 != -1) { *pb8 |= 0xffff; goto L_47cc45; } }
    // 0x47c52d
    if (g_pDisplay->CursorMoneyType!= 0) goto Lret;
    if (CursorObject != 0) {
        CursorObject = 0;
        g_pDisplay->CursorHasItem= 0;
    }
    goto L_47c555;

L_47c555:   // 0x47c555
    if (g_pCharInfo->Inventory[0] == 0) {
    item = (int)g_pCharInfo->Inventory[actionCode];
    if (item == 0) goto L_47c6ec;
    if (IsStackable((EQ_Item*)item) != 0) {   // 0x004f0bd4
        g_pHSlider2->Activate(   // 0x004986ac
            &g_pCharInfo->Inventory[actionCode], actionCode);
        goto L_47c6e6;
    }
    // 0x47c5a6
    item = (int)g_pCharInfo->Inventory[actionCode];
    if (((EQ_Item*)item)->Type != 1) goto L_47c60f;
    if (g_pBag1->Active != 0 &&
        item == (int)g_pBag1->Container) {
        ((EQ_Container*)item)->isOpen = 0;
        g_pBag1->Deactivate();
        ov = g_pBag1;
        goto L_47c609;
    }
    if (g_pBag2->Active == 0) goto L_47c60f;
    if (item != (int)g_pBag2->Container) goto L_47c60f;
    ((EQ_Container*)item)->isOpen = 0;
    g_pBag2->Deactivate();
    ov = g_pBag2;
L_47c609:   // 0x47c609
    ov->Container = 0;
L_47c60f:   // 0x47c60f
    g_pEqSoundManager->WavePlay(0x92, (void*)(zero)); // 0x004d518b
    g_pEQMain->MoveItem(actionCode, 0, 1, 1); // 0x0047db86
    UpdateLight(g_pCharInfo);
    if (g_pCharInfo->Inventory[0] != 0) goto L_47c6e2;
    g_pDisplay->CursorHasItem= 0;
    goto L_47c6e6;
    }
    goto L_47c62d;

L_47c62d:   // 0x47c62d
    { int ac2 = ACH;
    item = (int)g_pCharInfo->Inventory[ac2];
    if (item == 0) goto L_47c69d;
    if (((EQ_Item*)item)->Type != 1) goto L_47c69d;
    if (g_pBag1->Active != 0 &&
        item == (int)g_pBag1->Container) {
        ((EQ_Container*)item)->isOpen = 0;
        g_pBag1->Deactivate();
        ov = g_pBag1;
        goto L_47c697;
    }
    if (g_pBag2->Active == 0) goto L_47c69d;
    if (item != (int)g_pBag2->Container) goto L_47c69d;
    ((EQ_Container*)item)->isOpen = 0;
    g_pBag2->Deactivate();
    ov = g_pBag2;
L_47c697:   // 0x47c697
    ov->Container = 0;
L_47c69d:   // 0x47c69d
    g_pEqSoundManager->WavePlay(0x92, (void*)(zero)); // 0x004d518b
    g_pEQMain->MoveItem(0, ac2, 1, 1); } // 0x0047db86
    UpdateLight(g_pCharInfo);
    if (g_pCharInfo->Inventory[0] == 0)
        g_pDisplay->CursorHasItem= 0;
    else {
L_47c6e2:   // 0x47c6e2
        g_pDisplay->CursorHasItem= 1;
    }
L_47c6e6:   // 0x47c6e6
    goto L_47c6ec;

    if (0) {
L_p5a9:
        LearningSpellId = -1;
        Unknown6327C = 0;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTED_SCRIBING_SPELL, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        goto Lret;
    }

L_47c6ec:   // 0x47c6ec
    if (actionCode < 0x2b || actionCode > 0x34) goto L_47c9f9;
    SelectedSpellbookSlot |= 0xffffffff;
    if (LearningSpellId != -1) {
        LearningSpellId = -1;
        Unknown6327C = 0;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTED_SCRIBING_SPELL, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        goto Lret;
    } else if (MemorizingSpellId != -1) {
        MemorizingSpellId = -1;
        Unknown6327E = 0;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTING_MEMORIZATION_OF_SPELL, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        CursorObject = 0;
        g_pDisplay->CursorHasItem= 0;
        goto Lret;
    }
    // 0x47c73c
    if (g_pDisplay->CursorMoneyType!= 0) goto Lret;
    SpellbookSlotIndex = (short)(SpellbookPage * 10 + actionCode - 0x2b);
    if (CursorObject == 1) {
    item8 = (int)g_pCharInfo->Inventory[0];
    ;
    if (item8 == 0) goto L_47c983;
    if (SpellbookSlotIndex > 0xfa) goto L_47c983;
    if (((EQ_Equipment*)item8)->Skill == 0x14 && g_pCharInfo->can_use_item((EQ_Item*)item8) != 0) {
    if (g_pCharInfo->SpellBook[SpellbookSlotIndex] == -1) {
    if (g_pCharInfo->HasSpell(((EQ_Equipment*)item8)->SpellIdEx) == 0) { // 0x004b90e4
    // 0x47c7de
    spellId = ((EQ_Equipment*)item8)->SpellIdEx;
    if (spellId < 0 || spellId >= 0xfa0) goto L_47c7fb;
    spellPtr = (g_pSpellManager)->Spells[spellId];   // 0x00805cb0 g_pSpellManager, by name (staged compare same, build 4 of 4; the note that the name changed the code no longer holds)
    goto L_47c806;
L_47c7fb:   // 0x47c7fb
    spellPtr = (g_pSpellManager)->DefaultSpell;   // 0x00805cb0 g_pSpellManager, by name (staged compare same, build 4 of 4; the note that the name changed the code no longer holds)
L_47c806:   // 0x47c806
    lvl = spellPtr->ClassLevel[g_pCharInfo->Class];
    if (lvl <= g_pCharInfo->Level) {
        if (lvl == 0xff) goto L_47c8f1;
        if (g_WaitingForServerAck != 0) goto L_47c9f9;
        if (g_pEQMain->LearningSpellId != -1) goto L_47c9f9;
        if (g_pEQMain->MemorizingSpellId != -1) goto L_47c9f9;
        build_token_string_PARAM((char*)(tbuf), (int)(STR_BEGINNING_TO_SCRIBE), spellPtr->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        g_pEverQuest->dsp_chat(tbuf, 0x108, 1); // 0x00537f99
        g_pEQMain->LearningSpellId = ((EQ_Equipment*)item8)->SpellIdEx;
        g_pEQMain->Unknown6327C = 0;
        g_pEQMain->LearnSlot = SpellbookSlotIndex;
        g_pEQMain->LearnCountdown = 0x5c;
        g_pEQMain->NeedsRedraw = 1;
        goto L_47c9f3;
    }
    goto L_47c8ed;

L_47c8ed:   // 0x47c8ed
    if (lvl == 0xff) {
    L_47c8f1:   // 0x47c8f1
        build_token_string_PARAM((char*)(tbuf), (int)(STR_YOUR_CLASS_CAN_NEVER_USE_THE), g_pCharInfo->Inventory[0]->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        goto L_47c946;
    }
    goto L_47c906;

L_47c906:   // 0x47c906
    build_token_string_PARAM((char*)(tbuf), (int)(STR_SPELL_LEVEL_TO_LOW), (char*)(_itoa(lvl, g_0x00806154, 10)), spellPtr->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x005d65ab */;
    goto L_47c946;
    }
L_47c92e:   // 0x47c92e
    build_token_string_PARAM((char*)(tbuf), (int)(STR_YOU_ALREADY_HAVE_SCRIBED_THE_IN), ((EQ_Item*)*(int*)((char*)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
L_47c946:   // 0x47c946
    g_pEverQuest->dsp_chat(tbuf, 0x108, 1); // 0x00537f99
    goto L_47c9f3;
    }
    goto L_47c973;

L_47c973:   // 0x47c973
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ALREADY_HAVE_A_SPELL_IN, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    goto L_47c9f3;
    } else {
L_47c97b:   // 0x47c97b
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_CANNOT_USE_ITEM, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    goto L_47c9f3;
    }
    }

L_47c983:   // 0x47c983
    if (CursorObject != 0) goto L_47c9f9;
    if (SpellbookSlotIndex > 0xfa) goto L_47c9f9;
    sidx = g_pCharInfo->SpellBook[SpellbookSlotIndex];
    if (sidx == -1) goto L_47c9f9;
    fnd = -1;
    jj = 0;
    p16 = g_pCharInfo->MemorizedSpell;
    do {
        if (*p16 == sidx) fnd = jj;
        jj++;
        p16++;
    } while ((short)jj < 8);
    if ((short)fnd == -1) {
    CursorObject = (short)(sidx + 0x3e8);
    g_pDisplay->CursorHasItem= 1;
    goto L_47c9f3;
    }
L_47c9d6:   // 0x47c9d6
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_CANNOT_MEMORIZE_A_SPELL_YOU, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
L_47c9f3:   // 0x47c9f3
L_47c9f9:   // 0x47c9f9
    if (actionCode < 0xc8 || actionCode > 0xd1) goto L_47cbf1;
    if (LearningSpellId != -1) goto L_p5a9;
    else if (MemorizingSpellId != -1) goto L_p5a8;
    if (0) {
L_p5a8:
        MemorizingSpellId = -1;
        Unknown6327E = 0;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTING_MEMORIZATION_OF_SPELL, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        CursorObject = 0;
        g_pDisplay->CursorHasItem= 0;
        goto Lret;
    }
    // 0x47ca39
    if (g_pDisplay->CursorMoneyType!= 0) goto Lret;
    { int actionIndex = actionCode; int cq = *(char*)0x7f69f6; jj = (cq * 10 + actionIndex) * 4;
    if (((char*)g_HotButtonSlotsByAction)[jj] != 7) { if (cq != actionIndex) goto L_47cbf1; goto L_47cbf1; } }   // 0x007F6542
    e90 = CursorObject;
    if (e90 < 0x3e8) goto L_47cbf1;
    if (g_pCharInfo->MemorizedSpell[*(short*)&((char*)g_HotButtonSlotsByAction)[jj + 2]] != -1)   // 0x007f6542
        goto L_47cbf1;
    spellId = e90 - 0x3e8;
    if (e90 - 0x3e8 < 0 || spellId >= 0xfa0) goto L_47cab5;
    cbA = *(SpellManager**)0x805cb0;   // 0x00805cb0 g_pSpellManager, by name (staged compare same, build 4 of 4; the note that the name changed the code no longer holds)
    spellPtr = cbA->Spells[spellId];
    goto L_47cac0;
L_47cab5:   // 0x47cab5
    cbA = g_pSpellManager;   // 0x00805cb0 g_pSpellManager, by name (staged compare same, build 4 of 4; the note that the name changed the code no longer holds)
    spellPtr = cbA->DefaultSpell;
L_47cac0:   // 0x47cac0
    if ((int)g_pCharInfo->Level -
        (int)spellPtr->ClassLevel[g_pCharInfo->Class] >= 0) {
    if (g_WaitingForServerAck != 0) goto L_47cbf1;
    if (g_pEQMain->LearningSpellId != -1) goto L_47cbf1;
    if (g_pEQMain->MemorizingSpellId != -1) goto L_47cbf1;
    if (spellId < 0 || spellId >= 0xfa0) goto L_47cb20;
    spellPtr = cbA->Spells[spellId];
    goto L_47cb26;
L_47cb20:   // 0x47cb20
    spellPtr = cbA->DefaultSpell;
L_47cb26:   // 0x47cb26
    build_token_string_PARAM((char*)(tbuf), (int)(STR_BEGINNING_TO_MEMORIZE), spellPtr->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(tbuf, 0x108, 1); // 0x00537f99
    g_pEQMain->MemorizingSpellId = (short)(CursorObject - 0x3e8);
    g_pEQMain->Unknown6327E = 0;
    g_pEQMain->MemorizeSlot =
        *(short*)&((char*)g_HotButtonSlotsByAction)[(actionCode + (*(char*)0x7f69f6) * 10) * 4 + 2];   // 0x007f6542
    g_pEQMain->MemorizeCountdown = 0x5c;
    g_pEQMain->NeedsRedraw = 1;
    CursorObject = 0;
    goto L_47cbeb;
    }
L_47cbce:   // 0x47cbce
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_NOT_HIGH_ENOUGH_LEVEL_TO_MEMORIZE, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
L_47cbeb:   // 0x47cbeb
L_47cbf1:   // 0x47cbf1
    if (actionCode < 0xd4 || actionCode > 0xdb) goto Lret;
    if (LearningSpellId != -1) { short* pc9 = &LearningSpellId; *pc9 |= 0xffff; goto L_47cc1a; }
    { short* pc8 = &MemorizingSpellId; if (*pc8 != -1) { *pc8 |= 0xffff; goto L_47cc45; } }
    goto L_47cc84;

L_47cc1a:   // 0x47cc1a
    Unknown6327C = 0;
    goto L_47cc23;
L_47cc45:   // 0x47cc45
    Unknown6327E = 0;
L_47cc4e:   // 0x47cc4e
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ABORTING_MEMORIZATION_OF_SPELL, (bool*)(zero)), 0x108, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    CursorObject = 0;
    goto L_47cc7c;
L_47cc7c:   // 0x47cc7c
    g_pDisplay->CursorHasItem= 0;
    goto Lret;
L_47cc84:   // 0x47cc84
    if ((*(CDisplay**)0x7f9510)->CursorMoneyType != 0) goto Lret;   // left on purpose (measured): rdf1 G9 (R5AA1/M2): literal-address read (mints no web) so the 58-ref g_0x007f9510 web does not reach here across R5AA1
    e90b = CursorObject;
    if (e90b < 0x3e8) goto Lret;
    if (*(short*)((char*)g_pCharInfo + ACH * 2 + (EQ_OFFSET(EQ_Character, SpellBook) + 300 * 2)) != -1) goto Lret;
    spellId = e90b - 0x3e8;
    if (e90b - 0x3e8 < 0 || spellId >= 0xfa0) goto L_47ccd7;
    cbB = *(SpellManager**)0x805cb0;   // 0x00805cb0 g_pSpellManager, by name (staged compare same, build 4 of 4; the note that the name changed the code no longer holds)
    spellPtr = cbB->Spells[spellId];
    goto L_47cce2;
L_47ccd7:   // 0x47ccd7
    cbB = g_pSpellManager;   // 0x00805cb0 g_pSpellManager, by name (staged compare same, build 4 of 4; the note that the name changed the code no longer holds)
    spellPtr = cbB->DefaultSpell;
L_47cce2:   // 0x47cce2
    if ((int)g_pCharInfo->Level -
        (int)spellPtr->ClassLevel[g_pCharInfo->Class] >= 0) {
    if (g_WaitingForServerAck != 0) goto Lret;
    if (g_pEQMain->LearningSpellId != -1) goto Lret;
    if (g_pEQMain->MemorizingSpellId != -1) goto Lret;
    if (spellId < 0 || spellId >= 0xfa0) goto L_47cd42;
    spellPtr = cbB->Spells[spellId];
    goto L_47cd48;
L_47cd42:   // 0x47cd42
    spellPtr = cbB->DefaultSpell;
L_47cd48:   // 0x47cd48
    build_token_string_PARAM((char*)(tbuf), (int)(STR_BEGINNING_TO_MEMORIZE), spellPtr->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(tbuf, 0x108, 1); // 0x00537f99
    g_pEQMain->MemorizingSpellId = (short)(CursorObject - 0x3e8);
    g_pEQMain->Unknown6327E = 0;
    g_pEQMain->MemorizeSlot = (short)(actionCode - 0xd4);
    g_pEQMain->MemorizeCountdown = 0x5c;
    g_pEQMain->NeedsRedraw = 1;
    CursorObject = 0;
    goto Lret;
    }
L_47cde3:   // 0x47cde3
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_ARE_NOT_HIGH_ENOUGH_LEVEL_TO_MEMORIZE, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    goto Lret;
    }
    goto L_47cdee;

L_47cdee:   // 0x47cdee
    if (CurrentScreen == 6) {
    if (MouseIsDown != 0 && G798628L == 0) {
    if (buttonId != 0) goto Lret;
    PressedAction = actionCode;
    ReleasedAction |= 0xffff;
    if (actionCode == 0x15) GmTeachableScrollDragging = 1;
    // 0x47ce32
    if (actionCode != 0x16) goto Lret;
    GmKnownScrollDragging = 1;
    goto Lret;
    }

L_47ce4b:   // 0x47ce4b
    if (buttonId != 0) goto Lret;
    ac0cf = actionCode;
    if (ac0cf <= 0xa) {
    if (ac0cf != 0xa) {
    if (ac0cf < 3) goto Lret;
    if (ac0cf > 7) {
    if (ac0cf != 8) {
    if (ac0cf != 9) goto Lret;
    g_pEverQuest->LeaveGuildMaster(); // 0x00528b99
    goto Lret;
    }
L_47ce94:   // 0x47ce94
    if (SelectedSkillIndex >= 0) {
        this->doLearn(); // 0x0047ea1f
        goto Lret;
    }
    goto L_47cea9;

L_47cea9:   // 0x47cea9
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_CHOOSE_A_SKILL_TO_STUDY_FIRST, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    return;
    }

L_47cecb:   // 0x47cecb
    SelectedSkillIndex = (short)(GmTeachableTop + actionCode - 3);
    lang = GmTeachableSkills[SelectedSkillIndex];
    if (lang > 0x63) {
        build_token_string_PARAM((char*)(tbuf), (int)(STR_SAYS_INTERESTED_IN_TRAINING_IN_THE), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pEverQuest->GetLangDesc(lang - 0x64)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* 0x0052d997 */;
        goto L_47cf53;
    }
    build_token_string_PARAM((char*)(tbuf), (int)(STR_SAYS_INTERESTED_IN_TRAINING_IN), (char*)(g_pEverQuest->trimName(g_pGMSpawn->Name)), (char*)(g_pStringTable->getString(SkillDict[lang]->nName, (bool*)(zero))), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */ /* 0x00550efe */;   // 0x007f9490
    goto L_47cf53;
L_479041:
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MAY_ONLY_CANCEL_THE_TRANSACTION, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    goto Lret;
    }
    goto L_47cf7d;

L_47cf7d:   // 0x47cf7d
    if (GmTeachableTop <= 0) goto Lret;
    GmTeachableTop = GmTeachableTop - 1;
    this->UpdateScrollbarPosition(-1, 0); // 0x0047e338
    goto Lret;
    }
    goto L_47cfa6;

L_47cfa6:   // 0x47cfa6
    switch (actionCode) {
    case 0xb:  goto L_47cffe;
    case 0x13: goto L_47cfe0;
    case 0x14: break;
    default:   goto Lret;
    }
    // 0x47cfb7
    if ((int)GmKnownTop >= GmKnownCount - 5) goto Lret;
    GmKnownTop = GmKnownTop + 1;
    this->UpdateScrollbarPosition(1, 1); // 0x0047e338
    goto Lret;
L_47cfe0:   // 0x47cfe0
    if (GmKnownTop <= 0) goto Lret;
    GmKnownTop = GmKnownTop - 1;
    this->UpdateScrollbarPosition(-1, 1); // 0x0047e338
    goto Lret;
L_47cffe:   // 0x47cffe
    if ((int)GmTeachableTop >= GmTeachableCount - 5) goto Lret;
    GmTeachableTop = GmTeachableTop + 1;
    this->UpdateScrollbarPosition(1, 0); // 0x0047e338
    goto Lret;
    }
    goto L_47d02b;

L_47d02b:   // 0x47d02b
    if (CurrentScreen == 8) {
    if (MouseIsDown != 0 && G798628L == 0) goto L_47d90c;
    // 0x47d047
    if (buttonId != 0) goto Lret;
    switch (actionCode) {
    case 0: goto L_47d0ce;
    case 1: goto L_47d0b6;
    case 2: { this->Deactivate(); CurrentScreen = ReturnScreen; LastActionCode |= 0xffff; PressedAction |= 0xffff; ReleasedAction |= 0xffff; this->Activate(); if (g_0x0063beb0 != 2) goto Lret; g_ScreenMode = 2; goto L_47d96e; }
    case 3: break;
    default: goto Lret;
    }
    this->SubmitBugOrFeedback(); // 0x0047db3f
L_47d06d:   // 0x47d06d
    this->Deactivate();
    CurrentScreen = ReturnScreen;
    LastActionCode |= 0xffff;
    PressedAction |= 0xffff;
    ReleasedAction |= 0xffff;
    this->Activate();
    if (g_0x0063beb0 != 2) goto Lret;
    g_ScreenMode = 2;
    goto L_47d96e;
L_47d0b6:   // 0x47d0b6
    if (IsFeedbackReport != 0) goto Lret;
    g_Feedback.isCrash ^= 1;   // 0x007f6b65
    goto Lret;
L_47d0ce:   // 0x47d0ce
    if (IsFeedbackReport != 0) goto Lret;
    g_Feedback.canDuplicate ^= 1;   // 0x007f6b64
    goto Lret;
    }
    goto L_47d0e6;

L_47d0e6:   // 0x47d0e6
    if (CurrentScreen == 9) {
    if (MouseIsDown == 0) goto L_47d133;
    if (G798628L == 0) {
    if (buttonId != 0) goto Lret;
    PressedAction = actionCode;
    ReleasedAction |= 0xffff;
    if (actionCode != 6) goto Lret;
    goto L_47d124;
    }

L_47d133:   // 0x47d133
    if (BoardRequestPending != 0) goto Lret;
    if (buttonId != 0) goto L_47d1a4;
    if (ACH < 0x10) goto L_47d267;
    if (D(ACH * 4 + 0xb4) == 0) goto L_47d267;
    BoardSelectedIndex = (short)(actionCode - 0x10);
    BoardPostIsMine = 0;
    if (strcmp((char*)(BoardEntries[BoardSelectedIndex] + 0x1a),  // 0x005c6940
                     g_pCharInfo->Name) != 0) goto L_47d267;
    BoardPostIsMine = 1;
L_47d1a4:   // 0x47d1a4
    if (buttonId != 1) goto L_47d25d;
    if (ACH < 0x10) goto Lret;
    if (D(ACH * 4 + 0xb4) == 0) goto Lret;
    BoardSelectedIndex = (short)(actionCode - 0x10);
    BoardPostIsMine = 0;
    if (strcmp((char*)(BoardEntries[BoardSelectedIndex] + 0x1a),  // 0x005c6940
                     g_pCharInfo->Name) == 0) BoardPostIsMine = 1;
    // 0x47d20b
    BoardRequestPending = 1;
    m6.category = (char)((char)BoardCategory - 9);
    m6.id = *(short*)(BoardEntries[BoardSelectedIndex] + 8);
    m6.EntityID = (short)g_pSelf->SpawnId;
    send_message((void*)&g_world, OP_MBRetrievalDetailRequest, &m6, sizeof(m6), 1);   // 0x0054e51a
L_47d25d:   // 0x47d25d
    if (buttonId != 0) goto Lret;
L_47d267:   // 0x47d267
    v = ACH;
    if (v <= 7) {
    if (v != 7) {
    if (v < 0) goto Lret;
    if (v > 3) {
    if (v != 4) {
    if (v != 5) goto Lret;
    // 0x47d299
    if ((int)BoardTopIndex < (int)BoardEntryCount - 1) BoardTopIndex = BoardTopIndex + 1;
    goto L_47d2b7;

L_47d2b7:   // 0x47d2b7
    q2 = g_pBBoardList;   // 0x007f94b0
    if (BoardTopIndex > 0) {
        kk = BoardTopIndex;
        do { q2 = q2->next; kk--; } while (kk != 0);
    }
    // 0x47d2d1
    pp = BoardEntries;
    kk = 0x14;
    do {
        *pp = 0;
        if (q2 != 0) { *pp = (int)q2; q2 = q2->next; }
        pp++;
        kk--;
    } while (kk != 0);
    goto L_47d379;
    }
    goto L_47d2f0;

L_47d2f0:   // 0x47d2f0
    if (BoardTopIndex > 0) BoardTopIndex = BoardTopIndex - 1;
    // 0x47d304
    q2 = g_pBBoardList;   // 0x007f94b0
    if (BoardTopIndex > 0) {
        kk = BoardTopIndex;
        do { q2 = q2->next; kk--; } while (kk != 0);
    }
    // 0x47d31e
    pp = BoardEntries;
    kk = 0x14;
    do {
        *pp = 0;
        if (q2 != 0) { *pp = (int)q2; q2 = q2->next; }
        pp++;
        kk--;
    } while (kk != 0);
    goto L_47d379;
    }
    goto L_47d33a;

L_47d33a:   // 0x47d33a
    BoardSortColumn = actionCode;
    doSort(actionCode);   // 0x0054e5de
    BoardTopIndex = 0;
    BoardSelectedIndex = 0;
    q2 = g_pBBoardList;   // 0x007f94b0
    pp = BoardEntries;
    kk = 0x14;
    do {
        *pp = 0;
        if (q2 != 0) { *pp = (int)q2; q2 = q2->next; }
        pp++;
        kk--;
    } while (kk != 0);
L_47d379:   // 0x47d379
    if (BoardEntryCount <= 1) { rv = 0x51; goto L_47d3ad; }
    rv = BoardTopIndex * 0x11c / (BoardEntryCount - 1) + 0x51;
    if ((short)rv > 0x16d) rv = 0x16d;
L_47d3ad:   // 0x47d3ad
    *(int*)(D(0x63300) + 4) = (short)rv;
    *(int*)(D(0x63300) + 0xc) = (short)rv + 0xb;
    CopyRect(&D(CurrentScreen * 0x2580 + 0x63ffc), (void*)D(0x63300));
    goto Lret;
    }
    goto L_47d3e9;

L_47d3e9:   // 0x47d3e9
    if (BoardCategory == 9 && (char)g_pSelf->IsGameMaster != 0) goto Lret;
    // 0x47d404
    strcpy(BoardSubject, "type subject here");  // 0x005c63c0; 0x006016c8
    strcpy(BoardBody, "type message here");  // 0x005c63c0; 0x006016b4
    this->Deactivate();
    CurrentScreen = 0xb;
    BoardIsReply = 0;
    goto L_47d584;
    }
    goto L_47d442;

L_47d442:   // 0x47d442
    if (v != 8) {
    if (v <= 8) goto Lret;
    if (v > 0xe) {
    if (v != 0xf) goto Lret;
    { this->Deactivate(); CurrentScreen = PreviousScreen; this->Activate(); if (g_0x0063beb0 != 2) goto Lret; g_ScreenMode = 2; if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1; goto L_47d96e; }   // 0x007f9574
    }

L_47d45a:   // 0x47d45a
    q2 = g_pBBoardList;   // 0x007f94b0
    if (q2 != 0) {
        ((EQBBoard_l*)q2)->~EQBBoard_l();   // 0x0049c1c7 (the definer's destructor, called explicitly)
        ::operator delete((void*)q2);  // 0x005c63b3
        goto L_47d45a;
    }
    // 0x47d474
    for (kk = 0; kk < 0x14; kk++) BoardEntries[kk] = 0;
    BoardTopIndex = 0;
    BoardPostIsMine = 0;
    BoardEntryCount = 0;
    short* bc = &BoardCategory;
    BoardSelectedIndex = 0;
    BoardRequestPending = 1;
    *bc = actionCode;
    av = (char)*bc;
    {
        m4c.category = (char)(av - 9);
        m4c.entityID = (short)g_pSelf->SpawnId;
        send_message((void*)&g_world, OP_MBRetrievalRequest, &m4c, sizeof(m4c), 1);   // 0x0054e51a
    }
    goto Lret;
    }
    goto L_47d4b7;

L_47d4b7:   // 0x47d4b7
    if (BoardPostIsMine == 0) goto Lret;
    band3.m10.category = BoardCategory - 9;
    band3.m10.id = *(short*)(BoardEntries[BoardSelectedIndex] + 8);
    band3.m10.EntityID = (short)g_pSelf->SpawnId;
    send_message((void*)&g_world, OP_MBRetrievalEraseRequest, &band3.m10, sizeof(band3.m10), 1);   // 0x0054e51a
L_47d510:   // 0x47d510
    q2 = g_pBBoardList;   // 0x007f94b0
    if (q2 == 0) goto L_47d788;
    ((EQBBoard_l*)q2)->~EQBBoard_l();   // 0x0049c1c7 (the definer's destructor, called explicitly)
    ::operator delete((void*)q2);  // 0x005c63b3
    goto L_47d510;

L_47d7f1:   // 0x47d7f1
    strcpy(sb2.body, BoardBody);  // 0x005c63c0
    strcpy(sb2.subject, BoardSubject);  // 0x005c63c0
    sb2.source = (short)g_pSelf->SpawnId;
    strcpy(sb2.author, g_pCharInfo->Name);  // 0x005c63c0
    sb2.type = (short)(BoardCategory - 9);
    sprintf(tbuf, "%02d%02d%02d%02d%02d",  // 0x005c5f6c; 0x0060169c
                 g_pEQWorldData->Year,
                 g_pEQWorldData->Month,
                 g_pEQWorldData->Day,
                 g_pEQWorldData->Hour,
                 g_pEQWorldData->Minute);
    strcpy(sb2.time, tbuf + 2);  // 0x005c63c0
    sb2.language = (unsigned char)SkillList[DefaultLanguage];
    bsz = strlen(sb2.body) + 0x97;  // 0x005c69d0
    send_message((void*)&g_world, OP_MBRetrievalPostRequest, &sb2, bsz, 1);   // 0x0054e51a
L_47d8da:   // 0x47d8da
    q2 = g_pBBoardList;   // 0x007f94b0
    if (q2 == 0) goto L_47d788b;
    ((EQBBoard_l*)q2)->~EQBBoard_l();   // 0x0049c1c7 (the definer's destructor, called explicitly)
    ::operator delete((void*)q2);  // 0x005c63b3
    goto L_47d8da;
L_47d788b:
    for (kk = 0; kk < 0x14; kk++) BoardEntries[kk] = 0;
    BoardTopIndex = 0;
    BoardPostIsMine = 0;
    BoardEntryCount = 0;
    BoardSelectedIndex = 0;
    BoardRequestPending = 1;
    av = (char)BoardCategory;
    {
        m4c.category = (char)(av - 9);
        m4c.entityID = (short)g_pSelf->SpawnId;
        send_message((void*)&g_world, OP_MBRetrievalRequest, &m4c, sizeof(m4c), 1);   // 0x0054e51a
    }
    goto Lret;

L_47d8f8:   // 0x47d8f8
    if (CurrentScreen != 0xc) goto Lret;
    if (MouseIsDown != 0 && G798628L == 0) {
    // (0x47d904)
L_47d90c:   // 0x47d90c
    if (buttonId != 0) goto Lret;
L_47d912b:  // 0x47d912
    PressedAction = actionCode;
    ReleasedAction |= 0xffff;
    goto Lret; }
L_47d927:   // 0x47d927
    if (buttonId != 0) goto Lret;
    if (actionCode != 0) goto Lret;
L_47d931:   // 0x47d933
    this->Deactivate();
    CurrentScreen = PreviousScreen;
    this->Activate();
    if (g_0x0063beb0 != 2) goto Lret;
    g_ScreenMode = 2;
    if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;   // 0x007f9574
    goto L_47d96e;
    }
    goto L_47d52e;
L_47d52e:   // 0x47d52e
    if (CurrentScreen == 0xa) {
    if (MouseIsDown != 0 && G798628L == 0) goto L_47d90c;
    // 0x47d54a
    if (BoardRequestPending != 0) goto Lret;
    if (buttonId != 0) goto Lret;
    switch (actionCode) {
    case 0: goto L_47d607;
    case 1: goto L_47d590;
    case 2: break;
    default: goto Lret;
    }
L_47d576:   // 0x47d576
    this->Deactivate();
    CurrentScreen = 9;
    goto L_47d584;

L_47d590:   // 0x47d590
    if (BoardPostIsMine == 0) goto Lret;
    band3.m10.category = BoardCategory - 9;
    band3.m10.id = *(short*)(BoardEntries[BoardSelectedIndex] + 8);
    band3.m10.EntityID = (short)g_pSelf->SpawnId;
    send_message(&g_world, OP_MBRetrievalEraseRequest, &band3.m10, sizeof(band3.m10), 1);   // 0x0054e51a
L_47d5e9:   // 0x47d5e9
    q2 = g_pBBoardList;   // 0x007f94b0
    if (q2 == 0) goto L_47d788;
    ((EQBBoard_l*)q2)->~EQBBoard_l();   // 0x0049c1c7 (the definer's destructor, called explicitly)
    ::operator delete((void*)q2);  // 0x005c63b3
    goto L_47d5e9;

L_47d607:   // 0x47d607
    if (BoardCategory == 9 && (char)g_pSelf->IsGameMaster == 0) goto Lret;
    // 0x47d622
    this->Deactivate();
    CurrentScreen = 0xb;
    BoardIsReply = 1;
    BoardEditingSubject = 0;
    strcpy(BoardSubject, (char*)(BoardEntries[BoardSelectedIndex] + 0x39));  // 0x005c63c0
    strcpy(BoardBody, "type message here");  // 0x005c63c0; 0x006016b4
    goto L_47d584;
    }
    goto L_47d674;

L_47d674:   // 0x47d674
    if (CurrentScreen == 0xb) {
    if (MouseIsDown != 0 && G798628L == 0) goto L_47d90c;
    // 0x47d690
    if (BoardRequestPending != 0) goto Lret;
    if (buttonId != 0) goto Lret;
    switch (actionCode) {
    case 0: goto L_47d7f1;
    case 1: goto L_47d715;
    case 2: goto L_47d6ec;
    case 3: this->Deactivate(); CurrentScreen = 9; goto L_47d584;
    case 4: goto L_47d6d4;
    case 5: break;
    default: goto Lret;
    }
    BoardEditingSubject = 0;
    goto Lret;
L_47d6d4:   // 0x47d6d4
    if (BoardIsReply != 0) goto Lret;
    BoardEditingSubject = 1;
    goto Lret;
L_47d6ec:   // 0x47d6ec
    DefaultLanguage++;
    if (DefaultLanguage <= LanguageCount) goto Lret;
    DefaultLanguage = 0;
    goto Lret;
L_47d715:   // 0x47d715
    if (BoardPostIsMine == 0) goto Lret;
    band3.m10.category = BoardCategory - 9;
    band3.m10.id = *(short*)(BoardEntries[BoardSelectedIndex] + 8);
    band3.m10.EntityID = (short)g_pSelf->SpawnId;
    send_message(&g_world, OP_MBRetrievalEraseRequest, &band3.m10, sizeof(band3.m10), 1);   // 0x0054e51a
L_47d76e:   // 0x47d76e
    q2 = g_pBBoardList;   // 0x007f94b0
    if (q2 == 0) goto L_47d788;
    ((EQBBoard_l*)q2)->~EQBBoard_l();   // 0x0049c1c7 (the definer's destructor, called explicitly)
    ::operator delete((void*)q2);  // 0x005c63b3
    goto L_47d76e;
L_47d124:   // 0x47d124
    List0ScrollDragging = 1;
    goto Lret;
    }
    goto L_47d8f8;

L_47d96e:   // 0x47d96e
    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
    goto Lret;
L_47d584:                // 0x47d584 shared status-commit tail (used by cases dc, de)
    this->Activate();
    return;
Lret:
    return;
}

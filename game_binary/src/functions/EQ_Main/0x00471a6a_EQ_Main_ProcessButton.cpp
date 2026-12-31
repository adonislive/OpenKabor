#include "EQ_Bag.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Requestor.h"
#include "EQ_Book.h"
#include "EQ_ItemData.h"
#include "EqSoundManager.h"
// Left on purpose (measured): the (int)g_pDisplay->GameTimeMs reads in this function keep the game time signed, as this
// function's code has it: CDisplay.h types GameTimeMs unsigned int (its other readers), and read unsigned this function compiles differently.
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// CharInfo cosmetic pass: the character reads are fields -- g_pCharInfo->X, the pc / c aliases too. 75 sites keep
// the int arithmetic g_0x007f94e8 + 0xNNN (the cursor slot +0xD78, cursor money, Expansions, the gem / spell-book / bank index reads):
// there the field form changes c2's code (measured by chunked builds), so their offset is the named constant EQ_OFFSET(cls, field).
extern "C" unsigned char g_0x007f6868[];   // container of the data around 0x007f6868
extern "C" short g_0x007f69f4;   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x007f66f8[];   // container of the data around 0x007f66f8
#include <string.h>  // strcpy, memcpy, memset, _stricmp (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" char string_TrackWinY[];  // 0x00601310
extern "C" char string_AltAdvWinX[];  // 0x0060131c
extern "C" char string_AltAdvWinY[];  // 0x00601328
extern "C" char string_InventoryWinX[];  // 0x00601354
extern "C" char string_InventoryWinY[];  // 0x00601364
extern "C" char string_MainMenuWinX[];  // 0x006013d4
extern "C" char string_MainMenuWinY[];  // 0x006013e4
extern "C" char string_AffectWinW[];  // 0x00601424
extern "C" char string_AffectWinH[];  // 0x00601430
extern "C" char string_AffectWinX[];  // 0x0060143c
extern "C" char string_AffectWinY[];  // 0x00601448
extern "C" char string_SpellsWinX[];  // 0x0060149c
extern "C" char string_SpellsWinY[];  // 0x006014a8
extern "C" char string_HotButtonWinX[];  // 0x006014d4
extern "C" char string_HotButtonWinY[];  // 0x006014e4
extern "C" char string_TargetWinX[];  // 0x0060150c
extern "C" char string_TargetWinY[];  // 0x00601518
extern "C" char string_PartyWinX[];  // 0x0060153c
extern "C" char string_PartyWinY[];  // 0x00601548
extern "C" char string_PlayerWinX[];  // 0x0060156c
extern "C" char string_PlayerWinY[];  // 0x00601584
extern int g_0x00605438; // best guess: CurrentSocial
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
extern int g_0x00798624; // flag3
extern int g_0x00798628; // flag2
extern "C" struct { char Unknown0[2]; short SkillInUse; } g_0x007989e0;   // g_SkillInUse (EQMisc.h) as a member of its own global on purpose: spelled as the alias, this function's code changes (measured)
extern int g_0x007989e4; // best guess: g_trackingUpdateTimer
extern int g_0x007989e8; // best guess: g_trackingTimeout
extern int g_0x007989ec; // best guess: g_lastTrackingUpdateTime
extern int g_0x00798b1c; // best guess: g_usePixelShaders
extern int g_0x007cf22c; // flag
// Left on purpose (measured): the ability buttons read their slot through these two biased symbols, which lie inside
// g_IgnoreList: g_0x007d008c[k] is g_AbilityList[k - 0xF0] (k 0xF0 to 0xF5) and g_0x007d0074[k] is g_DoAbilityList[k - 0xF8]
// (k 0xF8 to 0xFB). Read as g_AbilityList[k - 0xF0] / g_DoAbilityList[k - 0xF8] (declared below; this function also writes them
// by PickSlot), c2 allocates registers differently elsewhere in this function (+4 bytes), with or without these declarations kept.
extern short g_0x007d0074[];   // g_DoAbilityList biased by 0xF8 (0x007D0264 - 0xF8 * 2)
extern short g_0x007d008c[];   // g_AbilityList biased by 0xF0 (0x007D026C - 0xF0 * 2)
extern "C" int g_0x007d0254;  // g_actionInProgress
extern int g_0x00809434; // best guess: inputTextLength
extern int g_0x00809438; // best guess: inputTextPointer


extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(void*, int, void*, int, int);  // 0x0054e51a; send_message
#include "EQ_Overlay.h"
#include "EQ_Main.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration; 0x0054050c
extern "C" char g_0x007f62e8[];
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
struct RunModeView { char Unknown0; char RunMode; };   // g_RunMode (EQMisc.h) read as a member of 0x0079856c on purpose: spelled as the alias, this function's code changes (measured)
extern "C" char g_0x0062ffe0[];
extern "C" short g_0x007d026c[6];
extern "C" short g_0x007d0264[4];
extern "C" char g_0x007cd844;
extern "C" char g_0x007f62f8[];
extern "C" signed char g_0x007f67f8;
extern "C" char g_0x0079856c;
extern "C" int g_0x007d0258;
// Left on purpose (measured): the group buttons read g_GroupNames[n][0] (0x007912B5 + n * 64) through this view on
// 0x007912A8. Read through g_GroupNames (EQMisc.h, which bases it on g_0x007912b0), c2 allocates registers differently elsewhere in
// this function (+4 bytes), also with this declaration kept. The view's link name is only its base symbol.
extern "C" struct { char pad[0xd]; char v[]; } g_0x007912a8;   // .v = g_GroupNames[0] (0x007912B5), rows of 64; read through 0x007912a8 on purpose: through g_GroupNames (g_GroupNames[n][0], *g_GroupNames[n] or the flat row) this function grows 4 bytes (measured)
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
extern "C" int g_0x007f950c;
void __cdecl AutoInventory(EQ_PC* charInfo, EQ_Item** cursorPtr, short contextData);   // definer's C++ declaration; 0x004f0eeb

struct PBSlot { char kind; char pad; short id; };   // a hot-button slot (CHotButtonWnd.h's HotButtonSlot) with a signed kind on purpose: with HotButtonSlot's unsigned char Type this function's code changes (measured)
#pragma pack(push, 1)
extern "C" struct { char pad[0x246]; PBSlot SlotsByAction[]; } g_0x007f62fc;   // g_HotButtonSlotsByAction (0x007f6542, EQMisc.h) read through 0x007f62fc on purpose: through g_HotButtonSlotsByAction this function grows 4 bytes (measured); [300] is the cursor hot button, [301].kind the page
#pragma pack(pop)

extern "C" char string_Windows1024[];   // 0x0060140c

int IsPlaying();   // the definer's declaration (?IsPlaying@@YAHXZ, 0x00485184)

#include "CEverQuest.h"
#include "EQ_Item.h"
#include "EQ_HSlider.h"
#include "EQ_HSlider2.h"

#include "StringTable.h"
// message 0x40DA (trade accepted) is Packets.h's _readyTrade (PPC's name, Mac's table; tradePacket below), read by msg_ready_trade 0x004e75e4
#include "Packets.h"
extern "C" loot_msg g_0x0063b358;   // a copy of the last loot request sent (message 0x40A0)


// WndFT / WndFT2 / WndQ: views of FacePickerWin from +8 / +0xC / +4 (flag is Changed, test1 Visible, test2 IsMoving); kept on
// purpose: the direct FacePickerWin fields measured other bytes.
struct WndFT  { int pad[2]; int flag; int test1; };
struct WndFT2 { int pad; int flag; int pad2; int test2; };
struct WndQ   { int pad[3]; int flag; };

// M / M16 / M8: int / short / signed char at this + off (self is this as a char*). The scalar fields are by name; these
// macros stay for the uses whose typed forms change the code here (measured, 0 of 4): the window fields
// M(0x98bc8..0x98e40) (even <Win>.Changed alone), the constant-index elements TradeMyMoney[n], Unknown98B64[n],
// HouseBankMoney[n] (those three measured as a group), and the biased / computed indexes (M(itemListIndex * 4), M(idx * 4 + 0xac8), ...).
#define M(off)   (*(int*)(self + (off)))
#define M16(off) (*(short*)(self + (off)))
#define M8(off)  (*(signed char*)(self + (off)))

#define P2 ((short)p2)


#include "EQ_Character.h"
#include "EQ_CharCreateS.h"
#include "EQPMInfo.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
// Packets.h (included above g_0x0063b358): moveMoney 0x412D, retHouseMoney 0x4111, retHouseItem 0x4112, CancelTrade_Struct 0x40DB, loot_msg 0x40A0, moveItem 0x412C, launchSpellInfo 0x4182, updateFaceMsg 0x4225 (out)
// 0x00471a6a EQ_Main_ProcessButton (int, int)
// Mac and PPC name it ProcessButtonFullView(short, short) (__ZN7EQ_Main21ProcessButtonFullViewEss), the full-screen view's
// button handler. Kept on purpose: the rename would split the overload pair ProcessButton(int, int) / (short, short) in
// EQ_Main.h, as renaming UpdateScrollbarPosition 0x0047e235 split its pair, which moved MainThread 0x005589d1's scope-table
// name (link_facts/scope_tables.txt:3) and read 0 of 4. Its one caller: ProcessButton(short, short)
// 0x00476f70:283.
void EQ_Main::ProcessButton(int p1, int p2)   // 0x00471a6a
{
    char* self = (char*)this;

    char message[0x80];
    moveItem moveMsg;   // message 0x412C
    char itemName[0x20];
    loot_msg lootMsg;   // message 0x40A0
    launchSpellInfo spellMsg;   // message 0x4182
    CancelTrade_Struct cancelMsg;   // message 0x40DB
    retHouseMoney houseMoneyMsg;   // message 0x4111
    char modeName[0x10];
    retHouseItem houseItemMsg;   // message 0x4112
    // buffer: message 0x412D, the layout of moveMoney (from +0, to +4, typeFrom +8, typeTo +0xC, amt +0x10); kept as bytes on
    // purpose (measured): a moveMoney local, or a moveMoney reference on it, changes this function's code
    char buffer[0x14]; int cur; int hk;
    union { int (__cdecl* f)(); int (EQ_Main::*m)(); } ub;   // 0x00485184: the definer's free function IsPlaying, called with this in ECX as before (function level, as rows 85 / 86)
    ub.f = &::IsPlaying;   // 0x00485184

    memset(buffer, 0, 0x14);  // 0x005c6810; memset(&buffer, 0, 0x14)

    if (P2 < 0x168 || P2 > 0x174) goto Lrest;
    if ((short)p1 != 0) goto Lrest;
    if (MouseIsDown == 0) goto Lrest;   // placeholder: original -> 0x00472348

    {
        int w = g_mouse_screen_res_x;
        if (w == 0x320)      strcpy(modeName, "Windows800");  // 0x005c63c0; 0x00601418
        else if (w == 0x400) strcpy(modeName, string_Windows1024);  // 0x005c63c0; 0x0060140c
        else if (w == 0x500) strcpy(modeName, "Windows1280");  // 0x005c63c0; 0x00601400
        else if (w == 0x640) strcpy(modeName, "Windows1600");  // 0x005c63c0; 0x006013f4
        else                 strcpy(modeName, "Windows640");  // 0x005c63c0; 0x00601578
    }

    if (g_LockWindows != 0) {   // 0x007cf22c
        InitializeOverlayProperties_t* ov = &SpellsWin;
        M(0x98bd8) = 1;  M(0x98be0) = 0;
        M(0x98bf8) = 1;  M(0x98c00) = 0;
        M(0x98c18) = 1;  M(0x98c20) = 0;
        int* rp = (int*)((char*)this + 0x98ce8);   // = &AffectWin.X (index 4 Changed, 6 IsMoving, 7 IsResizing); raw on purpose (the named form measured other bytes)
        int* rq = (int*)((char*)this + 0x98ce8);   // = &AffectWin.X (index 4 Changed, 6 IsMoving, 7 IsResizing); raw on purpose (the named form measured other bytes)
        ov->Changed = 1;   ov->IsMoving = 0;
        M(0x98c58) = 1;  M(0x98c60) = 0;
        rp[4] = 1;       rp[6] = 0;
        rq[4] = 1;       rq[7] = 0;
        M(0x98dd8) = 1;  M(0x98de0) = 0;
        M(0x98d18) = 1;  M(0x98d20) = 0;
        M(0x98df8) = 1;  M(0x98e00) = 0;
        M(0x98e18) = 1;  M(0x98e20) = 0;
        M(0x98e38) = 1;  M(0x98e40) = 0;
        goto Lrest;
    }

    switch (P2) {
    case 0x168:
        {
        InitializeOverlayProperties_t* w = &PlayerWin;
        InitializeOverlayProperties_t* w2 = &PlayerWin;
        int* q = (int*)((char*)this + 0x98bd8);   // = &PlayerWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_PlayerWinX, w->X); // 0x0046a5ac; 0x0060156c
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_PlayerWinY, w->Y); // 0x0046a5ac; 0x00601584
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x169:
        {
        InitializeOverlayProperties_t* w = &PartyWin;
        InitializeOverlayProperties_t* w2 = &PartyWin;
        int* q = (int*)((char*)this + 0x98bf8);   // = &PartyWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_PartyWinX, w->X); // 0x0046a5ac; 0x0060153c
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_PartyWinY, w->Y); // 0x0046a5ac; 0x00601548
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x16a:
        {
        InitializeOverlayProperties_t* w = &TargetWin;
        InitializeOverlayProperties_t* w2 = &TargetWin;
        int* q = (int*)((char*)this + 0x98c18);   // = &TargetWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_TargetWinX, w->X); // 0x0046a5ac; 0x0060150c
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_TargetWinY, w->Y); // 0x0046a5ac; 0x00601518
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x16b:
        {
        InitializeOverlayProperties_t* w = &SpellsWin;
        InitializeOverlayProperties_t* w2 = &SpellsWin;
        int* q = (int*)((char*)this + 0x98c38);   // = &SpellsWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_SpellsWinX, w->X); // 0x0046a5ac; 0x0060149c
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_SpellsWinY, w->Y); // 0x0046a5ac; 0x006014a8
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x16c:
        {
        InitializeOverlayProperties_t* w = &HotButtonWin;
        InitializeOverlayProperties_t* w2 = &HotButtonWin;
        int* q = (int*)((char*)this + 0x98c58);   // = &HotButtonWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_HotButtonWinX, w->X); // 0x0046a5ac; 0x006014d4
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_HotButtonWinY, w->Y); // 0x0046a5ac; 0x006014e4
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x16d:
        {
        InitializeOverlayProperties_t* w = &AffectWin;
        InitializeOverlayProperties_t* w2 = &AffectWin;
        int* q = (int*)((char*)this + 0x98cf8);   // = &AffectWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_AffectWinX, w->X); // 0x0046a5ac; 0x0060143c
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_AffectWinY, w->Y); // 0x0046a5ac; 0x00601448
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x16e:
        {
        InitializeOverlayProperties_t* w = &AffectWin;
        InitializeOverlayProperties_t* w2 = &AffectWin;
        int* q = (int*)((char*)this + 0x98cf8);   // = &AffectWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsResizing != 0) {
                *q = 1;
                w2->IsResizing = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_AffectWinW, w->Width); // 0x0046a5ac; 0x00601424
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_AffectWinH, w->Height); // 0x0046a5ac; 0x00601430
            } else {
                *q = 1;
                w->IsResizing = 1;
            }
        }
        goto Lrest;
        }
    case 0x16f:
        {
        InitializeOverlayProperties_t* w = &MainMenuWin;
        InitializeOverlayProperties_t* w2 = &MainMenuWin;
        int* q = (int*)((char*)this + 0x98dd8);   // = &MainMenuWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_MainMenuWinX, w->X); // 0x0046a5ac; 0x006013d4
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_MainMenuWinY, w->Y); // 0x0046a5ac; 0x006013e4
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x170:
        {
        InitializeOverlayProperties_t* w = &InventoryWin;
        InitializeOverlayProperties_t* w2 = &InventoryWin;
        int* q = (int*)((char*)this + 0x98d18);   // = &InventoryWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_InventoryWinX, w->X); // 0x0046a5ac; 0x00601354
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_InventoryWinY, w->Y); // 0x0046a5ac; 0x00601364
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x171:
        {
        InitializeOverlayProperties_t* w = &TrackWin;
        InitializeOverlayProperties_t* w2 = &TrackWin;
        int* q = (int*)((char*)this + 0x98df8);   // = &TrackWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, "TrackWinX", w->X);  // 0x0046a5ac; 0x00601304
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_TrackWinY, w->Y); // 0x0046a5ac; 0x00601310
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x172:
        {
        InitializeOverlayProperties_t* w = &AltAdvWin;
        InitializeOverlayProperties_t* w2 = &AltAdvWin;
        int* q = (int*)((char*)this + 0x98e18);   // = &AltAdvWin.Changed; raw on purpose (the named form measured other bytes)
        w->Changed = 0;
        if (w->Visible != 0) {
            w->Changed = 0;
            if (w->IsMoving != 0) {
                *q = 1;
                w2->IsMoving = 0;  w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_AltAdvWinX, w->X); // 0x0046a5ac; 0x0060131c
                w->Changed = 0;
                WritePrivateProfileWindowValue(modeName, string_AltAdvWinY, w->Y); // 0x0046a5ac; 0x00601328
            } else {
                *q = 1;
                w->IsMoving = 1;
            }
        }
        goto Lrest;
        }
    case 0x174:
        {
        WndFT*  a  = (WndFT*)((char*)this + 0x98e30);
        WndFT2* b  = (WndFT2*)((char*)this + 0x98e34);
        WndQ*   qq = (WndQ*)((char*)this + 0x98e2c);
        int* t2s = (int*)((char*)this + 0x98e40);   // = &FacePickerWin.IsMoving; raw on purpose (the named form measured other bytes)
        a->flag = 0;
        if (a->test1 != 0) {
            b->flag = 0;
            if (b->test2 != 0) {
                qq->flag = 1;
                *t2s = 0;
                goto L_x174;
            } else {
                qq->flag = 1;
                *t2s = 1;
            }
        }
        goto Lrest;
        }
    default:
        break;
    }

Lrest:
    // 0x0047206c convergence -- master button dispatcher
    if (MouseIsDown != 0 && g_0x00798628 == 0) {
    if ((short)p1 == 0) {

    // 0x0047208a  p1 == 0 path
    PressedAction = P2;
    ReleasedAction |= (short)0xffff;
    if (M(0x98d1c) == 0) { M(0x98d18) = 0; goto L4720df; }
    M(0x98d18) = 0;
    if (P2 != 0x2a) goto L4720df;
    if (MerchantOpen != 0) goto L4720df;
    if (LootOpen != 0) goto L4720df;
    if (BankOpen == 0) {
    if (SkillsSubScreen == 0) goto Lend;
    List0ScrollDragging = 1;
    goto Lend;
    }

L4720df:
    if (M(0x98dfc) == 0) { M(0x98df8) = 0; goto Lend; }
    M(0x98df8) = 0;
    if (P2 != 0x6c) goto Lend;
    TrackScrollDragging = 1;
    goto Lend;
    }

L472106:
    if ((short)p1 != 1) goto Lend;
    if (g_0x00798624 == 0) goto Lend;
    {
    short wid;
    int obj;
    int idx;
    int val;
    int k;

    { InitializeOverlayProperties_t* w9 = &InventoryWin;
    w9->Changed = 0; if (w9->Visible == 0) goto L472261; }

    if (LootOpen != 0 && P2 >= 0x113 && P2 <= 0x122) {
        obj = *(int*)((char*)this + (P2 + ItemListPage * 2) * 4 + 0x62ec4);   // = ItemList[P2 + ItemListPage * 2 - 0x113]; raw on purpose (the named form measured other bytes)
        goto L4721b2;
    } else if (MerchantOpen != 0 && P2 >= 0x104 && P2 <= 0x10f) {
        obj = *(int*)((char*)this + (P2 + ItemListPage * 2 + 0x18bc0) * 4);   // = ItemList[P2 + ItemListPage * 2 - 0x104]; raw on purpose (the named form measured other bytes)
        goto L4721b2;
    } else if (BankOpen != 0 && P2 >= 0xaa && P2 <= 0xb1) {
        idx = P2;
        if (HouseBankOpen != 0) {
            obj = *(int*)((char*)this + idx * 4 - 0x1e4);   // = HouseBankItems[i - 0xaa]; raw on purpose (the named form measured other bytes)
        } else {
            goto L4721ca;
        }
    } else {
        goto L4721dc;
    }

L4721b2:
    if (obj == 0) goto Lend;
    g_pItemData->Item = (EQ_Item*)obj;
    goto L47233b;

L4721ca:
    val = *(int*)((int)g_pCharInfo + idx * 4 + (EQ_OFFSET(EQ_PC, InventoryBankItem) - 0xAA * 4));
    goto L4722f0;

L4721dc:
    if (P2 >= 1 && P2 <= 0x1d) {
        if (InspectActive != 0) {
            if (P2 >= 0x16) goto Lend;
            g_pItemData->InspectSlot = *(short*)((char*)&p1 + 4);
            goto L47233b;
        } else {
            idx = P2;
            goto L4722e3;
        }
    }

    if (TradeOpen != 0 && g_pTradeTarget != 0) {
        if (P2 >= 0x12c && P2 <= 0x133) {
            idx = P2;
            obj = *(int*)((char*)this + idx * 4 + 0x62d6c);   // = TradeTargetItems[i - 0x12c]; raw on purpose (the named form measured other bytes)
            if (obj == 0) goto Lend;
            g_pItemData->Item = (EQ_Item*)obj;
            goto L47233b;
        }
        if (P2 >= 0x136 && P2 <= 0x13d) {
            idx = P2;
            obj = *(int*)((char*)this + idx * 4 + 0x62d64);   // = TradeMyItems[i - 0x136]; raw on purpose (the named form measured other bytes)
            if (obj == 0) goto Lend;
            g_pItemData->Item = (EQ_Item*)obj;
            goto L47233b;
        }
    }

L472261:
    if (M(0x98c3c) != 0) {
        M(0x98c38) = 0;
        if (P2 >= 0xd4 && P2 <= 0xdb) {
            idx = P2;
            wid = *(short*)((int)g_pCharInfo + idx * 2 + (EQ_OFFSET(EQ_Character, SpellBook) + 300 * 2));
            goto L472324;
        }
    } else M(0x98c38) = 0;

    if (M(0x98c5c) == 0) { M(0x98c58) = 0; goto Lend; }
    M(0x98c58) = 0;
    if (P2 < 0xc8) goto Lend;
    if (P2 > 0xd1) goto Lend;
    k = P2 + g_HotkeyPage * 10;   // 0x007f69f6
    if ((g_0x007f62fc.SlotsByAction)[k].kind == 5) {   // 0x007f6542
        idx = (g_0x007f62fc.SlotsByAction)[k].id;   // 0x007f6542

L4722e3:
        val = *(int*)((int)g_pCharInfo + idx * 4 + EQ_OFFSET(EQ_Character, Inventory));

L4722f0:
        if (val == 0) goto Lend;
        g_pItemData->Item = (EQ_Item*)val;
        goto L47233b;
    }

L472306:
    if ((g_0x007f62fc.SlotsByAction)[k].kind != 7) goto Lend;   // 0x007f6542
    idx = (g_0x007f62fc.SlotsByAction)[k].id;   // 0x007f6542
    wid = *(short*)((int)g_pCharInfo + idx * 2 + EQ_OFFSET(EQ_Character, MemorizedSpell));

L472324:
    if (wid == -1) goto Lend;
    g_pItemData->ItemSlot = wid;
    }

L47233b:
    // 0x0047233b -> 0x00475fbd hub: virtual call obj->vf1(), then return
    goto L47233b_t;


    }
L472348:
    // 0x00472348 close/cancel tree
    { int* pd = (int*)(self + 0x98d18);   // = &InventoryWin.Changed, pd[1] its Visible; raw on purpose (EQ_Main check 2, measured): an InitializeOverlayProperties_t* with Changed / Visible, the two fields directly, and an int* store with a direct Visible test each compile to other bytes. rC_h9: store + test through ONE named base (cmp hoists above the store, the original order); keeps the D7 head-block store
    pd[0] = 0; if (pd[1] == 0) goto L475723; }
    if (g_WaitingForServerAck != 0) goto Lend;
    {
        if (TradeOpen != 0) {
            if (TradeAcceptedSelf != 0 && TradeAcceptedOther != 0) goto Lend;
        }
        if (TradeOpen != 0) {
            if (TradeAcceptedSelf != 0 && P2 != 0x144) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_MAY_ONLY_CANCEL_THE_TRANSACTION, 0), 0xf, 1); // 0x007f9490; 0x00550efe
                goto L_A2;
            }
        }
        if (TradeOpen != 0) {
            if (TradeInputEnabled == 0) goto Lend;
        }
    }
L4723be:
    if (MerchantOpen != 0) { if (MerchantReady == 0) goto Lend; }
    if (LootOpen != 0) { if (LootReady == 0) goto Lend; }
    // 0x004723e6  chat/hotbutton toggle
    if (g_0x00798628 == 0)
    {
        int expected;
        if ((short)p1 == 0 && (P2 == 0x27 || P2 == 0x38)) {
            expected = 1;
        } else {
            expected = 1;
            if ((short)p1 != expected) goto L4728f9;
            if (P2 != 0x20) goto L4724aa;
        }
    L47242c:
        if (g_pBook->Active != 0) {
            if (DetailedInventoryOpen == 0) goto Lend;
        }
        DetailedInventoryOpen ^= expected;
        if (DetailedInventoryOpen != 0) {
            M(0x98b64) = expected;  M(0x98b6c) = expected;
            M(0x98b70) = expected;  M(0x98b68) = expected;
        } else {
            M(0x98b64) = 0; M(0x98b6c) = 0;
            M(0x98b70) = 0; M(0x98b68) = 0;
        }
        Deactivate();
        ShowCharacterDoll = 1;
        CurrentScreen = 4;
        goto L475fb9;

    }

L47249a:
    // 0x0047249a
    if ((short)p1 != 1) goto L4728f9;
L4724aa:
    // 0x004724aa  hotbutton-panel (0xaa..0xb1) overlay attach/detach tree
    if (g_0x00798624 != 0) goto L474659;
    if (BankOpen != 0 && P2 >= 0xaa && P2 <= 0xb1) {
    if (HouseBankOpen != 0)
    {
        int sel;
        int wnd;

        sel = P2;
        wnd = *(int*)((char*)this + sel * 4 - 0x1e4);   // = HouseBankItems[i - 0xaa]; raw on purpose (the named form measured other bytes)
        if (wnd == 0) goto Lend;
        if (((EQ_Item*)wnd)->Type != 1) goto Lend;
        if (((EQ_Container*)wnd)->isOpen == 1) {

        if (g_pBag1->IsActive() != 0) { // 0x0049cdab
            if ((int)g_pBag1->Container == wnd) {
                ((EQ_Container*)wnd)->isOpen &= 0;
                goto L47261e;
            }
        }
        if (g_pBag2->IsActive() == 0) goto Lend; // 0x0049cdab
        if ((int)g_pBag2->Container != wnd) goto Lend;
        ((EQ_Container*)wnd)->isOpen &= 0;
        goto L47265b;
        }

    L472565:
        if (g_pBag1->IsActive() == 0) { // 0x0049cdab
            ((EQ_Container*)wnd)->isOpen = 1;
            sel -= 0xa2;
            g_pBag1->Container = (EQ_Container*)wnd;
            g_pBag1->Activate(sel);   // 0x0043d728
            g_pBag1->InventorySlot = (short)(p2 - 0xaa);
            goto L4726b9;
        }
        if (g_pBag2->IsActive() != 0) goto Lend; // 0x0049cdab
        ((EQ_Container*)wnd)->isOpen = 1;
        sel -= 0xa2;
        g_pBag2->Container = (EQ_Container*)wnd;
        g_pBag2->Activate(sel);   // 0x0043d728
        g_pBag2->InventorySlot = (short)(p2 - 0xaa);
        goto L4726c9;
    }
    goto L4725cd;

    if (0) {
L4725cd:
    {
        int invSlot;
        int obj;
        EQ_Bag* ov1; EQ_Bag* ov2;

        invSlot = P2;
        obj = *(int*)((int)g_pCharInfo + invSlot * 4 + (EQ_OFFSET(EQ_PC, InventoryBankItem) - 0xAA * 4));
        if (obj == 0) goto Lend;
        if (((EQ_Item*)obj)->Type != 1) goto Lend;
        if (((EQ_Container*)obj)->isOpen == 1) {

        if (g_pBag1->IsActive() != 0) { // 0x0049cdab
            if ((int)g_pBag1->Container == obj) {
                ((EQ_Container*)obj)->isOpen &= 0;
    L47261e:
                g_pBag1->Deactivate();
                ov1 = g_pBag1;
                goto L47266b;
            }
        }
        if (g_pBag2->IsActive() == 0) goto Lend; // 0x0049cdab
        if ((int)g_pBag2->Container != obj) goto Lend;
        ((EQ_Container*)obj)->isOpen &= 0;

    L47265b:
        g_pBag2->Deactivate();
        ov1 = g_pBag2;
    L47266b:
        *(int*)&ov1->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
        goto Lend;

        }

    L472677:
        if (g_pBag1->IsActive() == 0) { // 0x0049cdab
        ((EQ_Container*)obj)->isOpen = 1;
        invSlot -= 0xa2;
        g_pBag1->Container = (EQ_Container*)obj;
        g_pBag1->Activate(invSlot);   // 0x0043d728
        g_pBag1->InventorySlot = (short)(p2 - 0xaa);
    L4726b9:
        ov2 = g_pBag1;
    L4726be:
        ov2->BankBag = 1;
        goto Lend;
        }

    L4726cd:
        if (g_pBag2->IsActive() != 0) goto Lend; // 0x0049cdab
        ((EQ_Container*)obj)->isOpen = 1;
        invSlot -= 0xa2;
        g_pBag2->Container = (EQ_Container*)obj;
        g_pBag2->Activate(invSlot);   // 0x0043d728
        g_pBag2->InventorySlot = (short)(p2 - 0xaa);
    L4726c9:
        ov2 = g_pBag2;
        ov2->BankBag = 1;
        goto Lend;
    }
    }
    }

L472720:
    // 0x00472720  EQ_Character hotkey tree -- first block with real frame locals
    // [ebp-0x1c]=hk  [ebp-0x24]=off  [ebp-0x18]=cur
    {
        int off;
        EQ_Bag* ov1; EQ_Bag* ov2;

        if (P2 < 0x16) goto L474659;
        if (P2 > 0x1d) goto L474659;
        if (InspectActive != 0) goto L474659;
        hk = P2;
        off = hk * 4 + EQ_OFFSET(EQ_Character, Inventory);
        cur = *(int*)((int)g_pCharInfo + off);
        if (cur == 0) goto L47287f;
        if (((EQ_Item*)cur)->Type != 1) goto L472885;
        if (((EQ_Container*)cur)->isOpen == 1) {

        if (g_pBag1->IsActive() != 0) { // 0x0049cdab
            if ((int)g_pBag1->Container == cur) {
                ((EQ_Container*)cur)->isOpen &= 0;
                g_pBag1->Deactivate();
                ov1 = g_pBag1;
                goto L4727f7;
            }
        }
        if (g_pBag2->IsActive() == 0) goto L47287f; // 0x0049cdab
        if ((int)g_pBag2->Container != cur) goto L47287f;
        ((EQ_Container*)cur)->isOpen &= 0;
        g_pBag2->Deactivate();
        ov1 = g_pBag2;
    L4727f7:
        *(int*)&ov1->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
        goto L47287f;

        }

    L472800:
        if (g_pBag1->IsActive() == 0) { // 0x0049cdab
        ((EQ_Container*)cur)->isOpen = 1;
        g_pBag1->Container = (EQ_Container*)cur;
        g_pBag1->Activate(hk - 0x16);   // 0x0043d728
        ov2 = g_pBag1;
        goto L472874;
        }

    L472838:
        if (g_pBag2->IsActive() != 0) goto L47287f; // 0x0049cdab
        ((EQ_Container*)cur)->isOpen = 1;
        g_pBag2->Container = (EQ_Container*)cur;
        g_pBag2->Activate(hk - 0x16);   // 0x0043d728
        ov2 = g_pBag2;
    L472874:
        ov2->InventorySlot = P2;

    L47287f:
    L472885:
        cur = *(int*)((int)g_pCharInfo + off);
        if (cur == 0) goto L47465f;
        if (((EQ_Item*)cur)->Type != 2) goto L47465f;
        if (g_pBook->Active != 0) {
        if (g_pBook->IsActive() == 0) goto L474659s; // 0x0049cdab
        if ((int)g_pBook->Item != cur) goto L474659s;
        g_pBook->Deactivate();
        goto L474659s;
        }
        goto L4728db;
    L474659s: goto L474659;

    L4728db:
        g_pBook->Item = (EQ_Note*)cur;
        g_pBook->Item->SendTextRequestMsg(); // 0x004ce45d
    }

L4728f9:
    // 0x004728f9  "give all money on cursor" (p2 == 0x20)
    if ((short)p1 != 0) goto L474659;
    if (P2 != 0x20) goto L472a14;
    if (g_pDisplay->CursorMoneyType!= 0)
    {
        EQ_PC* pc = g_pCharInfo;
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 1;
        if (pc->CursorPlatinum > 0) {
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x10) = pc->CursorPlatinum;
            pc->Platinum += pc->CursorPlatinum;
        }
        else if (pc->CursorGold > 0) {
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x10) = pc->CursorGold;
            pc->Gold += pc->CursorGold;
        }
        else if (pc->CursorSilver > 0) {
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x10) = pc->CursorSilver;
            pc->Silver += pc->CursorSilver;
        }
        else if (pc->CursorCopper > 0) {
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x10) = pc->CursorCopper;
            pc->Copper += pc->CursorCopper;
        }
        else goto L4729bb;
    L4729bb:
        *(int*)(buffer + 0x0c) = *(int*)(buffer + 0x08);
        if (*(int*)(buffer + 0x10) <= 0) goto L472a1a;
        send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
        *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorPlatinum)) = 0;
        *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorGold)) = 0;
        *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorSilver)) = 0;
        *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorCopper)) = 0;
        g_pDisplay->CursorMoneyType&= 0;
    }
    else {
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) != 0)
            g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
        AutoInventory(g_pCharInfo, (EQ_Item**)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)), 0);   // 0x004f0eeb
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) == 0) goto Lend;   // -> 0x00476e5d
        goto L472a1a;
    }

L472a14:
L472a1a:
    switch ((int)P2) {
    case 0x1e:
        Deactivate();
        CurrentScreen = 4;
        if (SkillsSubScreen == 0) SkillsSubScreen = 1;
        Activate();
        goto L474659;
    case 0x1f:
        Deactivate();
        CurrentScreen = 4;
        if (SkillsSubScreen != 0) SkillsSubScreen &= 0;
        Activate();
        goto L474659;
    case 0x21:
        if (g_FastItemDestroy == 0)   // 0x00798b1c
        {
            int cur = *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory));
            if (cur != 0) {
                build_token_string_PARAM(g_pRequestor->Message, (int)(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT_TO), ((EQ_Item*)cur)->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                g_pRequestor->RequestType = 5;
                g_pRequestor->Activate();
                g_pRequestor->ExpireTime =
                    (int)g_pDisplay->GameTimeMs+ 0x2710;
                goto L474659;
            }
            if (g_pDisplay->CursorMoneyType== 0) goto L47465f;
            strcpy(g_pRequestor->Message,  // 0x005c63c0
                g_pStringTable->getString(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT, 0)); // 0x007f9490; 0x00550efe
            g_pRequestor->RequestType = 5;
            g_pRequestor->Activate();
            g_pRequestor->ExpireTime =
                (int)g_pDisplay->GameTimeMs+ 0x2710;
            goto L474659;
        }
        goto L472b8e;
    case 0x22:
        if (InspectActive != 0) {
            if (g_0x0063beb0 == 2) {
                g_ScreenMode = 2;
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                PreviousScreen &= 0;
            }
            Deactivate();
            CurrentScreen = PreviousScreen;
        goto L475fb9;

        }
        if (BankOpen != 0) {
            if (HouseBankOpen != 0) {
                g_pEqSoundManager->SetMusicSelection(3, 0); // 0x004d54c1
                ClearHouseBank(); // 0x00494e20
                goto Lend;
            }
            g_pEverQuest->LeaveBankMode(1); // 0x00528c88
            goto Lend;
        }
        if (MerchantOpen != 0 && g_pMerchant != 0) {
            ClearItems(); // 0x0047f0bb
            goto Lend;
        }
        if (LootOpen != 0 && g_pCorpse != 0) {
            ClearLoot(); // 0x0047f279
            goto Lend;
        }
        if (TradeOpen != 0) {
            g_pEverQuest->dsp_chat("You must cancel or complete the trade.", 0xf, 1); // 0x00537f99; 0x00601674
            goto Lend;
        }
        Deactivate();
        PressedAction |= (short)0xffff;
        LastActionCode |= (short)0xffff;
        ReleasedAction |= (short)0xffff;
        CurrentScreen = ReturnScreen;
        Activate();
        if (g_0x0063beb0 != 2) goto Lend;
        g_ScreenMode = 2;
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        goto Lend;
    case 0x28:
        if (MerchantOpen != 0) goto L47465f;
        if (LootOpen != 0) goto L47465f;
        if (BankOpen != 0) goto L47465f;
        if (SkillsSubScreen == 0) goto L47465f;
        if (SkillListTop <= 0) goto L47465f;
        SkillListTop = (short)(SkillListTop - 1);
        UpdateScrollbarPosition(-1); // 0x0047e235
        goto L474659;
    case 0x29:
        if (MerchantOpen != 0) goto L47465f;
        if (LootOpen != 0) goto L47465f;
        if (BankOpen != 0) goto L47465f;
        if (SkillsSubScreen == 0) goto L47465f;
        if ((int)SkillListTop >= SkillListCount - 6) goto L47465f;
        SkillListTop = (short)(SkillListTop + 1);
        UpdateScrollbarPosition(1); // 0x0047e235
        goto L474659;
    case 0x23:
    {
        EQ_PC* pc; int v; char ty; char ty2;
        if (g_pDisplay->CursorMoneyType!= 0) {
        pc = g_pCharInfo;
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 1;
        if (BankOpen == 0) goto Lret23;
        if (HouseBankOpen == 0) goto Lty23; goto Lret23;
    Lty23:
        ty = g_pDisplay->CursorMoneyType;
        if (ty == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancel23;
            pc->Platinum += v;
            { int* q = (int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorPlatinum));   // rA k85c: one q restored (spends the number k85b freed)
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel23;   // 0x0054e51a
        }
        if (ty == 2) {
            if (pc->CursorGold <= 0) goto Lcancel23;
            *(int*)(buffer + 0x10) = pc->CursorGold;
            pc->Platinum += pc->CursorGold / 10;
            {
            g_pCharInfo->CursorGold = g_pCharInfo->CursorGold % 10; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel23;   // 0x0054e51a
        }
        if (ty == 3) {
            if (pc->CursorSilver <= 0) goto Lcancel23;
            *(int*)(buffer + 0x10) = pc->CursorSilver;
            pc->Platinum += pc->CursorSilver / 100;
            {
            g_pCharInfo->CursorSilver = g_pCharInfo->CursorSilver % 100; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel23;   // 0x0054e51a
        }
        if (ty == 4) {
            if (pc->CursorCopper <= 0) goto Lcancel23;
            *(int*)(buffer + 0x10) = pc->CursorCopper;
            pc->Platinum += pc->CursorCopper / 1000;
            {
            g_pCharInfo->CursorCopper = g_pCharInfo->CursorCopper % 1000; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel23;   // 0x0054e51a
        }
        goto Lcancel23;
    Lret23:
        ty2 = g_pDisplay->CursorMoneyType;
        if (ty2 == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancel23;
            pc->Platinum += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorPlatinum;
            g_pCharInfo->CursorPlatinum &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel23;   // 0x0054e51a
        }
        if (ty2 == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancel23;
            pc->Gold += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorGold;
            g_pCharInfo->CursorGold &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel23;   // 0x0054e51a
        }
        if (ty2 == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancel23;
            pc->Silver += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorSilver;
            g_pCharInfo->CursorSilver &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel23;   // 0x0054e51a
        }
        if (ty2 == 4) {
            v = pc->CursorCopper;
            if (v <= 0) goto Lcancel23;
            pc->Copper += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorCopper;
            g_pCharInfo->CursorCopper &= 0; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel23;   // 0x0054e51a
        }
        goto Lcancel23;

    Lcancel23:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L474659; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L474659; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L474659; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L474659; }
        }
        goto L47465f;
        }
        if (g_pCharInfo->Platinum <= 0) goto L47465f;
        if (g_pEQMain->MerchantOpen != 0) goto L47465f;
        g_pHSlider->Activate(&g_pCharInfo->Platinum, 1, 1);   // 0x00497c62
        goto L474659;
    }
    case 0x24:
    {
        EQ_PC* pc; int v; char ty; char ty2;
        if (g_pDisplay->CursorMoneyType!= 0) {
        pc = g_pCharInfo;
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 1;
        if (BankOpen == 0) goto Lret24;
        if (HouseBankOpen == 0) goto Lty24; goto Lret24;
    Lty24:
        ty = g_pDisplay->CursorMoneyType;
        if (ty == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancel24;
            pc->Gold += v * 10;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorPlatinum;
            g_pCharInfo->CursorPlatinum &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb5;   /* rB j72d: x10 pair same label */   // 0x0054e51a
        }
        if (ty == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancel24;
            pc->Gold += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorGold;
            g_pCharInfo->CursorGold &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel24;   // 0x0054e51a
        }
        if (ty == 3) {
            if (pc->CursorSilver <= 0) goto Lcancel24;
            *(int*)(buffer + 0x10) = pc->CursorSilver;
            pc->Gold += pc->CursorSilver / 10;
            {
            g_pCharInfo->CursorSilver = g_pCharInfo->CursorSilver % 10; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel24;   // 0x0054e51a
        }
        if (ty == 4) {
            if (pc->CursorCopper <= 0) goto Lcancel24;
            *(int*)(buffer + 0x10) = pc->CursorCopper;
            pc->Gold += pc->CursorCopper / 100;
            {
            g_pCharInfo->CursorCopper = g_pCharInfo->CursorCopper % 100; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb5;   // 0x0054e51a
        }
        goto Lcancel24;
    Lret24:
        ty2 = g_pDisplay->CursorMoneyType;
        if (ty2 == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancel24;
            pc->Platinum += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorPlatinum;
            g_pCharInfo->CursorPlatinum &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel24;   // 0x0054e51a
        }
        if (ty2 == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancel24;
            pc->Gold += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorGold;
            g_pCharInfo->CursorGold &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel24;   // 0x0054e51a
        }
        if (ty2 == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancel24;
            pc->Silver += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorSilver;
            g_pCharInfo->CursorSilver &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel24;   // 0x0054e51a
        }
        if (ty2 == 4) {
            v = pc->CursorCopper;
            if (v <= 0) goto Lcancel24;
            pc->Copper += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorCopper;
            g_pCharInfo->CursorCopper &= 0; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel24;   // 0x0054e51a
        }
        goto Lcancel24;

    Lcancel24:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L474659; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L474659; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L474659; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L474659; }
        }
        goto L47465f;
        }
        if (g_pCharInfo->Gold <= 0) goto L47465f;
        if (g_pEQMain->MerchantOpen != 0) goto L47465f;
        g_pHSlider->Activate(&g_pCharInfo->Gold, 2, 1);   // 0x00497c62
        goto L474659;
    }
    case 0x25:
    {
        EQ_PC* pc; int v; char ty; char ty2;
        if (g_pDisplay->CursorMoneyType!= 0) {
        pc = g_pCharInfo;
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 1;
        if (BankOpen == 0) goto Lret25;
        if (HouseBankOpen == 0) goto Lty25; goto Lret25;
    Lty25:
        ty = g_pDisplay->CursorMoneyType;
        if (ty == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancel25;
            pc->Silver += v * 100;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorPlatinum;
            g_pCharInfo->CursorPlatinum &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel25;   // 0x0054e51a
        }
        if (ty == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancel25;
            pc->Silver += v * 10;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorGold;
            g_pCharInfo->CursorGold &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel25;   // 0x0054e51a
        }
        if (ty == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancel25;
            pc->Silver += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorSilver;
            g_pCharInfo->CursorSilver &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel25;   // 0x0054e51a
        }
        if (ty == 4) {
            if (pc->CursorCopper <= 0) goto Lcancel25;
            *(int*)(buffer + 0x10) = pc->CursorCopper;
            pc->Silver += pc->CursorCopper / 10;
            {
            g_pCharInfo->CursorCopper = g_pCharInfo->CursorCopper % 10; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb6;   // 0x0054e51a
        }
        goto Lcancel25;
    Lret25:
        ty2 = g_pDisplay->CursorMoneyType;
        if (ty2 == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancel25;
            pc->Platinum += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorPlatinum;
            g_pCharInfo->CursorPlatinum &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel25;   // 0x0054e51a
        }
        if (ty2 == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancel25;
            pc->Gold += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorGold;
            g_pCharInfo->CursorGold &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel25;   // 0x0054e51a
        }
        if (ty2 == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancel25;
            pc->Silver += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorSilver;
            g_pCharInfo->CursorSilver &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel25;   // 0x0054e51a
        }
        if (ty2 == 4) {
            v = pc->CursorCopper;
            if (v <= 0) goto Lcancel25;
            pc->Copper += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorCopper;
            g_pCharInfo->CursorCopper &= 0; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel25;   // 0x0054e51a
        }
        goto Lcancel25;

    Lcancel25:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L474659; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L474659; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L474659; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L474659; }
        }
        goto L47465f;
        }
        if (g_pCharInfo->Silver <= 0) goto L47465f;
        if (g_pEQMain->MerchantOpen != 0) goto L47465f;
        g_pHSlider->Activate(&g_pCharInfo->Silver, 3, 1);   // 0x00497c62
        goto L474659;
    }
    {
        EQ_PC* pc; int v; char ty; char ty2;
    case 0x26:
        if (g_pDisplay->CursorMoneyType!= 0) {
        pc = g_pCharInfo;
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 1;
        if (BankOpen == 0) goto Lret26;
        if (HouseBankOpen != 0) goto Lret26;
        ty = g_pDisplay->CursorMoneyType;
        if (ty == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancel26;
            pc->Copper += v * 1000;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorPlatinum;
            g_pCharInfo->CursorPlatinum &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel26;   // 0x0054e51a
        }
        if (ty == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancel26;
            pc->Copper += v * 100;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorGold;
            g_pCharInfo->CursorGold &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel26;   // 0x0054e51a
        }
        if (ty == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancel26;
            pc->Copper += v * 10;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorSilver;
            g_pCharInfo->CursorSilver &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel26;   // 0x0054e51a
        }
        if (ty == 4) {
            v = pc->CursorCopper;
            if (v <= 0) goto Lcancel26;
            pc->Copper += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorCopper;
            g_pCharInfo->CursorCopper &= 0; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel26;   // 0x0054e51a
        }
        goto Lcancel26;
        }
        if (g_pCharInfo->Copper <= 0) goto L47465f;
        if (g_pEQMain->MerchantOpen != 0) goto L47465f;
        g_pHSlider->Activate(&g_pCharInfo->Copper, 4, 1);   // 0x00497c62
        goto L474659;
    case 0x66:
        if (g_pDisplay->CursorMoneyType== 0) goto L47465f;
        pc = g_pCharInfo;
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 1;
    Lret26:
        ty2 = g_pDisplay->CursorMoneyType;
        if (ty2 == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancel26;
            pc->Platinum += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorPlatinum;
            g_pCharInfo->CursorPlatinum &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel26;   // 0x0054e51a
        }
        if (ty2 == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancel26;
            pc->Gold += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorGold;
            g_pCharInfo->CursorGold &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel26;   // 0x0054e51a
        }
        if (ty2 == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancel26;
            pc->Silver += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorSilver;
            g_pCharInfo->CursorSilver &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel26;   // 0x0054e51a
        }
        if (ty2 == 4) {
            v = pc->CursorCopper;
            if (v <= 0) goto Lcancel26;
            pc->Copper += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorCopper;
            g_pCharInfo->CursorCopper &= 0; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancel26;   // 0x0054e51a
        }
        goto Lcancel26;

    Lcancel26:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L474659; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L474659; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L474659; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L474659; }
        }
        goto L47465f;
    }
    case 0xb5:
    {
        EQ_PC* pc; int v; char ty; char ty2;
        pc = g_pCharInfo;
        ty = g_pDisplay->CursorMoneyType;
        if (ty != 0) {
            if (HouseBankOpen != 0) {
            if (ty != 2) goto L47465f;
            v = pc->CursorGold;
            if (v <= 0) goto L47465f;
            M(0xe8) += v;
            {
            g_pCharInfo->CursorGold &= 0; }
            g_pDisplay->CursorMoneyType&= 0;
            houseMoneyMsg.id = (short)g_pSelf->SpawnId;
            houseMoneyMsg.sernbr = (int)*(short*)(g_0x007f950c + 0x62);
            houseMoneyMsg.type = 1;
            houseMoneyMsg.qty = M(0xe8);
            send_message(&g_world, OP_HouseMoney, &houseMoneyMsg, sizeof(houseMoneyMsg), 1);   // 0x0054e51a
            goto L474659;
            }
    Lretb5:
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 2;
        ty2 = g_pDisplay->CursorMoneyType;
        if (ty2 == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancelb5;
            pc->BankGold += v * 10;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorPlatinum;
            g_pCharInfo->CursorPlatinum &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb5;   // 0x0054e51a
        }
        if (ty2 == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancelb5;
            pc->BankGold += v;
            {
            *(int*)(buffer + 0x10) = g_pCharInfo->CursorGold;
            g_pCharInfo->CursorGold &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb5;   // 0x0054e51a
        }
        if (ty2 == 3) {
            if (pc->CursorSilver <= 0) goto Lcancelb5;
            *(int*)(buffer + 0x10) = pc->CursorSilver;
            pc->BankGold += pc->CursorSilver / 10;
            {
            g_pCharInfo->CursorSilver = g_pCharInfo->CursorSilver % 10; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb5;   // 0x0054e51a
        }
        if (ty2 == 4) {
            if (pc->CursorCopper <= 0) goto Lcancelb5;
            *(int*)(buffer + 0x10) = pc->CursorCopper;
            pc->BankGold += pc->CursorCopper / 100;
            {
            g_pCharInfo->CursorCopper = g_pCharInfo->CursorCopper % 100; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb5;   // 0x0054e51a
        }
        goto Lcancelb5;

    Lcancelb5:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L474659; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L474659; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L474659; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L474659; }
        }
        goto L47465f;
        }
        if (HouseBankOpen != 0) {
            if (M(0xe8) <= 0) goto L47465f;
            g_pHSlider->HouseBankMove = 1;
            g_pHSlider->Activate((int*)((char*)this + 0xe8), 2, 7);   // 0x00497c62   // = &HouseBankMoney[1]; raw on purpose (the named form measured other bytes)
            goto L474659;
        }
        if (pc->BankGold <= 0) goto L47465f;
        g_pHSlider->Activate(&pc->BankGold, 2, 2);   // 0x00497c62
        goto L474659;
    }
    case 0xb4:
    {
        EQ_PC* pc; int v; char ty; char ty2;
        pc = g_pCharInfo;
        ty = g_pDisplay->CursorMoneyType;
        if (ty != 0) {
            if (HouseBankOpen != 0) {
            if (ty != 1) goto L47465f;
            v = pc->CursorPlatinum;
            if (v <= 0) goto L47465f;
            M(0xe4) += v;
            {
            g_pCharInfo->CursorPlatinum &= 0; }
            g_pDisplay->CursorMoneyType&= 0;
            houseMoneyMsg.id = (short)g_pSelf->SpawnId;
            houseMoneyMsg.sernbr = (int)*(short*)(g_0x007f950c + 0x62);
            houseMoneyMsg.type &= 0;
            houseMoneyMsg.qty = M(0xe4);
            send_message(&g_world, OP_HouseMoney, &houseMoneyMsg, sizeof(houseMoneyMsg), 1);   // 0x0054e51a
            goto L474659;
            }
    Lretb4:
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 2;
        ty2 = g_pDisplay->CursorMoneyType;
        if (ty2 == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancelb4;
            pc->BankPlatinum += v;
            { int* q = &g_pCharInfo->CursorPlatinum;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb4;   // 0x0054e51a
        }
        if (ty2 == 2) {
            if (pc->CursorGold <= 0) goto Lcancelb4;
            *(int*)(buffer + 0x10) = pc->CursorGold;
            pc->BankPlatinum += pc->CursorGold / 10;
            { int* q = &g_pCharInfo->CursorGold;
            *q = *q % 10; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb4;   // 0x0054e51a
        }
        if (ty2 == 3) {
            if (pc->CursorSilver <= 0) goto Lcancelb4;
            *(int*)(buffer + 0x10) = pc->CursorSilver;
            pc->BankPlatinum += pc->CursorSilver / 100;
            { int* q = &g_pCharInfo->CursorSilver;
            *q = *q % 100; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb4;   // 0x0054e51a
        }
        if (ty2 == 4) {
            if (pc->CursorCopper <= 0) goto Lcancelb4;
            *(int*)(buffer + 0x10) = pc->CursorCopper;
            pc->BankPlatinum += pc->CursorCopper / 1000;
            { int* q = (int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorCopper));
            *q = *q % 1000; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb4;   // 0x0054e51a
        }
        goto Lcancelb4;

    Lcancelb4:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L474659; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L474659; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L474659; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L474659; }
        }
        goto L47465f;
        }
        if (HouseBankOpen != 0) {
            if (M(0xe4) <= 0) goto L47465f;
            g_pHSlider->HouseBankMove = 1;
            g_pHSlider->Activate((int*)((char*)this + 0xe4), 1, 7);   // 0x00497c62   // = &HouseBankMoney[0]; raw on purpose (the named form measured other bytes)
            goto L474659;
        }
        if (pc->BankPlatinum <= 0) goto L47465f;
        g_pHSlider->Activate(&pc->BankPlatinum, 1, 2);   // 0x00497c62
        goto L474659;
    }
    case 0xaa: case 0xab: case 0xac: case 0xad:
    case 0xae: case 0xaf: case 0xb0: case 0xb1:
    {
        EQ_Item** ps;
        if (g_pDisplay->CursorMoneyType!= 0) goto L47465f;
        p2 -= 0xaa;
        if (HouseBankOpen != 0) {
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) == 0) {
        ps = &HouseBankItems[(int)P2];
        if (*ps == 0) goto Lend;
        if (IsStackable(*ps) != 0) {   // 0x004f0bd4
            g_pHSlider2->HouseBankMove = 1;
            g_pHSlider2->HouseBankSlot = P2;
            (g_pHSlider2->*(void (EQ_HSlider2::*)(int, int))&EQ_HSlider2::Activate)((int)ps, (int)P2);   // 0x004986ac (re-typed: the caller's types kept)
            goto Lend;
        }
        houseItemMsg.id = (short)g_pSelf->SpawnId;
        houseItemMsg.sernbr = (int)*(short*)(g_0x007f950c + 0x62);
        houseItemMsg.recnum |= (short)0xffff;
        houseItemMsg.slot = P2;
        houseItemMsg.value = 0;
        send_message(&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
        *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) = (int)*ps;
        *ps = 0;
        {
            int nw = *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory));
            if (((EQ_Item*)nw)->Type != 1) goto L4739a2t;
            if (((EQ_Container*)nw)->Close() == 0) goto L4739a2t;   // Close 0x004cd7c5
            if (nw == (int)g_pBag1->Container) {
                g_pBag1->Deactivate();
                g_pBag1->Container = 0;
                goto L4739a2t;
            }
            if (nw == (int)g_pBag2->Container) {
                g_pBag2->Deactivate();
                g_pBag2->Container = 0;
                goto L4739a2t;
            }
            EQTRACE("trying to close something other than bag1 or bag2\n");   // 0x00402314; 0x00601640
        }
    L4739a2t:
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) != 0) { g_pDisplay->CursorHasItem= 1; goto L4739a2x; }
        goto L473ee2;
        }
    L473a16:
        if (CanDrop((EQ_Item*)((EQ_Item*)(*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))), (int)(1)) == 0) goto Lend;
        ps = &HouseBankItems[(int)P2];
        if (SwapCombine((EQ_Item**)((int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory))), ps, (short)(0), (short)(p2 + 0x1f40)) == 0) goto L473a16c;
        goto L473cd4;
    L473a16c:
        if (*ps == 0) goto L473a16d;
        houseItemMsg.id = (short)g_pSelf->SpawnId;
        houseItemMsg.sernbr = (int)*(short*)(g_0x007f950c + 0x62);
        houseItemMsg.recnum =
            ((EQ_Item*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->ID;
        houseItemMsg.slot = P2;
        goto L473bc0;
    L473a16d:
        houseItemMsg.id = (short)g_pSelf->SpawnId;
        houseItemMsg.sernbr = (int)*(short*)(g_0x007f950c + 0x62);
        houseItemMsg.recnum =
            ((EQ_Item*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->ID;
        houseItemMsg.slot = P2;
        houseItemMsg.value = ((EQ_Item*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->Cost;
        houseItemMsg.type =
            (short)((EQ_Item*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->Type;
        if (houseItemMsg.type == 0)
            memcpy(&houseItemMsg.affect,  // 0x005c6c50
                         &((EQ_Equipment*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->EffectBuffType, 0xa);   // the 10-byte buff record (EQ_Equipment.h)
        send_message(&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
        if (houseItemMsg.type == 1) {
            int i = 0;
            EQ_Item** pb = ((EQ_Container*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->items;
            do {
                houseItemMsg.value &= 0;
                houseItemMsg.slot = (short)((*(int*)((char*)&p1 + 4) * 5 + 0xf) * 2 + i);
                if (*pb == 0) houseItemMsg.recnum |= (short)0xffff;
                else {
                    houseItemMsg.recnum = (*pb)->ID;
                    houseItemMsg.type =
                        (short)(unsigned char)(char)(*pb)->Type;
                    houseItemMsg.value = (*pb)->Cost;
                    if (houseItemMsg.type == 0)
                        memcpy(&houseItemMsg.affect, &((EQ_Equipment*)*pb)->EffectBuffType, 0xa);  // 0x005c6c50
                }
                send_message(&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
                i++;
                pb++;
            } while ((short)i < 8);
        }
        *ps = *(EQ_Item**)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory));
        *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) &= 0;
        if (P2 != 0) goto L473d57;
        goto L473d57;
    L473bc0:
        houseItemMsg.type =
            (short)((EQ_Item*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->Type;
        houseItemMsg.value = ((EQ_Item*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->Cost;
        if (houseItemMsg.type == 0)
            memcpy(&houseItemMsg.affect,  // 0x005c6c50
                         &((EQ_Equipment*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->EffectBuffType, 0xa);   // the 10-byte buff record (EQ_Equipment.h)
        send_message(&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
        if (houseItemMsg.type == 1) {
            int i = 0;
            EQ_Item** pb = ((EQ_Container*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))->items;
            do {
                houseItemMsg.value &= 0;
                houseItemMsg.slot = (short)((*(int*)((char*)&p1 + 4) * 5 + 0xf) * 2 + i);
                if (*pb == 0) houseItemMsg.recnum |= (short)0xffff;
                else {
                    houseItemMsg.recnum = (*pb)->ID;
                    houseItemMsg.type =
                        (short)(unsigned char)(char)(*pb)->Type;
                    houseItemMsg.value = (*pb)->Cost;
                    if (houseItemMsg.type == 0)
                        memcpy(&houseItemMsg.affect, &((EQ_Equipment*)*pb)->EffectBuffType, 0xa);  // 0x005c6c50
                }
                send_message(&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
                i++;
                pb++;
            } while ((short)i < 8);
        }
        {
            int* pc2 = (int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory));
            int t = (int)*ps;
            int u = *pc2;
            *pc2 = t;
            *ps = (EQ_Item*)u;
        }
        if (P2 != 0) goto L473d57;
        goto L473d57;
    L473cd4:
        houseItemMsg.id = (short)g_pSelf->SpawnId;
        houseItemMsg.sernbr = (int)*(short*)((*(char**)&g_0x007f950c) + 0x62);   // 0x007f950c
        houseItemMsg.slot = P2;
        houseItemMsg.value = 0;
        if (*ps == 0) houseItemMsg.recnum |= (short)0xffff;
        else {
            houseItemMsg.recnum = (*ps)->ID;
            houseItemMsg.type =
                (short)(unsigned char)(char)(*ps)->Type;
            houseItemMsg.value = (*ps)->Cost;
            if (houseItemMsg.type == 0)
                memcpy(&houseItemMsg.affect, &((EQ_Equipment*)*ps)->EffectBuffType, 0xa);  // 0x005c6c50
        }
        send_message(&g_world, OP_HouseItem, &houseItemMsg, sizeof(houseItemMsg), 1);   // 0x0054e51a
    L473d57:
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) != 0) { g_pDisplay->CursorHasItem= 1; goto Lend; }
        goto L473ee2;
    L4739a2x:
        goto Lend;
        }
    L473d77:
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) == 0) {
        if (*(int*)((int)g_pCharInfo + ((int)P2 * 4 + EQ_OFFSET(EQ_PC, InventoryBankItem))) == 0) goto Lend;
        if (IsStackable((EQ_Item*)((void*)*(int*)((int)g_pCharInfo + ((int)P2 * 4 + EQ_OFFSET(EQ_PC, InventoryBankItem))))) != 0) {   // 0x004f0bd4
            (g_pHSlider2->*(void (EQ_HSlider2::*)(int, int))&EQ_HSlider2::Activate)((int)g_pCharInfo + ((int)P2 * 4 + EQ_OFFSET(EQ_PC, InventoryBankItem)), (int)P2 + 0x7d0);   // 0x004986ac (re-typed: the caller's types kept)
            goto Lend;
        }
        {
            int obj = *(int*)((int)g_pCharInfo + ((int)P2 * 4 + EQ_OFFSET(EQ_PC, InventoryBankItem)));
            if (((EQ_Item*)obj)->Type == 1) {
                if (g_pBag1->Active != 0 &&
                    obj == (int)g_pBag1->Container) {
                    ((EQ_Container*)obj)->isOpen &= 0;
                    g_pBag1->Deactivate();
                    g_pBag1->Container = 0;
                }
                else if (g_pBag2->Active != 0 &&
                         obj == (int)g_pBag2->Container) {
                    ((EQ_Container*)obj)->isOpen &= 0;
                    g_pBag2->Deactivate();
                    g_pBag2->Container = 0;
                }
            }
        }
        g_pEQMain->MoveItem((int)P2 + 0x7d0, 0, 1, 1); // 0x0047db86
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) != 0) { g_pDisplay->CursorHasItem= 1; goto Lend; }
        goto L473ee2;
        }
        goto L473e50;
    L473e50:
        {
            int obj = *(int*)((int)g_pCharInfo + (int)P2 * 4 + EQ_OFFSET(EQ_PC, InventoryBankItem));
            if (obj != 0 && ((EQ_Item*)obj)->Type == 1) {
                if (g_pBag1->Active != 0 &&
                    obj == (int)g_pBag1->Container) {
                    ((EQ_Container*)obj)->isOpen &= 0;
                    g_pBag1->Deactivate();
                    *(int*)&g_pBag1->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
                }
                else if (g_pBag2->Active != 0 &&
                         obj == (int)g_pBag2->Container) {
                    ((EQ_Container*)obj)->isOpen &= 0;
                    g_pBag2->Deactivate();
                    *(int*)&g_pBag2->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
                }
            }
        }
        g_pEQMain->MoveItem(0, (int)P2 + 0x7d0, 1, 1); // 0x0047db86
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) != 0) { g_pDisplay->CursorHasItem= 1; goto Lend; }
        goto L473ee2;
    L473ee2:
        g_pDisplay->CursorHasItem&= 0;
        goto Lend;
    }
    case 0xb6:
    {
        EQ_PC* pc; int v; char ty; char ty2;
        pc = g_pCharInfo;
        ty = g_pDisplay->CursorMoneyType;
        if (ty != 0) {
            if (HouseBankOpen != 0) {
        if (ty != 3) goto L47465f;
        v = pc->CursorSilver;
        if (v <= 0) goto L47465f;
        M(0xec) += v;
        { int* q = (int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorSilver));
        *q &= 0; }
        g_pDisplay->CursorMoneyType&= 0;
        houseMoneyMsg.id = (short)g_pSelf->SpawnId;
        houseMoneyMsg.sernbr = (int)*(short*)(g_0x007f950c + 0x62);
        houseMoneyMsg.type = 2;
        houseMoneyMsg.qty = M(0xec);
        send_message(&g_world, OP_HouseMoney, &houseMoneyMsg, sizeof(houseMoneyMsg), 1);   // 0x0054e51a
        goto L474659;
            }
    Lretb6:
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 2;
        ty2 = g_pDisplay->CursorMoneyType;
        if (ty2 == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancelb6;
            pc->BankSilver += v * 100;
            { int* q = (int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorPlatinum));
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb6;   // 0x0054e51a
        }
        if (ty2 == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancelb6;
            pc->BankSilver += v * 10;
            { int* q = (int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorGold));
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb6;   // 0x0054e51a
        }
        if (ty2 == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancelb6;
            pc->BankSilver += v;
            { int* q = &g_pCharInfo->CursorSilver;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb6;   // 0x0054e51a
        }
        if (ty2 == 4) {
            if (pc->CursorCopper <= 0) goto Lcancelb6;
            *(int*)(buffer + 0x10) = pc->CursorCopper;
            pc->BankSilver += pc->CursorCopper / 10;
            { int* q = &g_pCharInfo->CursorCopper;
            *q = *q % 10; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb6;   // 0x0054e51a
        }
        goto Lcancelb6;

    Lcancelb6:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L474659; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L474659; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L474659; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L474659; }
        }
        goto L47465f;
        }
            if (HouseBankOpen != 0) {
                if (M(0xec) <= 0) goto L47465f;
                g_pHSlider->HouseBankMove = 1;
                g_pHSlider->Activate((int*)((char*)this + 0xec), 3, 7);   // 0x00497c62   // = &HouseBankMoney[2]; raw on purpose (the named form measured other bytes)
                goto L474659;
            }
            if (pc->BankSilver <= 0) goto L47465f;
            g_pHSlider->Activate(&pc->BankSilver, 3, 2);   // 0x00497c62
            goto L474659;
    }
    case 0xb8:
    {
        EQ_PC* pc; int v; char ty; char ty2;
        int zero = 0;
        if (HouseBankOpen != 0) goto L47465f;
        pc = g_pCharInfo;
        if (g_pDisplay->CursorMoneyType!= 0) {
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 2;
        ty = g_pDisplay->CursorMoneyType;
        if (ty == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancelb8;
            pc->BankPlatinum += v;
            { int* q = &g_pCharInfo->CursorPlatinum;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) = 3;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb8;   // 0x0054e51a
        }
        if (ty == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancelb8;
            pc->BankGold += v;
            { int* q = &g_pCharInfo->CursorGold;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) = 2;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb8;   // 0x0054e51a
        }
        if (ty == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancelb8;
            pc->BankSilver += v;
            { int* q = &g_pCharInfo->CursorSilver;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) = 1;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb8;   // 0x0054e51a
        }
        if (ty == 4) {
            v = pc->CursorCopper;
            if (v <= 0) goto Lcancelb8;
            pc->BankCopper += v;
            { int* q = &g_pCharInfo->CursorCopper;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb8;   // 0x0054e51a
        }
        goto Lcancelb8;

    Lcancelb8:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L47423a; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L47423a; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L47423a; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L47423a; }
        }
        goto L474240;
        }
        goto L4741e2;
    L4741e2:
        if (*(int*)((int)pc + EQ_OFFSET(EQ_Character, Inventory)) != 0) {
        {
            int found = -1;
            int i = 0;
            EQ_Item** pa = (pc)->InventoryBankItem;
            do {
                if ((short)found < 0 && *pa == 0) found = i;
                i++;
                pa++;
            } while ((short)i < 8);
            if ((short)found < 0) goto L474240;
            g_pEQMain->MoveItem(0, (short)found + 0x7d0, 0, 1);
        }
    L47423a:
    L474240:
        if (g_pCharInfo->Inventory[0] != 0) goto L474257;
        }
        goto L474249;
    L474249:
        g_pDisplay->CursorHasItem&= 0;
        { int dk = zero; if (dk != zero) goto L474257; }
        goto L474659;
    L474257:
        g_pDisplay->CursorHasItem= 1;
        goto L474659;
    }
    case 0xb7:
    {
        EQ_PC* pc; int v; char ty; char ty2;
        pc = g_pCharInfo;
        ty = g_pDisplay->CursorMoneyType;
        if (ty != 0) {
            if (HouseBankOpen != 0) {
        if (ty != 4) goto L47465f;
        v = pc->CursorCopper;
        if (v <= 0) goto L47465f;
        M(0xf0) += v;
        { int* q = &g_pCharInfo->CursorCopper;
        *q &= 0; }
        g_pDisplay->CursorMoneyType&= 0;
        houseMoneyMsg.id = (short)g_pSelf->SpawnId;
        houseMoneyMsg.sernbr = (int)*(short*)(g_0x007f950c + 0x62);
        houseMoneyMsg.type = 3;
        houseMoneyMsg.qty = M(0xf0);
        send_message(&g_world, OP_HouseMoney, &houseMoneyMsg, sizeof(houseMoneyMsg), 1);   // 0x0054e51a
        goto L474659;
            }
    Lretb7:
        *(int*)(buffer + 0x00) &= 0;
        *(int*)(buffer + 0x04) = 2;
        ty2 = g_pDisplay->CursorMoneyType;
        if (ty2 == 1) {
            v = pc->CursorPlatinum;
            if (v <= 0) goto Lcancelb7;
            pc->BankCopper += v * 1000;
            { int* q = &g_pCharInfo->CursorPlatinum;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 3;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb7;   // 0x0054e51a
        }
        if (ty2 == 2) {
            v = pc->CursorGold;
            if (v <= 0) goto Lcancelb7;
            pc->BankCopper += v * 100;
            { int* q = &g_pCharInfo->CursorGold;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 2;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb7;   // 0x0054e51a
        }
        if (ty2 == 3) {
            v = pc->CursorSilver;
            if (v <= 0) goto Lcancelb7;
            pc->BankCopper += v * 10;
            { int* q = &g_pCharInfo->CursorSilver;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) = 1;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb7;   // 0x0054e51a
        }
        if (ty2 == 4) {
            v = pc->CursorCopper;
            if (v <= 0) goto Lcancelb7;
            pc->BankCopper += v;
            { int* q = &g_pCharInfo->CursorCopper;
            *(int*)(buffer + 0x10) = *q;
            *q &= 0; }
            *(int*)(buffer + 0x08) &= 0;
            *(int*)(buffer + 0x0c) &= 0;
            send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1); goto Lcancelb7;   // 0x0054e51a
        }
        goto Lcancelb7;

    Lcancelb7:
        g_pDisplay->CursorMoneyType&= 0;
        {
            EQ_PC* c = g_pCharInfo;
            if (c->CursorPlatinum > 0) { g_pDisplay->CursorMoneyType= 1; goto L474659; }
            if (c->CursorGold > 0) { g_pDisplay->CursorMoneyType= 2; goto L474659; }
            if (c->CursorSilver > 0) { g_pDisplay->CursorMoneyType= 3; goto L474659; }
            if (c->CursorCopper > 0) { g_pDisplay->CursorMoneyType= 4; goto L474659; }
        }
        goto L47465f;
        }
        if (HouseBankOpen != 0) {
            if (M(0xf0) <= 0) goto L47465f;
            g_pHSlider->HouseBankMove = 1;
            g_pHSlider->Activate((int*)((char*)this + 0xf0), 4, 7);   // 0x00497c62   // = &HouseBankMoney[3]; raw on purpose (the named form measured other bytes)
            goto L474659;
        }
        if (pc->BankCopper <= 0) goto L47465f;
        g_pHSlider->Activate(&pc->BankCopper, 4, 2);   // 0x00497c62
        goto L474659;
    }
    case 0x1c0:
        if ((*(char*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Expansions)) & 4) == 0 &&
            (char)g_pSelf->IsGameMaster == 0) goto L47465f;
        M(0x98d18) &= 0;
        if (M(0x98d1c) != 0) ExecuteCmd(0xc, 1, 0);   // 0x0054050c
        M(0x98e38) &= 0;
        if (M(0x98e3c) != 0) goto L474659;
        ExecuteCmd(0xd2, 1, 0);   // 0x0054050c
        goto L474659;

    case 0x199:
        if ((*(char*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Expansions)) & 4) == 0 &&
            (char)g_pSelf->IsGameMaster == 0) goto L47465f;
        M(0x98d18) &= 0;
        if (M(0x98d1c) != 0) ExecuteCmd(0xc, 1, 0);   // 0x0054050c
        M(0x98e18) &= 0;
        if (M(0x98e1c) != 0) goto L474659;
        ExecuteCmd(0x62, 1, 0);   // 0x0054050c
        goto L474659;
    case 0x144:
        if (TradeOpen == 0) goto L474db6;
        if (g_pTradeTarget == 0) goto L47465f;
        if (TradeAcceptedOther + TradeAcceptedSelf >= 2) goto L47465f;
        g_pEQMain->TradeInputEnabled &= 0;
        cancelMsg.fromid = (short)g_pTradeTarget->SpawnId;
        cancelMsg.action = (short)g_pSelf->SpawnId;
        send_message(&g_world, OP_CancelTrade, &cancelMsg, sizeof(cancelMsg), 1);   // 0x0054e51a
        goto L474659;
    case 0x143:
    {
        _readyTrade tradePacket;
        if (TradeOpen == 0) goto L47465f;
        if (g_pTradeTarget == 0) goto L47465f;
        if (TradeAcceptedSelf != 0) goto L47465f;
        TradeAcceptedSelf = 1;
        tradePacket.flag = (signed char)TradeAcceptedSelf;
        tradePacket.id = (short)g_pTradeTarget->SpawnId;
        send_message(&g_world, OP_TradeAcceptClick, &tradePacket, 4, 1);   // 0x0054e51a
        goto L474659;
    }
    case 0x111: case 0x124:
        if (MerchantOpen == 0 && LootOpen == 0) goto L47465f;
        ItemListPage += 1;
        if (MerchantOpen != 0) {
            if (TradeOpen != 0) { if (ItemListPage > 9) ItemListPage = 9; } else { if (ItemListPage > 9) ItemListPage = 9; }
        }
        else if (LootOpen != 0) {
            if (ItemListPage > 7) ItemListPage = 7;
        }
        goto L474659;
    case 0x110: case 0x123:
        if (MerchantOpen == 0 && LootOpen == 0) goto L47465f;
        ItemListPage -= 1;
        if (ItemListPage < 0) ItemListPage &= 0;
        goto L474659;
    case 0x112:
        Btn_Merc_Buy_Sell(); // 0x00471660
        goto L474659;
    }
    goto L474659;


L472b8e:
    // 0x00472b8e  cancel money-on-cursor / send held coin back
    if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) != 0) {
        moveMsg.from &= 0;
        moveMsg.to |= 0xffffffff;
        moveMsg.qty &= 0;
        send_message(&g_world, OP_MoveItem, &moveMsg, sizeof(moveMsg), 1);   // 0x0054e51a
        g_pDisplay->CursorHasItem&= 0;
        ::operator delete(*(void**)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)));  // 0x005c63b3
        *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) &= 0;
        goto L474659;
    }
    if (g_pDisplay->CursorMoneyType== 0) goto L47465f;
    {
        EQ_PC* pc = g_pCharInfo;
        int* pv;
        *(int*)(buffer + 0x04) |= 0xffffffff;
        *(int*)(buffer + 0x00) = 0;
        if (*(pv = &pc->CursorPlatinum) > 0)      { *(int*)(buffer + 0x08) = 3; *(int*)(buffer + 0x10) = *pv; }
        else if (*(pv = &pc->CursorGold) > 0) { *(int*)(buffer + 0x08) = 2; *(int*)(buffer + 0x10) = *pv; }
        else if (*(pv = &pc->CursorSilver) > 0) { *(int*)(buffer + 0x08) = 1; *(int*)(buffer + 0x10) = *pv; }
        else if (*(pv = &pc->CursorCopper) > 0) { *(int*)(buffer + 0x08) = 0; *(int*)(buffer + 0x10) = *pv; }
    }
L472c59:
    if (*(int*)(buffer + 0x10) <= 0) goto L47465f;
    *(int*)(buffer + 0x0c) = *(int*)(buffer + 0x08);
    send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
    g_pDisplay->CursorMoneyType&= 0;
    *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, CursorPlatinum)) = 0;
    g_pCharInfo->CursorGold = 0;
    g_pCharInfo->CursorSilver = 0;
    g_pCharInfo->CursorCopper = 0;


L474659:
L47465f:
    // 0x0047465f  trade-panel (0x12c..0x133) copy of the overlay attach/detach idiom.
    // NOTE: this region compares against IMMEDIATE 0 in the original -- the ESI 0-cache
    // has been reassigned by here (0x4723e8 MOV ESI,0x412d), so literals are used on purpose.
    {
        int cur;
        int ov1; EQ_Bag* ov2; int ov3; int ov4;

        if (TradeOpen == 0) goto L474db6;        // -> 0x00474db6 FUTURE
        if (g_pTradeTarget == 0) goto L474db6;      // -> 0x00474db6 FUTURE
        if ((short)p1 != 1) goto L47498b;
        if (g_0x00798624 != 0) goto L474db6;      // -> 0x00474db6 FUTURE
        if (P2 < 0x12c) goto L474810;
        if (P2 > 0x133) goto L474810;
        cur = *(int*)((char*)this + P2 * 4 + 0x62d6c);   // = TradeTargetItems[i - 0x12c]; raw on purpose (the named form measured other bytes)
        if (cur == 0) goto L474810;
        if (((EQ_Item*)cur)->Type != 1) goto L474810;
        if (((EQ_Container*)cur)->isOpen == 1) {
            if (g_pBag1->IsActive() != 0) { // 0x0049cdab
                if ((int)g_pBag1->Container == cur) {
                    ((EQ_Container*)cur)->isOpen &= 0;
                    g_pBag1->Deactivate();
                    *(int*)&g_pBag1->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
                    goto L4747fd;
                }
            }
            if (g_pBag2->IsActive() == 0) goto L4747fd; // 0x0049cdab
            if ((int)g_pBag2->Container != cur) goto L4747fd;
            ((EQ_Container*)cur)->isOpen &= 0;
            g_pBag2->Deactivate();
            *(int*)&g_pBag2->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
            goto L4747fd;
        }
        goto L47475f;

    L47475f:
        if (g_pBag1->IsActive() == 0) { // 0x0049cdab
        ((EQ_Container*)cur)->isOpen = 1;
        g_pBag1->Container = (EQ_Container*)cur;
        g_pBag1->Activate(-1);   // 0x0043d728
        g_pBag1->InventorySlot = (short)(p2 - 0x12c);
        ov2 = g_pBag1;
        goto L4747f3; }
        goto L4747a7;

    L4747a7:
        if (g_pBag2->IsActive() != 0) goto L4747fd; // 0x0049cdab
        ((EQ_Container*)cur)->isOpen = 1;
        g_pBag2->Container = (EQ_Container*)cur;
        g_pBag2->Activate(-1);   // 0x0043d728
        g_pBag2->InventorySlot = (short)(p2 - 0x12c);
        ov2 = g_pBag2;
    L4747f3:
        ov2->TradeTargetBag = 1;

    L4747fd:
        if (g_0x00798624 != 0) goto L474db6;      // -> 0x00474db6 FUTURE
    L474810:
        if (P2 < 0x136) goto L474db6x;             // -> 0x00474db6 FUTURE
        if (P2 > 0x13d) goto L474db6x;             // -> 0x00474db6 FUTURE
        cur = *(int*)((char*)this + P2 * 4 + 0x62d64);   // = TradeMyItems[i - 0x136]; raw on purpose (the named form measured other bytes)
        if (cur == 0) goto L474db6x;               // -> 0x00474db6 FUTURE
        if (((EQ_Item*)cur)->Type != 1) goto L474db6x;
        if (((EQ_Container*)cur)->isOpen == 1) {
            int zero = 0;
            int pov;
            if (g_pBag1->IsActive() != 0) { // 0x0049cdab
                if ((int)g_pBag1->Container == cur) {
                    ((EQ_Container*)cur)->isOpen &= 0;
                    g_pBag1->Deactivate();
                    *(int*)&g_pBag1->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
                    goto L474db0;
                } pov = cur; pov += zero;
            }
            else { pov = cur; pov |= zero; }
            if (g_pBag2->IsActive() == 0) goto L474db0;   /* the original 0x4748a6 jz 0x474db0 */ // 0x0049cdab
            if ((int)g_pBag2->Container != pov) goto L474db0;   /* the original 0x4748b7 jnz 0x474db0 */
            ((EQ_Container*)pov)->isOpen &= 0;
            g_pBag2->Deactivate();
            *(int*)&g_pBag2->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
            goto L474db0;
        }
        goto L4748d6;

    L4748d6:
        if (g_pBag1->IsActive() == 0) { // 0x0049cdab
        ((EQ_Container*)cur)->isOpen = 1;
        g_pBag1->Container = (EQ_Container*)cur;
        g_pBag1->Activate(-1);   // 0x0043d728
        g_pBag1->InventorySlot = (short)(p2 - 0x136);
        g_pBag1->TradeMyBag = 1;
        goto L474db0; }
        goto L47492b;

    L47492b:
        if (g_pBag2->IsActive() != 0) goto L474db0;   /* the original 0x474938 jnz 0x474db0 */ // 0x0049cdab
        ((EQ_Container*)cur)->isOpen = 1;
        g_pBag2->Container = (EQ_Container*)cur;
        g_pBag2->Activate(-1);   // 0x0043d728
        g_pBag2->InventorySlot = (short)(p2 - 0x136);
        g_pBag2->TradeMyBag = 1;
    }

L47498b:
    // 0x0047498b  money-transfer dispatch (p2 0x13e..0x142) then 0x474cbe item-move tail.
    // EDI=0x7952fc and ESI=0x412d are the two invariant send_message args for this region.
    if ((short)p1 != 0) goto L474db6;                    // -> 0x00474db6
    if (P2 >= 0x13e && P2 <= 0x142) {
        EQ_PC* pc;
        TradeAcceptedSelf &= 0;
        TradeAcceptedOther &= 0;
        if (g_pDisplay->CursorMoneyType!= 0) {
            pc = g_pCharInfo;
            *(int*)(buffer + 0x00) &= 0;
            *(int*)(buffer + 0x04) = 3;
            if (pc->CursorPlatinum > 0) {
                *(int*)(buffer + 0x08) = 3;
                *(int*)(buffer + 0x0c) = 3;
                *(int*)(buffer + 0x10) = pc->CursorPlatinum;
                send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
                M(0x6325c) += g_pCharInfo->CursorPlatinum;
                g_pCharInfo->CursorPlatinum &= 0;
                g_pDisplay->CursorMoneyType&= 0;
            }
            pc = g_pCharInfo;
            if (pc->CursorGold > 0) {
                *(int*)(buffer + 0x08) = 2;
                *(int*)(buffer + 0x0c) = 2;
                *(int*)(buffer + 0x10) = pc->CursorGold;
                send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
                M(0x63260) += g_pCharInfo->CursorGold;
                g_pCharInfo->CursorGold &= 0;
                g_pDisplay->CursorMoneyType&= 0;
            }
            pc = g_pCharInfo;
            if (pc->CursorSilver > 0) {
                *(int*)(buffer + 0x08) = 1;
                *(int*)(buffer + 0x0c) = 1;
                *(int*)(buffer + 0x10) = pc->CursorSilver;
                send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
                M(0x63264) += g_pCharInfo->CursorSilver;
                g_pCharInfo->CursorSilver &= 0;
                g_pDisplay->CursorMoneyType&= 0;
            }
            pc = g_pCharInfo;
            if (pc->CursorCopper > 0) {
                *(int*)(buffer + 0x08) &= 0;
                *(int*)(buffer + 0x0c) &= 0;
                *(int*)(buffer + 0x10) = pc->CursorCopper;
                send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
                M(0x63268) += g_pCharInfo->CursorCopper;
                g_pCharInfo->CursorCopper &= 0;
                g_pDisplay->CursorMoneyType&= 0;
            }
        }
        else if (g_pDisplay->CursorHasItem== 0) {
            int v;
            *(int*)(buffer + 0x04) &= 0;
            *(int*)(buffer + 0x00) = 3;
            switch (P2) {
            case 0x13e:
                v = M(0x6325c);
                if (v > 0) {
                    *(int*)(buffer + 0x08) = 3;
                    *(int*)(buffer + 0x0c) = 3;
                    *(int*)(buffer + 0x10) = v;
                    send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
                    g_pCharInfo->CursorPlatinum += M(0x6325c);
                    M(0x6325c) &= 0;
                    g_pDisplay->CursorMoneyType= 1;
                }
                break;
            case 0x13f:
                v = M(0x63260);
                if (v > 0) {
                    *(int*)(buffer + 0x08) = 2;
                    *(int*)(buffer + 0x0c) = 2;
                    *(int*)(buffer + 0x10) = v;
                    send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
                    g_pCharInfo->CursorGold += M(0x63260);
                    M(0x63260) &= 0;
                    g_pDisplay->CursorMoneyType= 2;
                }
                break;
            case 0x140:
                v = M(0x63264);
                if (v > 0) {
                    *(int*)(buffer + 0x08) = 1;
                    *(int*)(buffer + 0x0c) = 1;
                    *(int*)(buffer + 0x10) = v;
                    send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
                    g_pCharInfo->CursorSilver += M(0x63264);
                    M(0x63264) &= 0;
                    g_pDisplay->CursorMoneyType= 3;
                }
                break;
            case 0x141:
                v = M(0x63268);
                if (v > 0) {
                    *(int*)(buffer + 0x08) &= 0;
                    *(int*)(buffer + 0x0c) &= 0;
                    *(int*)(buffer + 0x10) = v;
                    send_message(&g_world, OP_MoveCoin, buffer, 0x14, 1);   // 0x0054e51a
                    g_pCharInfo->CursorCopper += M(0x63268);
                    M(0x63268) &= 0;
                    g_pDisplay->CursorMoneyType= 4;
                }
                break;
            }
        }
    }

    if (P2 < 0x136 || P2 > 0x13d) goto L474db6;
    if (g_pDisplay->CursorMoneyType!= 0) goto L474db6;
    TradeAcceptedSelf = 0;
    TradeAcceptedOther = 0;
    if (g_pCharInfo->Inventory[0] == 0) {
        if (M((int)P2 * 4 + 0x62d64) != 0) {   // = TradeMyItems[i - 0x136]; raw on purpose (the named form measured other bytes)
            g_pEverQuest->dsp_chat("You must cancel or complete the trade.", 0xf, 1); // 0x00537f99; 0x00601674
            goto L474db0;
        }
        goto L474d28;
L474d43:
        g_pDisplay->CursorHasItem&= 0;
        goto L474db0;
    }
L474d49:
    if (g_pTradeTarget != 0 && g_pTradeTarget->Type == 1) goto L474d69;
    if (CanDrop((EQ_Item*)((EQ_Item*)(g_pCharInfo->Inventory[0])), (int)(1)) == 0) goto L474db0;
L474d69:
    if (M((int)P2 * 4 + 0x62d64) != 0) { g_pEverQuest->dsp_chat("You must cancel or complete the trade.", 0xf, 1); goto L474db0; } // 0x00537f99   // = TradeMyItems[i - 0x136]; raw on purpose (the named form measured other bytes); 0x00601674
    TradeAcceptedSelf = 0;
    TradeAcceptedOther = 0;
    g_pEQMain->MoveItem(0, (int)P2 + 0xa82, 1, 1); // 0x0047db86
    if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) == 0) { g_pDisplay->CursorHasItem&= 0; goto L474db0; }
    g_pDisplay->CursorHasItem= 1;
    goto L474db0;
L474d28:
    TradeAcceptedSelf = 0;
    TradeAcceptedOther = 0;
    g_pEQMain->MoveItem((int)P2 + 0xa82, 0, 1, 1); // 0x0047db86
    if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) != 0) { g_pDisplay->CursorHasItem= 1; goto L474db6; }
    goto L474d43;

L474db0:
L474db6: L474db6x:
    // 0x00474db6  shift-click inspect / price hub.  Reached by ~10 fall-outs.
    if (MerchantOpen == 0) goto L47504f;
    if ((short)p1 != 0) goto L475091;
    if (P2 > 0x1d) goto L4750e6;
    if (g_0x00798628 != 0) goto L475057;
    {
        int off  = (int)P2 * 4 + EQ_OFFSET(EQ_Character, Inventory);
        int item = *(int*)((int)g_pCharInfo + off);
        char kind;
        if (item == 0) goto L475057;
        SelectedItem = (EQ_Item**)((int)g_pCharInfo + off);
        SelectedItemIndex = (short)(p2 + 0x64);
        strcpy(itemName, ((EQ_Item*)*(int*)((int)g_pCharInfo + off))->Name);  // 0x005c63c0
        item = *(int*)((int)g_pCharInfo + off);
        kind = (char)((EQ_Item*)item)->Type;
        if (kind == 0) goto L474e3b;
        goto L474e88;
L474e3b:
        if (IsStackable((EQ_Item*)((void*)item)) != 0)   // 0x004f0bd4
            sprintf(message, "%s tells you, 'I'll give you%s per %s.'",  // 0x005c5f6c; 0x00601618
                g_pEverQuest->trimName(g_pMerchant->Name), // 0x00537d39
                ((EQ_Item*)*(int*)((int)g_pCharInfo + off))->ValueSSell(   // ValueSSell 0x004cdb0f
                    g_pEQMain->PriceRate, 1),
                itemName);
        else
            sprintf(message, "%s tells you, 'I'll give you%s for the %s.'",  // 0x005c5f6c; 0x006015ec
                g_pEverQuest->trimName(g_pMerchant->Name), // 0x00537d39
                ((EQ_Item*)*(int*)((int)g_pCharInfo + off))->ValueSSell(   // ValueSSell 0x004cdb0f
                    g_pEQMain->PriceRate, 1),
                itemName);
        goto L474ed1;
L474e88:
        if (kind == 2) {
L474ea7:
            sprintf(message, "%s tells you, 'I'll give you%s for the %s.'",  // 0x005c5f6c; 0x006015ec
                g_pEverQuest->trimName(g_pMerchant->Name), // 0x00537d39
                ((EQ_Item*)item)->ValueSSell(g_pEQMain->PriceRate, 1),   // ValueSSell 0x004cdb0f
                itemName);
L474ed1:
            g_pEverQuest->dsp_chat(message, 0x113, 1); // 0x00537f99
            goto L475057b;
        }
L474ef8:
        if (kind != 1) goto L475057b; {
            int i = 0;
            while ((short)i < (short)((EQ_Container*)item)->Capacity) {
                EQ_Item** slot = &((EQ_Container*)item)->items[(short)i];
                int s = (int)*slot;
                if (i != 0) { if (s == 0) goto Lk1next; } else { if (s == 0) goto Lk1next; }
                {
                    strcpy(itemName, (*slot)->Name);  // 0x005c63c0
                    if (IsStackable(*slot) != 0)   // 0x004f0bd4
                        sprintf(message, "%s tells you, 'I'll give you%s per %s.'",  // 0x005c5f6c; 0x00601618
                            g_pEverQuest->trimName(g_pMerchant->Name), // 0x00537d39
                            (*slot)->ValueSSell(g_pEQMain->PriceRate, 1),   // ValueSSell 0x004cdb0f
                            itemName);
                    else
                        sprintf(message, "%s tells you, 'I'll give you%s for the %s.'",  // 0x005c5f6c; 0x006015ec
                            g_pEverQuest->trimName(g_pMerchant->Name), // 0x00537d39
                            (*slot)->ValueSSell(g_pEQMain->PriceRate, 1),   // ValueSSell 0x004cdb0f
                            itemName);
                    g_pEverQuest->dsp_chat(message, 0x113, 1); // 0x00537f99
                }
            Lk1next:
                i = i + 1;
            }
            sprintf(message, "%s tells you, 'I'll give you%s for the %s.'",  // 0x005c5f6c; 0x006015ec
                g_pEverQuest->trimName(g_pMerchant->Name), // 0x00537d39
                ((EQ_Item*)*(int*)((int)g_pCharInfo + off))->ValueSSell(   // ValueSSell 0x004cdb0f
                    g_pEQMain->PriceRate, 1),
                ((EQ_Item*)*(int*)((int)g_pCharInfo + off))->Name);
            g_pEverQuest->dsp_chat(message, 0x113, 1); // 0x00537f99
        }
    }

L47504f:
    if ((short)p1 == 0) {
L475057:
L475057b:   // rA p1
    int sel = *(int*)((char*)message + 0x134);
    if ((short)sel > 0x1d) goto L4750e6;
    if (g_0x00798628 == 0) goto L4750e6;
    if (InspectActive != 0) goto L4750e6;
    g_CursorHotButtonType = 5;   // 0x007f69f2
    g_CursorHotButtonIndex = (short)sel;   // 0x007f69f4
    g_pDisplay->CursorHasHotButton= 1;
    goto Lend;                                 // -> 0x00476e5d epilogue
    }

L475091:
    if ((short)p1 != 1) goto L4750e6;
    if (P2 > 0x1d) goto L4750e6;
    if (InspectActive != 0) goto L4750e6;
    if (g_pCharInfo != 0) { if (LootOpen != 0) goto L4750e6; } else { if (LootOpen != 0) goto L4750e6; }
    if (MerchantOpen != 0) goto L4750e6;
    {
        int it = *(int*)((int)g_pCharInfo + (int)P2 * 4 + EQ_OFFSET(EQ_Character, Inventory));
        if (it == 0) goto L4750e6;
        if (((EQ_Item*)it)->Type != 0) goto L4750e6;
        it = *(int*)((int)g_pCharInfo + (int)P2 * 4 + EQ_OFFSET(EQ_Character, Inventory));
        if (it == 0) goto L4750e6;
        DoDrinkEatPoison((EQ_Equipment*)((void*)(it)), (EQ_Item*)it, p2); // 0x00485653
    }

L4750e6:
    if (MerchantOpen != 0) goto L4753b6;
    if ((short)p1 != 0) goto L4753b6;
    if (P2 > 0x1d) goto L4753b6;
    if (InspectActive != 0) goto L4753b6;
    if (g_pDisplay->CursorMoneyType!= 0) goto Lend;   { int idx;
    if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) == 0)
    {
        idx = (int)P2;
        int c;
        EQ_Bag* ov1; EQ_Bag* ov2;
        if (*(int*)((int)g_pCharInfo + idx * 4 + EQ_OFFSET(EQ_Character, Inventory)) == 0) goto L4753b6;
        if (IsStackable((EQ_Item*)((void*)*(int*)((int)g_pCharInfo + idx * 4 + EQ_OFFSET(EQ_Character, Inventory)))) != 0) {   // 0x004f0bd4
            (g_pHSlider2->*(void (EQ_HSlider2::*)(int, int))&EQ_HSlider2::Activate)((int)g_pCharInfo + idx * 4 + EQ_OFFSET(EQ_Character, Inventory), idx);   // 0x004986ac (re-typed: the caller's types kept)
            goto L4753b6;
        }
        c = *(int*)((int)g_pCharInfo + idx * 4 + EQ_OFFSET(EQ_Character, Inventory));
        if (((EQ_Item*)c)->Type == 1) {
            if (g_pBag1->Active != 0 &&
                c == (int)g_pBag1->Container) {
                ((EQ_Container*)c)->isOpen &= 0;
                g_pBag1->Deactivate();
                ov1 = g_pBag1;
            }
            else if (g_pBag2->Active != 0 &&
                     c == (int)g_pBag2->Container) {
                ((EQ_Container*)c)->isOpen &= 0;
                g_pBag2->Deactivate();
                ov1 = g_pBag2;
            }
            else goto L4751e7;
            *(int*)&ov1->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
        }
    L4751e7:
        g_pDisplay->HandleMaterial(g_pCharInfo, p2, // 0x004a28b0
            (EQ_Equipment*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)), (EQ_Equipment*)*(int*)((int)g_pCharInfo + idx * 4 + EQ_OFFSET(EQ_Character, Inventory)));
        g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
        g_pEQMain->MoveItem(idx, 0, 1, 1); // 0x0047db86
        g_pDisplay->DoItemSlot(g_pSelf, p2); // 0x004a9c8a
        UpdateLight(g_pCharInfo);
        if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) == 0) {
            g_pDisplay->CursorHasItem&= 0;
            goto L4753b0a;
        }
        g_pDisplay->CursorHasItem= 1;
        goto L4753b0b;
    L4753b0a:
        goto L4753b0;
    L4753b0b:
        goto L4753b0;
    }

L475255:
    {
        int cursor = *(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory));
        int off;
        int c;
        EQ_Bag* ov1; EQ_Bag* ov2;
        if (CanItemEquipInSlot(g_pCharInfo, ((EQ_Item*)cursor)->EquipableSlots, (short)(p2), (EQ_Item*)(cursor)) == 0)
            goto L475393;
        if (P2 < 0x16) {
            if (g_pCharInfo->can_use_item((EQ_Item*)(*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)))) == 0) { // 0x004bb8e8
                g_pEverQuest->dsp_chat("Your class, deity and/or race may not equip that item.", 0xd, 1); // 0x00537f99; 0x006015b4
                goto L475393;
            }
        }
        hk = (int)P2;
        off = hk * 4 + EQ_OFFSET(EQ_Character, Inventory);
        c = *(int*)((int)g_pCharInfo + off);
        if (c != 0 && ((EQ_Item*)c)->Type == 1) {
            if (g_pBag1->Active != 0 &&
                c == (int)g_pBag1->Container) {
                ((EQ_Container*)c)->isOpen &= 0;
                g_pBag1->Deactivate();
                ov1 = g_pBag1;
            }
            else if (g_pBag2->Active != 0 &&
                     c == (int)g_pBag2->Container) {
                ((EQ_Container*)c)->isOpen &= 0;
                g_pBag2->Deactivate();
                ov1 = g_pBag2;
            }
            else goto L47532c;
            *(int*)&ov1->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
        }
    L47532c:
        g_pDisplay->HandleMaterial(g_pCharInfo, p2, // 0x004a28b0
            (EQ_Equipment*)*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)), (EQ_Equipment*)*(int*)((int)g_pCharInfo + off));
        g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
        g_pEQMain->MoveItem(0, hk, 1, 1); // 0x0047db86
        if (*(int*)((int)g_pCharInfo + off) == 0) {
            g_pDisplay->DoItemSlot(g_pSelf, p2); // 0x004a9c8a
            UpdateLight(g_pCharInfo);
        } else {
            g_pDisplay->DoItemSlot(g_pSelf, p2); // 0x004a9c8a
            UpdateLight(g_pCharInfo);
        }
    }

L475393:
L47539f:
    if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) == 0)
        g_pDisplay->CursorHasItem&= 0;
    else
        g_pDisplay->CursorHasItem= 1;
L4753b0:
L4753b6:
    // 0x004753b6  merchant window (p2 0x104..0x10f): price / rent chat line
    if (MerchantOpen == 0) goto L475548;
    if (g_0x00798628 != 0) goto L475548;
    if ((short)p1 != 0) goto L475548;
    if (P2 < 0x104) goto L475548;
    if (P2 > 0x10f) goto L475548;
    {
        int itemListIndex;
        int it;
        int zero = 0;
        itemListIndex = (short)P2 + ItemListPage * 2 + 0x18bc0;   // = itemListIndex - 0x18cc4 is the ItemList index; raw on purpose (the named form measured other bytes)
        if (M(itemListIndex * 4) == 0) goto L475548b;
        SelectedItem = (EQ_Item**)&M(itemListIndex * 4);
        SelectedItemIndex = (short)(p2 +
            (short)ItemListPage * 2 - 0x104);
        strcpy(itemName, (char*)ItemList[(int)SelectedItemIndex]);  // 0x005c63c0
        cur = (int)ItemList[(int)SelectedItemIndex]->ValueSBuy(   // ValueSBuy 0x004cdcaa
            g_pEQMain->PriceRate, 1);
        it = (int)ItemList[(int)SelectedItemIndex];
        if (((EQ_Item*)it)->Type == 0) goto Lb2then;
        goto Lb2else;
    Lb2then:
        {
            if (((EQ_Equipment*)it)->Skill == 0x27) {
                int rv = (int)((EQ_Item*)it)->ValueSRent();   // ValueSRent 0x004cde45
                build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_THATLL_BE_FOR_THE_AND), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(cur), (char*)(itemName), (char*)(rv), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
                goto L47551a;
            }
            if (IsStackable((EQ_Item*)((void*)it)) == 0) {   // 0x004f0bd4
                build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_THATLL_BE_FOR_THE), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(cur), (char*)(itemName), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
                goto L47551a;
            }
            build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_THATLL_BE_PER), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(cur), (char*)(itemName), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
            goto L47551a;
        }
    Lb2else:
        {
            build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_THATLL_BE_FOR_THE), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)(cur), (char*)(itemName), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
        }
    L47551a:
        g_pEverQuest->dsp_chat(message, 0x113, 1); // 0x00537f99
    }

L475548:
L475548b:
    // 0x00475548  give-item-to-NPC (p2 0x113..0x122)
    if (LootOpen == 0) goto L475723;
    if (LootReady == 0) goto L475723;
    if (g_pDisplay->CursorMoneyType!= 0) goto Lend;   // -> 0x00476e5d epilogue
    if (*(int*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory)) != 0) goto Lend;   // -> 0x00476e5d epilogue
    if (P2 < 0x113) goto L475723;
    if (P2 > 0x122) goto L475723;
    if ((short)p1 != 0) {
        if ((short)p1 != 1) goto L475723;
    }
    if (g_0x00798624 != 0) goto L475723;
    {
        short v = (short)(p2 +
            (short)ItemListPage * 2 - 0x113);
        EQ_Item** pp = &ItemList[(int)v];
        int ok;
        if (*pp == 0) goto L475723;
        if (g_LootNoDrop > 2) { ok = 1; g_LootNoDrop = 0; } else { ok = 1; if (g_LootNoDrop < 0) g_LootNoDrop = 0; }
        lootMsg.target = (short)g_pCorpse->SpawnId;
        lootMsg.me = (short)g_pSelf->SpawnId;
        lootMsg.slot = LootSlots[(int)v];
        lootMsg.autoInven = (int)((char*)&ok - (char*)&ok);   // A 23:58: &pp dropped from the pv3n device
        if ((short)p1 == 1) lootMsg.autoInven = 1;
        if (CanDrop((EQ_Item*)((EQ_Item*)(*pp)), (int)(0)) == 0) {
            if (g_LootNoDrop != 2) {
                if (g_LootNoDrop == 0) ok = 0;
                else if (g_pCharInfo->can_use_item((EQ_Item*)(*pp)) == 0) ok = 0; // 0x004bb8e8
            }
        }
        if (ok != 0) { if (_stricmp(g_pSelf->Name, g_pEverQuest->stripName(g_pCorpse->Name)) == 0) ok = 1; }  // 0x005ca3d0; 0x00537e4b
        else { if (_stricmp(g_pSelf->Name, g_pEverQuest->stripName(  // 0x005ca3d0; 0x00537e4b
                    g_pCorpse->Name)) == 0)
            ok = 1; }
        if (ok != 0) {
            LootReady = 0;
            g_WaitingForServerAck = g_WaitingForServerAck + 1;
            send_message(&g_world, OP_LootItem, &lootMsg, sizeof(lootMsg), 1);   // 0x0054e51a
            goto L475723;
        }
        g_0x0063b358 = lootMsg;
        strcpy(g_pRequestor->Message,  // 0x005c63c0
            g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WISH_TO_LOOT, 0)); // 0x007f9490; 0x00550efe
        g_pRequestor->RequestType = 0x16;
        g_pRequestor->Activate();
        g_pRequestor->ExpireTime = (int)g_pDisplay->GameTimeMs+ 0x4e20;
    }

L475723:
    // 0x00475723  auto-attack / target-ring block
    if (M(0x98dfc) == 0) { M(0x98df8) = 0; goto L475876; }
    M(0x98df8) = 0;
    if ((short)p1 != 0) goto L475876;
    if (TrackSelectionOpen == 0) goto L475876;
    {
        int k = (int)P2;
        switch (k) {
        case 0x50: {
            if (M(TrackSelectedIndex * 16 + 0x5f328) != 0) {
                g_0x007989e0.SkillInUse = 0x35;   // 0x007989e2, g_SkillInUse
                g_pTrackingHiddenTarget = (EQPlayer*)M(TrackSelectedIndex * 16 + 0x5f328);
                g_0x007989e4 = EqGetTime();
                g_0x007989ec = 0;
                g_0x007989e8 = g_0x007989e4 + 0x57e40;
                sprintf(message, "You begin tracking %s.",  // 0x005c5f6c; 0x0060159c
                    g_pEverQuest->trimName( // 0x00537d39
                        g_pTrackingHiddenTarget->Name));
                g_pEverQuest->dsp_chat(message, 0x10e, 1); // 0x00537f99
            }
        {
            int i = 0;
            int n = 0x3e8;
            do {
                *(int*)((char*)this + 0x5f328 + i) = 0;   // = TrackList[i / 0x10].Entity; raw on purpose (the named form measured other bytes)
                *(float*)((char*)this + 0x5f32c + i) = -1.0f;   // = TrackList[i / 0x10].Distance; raw on purpose (the named form measured other bytes)
                *(int*)((char*)this + 0x5f330 + i) |= 0xffffffff;   // = TrackList[i / 0x10].Index; raw on purpose (the named form measured other bytes)
                *(int*)((char*)this + 0x5f334 + i) = 0;   // = TrackList[i / 0x10].Flags; raw on purpose (the named form measured other bytes)
                i += 0x10;
                n = n - 1;
            } while (n != 0);
        }
        break; }
        case 0x51: {
            if (g_0x007989e0.SkillInUse == SKILL_TRACKING) g_0x007989e0.SkillInUse |= (short)0xffff;   // 0x007989e2, g_SkillInUse
        {
            int i = 0;
            int n = 0x3e8;
            do {
                *(int*)((char*)this + 0x5f328 + i) = 0;   // = TrackList[i / 0x10].Entity; raw on purpose (the named form measured other bytes)
                *(float*)((char*)this + 0x5f32c + i) = -1.0f;   // = TrackList[i / 0x10].Distance; raw on purpose (the named form measured other bytes)
                *(int*)((char*)this + 0x5f330 + i) |= 0xffffffff;   // = TrackList[i / 0x10].Index; raw on purpose (the named form measured other bytes)
                *(int*)((char*)this + 0x5f334 + i) = 0;   // = TrackList[i / 0x10].Flags; raw on purpose (the named form measured other bytes)
                i += 0x10;
                n = n - 1;
            } while (n != 0);
        }
        break; }
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5a:
        case 0x5b:
        case 0x5c:
        case 0x5d:
        case 0x5e:
        case 0x5f:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
            TrackSelectedIndex = M(k * 4 + 0x63070);
            goto L475876;
        default: goto L475876;
        }
        Deactivate();
        CurrentScreen &= 0;
        Activate();
    }

L475876:
    // 0x00475876  alt-advancement hotkey / train dispatch
    if (M(0x98e1c) == 0) { M(0x98e18) = 0; goto L47598e; }
    M(0x98e18) = 0;
    if ((short)p1 != 0) goto L47598e;
    if ((*(char*)((int)g_pCharInfo + EQ_OFFSET(EQ_Character, Expansions)) & 4) == 0) {
        if ((char)g_pSelf->IsGameMaster == 0) goto L47598e;
    }
    {
        idx = (int)P2;
        switch (idx) {
        case 0x191: case 0x192: case 0x193:
            AltAdvSelected |= (short)0xffff;
            AltAdvTab = (short)p2;
            cacheAltAdvance(); // 0x00453976
            break;
        case 0x194:
            if (g_pEQMain->AltAdvTrainDisabled == 0) DoAltAdvTrain(); // 0x0049619c
            break;
        case 0x195:
            if (g_pEQMain->AltAdvHotkeyEnabled != 0) DoAltAdvHotkey(); // 0x00496247
            break;
        case 0x196:
            DoAltAdvExpPercent(-1); // 0x004962c9
            break;
        case 0x197:
            DoAltAdvExpPercent(1); // 0x004962c9
            break;
        case 0x198:
            ExecuteCmd(0x62, 1, 0);   // 0x0054050c
            break;
        }
        if (P2 >= 0x1f4 && P2 <= 0x204) {
            int c = idx - 0x1f4;
            if (c == (int)AltAdvSelected)
                AltAdvSelected |= (short)0xffff;
            else
                AltAdvSelected = (short)c;
            cacheAltAdvance(); // 0x00453976
        }
    } }

L47598e:
    // 0x0047598e  character-creation / appearance switch (p2 0x1af..0x1bf)
    if (M(0x98e3c) == 0) { M(0x98e38) = 0; goto L475d39; }
    M(0x98e38) = 0;
    if ((short)p1 != 0) goto L475d39;
    if (((char)g_pCharInfo->Expansions & 4) == 0) {
        if ((char)g_pSelf->IsGameMaster == 0) goto L475d39;
    }
    {
        updateFaceMsg faceMsg;   // message 0x4225: this player's face and hair
        switch ((int)P2) {
        case 0x1af:
            g_pCharCreateS->FeatureType = 1;
            g_pCharCreateS->CycleThroughFHEB(0, 0); // 0x00441978
            break;
        case 0x1b0:
            g_pCharCreateS->FeatureType = 1;
            g_pCharCreateS->CycleThroughFHEB(1, 0); // 0x00441978
            break;
        case 0x1b1:
            g_pCharCreateS->FeatureType = 2;
            g_pCharCreateS->CycleThroughFHEB(0, 0); // 0x00441978
            break;
        case 0x1b2:
            g_pCharCreateS->FeatureType = 2;
            g_pCharCreateS->CycleThroughFHEB(1, 0); // 0x00441978
            break;
        case 0x1b3:
            g_pCharCreateS->FeatureType = 2;
            g_pCharCreateS->CycleThroughFHEB(0, 1); // 0x00441978
            break;
        case 0x1b4:
            g_pCharCreateS->FeatureType = 2;
            g_pCharCreateS->CycleThroughFHEB(1, 1); // 0x00441978
            break;
        case 0x1b5:
            g_pCharCreateS->FeatureType = 3;
            g_pCharCreateS->CycleThroughFHEB(0, 0); // 0x00441978
            break;
        case 0x1b6:
            g_pCharCreateS->FeatureType = 3;
            g_pCharCreateS->CycleThroughFHEB(1, 0); // 0x00441978
            break;
        case 0x1b7:
            g_pCharCreateS->FeatureType = 4;
            g_pCharCreateS->CycleThroughFHEB(0, 0); // 0x00441978
            break;
        case 0x1b8:
            g_pCharCreateS->FeatureType = 4;
            g_pCharCreateS->CycleThroughFHEB(1, 0); // 0x00441978
            break;
        case 0x1b9:
            g_pCharCreateS->FeatureType = 4;
            g_pCharCreateS->CycleThroughFHEB(0, 1); // 0x00441978
            break;
        case 0x1ba:
            g_pCharCreateS->FeatureType = 4;
            g_pCharCreateS->CycleThroughFHEB(1, 1); // 0x00441978
            break;
        case 0x1be:
            g_pCharCreateS->FeatureType = 1;
            g_pCharCreateS->CycleThroughFHEB(0, 1); // 0x00441978
            break;
        case 0x1bf:
            g_pCharCreateS->FeatureType = 1;
            g_pCharCreateS->CycleThroughFHEB(1, 1); // 0x00441978
            break;
        case 0x1bb:
            g_pSelf->BeardStyle = g_pCharCreateS->BeardStyle;
            g_pSelf->BeardColor = g_pCharCreateS->BeardColor;
            g_pSelf->HairStyle = g_pCharCreateS->HairStyle;
            g_pSelf->HairColor = g_pCharCreateS->HairColor;
            g_pSelf->EyeColor1 = g_pCharCreateS->EyeColor1;
            g_pSelf->EyeColor2 = g_pCharCreateS->EyeColor2;
            faceMsg.Beard = (char)g_pSelf->BeardStyle;
            faceMsg.BeardColor = (char)g_pSelf->BeardColor;
            faceMsg.face = (char)g_pSelf->Face;
            faceMsg.Hair = (char)g_pSelf->HairStyle;
            faceMsg.HairColor = (char)g_pSelf->HairColor;
            faceMsg.LeftEye = (char)g_pSelf->EyeColor1;
            faceMsg.RightEye = (char)g_pSelf->EyeColor2;
            send_message(&g_world, OP_FaceChange, &faceMsg, sizeof(faceMsg), 1);   // 0x0054e51a
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_FACE_ACCEPTED, 0)); // 0x007f9490; 0x00550efe
            M(0x98e38) = 0;
            if (M(0x98e3c) != 0) ExecuteCmd(0xd2, 1, 0);   // 0x0054050c
            break;
        case 0x1bc:
            g_pSelf->Face  = g_pCharInfo->Face;
            g_pSelf->HairStyle = (char)g_pCharInfo->HairStyle;
            g_pSelf->HairColor = (char)g_pCharInfo->HairColor;
            g_pSelf->BeardStyle = (char)g_pCharInfo->BeardStyle;
            g_pSelf->BeardColor = (char)g_pCharInfo->BeardColor;
            g_pSelf->EyeColor1 = (char)g_pCharInfo->EyeColor1;
            g_pSelf->EyeColor2 = (char)g_pCharInfo->EyeColor2;
            { int* p38 = &FacePickerWin.Changed; *p38 = 0; }
            if (M(0x98e3c) != 0) ExecuteCmd(0xd2, 1, 0);   // 0x0054050c
            break;
        case 0x1bd:
            g_pSelf->SetDefaultFacialFeaturesByFace(-1, 1, 1); // 0x005204ee
            g_pDisplay->UpdateAppearance(g_pSelf); // 0x004a0233
            break;
        }
    }
    if (g_pCharCreateS != 0) {
        g_pSelf->BeardStyle = g_pCharCreateS->BeardStyle;
        g_pSelf->BeardColor = g_pCharCreateS->BeardColor;
        g_pSelf->HairStyle = g_pCharCreateS->HairStyle;
        g_pSelf->HairColor = g_pCharCreateS->HairColor;
        g_pSelf->EyeColor1 = g_pCharCreateS->EyeColor1;
        g_pSelf->EyeColor2 = g_pCharCreateS->EyeColor2;
    }

L475d39:
    // 0x00475d39  main-menu / group command dispatch (p2 0xe3..0xeb)
    if (CurrentScreen == 0) {
    if ((short)p1 != 0) goto L475dbb;
    if (g_0x00798628 != 0) {
        if ((short)p2 >= 0xe6 && (short)p2 <= 0xeb) {
            g_CursorHotButtonType = 6;   // 0x007f69f2
            g_CursorHotButtonIndex = (short)(p2 - 0xe6);   // 0x007f69f4
            g_pDisplay->CursorHasHotButton= 1;
            goto Lend;                         // -> 0x00476e5d epilogue
        }
    }
    switch ((int)P2) {
    case 0xe3:
        goto L475d8f;   // rB k25e: stub; body textually last (B src 1337-1338)
    case 0xe4:
        goto L4764ef;
    case 0xe5:
        goto L476117;
    case 0xe6:
        if (passed_solo == 0)
            g_pEverQuest->Who(g_0x0062ffe0); // 0x0052f614
        goto L475dbb;
    case 0xe7:
        if (g_InvitePending != 0)   // 0x007f6afa
            g_pEverQuest->AcceptGroupInvite(); // 0x0053069c
        else
            g_pEverQuest->Invite(); // 0x005302c1
        goto L475dbb;
    case 0xe8:
        g_pEverQuest->Disband(); // 0x00530829
        goto L475dbb;
    case 0xe9:
        g_pEverQuest->Camp(); // 0x00530c7b
        goto L475dbb;
    case 0xea:
        g_pEverQuest->Sit(); // 0x00530bd1
        goto L475dbb;
    case 0xeb:
        ((RunModeView*)&g_0x0079856c)->RunMode ^= 1;   // 0x0079856d, g_RunMode
        goto L475dbb;
    }
    } else goto L475eff;

L475dbb:
    // 0x00475dbb  hotbutton bar (p2 0xc8..0xd1) -- close the item's overlay
    M(0x98c58) &= 0;
    if (M(0x98c5c) == 0) goto L476a70;
    if ((short)p1 != 1) goto L476780;
    if (P2 < 0xc8) goto L476a70;
    if (P2 > 0xd1) goto L4768c6a;
    if (g_0x00798624 != 0) goto L476715;
    {
        int idx = (int)P2;
        int it;
        if ((g_0x007f62fc.SlotsByAction)[idx + g_HotkeyPage * 10].kind != 5) goto L476715;   // 0x007f69f6
        it = (int)g_pCharInfo->Inventory[(int)(g_0x007f62fc.SlotsByAction)[idx + g_HotkeyPage * 10].id];   // 0x007f69f6
        if (it == 0) goto L476715;
        if (((EQ_Item*)it)->Type != 1) goto L476715;
        if (((EQ_Container*)it)->isOpen == 1) {
        if (g_pBag1->IsActive() == 0) goto L476608; // 0x0049cdab
        if ((int)g_pBag1->Container == it) {
        ((EQ_Container*)it)->isOpen &= 0;
        g_pBag1->Deactivate();
        *(int*)&g_pBag1->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
        goto L476715;
        }
        goto L476608;
        }
        goto L476648;

    L476608:
        if (g_pBag2->IsActive() == 0) goto L476715; // 0x0049cdab
        if ((int)g_pBag2->Container != it) goto L476715;
        ((EQ_Container*)it)->isOpen &= 0;
        g_pBag2->Deactivate();
        *(int*)&g_pBag2->Container &= 0;   // on purpose: &= 0 is the original's and dword ptr [...], 0 store
        goto L476715;

    L476648:
        if (g_pBag1->IsActive() == 0) { // 0x0049cdab
        ((EQ_Container*)it)->isOpen = 1;
        g_pBag1->Container = (EQ_Container*)it;
        g_pBag1->Activate(
            (int)(g_0x007f62fc.SlotsByAction)[idx + g_HotkeyPage * 10].id - 0x16);   // 0x007f69f6; 0x0043d728
        g_pBag1->InventorySlot =
            (g_0x007f62fc.SlotsByAction)[idx + g_HotkeyPage * 10].id;   // 0x007f69f6
        goto L476715;
        }
        goto L4766a9;

    L4766a9:
        if (g_pBag2->IsActive() != 0) goto L476715; // 0x0049cdab
        ((EQ_Container*)it)->isOpen = 1;
        g_pBag2->Container = (EQ_Container*)it;
        g_pBag2->Activate(
            (int)(g_0x007f62fc.SlotsByAction)[idx + g_HotkeyPage * 10].id - 0x16);   // 0x007f69f6; 0x0043d728
        g_pBag2->InventorySlot =
            (g_0x007f62fc.SlotsByAction)[idx + g_HotkeyPage * 10].id;   // 0x007f69f6
    }

L476715:
    if (*(short*)((char*)&p1 + 4) > 0xd1) goto L4768c6;
    {
        int idx2 = (int)P2;
        short id;
        int it2;
        int k4 = (idx2 + g_HotkeyPage * 10) * 4;   // 0x007f69f6
        if (*((char*)(g_0x007f62fc.SlotsByAction) + k4) != 5) goto L4768c6;   // 0x007f6542
        id = *(short*)((char*)(g_0x007f62fc.SlotsByAction) + k4 + 2);   // 0x007f6542
        it2 = (int)g_pCharInfo->Inventory[(int)id];
        if (it2 == 0) goto L4768c6;
        if (((EQ_Item*)it2)->Type != 0) goto L4768c6;
        it2 = *(int*)((int)g_pCharInfo + (int)id * 4 + EQ_OFFSET(EQ_Character, Inventory));
        if (it2 == 0) goto L4768c6;
        DoDrinkEatPoison((EQ_Equipment*)((void*)(it2)), (EQ_Item*)it2, id); // 0x00485653
    }

L476780:
    if ((short)p1 == 0) {
    if (P2 < 0xc8) goto L476a70;
    if (P2 > 0xd1) goto L476bb0;
    if (g_0x00798628 != 0) {
        int k = (int)*(short*)((char*)&p1 + 4);
        char type = *((char*)(g_0x007f62fc.SlotsByAction) + (k + (g_0x007f62fc.SlotsByAction)[301].kind * 10) * 4);
        if (type == 0) goto Lend;           // -> 0x00476e5d epilogue
        g_CursorHotButtonType = type;   // 0x007f69f2
        { short* pid = (short*)((char*)(g_0x007f62fc.SlotsByAction) + (k + (g_0x007f62fc.SlotsByAction)[301].kind * 10) * 4 + 2); g_CursorHotButtonIndex = *pid; }   // 0x007f69f4
        g_pDisplay->CursorHasHotButton= 1;
        (g_0x007f62fc.SlotsByAction)[k + (g_0x007f62fc.SlotsByAction)[301].kind * 10].kind &= 0;   // 0x007f6542
        (g_0x007f62fc.SlotsByAction)[k + (g_0x007f62fc.SlotsByAction)[301].kind * 10].id &= 0;   // 0x007f6542
        ((char*)g_HotButtonDirtyByAction)[k + (g_0x007f62fc.SlotsByAction)[301].kind * 10] = 1;   // 0x007f6735
        goto Lend;                              // -> 0x00476e5d epilogue
    }

L476832:
    if (g_pDisplay->CursorHasHotButton!= 0) {
        int k = (int)*(short*)((char*)&p1 + 4);
        int k4 = (k + (g_0x007f62fc.SlotsByAction)[301].kind * 10) * 4;   // 0x007f6542
        char savedKind = *((char*)(g_0x007f62fc.SlotsByAction) + k4);
        short savedId = *(short*)((char*)(g_0x007f62fc.SlotsByAction) + k4 + 2);
        *((char*)(g_0x007f62fc.SlotsByAction) + k4) = (g_0x007f62fc.SlotsByAction)[300].kind;
        (g_0x007f62fc.SlotsByAction)[k + (g_0x007f62fc.SlotsByAction)[301].kind * 10].id = (g_0x007f62fc.SlotsByAction)[300].id;
        *((char*)(g_0x007f62fc.SlotsByAction) + 0x1f3 + k + (g_0x007f62fc.SlotsByAction)[301].kind * 10) = 1;
        (g_0x007f62fc.SlotsByAction)[300].kind = savedKind;   // 0x007f6542
        (g_0x007f62fc.SlotsByAction)[300].id = savedId;   // 0x007f6542
        if (savedKind == 0) g_pDisplay->CursorHasHotButton&= savedKind;
        goto L476c33;
    }
    goto L476bb6;
    }

L4768bb:
    if ((short)p1 != 1) goto L476ba5;
L4768c6a: L4768c6:
    if (P2 < 0xc8) goto L476a70;
    if (P2 > 0xd1) goto L476a70;
    char kind;
    {
        PBSlot* entry = &(g_0x007f62fc.SlotsByAction)[(int)P2 + g_HotkeyPage * 10];   // 0x007f69f6
        kind = entry->kind;
        if (kind == 2) {
            Deactivate();
            PickingCombatSkill = 1;
            short id2 = (short)*(signed char*)&(g_0x007f62fc.SlotsByAction)[(int)P2 + g_HotkeyPage * 10].id;   // 0x007f69f6
            LastActionCode |= (short)0xffff;
            PressedAction |= (short)0xffff;
            ReleasedAction |= (short)0xffff;
            PickSlot = id2;
            CurrentScreen = 2;
            goto L476a69;
        }
        if (kind == 3) {
            Deactivate();
            PickingAbilitySkill = 1;
            short id3 = (short)*(signed char*)&(g_0x007f62fc.SlotsByAction)[(int)P2 + g_HotkeyPage * 10].id;   // 0x007f69f6
            LastActionCode |= (short)0xffff;
            PressedAction |= (short)0xffff;
            ReleasedAction |= (short)0xffff;
            PickSlot = id3;
            CurrentScreen = 1;
            goto L476a69;
        }
        if (kind == 4) {
        g_EditHotButtonId = (g_0x007f62fc.SlotsByAction)[(int)P2 + g_HotkeyPage * 10].id;   // 0x007f67fa; 0x007f69f6
        if (g_EditHotButtonId < 0x78) {   // 0x007f67fa
        Deactivate();
        g_0x0079856c &= 0;
        {
            short v = *(short*)(((int)P2 + g_HotkeyPage * 10) * 4 + 0x7f6544);   // 0x007f69f6
            int n;
            g_EditHotButtonId = v;   // 0x007f67fa
            n = (int)v;
            memcpy(&g_EditSocial, &g_Socials[n / 12 * 12 + n % 12], sizeof(EQSOCIAL));  // 0x007F62E8; 0x005c6c50
        }
        g_SocialEditLine |= (signed char)0xff;   // 0x007f67fc
        Deactivate();
            LastActionCode |= (short)0xffff;
            PressedAction |= (short)0xffff;
            ReleasedAction |= (short)0xffff;
        CurrentScreen = 3;
        SocialEditOpen = 1;
        g_pEverQuest->TextIORedrawPending = 1;
        } else goto L476b17;
        } else goto L476b2a;
    }

L476a69:
    Activate();

L476a70:
    // 0x00476a70  spell-gem / hot-button cast dispatch
    if (M(0x98c3c) != 0) { M(0x98c38) = 0;
    if ((short)p1 == 1) {
    if (g_0x00798624 != 0) goto Lend;          // -> 0x00476e5d epilogue
    if (P2 < 0xd4) goto Lend;
    if (P2 > 0xdb) goto Lend;
    {
        int idx = (int)P2;
        short* ps = (short*)((int)g_pCharInfo + idx * 2 + (EQ_OFFSET(EQ_Character, SpellBook) + 300 * 2));
        if (*ps == -1) goto Lend;
        if (g_WaitingForServerAck != 0) goto Lend;
        g_WaitingForServerAck = 1;
        spellMsg.slot = idx - 0xd4;
        spellMsg.spell = (int)*ps;
        spellMsg.type = 2;
        send_message(&g_world, OP_MemorizeSpell, &spellMsg, sizeof(spellMsg), 1);   // 0x0054e51a
        goto Lend;                             // -> 0x00476e5d epilogue
    }
    } else goto L476c54;

    L476b17:
        ShowAltAbility((int)g_EditHotButtonId - 0x78); // 0x007f67fa; 0x004963cb
        goto L476a70;

    L476b2a:
        if (kind != 7) goto L476a70;
        if (g_0x00798624 != 0) goto L476a70;
        {
        short* pid = &(g_0x007f62fc.SlotsByAction)[(int)P2 + g_HotkeyPage * 10].id;   // 0x007f69f6
        if (g_pCharInfo->MemorizedSpell[(int)*pid] == -1) goto L476a70;
        if (g_WaitingForServerAck != 0) goto L476a70;
        g_WaitingForServerAck = 1;
        int id2 = (int)*pid;
        spellMsg.slot = id2;
        spellMsg.spell = (int)*(short*)((int)g_pCharInfo + id2 * 2 + EQ_OFFSET(EQ_Character, MemorizedSpell));
        spellMsg.type = 2;
        send_message(&g_world, OP_MemorizeSpell, &spellMsg, sizeof(spellMsg), 1);   // 0x0054e51a
        }

L476ba5:
    if ((short)p1 != 0) goto L476a70;
L476bb0:
L476bb6:
    if (*(short*)((char*)&p1 + 4) < 0xc8) goto L476a70;
    if (*(short*)((char*)&p1 + 4) <= 0xd1) {
    if (g_pDisplay->CursorHasHotButton!= 0) {
        (g_0x007f62fc.SlotsByAction)[(int)P2 + (g_0x007f62fc.SlotsByAction)[301].kind * 10].kind = (g_0x007f62fc.SlotsByAction)[300].kind;   // 0x007f6542
        (g_0x007f62fc.SlotsByAction)[(int)P2 + (g_0x007f62fc.SlotsByAction)[301].kind * 10].id = (g_0x007f62fc.SlotsByAction)[300].id;   // 0x007f6542
        *((char*)(g_0x007f62fc.SlotsByAction) + 0x1f3 + (int)P2 + (g_0x007f62fc.SlotsByAction)[301].kind * 10) = 1;   // 0x007f6542
        g_pDisplay->CursorHasHotButton&= 0;
        (g_0x007f62fc.SlotsByAction)[300].kind &= 0;   // 0x007f6542
        (g_0x007f62fc.SlotsByAction)[300].id |= (short)0xffff;   // 0x007f6542
L476c33:
        g_pEverQuest->saveCustom(); // 0x00548348
        goto Lend;                             // -> 0x00476e5d epilogue
    }

L476c43:
    doHotButton(p2, 1); // 0x00495861
    goto Lend;                                 // -> 0x00476e5d epilogue
    }
    goto L476a70;


L476c54:
    if ((short)p1 != 0) goto Lend;                    // -> 0x00476e5d epilogue
    if ((short)p2 < 0xd4) goto L476d74;
    if ((short)p2 > 0xdb) goto L476d74;
    if (g_0x00798628 != 0) {
        g_CursorHotButtonType = 7;   // 0x007f69f2
        g_CursorHotButtonIndex = (short)(p2 - 0xd4);   // 0x007f69f4
        g_pDisplay->CursorHasHotButton= 1;
        goto Lend;                             // -> 0x00476e5d epilogue
    }
    {
        int idx = (int)P2;
        short entry;
        if (M(idx * 4 + 0xac8) == 0 && g_pSelf->ActorInfo->CastingSpellId == -1) {
            entry = *(short*)((int)g_pCharInfo + idx * 2 + (EQ_OFFSET(EQ_Character, SpellBook) + 300 * 2));
            if (entry == -1) goto Lend;
            if (CursorObject != 0) goto Lend;
            if (g_WaitingForServerAck != 0) goto Lend;
            if (g_WaitingForNPC != 0) goto Lend;
            if ((g_pCharInfo->*(char (EQ_Character::*)(char, short, int, int))&EQ_Character::CastSpell)((char)(p2 + 0x2c), entry, 0, -1) == 0)   // 0x004c483b (re-typed: the caller's types kept)
                goto Lend;
            {
                int* q = SpellGemState;
                int n = 8;
                do {
                    if (*q == 0) *q = 1;
                    q[8] = 0;   // = SpellGemRecastReady[i]; raw on purpose (EQ_Main check 2, measured): SpellGemState[i] / SpellGemRecastReady[i] and two int* walkers each compile to other bytes
                    q = q + 1;
                    n = n - 1;
                } while (n != 0);
            }
            goto Lend;                             // -> 0x00476e5d epilogue
        }
    }

L476d2b:
    if ((this->*ub.m)() != 0) {
        g_pCharInfo->StopSpellCast2(0); // 0x004cb4e8
        goto Lend;                             // -> 0x00476e5d epilogue
    }
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_SPELL_NOT_RECOVERED, 0), 0x108, 1); // 0x007f9490; 0x00550efe
    goto L_B2;                                 // -> 0x00472d89 FUTURE
L_A2:
    goto Lend;
L_B2:
    goto Lend;
L_x174:
    goto Lrest;

    } else M(0x98c38) = 0;
    goto L476d67;

L475eff:
    // 0x00475eff  hotkey-assign mode (m_e88 == 1)
    if (CurrentScreen == 1) {
    if ((short)p1 == 0) {
    if (g_0x00798628 != 0) {
        if ((short)p2 >= 0xf0 && (short)p2 <= 0xf5) {
            g_CursorHotButtonType = 3;   // 0x007f69f2
            g_CursorHotButtonIndex = (short)(p2 - 0xf0);   // 0x007f69f4
            g_pDisplay->CursorHasHotButton= 1;
            goto Lend;                         // -> 0x00476e5d epilogue
        }
    }
    {
        int k;
        k = (int)P2;
        if (k == 0xe3) goto L4764ef;
        if (k == 0xe4) goto L4764b1;
        if (k == 0xe5) goto L476117;
        if (k > 0xef) {
            if (k > 0xf5) {
                if (k != 0x163) goto L475fde;
                PickingAbilitySkill = 0;
                goto L47602c;
            }
            if (g_0x007d008c[k] == -1) {   // g_AbilityList[k - 0xf0] (the label at the declaration says why it is read this way)
                Deactivate();
                PickingAbilitySkill = 1;
                PickSlot = (short)(p2 - 0xf0);
            L475fb2:
                CurrentScreen = 1;
            L475fb9:
                Activate();
                goto Lend;
            }
            g_pCharInfo->UseSkill((char)g_0x007d008c[k], // 0x004bdf2f; g_AbilityList[k - 0xf0]
                                                  g_pTarget);
            goto Lend;                         // -> 0x00476e5d epilogue
        }
    L475fde:
        if (PickingAbilitySkill == 0) goto L475dbb;
        if (P2 < 0x145) goto L475dbb;
        if (P2 > 0x162) goto L475dbb;
        PickingAbilitySkill = 0;
        g_AbilityList[(int)PickSlot] = M16(k * 2 + 0x63a64);
        g_pEverQuest->saveCustom(); // 0x00548348
    L47602c:
        Deactivate();
        CurrentScreen = 1;
        Activate();
        goto Lend;
    }
    }

L476038:
    if ((short)p1 != 1) goto L475dbb;
    if (P2 < 0xf0) goto L475dbb;
    if (P2 > 0xf5) goto L475dbb;
    Deactivate();
    PickingAbilitySkill = 1;
    CurrentScreen = 1;
    PickSlot = (short)(p2 - 0xf0);
    goto L476470;
    } else goto L476087;

L476087:
    // 0x00476087  social/combat-hotkey assign mode (m_e88 == 2)
    if (CurrentScreen == 2) {
    if ((short)p1 == 0) {
    if (g_0x00798628 != 0) {
        if ((short)p2 == 0xf6 || (short)p2 == 0xf7) {
            g_CursorHotButtonType = 1;   // 0x007f69f2
            g_CursorHotButtonIndex = (short)(p2 - 0xf6);   // 0x007f69f4
            g_pDisplay->CursorHasHotButton= 1;
            goto Lend;                         // -> 0x00476e5d epilogue
        }
        if ((short)p2 < 0xf8 || (short)p2 > 0xfb) goto Lj48k;   // rA j48f: f8..fb failure as an explicit goto to the k-block join
        {
            g_CursorHotButtonType = 2;   // 0x007f69f2
            g_CursorHotButtonIndex = (short)(p2 - 0xf8);   // 0x007f69f4
            g_pDisplay->CursorHasHotButton= 1;
            goto Lend;                         // -> 0x00476e5d epilogue
        }
    }
Lj48k:
    {
        int k;
        k = (int)P2;
        if (k <= 0xf6) {
            if (k != 0xf6) {
                switch (k) {
                case 0xe3: goto L475d8f_s2;   // rB k25e: switch-2 own copy (B src 1462 L_s2e3)
                case 0xe4: goto L4764b1;
                case 0xe5:
                L476117:
                    Deactivate();
                    CurrentScreen = 3;
                    goto L4764bf;
                }
                goto L4761eb;
            }
            ExecuteCmd(8, 1, 0);   // 0x0054050c
            goto L4761eb;
        }
        if (k != 0xf7) {
        if (k <= 0xf7) goto L4761eb;
        if (k > 0xfb) {
            if (k != 0x163) goto L4761eb;
            Deactivate();
            PickingCombatSkill &= 0;
            goto L476287;
        }
            if (g_0x007d0074[k] == -1) {   // g_DoAbilityList[k - 0xf8] (the label at the declaration says why it is read this way)
                Deactivate();
                PickingCombatSkill = 1;
                PickSlot = (short)(p2 - 0xf8);
                CurrentScreen = 2;
                Activate();
                { if (k == 0x1a9) goto L4761eb; goto L4761eb; }
            }
            g_pCharInfo->UseSkill((char)g_0x007d0074[k], // 0x004bdf2f; g_DoAbilityList[k - 0xf8]
                                                  g_pTarget);
            goto L4761eb;
        }
        goto Lf7;
    Lf7:
        if (g_PrimaryAttackReady != 0) {   // 0x007cd844
            g_PrimaryAttackReady &= 0;   // 0x007cd844
            g_pSelf->DoAttack(0xb, 0, g_pTarget); // 0x0050a0f8
        }
    L4761eb:
        if (PickingCombatSkill == 0) goto L475dbb;
        if (P2 < 0x145) goto L475dbb;
        if (P2 > 0x162) goto L475dbb;
        PickingCombatSkill &= 0;
        g_DoAbilityList[(int)PickSlot] = M16(k * 2 + 0x63a64);
        g_pEverQuest->saveCustom(); // 0x00548348
        Deactivate();
        goto L476287;
    }
    }

L476244:
    if ((short)p1 != 1) goto L475dbb;
    if (P2 < 0xf8) goto L475dbb;
    if (P2 > 0xfb) goto L475dbb;
    Deactivate();
    PickingCombatSkill = 1;
    PickSlot = (short)(p2 - 0xf8);
L476287:
    CurrentScreen = 2;
    Activate();
    goto Lend;                                 // -> 0x00476e5d epilogue
    } else goto L476293;

L476293:
    // 0x00476293  spell-book / spell-gem assign mode (m_e88 == 3)
    if (CurrentScreen == 3) {
    if ((short)p1 != 0) goto L476549;
    if (g_0x00798628 != 0) {
        if ((short)p2 >= 0x39 && (short)p2 <= 0x44) {
            g_CursorHotButtonType = 4;   // 0x007f69f2
            g_CursorHotButtonIndex = (short)(p2 + (short)g_SocialPage * 12 - 0x39);   // 0x007f67f9; 0x007f69f4
            g_pDisplay->CursorHasHotButton= 1;
            goto Lend;                         // -> 0x00476e5d epilogue
        }
    }
    {
        int k; int n;
        k = (int)P2;
        switch (k) {
        case 0xe5:
            Unknown5F2E0 = 0;
            g_SocialEditLine |= (signed char)0xff;   // 0x007f67fc
            SocialEditOpen = 0;
            goto L4764b1;
        case 0xe4:
            Unknown5F2E0 = 0;
            g_SocialEditLine |= (signed char)0xff;   // 0x007f67fc
            SocialEditOpen = 0;
            goto L4764ef;
        case 0xe3: goto L4764ff;   // rB k25e (B src 1649)
        case 0x4f: goto L476517;
        case 0x4e: goto L476536;
        case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e:
        case 0x3f: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
            goto L47639f;
        case 0x45: goto L47637a;
        case 0x46: goto L47635b;
        case 0x47: case 0x48: case 0x49: case 0x4a: case 0x4b:
            goto L476333;
        case 0x4c:
            Unknown5F2E0 = 0;
            g_SocialEditLine |= (signed char)0xff;   // 0x007f67fc
            SocialEditOpen = 0;
            goto L476443;
        case 0x4d: goto L4763ca;
        default: goto L475dbb;
        }
    L476333:
            g_0x00809434 = 0;
            g_0x00809438 = 0;
            g_SocialEditLine = (signed char)(p2 - 0x47);   // 0x007f67fc
            strcpy(g_EditSocial.Line[0] + (int)g_SocialEditLine * 0x100, g_0x0062ffe0);  // 0x007F62F8; 0x007f67fc; 0x005c63c0
            goto L475dbb;
    L47635b:
            g_EditSocial.Color = g_EditSocial.Color + 1;   // 0x007f67f8
            if (g_EditSocial.Color > 0x13) g_EditSocial.Color &= 0;   // 0x007f67f8
            goto L475dbb;
    L47637a:
            g_SocialEditLine = 5;   // 0x007f67fc
            g_0x00809434 = 0;
            g_0x00809438 = 0;
            strcpy(g_EditSocial.Name, g_0x0062ffe0);  // 0x007F62E8; 0x005c63c0
            goto L475dbb;
    L47639f:
            if (g_CurrentSocial != -1) goto L475dbb;   // 0x00605438
            g_CurrentSocial = (k + (int)g_SocialPage * 12) * 8 - 0x1c8;   // 0x00605438; 0x007f67f9
            goto L475dbb;
    L4763ca:
            n = (int)g_EditHotButtonId;   // 0x007f67fa
            memcpy(&g_Socials[n / 12 * 12 + n % 12], &g_EditSocial, sizeof(EQSOCIAL));  // 0x007F62E8; 0x005c6c50
            n = (int)g_EditHotButtonId;   // 0x007f67fa
            g_SocialDirty[n / 12][n % 12] = 1;
            Unknown5F2E0 &= 0;
            SocialEditOpen &= 0;
            g_SocialEditLine |= (signed char)0xff;   // 0x007f67fc
            g_pEverQuest->saveCustom(); // 0x00548348
L476443:
    Deactivate();
    LastActionCode |= (short)0xffff;
    PressedAction |= (short)0xffff;
    ReleasedAction |= (short)0xffff;
    CurrentScreen = 3;
    g_0x0079856c = 1;
L476470:
    Activate();
    goto L475dbb;
    }


L4764ef:
    Deactivate();
    CurrentScreen = 2;
    LastActionCode |= (short)0xffff; PressedAction |= (short)0xffff; ReleasedAction |= (short)0xffff; Activate(); goto Lend;

L475d8f:
    Deactivate(); CurrentScreen = 1; LastActionCode |= (short)0xffff; PressedAction |= (short)0xffff; ReleasedAction |= (short)0xffff; Activate(); goto Lend;
L4764ff:   // 0x4764ff (switch-3 case 0xe3)
    Unknown5F2E0 = 0;
    g_SocialEditLine |= (signed char)0xff;   // 0x007f67fc
    SocialEditOpen = 0;
    Deactivate(); CurrentScreen = 1; LastActionCode |= (short)0xffff; PressedAction |= (short)0xffff; ReleasedAction |= (short)0xffff; Activate(); goto Lend;
L475d8f_s2:
    Deactivate(); CurrentScreen = 1; LastActionCode |= (short)0xffff; PressedAction |= (short)0xffff; ReleasedAction |= (short)0xffff; Activate(); goto Lend;
L4764b1:
    Deactivate();
    CurrentScreen &= 0;
L4764bf:
    LastActionCode |= (short)0xffff;
    PressedAction |= (short)0xffff;
    ReleasedAction |= (short)0xffff;
    Activate();
    goto Lend;

L476517:
    g_SocialPage = g_SocialPage + 1;   // 0x007f67f9
    if (g_SocialPage > 9) g_SocialPage &= 0;   // 0x007f67f9
    goto L475dbb;

L476536:
    g_SocialPage = g_SocialPage - 1;   // 0x007f67f9
    if (g_SocialPage >= 0) goto L475dbb;   // 0x007f67f9
    g_SocialPage = 9;   // 0x007f67f9

L476549:
    if ((short)p1 != 1) goto L475dbb;
    if (P2 < 0x39) goto L475dbb;
    if (P2 > 0x44) goto L475dbb;
    {
        short v;
        int n;
        g_0x0079856c &= 0;
        g_pEverQuest->TextIORedrawPending = 1;
        v = (short)(p2 + (short)g_SocialPage * 12 - 0x39);   // 0x007f67f9
        g_EditHotButtonId = v;   // 0x007f67fa
        n = (int)v;
        memcpy(&g_EditSocial, &g_Socials[n / 12 * 12 + n % 12], sizeof(EQSOCIAL));  // 0x007F62E8; 0x005c6c50
    }
    g_SocialEditLine |= (signed char)0xff;   // 0x007f67fc
    Deactivate();
    LastActionCode |= (short)0xffff;
    PressedAction |= (short)0xffff;
    ReleasedAction |= (short)0xffff;
    CurrentScreen = 3;
    SocialEditOpen = 1;
    Activate();
    goto Lend;                                 // -> 0x00476e5d epilogue
    } else goto L475dbb;


L476d67:
    if ((short)p1 != 0) goto Lend;                    // -> 0x00476e5d epilogue
L476d74:
    {
        int k = (int)P2;
        switch (k) {
        case 0xd2: goto L476e40;
        case 0xd3: goto L476e1a;
        case 0xfc: goto L476df8;
        case 0xfe: case 0xff: case 0x100: case 0x101: case 0x102: break;
        default: goto Lend;
        }
        if (M(0x98bfc) == 0) { M(0x98bf8) = 0; goto Lend; }
        M(0x98bf8) = 0;
        {
            int n = k - 0xfe;
            if ((g_0x007912a8.v)[n * 64] == 0) goto Lend;   // g_GroupNames[n][0] (the label at the view says why it is read this way)
            if (g_GroupMembers[n] != 0) g_pTarget = g_GroupMembers[n];
            g_pSelf->ActorInfo->GroupIndex = n;
        }
        goto Lend;                             // -> 0x00476e5d epilogue
    }

L476df8:
    if (g_pSelf == 0) goto Lend;
    if (M(0x98bdc) == 0) { M(0x98bd8) = 0; goto Lend; }
    M(0x98bd8) = 0;
    g_pTarget = (EQPlayer*)(int)g_pSelf;
    goto Lend;                                 // -> 0x00476e5d epilogue

L476e1a:
    if (M(0x98c5c) == 0) { M(0x98c58) = 0; goto Lend; }
    M(0x98c58) = 0;
    g_HotkeyPage = g_HotkeyPage + 1;   // 0x007f69f6
    if (g_HotkeyPage > 9) g_HotkeyPage &= 0;   // 0x007f69f6
    goto Lend;                                 // -> 0x00476e5d epilogue

L476e40:
    if (M(0x98c5c) == 0) { M(0x98c58) = 0; goto Lend; }
    M(0x98c58) = 0;
    g_HotkeyPage = g_HotkeyPage - 1;   // 0x007f69f6
    if (g_HotkeyPage >= 0) goto Lend;   // 0x007f69f6
    g_HotkeyPage = 9;   // 0x007f69f6
    goto Lend;


L47233b_t:
    g_pItemData->Activate();
    goto Lend;

Lend:
    return;
}

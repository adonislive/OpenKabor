#include "EQ_Main4.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x0079875c[];   // container of the data around 0x0079875c
extern "C" unsigned char g_0x0079977c[];   // container of the data around 0x0079977c
extern "C" unsigned char g_0x007989c0[];   // container of the data around 0x007989c0
extern "C" unsigned char g_0x00799750[];   // container of the data around 0x00799750
extern "C" unsigned char g_0x0079974c[];   // container of the data around 0x0079974c
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x00799754[];   // container of the data around 0x00799754
extern "C" unsigned char g_0x00798614[];   // container of the data around 0x00798614
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
#include <string.h>  // strcpy, strlen (the real C runtime header)
extern int g_0x007985e0; // best guess: g_displayWidth_or_g_cooldownSyncTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007985e4; // best guess: g_displayHeight_or_g_globalCooldownEnd; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007985f4; // best guess: g_playerCustomStateFlags; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007985f8; // best guess: g_playerStatusTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007985fc; // best guess: JumpingValue; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798600; // best guess: AutoRunBoolean_Numlock; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798604; // best guess: g_poisonEffectTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798608; // best guess: g_activePoisonEffect; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x0079860c; // best guess: g_lastServerMessageID; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798610; // best guess: g_lastClientMessageID; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798628; // best guess: g_leftClickProcessed; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798630; // best guess: EQ_MOUSE_TIMER_LEFT_CLICK; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x0079867c; // best guess: g_movementStateFlags; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x0079868c; // best guess: g_movementSpeedBase_or_defaultUpdateInterval; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798694; // best guess: g_keyBindForward; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798698; // best guess: g_keyBindBackward; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x0079869c; // best guess: g_keyBindTurnLeft; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007986a0; // best guess: g_keyBindTurnRight; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007986a4; // best guess: g_keyBindJump; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007986a8; // best guess: g_keyBindSpecialAction; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007986b0; // best guess: g_maxHotbarButtons; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798730; // best guess: g_currentZoneTime_or_globalTimerTick; C++ kept: first declaration, ahead of the extern "C" list below
extern "C" int g_0x00798738; // best guess: CampingInProgress; now C, as the extern "C" list below (the C name 0x00530829 defines -- SH)
extern int g_0x0079873c; // best guess: g_campingTimeRemaining; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x0079874c; // the next free switch id (EQSwitch's ctor raises it); C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798750; // best guess: g_campingTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798754; // best guess: g_autoAfkTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798758; // best guess: g_worldUpdateTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798764; // best guess: g_animationTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798768; // best guess: g_lastHidingPositionX; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x0079876c; // best guess: g_lastHidingPositionY; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798770; // best guess: g_lastHidingPositionZ; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798774; // best guess: g_environmentTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798778; // best guess: g_weatherTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x0079877c; // best guess: g_particleEffectsTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007989c4; // best guess: g_trackingAccuracy; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007989d8; // best guess: g_everquestDisplayMode; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007989dc; // best guess: g_trackingFlags; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007989e4; // best guess: g_trackingUpdateTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007989e8; // best guess: g_trackingTimeout; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007989ec; // best guess: g_lastTrackingUpdateTime; C++ kept: first declaration, ahead of the extern "C" list below
extern short g_0x007989f4; // best guess: g_trackingTargetStatus; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x007989f8; // best guess: g_additionalTrackingData; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798a1c; // best guess: g_performanceLevel; C++ kept: first declaration, ahead of the extern "C" list below
extern short g_0x00798a20; // best guess: g_selectedSpellGem; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798ab4; // best guess: g_resourceCount; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798ab8; // best guess: g_resourceCapacity; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798abc; // best guess: g_resourceFlags; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00798ac0; // best guess: g_resourceLastID; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00799734; // best guess: g_gameStateTimer; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00799738; // best guess: KeyMods; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x0079973c; // best guess: CTRLisPressed; C++ kept: first declaration, ahead of the extern "C" list below
extern int g_0x00799740; // best guess: ALTisPressed; C++ kept: first declaration, ahead of the extern "C" list below
extern float g_0x00799780; // best guess: strafe_speed
extern int g_0x007cf1e4; // best guess: g_clientVersion; C++ kept: first declaration, ahead of the extern "C" list below
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
extern int g_0x007f95bc; // best guess: CampToDesktopBoolean; C++ kept: first declaration, ahead of the extern "C" list below
// 0x0053d2c4 CEverQuest_EnterZone  member function, ECX=this; Mac, PPC EnterZone(HWND__*)
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(HWND__* hWnd, const char* str);
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

// ---- pointer-base globals ----
extern "C" int g_0x007989d4; extern int g_0x0079862c; extern int g_0x00798624;  // g_0x00798624 was extern "C" (g_0x0079862c was extern "C")
#include "EQ_Main.h"
#include "EQMisc.h"   // g_WaitingForNPC; g_bNewUI; _EverQuestinfo, g_EverQuestinfo
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World struct (send_message target)

// ---- dword globals ----
extern "C" int g_0x00798000[0x700];   // kept on purpose (measured): the writes below reach six separate globals through 0x00798000 as one int array; written through each global's own symbol, this function's code changes (the stores reorder)
extern "C" int g_0x00798708,
    g_0x00798730, g_0x00799734, g_0x007989e4, g_0x007989e8, g_0x007989ec,
    g_0x007989f8, g_0x00798a1c, g_0x00799740, g_0x0079860c, g_0x00798610, g_0x0079874c,
    g_0x0079867c, g_0x007989dc, g_0x00798764, g_0x00798768, g_0x0079876c, g_0x00798770,
    g_0x00798774, g_0x00798778, g_0x0079877c, g_CampStartTime, g_CampingInProgress, g_0x007f95bc,   // 0x0079873c; 0x00798738
    g_0x00798750, g_0x00798754, g_0x00798758, g_0x007989c4, g_0x00799738, g_0x0079973c,
    g_0x007985e0, g_0x007985e4, g_0x0079868c, g_0x00798600, g_0x00798608, g_0x00798604,
    g_0x00798694, g_0x007cf1e4, g_0x007986a0, g_0x00798698, g_0x0079869c, g_0x007986a4,
    g_0x007986a8, g_0x007989d8, g_LimboPlat, g_LimboGold, g_LimboSilver,   // 0x00798ab4; 0x00798ab8; 0x00798abc
    g_LimboCopper, g_0x007985f4, g_0x007985f8, g_0x007985fc, g_0x007986b0, g_0x00798628,   // 0x00798ac0
    g_0x00798630, g_0x007f94d8, g_0x007f94d4,
    g_WaitingForNPC, g_WaitingForServerAck, passed_tutorial;

// ---- word globals ----
extern "C" short g_0x007989f4, g_0x00798a20, g_0x00799788;   // 0x007989e2

// ---- byte globals ----
extern "C" char g_0x00798780, g_0x0079856c, g_0x00799774, g_0x00798ac4, g_0x00798570, g_0x00798560;   // 0x007989e0
extern "C" unsigned char g_0x008092d8;   // g_bNewUI

// ---- float global ----

// ---- functions ----
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
void __cdecl ResetKeys();   // definer's C++ declaration; 0x0055889b
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" int  __cdecl send_message(int, int, const char*, int, int); // 0x0054e51a; send_message


#include "CEverQuest.h"

#include "EQWorldData.h"
extern "C" char g_0x007989fc[];   // 0x007989fc, its own symbol
extern "C" char strings_InitWorldDone[];   // 0x00612e1c (the block; uses below at offsets into it)
extern char g_0x00798784[];   // 0x00798784
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
void CEverQuest::EnterZone(HWND__* hwnd)   // 0x0053d2c4
{
    int zero;
    int flag;
    char zoneName[0x14];
    int* memPtr;
    short slotIndex;
    int tv;
    void** dmemPtr;
    int zoneId_00;
    int characterZoneId;
    int flag_cnt;
    int flag_one;

    EQTRACE(1, (int)(strings_InitWorldDone + 964));   // 0x00402314; 0x006131e0
    SetWindowTextA(hwnd, strings_InitWorldDone + 944);   // 0x006131cc

    zero = 0;
    memset(&g_0x00798000[0xD813], 0, 0x400);   // 0x007ce04c (1024 bytes)
    g_0x00798000[0x189] = zero;   // 0x00798624
    g_0x00798000[0x18B] = zero;   // 0x0079862c
    g_0x00798000[0x275] = zero;   // 0x007989d4
    ((short*)g_0x00798000)[0xBBE] = (short)zero;   // 0x0079977c
    ((short*)g_0x00798000)[0xBBF] = (short)zero;   // 0x0079977e

    if (g_pEQMain != (EQ_Main*)zero) {
        slotIndex = 0;
        do {
            g_pEQMain->TradeMyItems[slotIndex] = (EQ_Item*)zero;
            g_pEQMain->TradeTargetItems[slotIndex] = (EQ_Item*)zero;
            if (slotIndex < 4) {
                g_pEQMain->TradeMyMoney[slotIndex] = zero;
                g_pEQMain->TradeTargetMoney[slotIndex] = zero;
            }
            slotIndex++;
        } while (slotIndex < 8);
    }

    memPtr = &g_0x00798708;
    tv = 10;
    do {
        memPtr[-10] = 0;   // 0x007986E0 + 4*i: kept on purpose (measured): the loop clears two separate 10-int globals, 0x007986E0 and 0x00798708, through one pointer; written with 0x007986E0's own symbol (a second pointer, or an index) this function's code grows 3 bytes
        *memPtr = 0;   // 0x00798708 + 4*i
        memPtr++;
    } while (--tv != 0);

    flag = -1;
    g_0x00798730 = 0;
    g_0x00799734 = 0;
    (*(char*)((unsigned char*)&g_0x007989e0 + 0x0)) = 0;   // 0x007989e0, left by address on purpose: only cleared here; nothing in our code reads it, so it has no name
    g_SkillInUse = (short)flag;   // 0x007989e2
    g_0x007989e4 = 0;
    g_0x007989e8 = 0;
    g_0x007989ec = 0;
    g_pTrackingHiddenTarget = 0;
    g_0x007989f4 = 0;
    g_0x007989f8 = 0;
    strcpy((char*)g_0x007989fc, g_0x0062ffe0);  // 0x005c63c0; 0x0062ffe0; 0x007989fc
    g_0x00798a1c = 0;
    g_0x00798a20 = (short)flag;
    ResetKeys();   // 0x0055889b

    g_0x00799740 = 0;
    g_0x0079860c = flag;
    g_0x00798610 = flag;
    is_left_mouse_down = 0;   // 0x00798614
    is_right_mouse_down = 0;   // 0x00798615
    is_left_mouse_down_from_dinput = 0;   // 0x00798617
    is_right_mouse_down_from_dinput = 0;   // 0x00798616
    g_0x0079874c = 0;
    g_DuelTarget = 0;
    g_DuelChallenger = 0;
    g_0x0079867c = 0;
    g_InDuel = 0;
    g_0x007989dc = 0;
    g_0x007989d4 = 0;
    g_ZoneServer = 0;   // 0x00799776
    g_0x00798780 = 0;
    (*(short*)((unsigned char*)&g_0x0079875c + 0x2)) = 0;   // 0x0079875e, left by address on purpose: only written, never read in our code, so it has no name
    g_0x0079856c = 1;
    g_0x00798764 = 0;
    g_0x00798768 = 0;
    g_0x0079876c = 0;
    g_0x00798770 = 0;
    g_0x00798774 = 0;
    g_0x00798778 = 0;
    g_0x0079877c = 0;
    is_right_mouse_look_down = 0;   // 0x007985ea
    g_0x00799788 = 0;
    g_CampStartTime = 0;   // 0x0079873c
    g_CampingInProgress = 0;   // 0x00798738
    g_0x007f95bc = 0;
    g_0x00798750 = 0;
    g_0x00798754 = 0;
    g_0x00798758 = 0;
    g_0x007989c4 = 0;
    (*(short*)((unsigned char*)&g_0x007989c0 + 0x2)) = 0;   // 0x007989c2, left by address on purpose: only cleared here; nothing in our code reads it, so it has no name
    g_0x00799738 = 0;
    g_0x0079973c = 0;
    g_EverQuestinfo.SetAutoAttack(0);

    strafe_speed = 0.0f;   // 0x00799780
    g_0x007985e0 = 0;
    g_0x007985e4 = 0;
    strafe_direction = 0;   // 0x007985eb
    g_PitchUpSpeed = 0;   // 0x0079974c
    g_PitchDownSpeed = 0;   // 0x0079974e
    (*(short*)((unsigned char*)&g_0x00799750 + 0x0)) = 0;   // 0x00799750, left by address on purpose: only cleared, never read in our code, so it has no name
    (*(short*)((unsigned char*)&g_0x00799750 + 0x2)) = 0;   // 0x00799752, left by address on purpose: only cleared, never read in our code, so it has no name
    g_TurnLeftSpeed = 0;   // 0x00799754
    g_TurnRightSpeed = 0;   // 0x00799756
    (*(short*)((unsigned char*)&g_0x0079977c + 0x0)) = 0;   // 0x0079977c, left by address on purpose: only cleared, never read in our code, so it has no name
    (*(short*)((unsigned char*)&g_0x0079977c + 0x2)) = 0;   // 0x0079977e, left by address on purpose: only cleared, never read in our code, so it has no name
    g_ControlledPositionChanged = 0;   // 0x00799774
    g_SelfPositionChanged = 0;   // 0x00799775
    g_0x00798ac4 = 0;
    g_MouseForward = 0;   // 0x00798570
    g_0x0079868c = 0x96;
    g_0x00798600 = 0;
    g_0x00798608 = 0;
    g_0x00798604 = 0;
    g_0x00798694 = 0x4b;
    g_0x007cf1e4 = 0;
    g_0x007986a0 = 0x52;
    g_0x00798698 = 0x26;
    g_0x0079869c = 0x26;
    g_0x007986a4 = 0x37;
    g_0x007986a8 = 0xa4;
    g_0x007989d8 = 0;

    dmemPtr = (void**)g_LimboItems;
    flag_cnt = 0x24;
    do {
        if (*dmemPtr != 0) {
            ::operator delete(*dmemPtr);  // 0x005c63b3
            *dmemPtr = 0;
        }
        dmemPtr++;
    } while (--flag_cnt != 0);

    memset((void*)&g_0x00798ab4, 0, 16);   // 0x00798ab4

    flag_one = 1;
    g_0x007985f4 = 0;
    g_0x007985f8 = 0;
    g_0x007985fc = 0;
    g_0x007986b0 = 0xb;
    g_0x00798624 = 0;
    g_0x0079862c = 0;
    g_0x00798628 = 0;
    g_0x00798630 = 0;
    zoneId_00 = flag_one;
    g_pTradeTarget = 0;
    g_pTarget = 0;
    g_0x007f94d8 = 0;
    g_0x007f94d4 = 0;
    g_pMerchant = 0;
    g_pBanker = 0;
    g_pCorpse = 0;
    g_pGMSpawn = 0;

    if (g_pCharInfo != 0 &&
        (characterZoneId = g_pCharInfo->ZoneId) != 0) {
        zoneId_00 = characterZoneId;
        g_pEQWorldData->GetZoneNameFromIndex(characterZoneId, zoneName); // 0x00523f73
        strcpy((g_0x00798784 + 64), zoneName);  // 0x005c63c0; 0x007987c4
        strcpy(g_0x00798784, zoneName);  // 0x005c63c0; 0x00798784
    }
    fdebug(strings_InitWorldDone + 904);   // 0x00564b10; 0x006131a4
    g_pDisplay->StartWorldDisplay(zoneId_00, flag_one); // 0x004a849e
    if (g_pDisplay->LastResult == 1) {
        fdebug(strings_InitWorldDone + 856, (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x5676);   // 0x00564b10; 0x00613174; 0x00612ae0
        AbortRequested = flag_one;
    } else {
        if (passed_solo == 0 && passed_tutorial == 0) {
            fdebug(strings_InitWorldDone + 824);   // 0x00564b10; 0x00613154
            const char* inputString = (const char*)(g_pSelf->Name);
            int len = strlen(inputString);  // 0x005c69d0
            send_message((int)&g_world, OP_ReqNewZone, inputString, len + 1, flag_one);   // 0x0054e51a
        }
        g_Cameras[5].zoom = 11.0f;   // 0x00799714, 0x41300000
        g_Cameras[5].heading = 500.0f;   // 0x00799718, 0x43FA0000
        g_Cameras[5].height = -1.0f;   // 0x0079971c, 0xBF800000
        g_Cameras[5].autoHeading = 0.001f;   // 0x00799720, 0x3A83126F
        g_Cameras[5].pitch = -7.999f;   // 0x00799724, 0xC0FFF7CF
        g_Cameras[5].viewAngle = 90.0f;   // 0x00799728, 0x42B40000
        fdebug(strings_InitWorldDone + 796);   // 0x00564b10; 0x00613138
        ResetVisionRGBs();   // 0x00526333
        fdebug(strings_InitWorldDone + 768);   // 0x00564b10; 0x0061311c
        if (g_bNewUI != 0) {
            g_pMerchant = 0;
            g_pBanker = 0;
            g_pCorpse = 0;
            g_pGMSpawn = 0;
            g_WaitingForNPC = 0;
            g_WaitingForServerAck = 0;
            fdebug(strings_InitWorldDone + 736);   // 0x00564b10; 0x006130fc
            goto trailing;
        }
        if (g_pMain4 == 0) {
            fdebug(strings_InitWorldDone + 700);   // 0x00564b10; 0x006130d8
            g_pMain4 = new EQ_Main4;
            if (g_pMain4 == 0) {
                fdebug(strings_InitWorldDone + 628);   // 0x00564b10; 0x00613090
                AbortRequested = flag_one;
                goto done;
            }
        }
        if (g_pEQMain != 0) {
            g_pEQMain->LootOpen = 0;
            g_pEQMain->TradeOpen = 0;
            g_pEQMain->MerchantOpen = 0;
            g_pEQMain->InspectActive = 0;
            g_pEQMain->MenuPage = 0;
            g_pEQMain->BankOpen = 0;
            g_pEQMain->TrackSelectionOpen = 0;
            g_pEQMain->SkillsSubScreen = 0;
            g_pEQMain->Deactivate();   // vtable slot 2
            g_pEQMain->CurrentScreen = 0;
            g_pEQMain->ReturnScreen = 0;
            g_pEQMain->PreviousScreen = 0;
            g_pEQMain->Activate();   // vtable slot 1
            g_pEQMain->NeedsRedraw = flag_one;
        }
        g_pMerchant = 0;
        g_pBanker = 0;
        g_pCorpse = 0;
        g_pGMSpawn = 0;
        g_WaitingForNPC = 0;
        g_WaitingForServerAck = 0;
        fdebug(strings_InitWorldDone + 736);   // 0x00564b10; 0x006130fc
        this->DrawOverlays();   // 0x0054556f
trailing:
        fdebug(strings_InitWorldDone + 596);   // 0x00564b10; 0x00613070
        fdebug(strings_InitWorldDone + 572);   // 0x00564b10; 0x00613058
    }
done:;
}

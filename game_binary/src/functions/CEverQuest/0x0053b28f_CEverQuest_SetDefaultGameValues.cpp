#include "EQ_Main.h"
#include "EQPlayer.h"
extern "C" unsigned char g_0x0079875c[];   // container of the data around 0x0079875c
extern "C" unsigned char g_0x0079977c[];   // container of the data around 0x0079977c
extern "C" unsigned char g_0x007989c0[];   // container of the data around 0x007989c0
extern "C" unsigned char g_0x00799750[];   // container of the data around 0x00799750
extern "C" unsigned char g_0x007ce458[];   // container of the data around 0x007ce458
extern "C" unsigned char g_0x0079974c[];   // container of the data around 0x0079974c
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x00799754[];   // container of the data around 0x00799754
extern "C" unsigned char g_0x007ce44c[];   // container of the data around 0x007ce44c
extern "C" unsigned char g_0x00798614[];   // container of the data around 0x00798614
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
// 0x0053b28f CEverQuest::SetDefaultGameValues
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
extern "C" {
    extern int g_0x007d0258;
    extern int g_0x007989d4;
    extern char g_0x00798780;
    extern char g_0x0079856c;
    extern short g_0x00799788;
    extern char g_0x00799774;
    extern char g_0x00798ac4;
    extern char g_0x00798570;
    extern int g_0x007cd64c;
    extern unsigned char g_0x008092d8;
    extern char g_0x007985ec;
    extern char g_0x00798734;
    extern unsigned char g_0x00798598;
    extern char g_0x0079859c[64];   // g_DefaultChannelTell (EQMisc.h, char[64])
    __declspec(dllimport) int __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*); // 0x005e3218 GetPrivateProfileStringA
    __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA
    extern char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])
    extern unsigned char g_0x007cd7e0[];

    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
}
extern int g_0x00798554; // best guess: g_isGMInvisible
extern int g_0x007985e0; // best guess: g_displayWidth_or_g_cooldownSyncTimer
extern int g_0x007985e4; // best guess: g_displayHeight_or_g_globalCooldownEnd
extern int g_0x007985f4; // best guess: g_playerCustomStateFlags
extern int g_0x007985f8; // best guess: g_playerStatusTimer
extern int g_0x007985fc; // best guess: JumpingValue
extern int g_0x00798600; // best guess: AutoRunBoolean_Numlock
extern int g_0x00798604; // best guess: g_poisonEffectTimer
extern int g_0x00798608; // best guess: g_activePoisonEffect
extern int g_0x0079860c; // best guess: g_lastServerMessageID
extern int g_0x00798610; // best guess: g_lastClientMessageID
extern int g_0x00798618; // best guess: g_hoveredEntityID
extern int g_0x00798624; // best guess: g_rightClickProcessed
extern int g_0x00798628; // best guess: g_leftClickProcessed
extern int g_0x0079862c; // best guess: EQ_MOUSE_TIMER_RIGHT_CLICK
extern int g_0x00798630; // best guess: EQ_MOUSE_TIMER_LEFT_CLICK
extern int g_0x0079867c; // best guess: g_movementStateFlags
extern int g_0x00798684; // best guess: g_lastValidPositionX
extern int g_0x00798688; // best guess: lastControlUpdateTime
extern int g_0x0079868c; // best guess: g_movementSpeedBase_or_defaultUpdateInterval
extern int g_0x00798690; // best guess: g_movementSpeedModifier
extern int g_0x00798694; // best guess: g_keyBindForward
extern int g_0x00798698; // best guess: g_keyBindBackward
extern int g_0x0079869c; // best guess: g_keyBindTurnLeft
extern int g_0x007986a0; // best guess: g_keyBindTurnRight
extern int g_0x007986a4; // best guess: g_keyBindJump
extern int g_0x007986a8; // best guess: g_keyBindSpecialAction
extern int g_0x007986b0; // best guess: g_maxHotbarButtons
extern int g_0x007986d4; // best guess: g_castingSpellID
extern int g_0x007986d8; // best guess: g_castingTargetID
extern int g_0x007986dc; // best guess: g_castingTimer
extern int g_0x00798730; // best guess: g_currentZoneTime_or_globalTimerTick
extern "C" int g_0x00798738; // best guess: CampingInProgress (the C name 0x00530829 defines -- SH)
extern int g_0x0079873c; // best guess: g_campingTimeRemaining
extern int g_0x0079874c; // the next free switch id (EQSwitch's ctor raises it)
extern int g_0x00798750; // best guess: g_campingTimer
extern int g_0x00798754; // best guess: g_autoAfkTimer
extern int g_0x00798758; // best guess: g_worldUpdateTimer
extern int g_0x00798764; // best guess: g_animationTimer
extern int g_0x00798768; // best guess: g_lastHidingPositionX
extern int g_0x0079876c; // best guess: g_lastHidingPositionY
extern int g_0x00798770; // best guess: g_lastHidingPositionZ
extern int g_0x00798774; // best guess: g_environmentTimer
extern int g_0x00798778; // best guess: g_weatherTimer
extern int g_0x0079877c; // best guess: g_particleEffectsTimer
extern int g_0x007989c4; // best guess: g_trackingAccuracy
extern int g_0x007989d8; // best guess: g_everquestDisplayMode
extern int g_0x007989dc; // best guess: g_trackingFlags
extern int g_0x007989e4; // best guess: g_trackingUpdateTimer
extern int g_0x007989e8; // best guess: g_trackingTimeout
extern int g_0x007989ec; // best guess: g_lastTrackingUpdateTime
extern short g_0x007989f4; // best guess: g_trackingTargetStatus
extern int g_0x007989f8; // best guess: g_additionalTrackingData
extern int g_0x00798a1c; // best guess: g_performanceLevel
extern short g_0x00798a20; // best guess: g_selectedSpellGem
extern int g_0x00799734; // best guess: g_gameStateTimer
extern int g_0x00799738; // best guess: KeyMods
extern int g_0x0079973c; // best guess: CTRLisPressed
extern int g_0x00799740; // best guess: ALTisPressed
extern float g_0x00799780; // best guess: strafe_speed
extern int g_0x007b9640; // best guess: g_chatHistoryIndex
extern int g_0x007cd650[];
extern int g_0x007cf1e4; // best guess: g_clientVersion
extern "C" int g_0x007d0254;  // best guess: g_actionInProgress

#include "EQ_TextIO.h"



#include "CEverQuest.h"
#include "EQMisc.h"   // g_GroupLeader; _EverQuestinfo, g_EverQuestinfo
// Left on purpose (measured): 11 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x00799d90[];   // 0x00799d90
extern "C" char g_0x007989fc[];   // 0x007989fc, its own symbol
extern "C" char g_0x00799b90[];   // 0x00799b90 (the block; uses below at offsets into it)
extern "C" char strings_ShowInspectMessage[];   // 0x006121c4 (the block; uses below at offsets into it)
extern "C" char strings_24[];   // 0x0060c0f8 (the block; uses below at offsets into it)
extern short g_0x007b9258;   // 0x007b9258
extern int g_0x007ce04c[];   // 0x007ce04c
extern int g_0x007b91f4;   // 0x007b91f4
extern "C" int g_0x00798708[];   // 0x00798708
extern "C" char strings_TextIOIsNULLCanTClearRawTextBuffer[];   // 0x00612b84
extern "C" char g_0x00798634[];   // 0x00798634
extern "C" char g_0x005fba28[];   // 0x005fba28
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
void CEverQuest::SetDefaultGameValues()   // 0x0053b28f
{
    int zero = 0;
    typedef int (__stdcall *GPP)(const char*, const char*, const char*, char*, int, const char*);
    GPP getPP;
    char configBuffer[32];

    if (g_pEQMain != (EQ_Main*)zero)
        g_WaitingForNPC = zero;

    g_WaitingForServerAck = zero;
    g_0x0079860c = -1;
    g_0x00798610 = -1;
    is_left_mouse_down = (char)zero;   // 0x00798614
    is_right_mouse_down = (char)zero;   // 0x00798615
    is_left_mouse_down_from_dinput = (char)zero;   // 0x00798617
    is_right_mouse_down_from_dinput = (char)zero;   // 0x00798616
    g_0x00799740 = zero;
    g_0x0079973c = zero;
    g_0x00799738 = zero;
    g_0x00798554 = zero;
    g_0x00799734 = zero;
    is_right_mouse_look_down = (char)zero;   // 0x007985ea
    (*(char*)((unsigned char*)&g_0x007989e0 + 0x0)) = (char)zero;   // 0x007989e0, left by address on purpose: only cleared here; nothing in our code reads it, so it has no name
    g_SkillInUse = (short)-1;   // 0x007989e2
    g_0x007989e4 = zero;
    g_0x007989e8 = zero;
    g_0x007989ec = zero;
    g_pTrackingHiddenTarget = (EQPlayer*)zero;
    g_0x007989f4 = (short)zero;
    g_0x007989f8 = zero;
    strcpy((char*)g_0x007989fc, (const char*)0x62ffe0);  // 0x005c63c0; 0x007989fc

    g_0x00798a1c = zero;
    g_0x00798a20 = (short)-1;
    strcpy((char*)((char*)&g_0x00799788 + 2), strings_ShowInspectMessage + 24);  // 0x005c63c0; 0x006121dc; 0x0079978a

    g_GuildMOTDPending = 1;   // 0x00799b8a
    g_0x00798618 = -1;
    g_0x007989dc = zero;
    g_Harmless = (char)zero;   // 0x007985f0
    strcpy(g_0x00798634, (const char*)0x62ffe0);  // 0x005c63c0; 0x00798634

    g_ChatDisabled = (char)zero;   // 0x007985f1
    g_0x007989d4 = zero;
    g_0x00798780 = (char)zero;
    (*(short*)((unsigned char*)&g_0x0079875c + 0x2)) = (short)zero;   // 0x0079875e, left by address on purpose: only written, never read in our code, so it has no name
    g_0x0079856c = 1;
    g_0x00798764 = zero;
    g_0x00798768 = zero;
    g_0x0079876c = zero;
    g_0x00798770 = zero;
    g_0x00798774 = zero;
    g_0x00798778 = zero;
    g_0x0079877c = zero;
    g_0x00799788 = (short)zero;
    g_CampStartTime = zero;   // 0x0079873c
    g_CampingInProgress = zero;   // 0x00798738
    g_0x00798750 = zero;
    g_0x00798754 = zero;
    g_0x00798758 = zero;
    g_LeaveWorld = (char)zero;   // 0x00799777
    g_0x007989c4 = zero;
    (*(short*)((unsigned char*)&g_0x007989c0 + 0x2)) = (short)zero;   // 0x007989c2, left by address on purpose: only cleared here; nothing in our code reads it, so it has no name
    g_ZoneServer = (char)zero;   // 0x00799776
    g_0x00799738 = zero;
    g_0x0079973c = zero;
    g_EverQuestinfo.SetAutoAttack(zero);

    g_RunMode = 1;   // 0x0079856d
    g_PitchUpSpeed = (short)zero;   // 0x0079974c
    g_PitchDownSpeed = (short)zero;   // 0x0079974e
    (*(short*)((unsigned char*)&g_0x00799750 + 0x0)) = (short)zero;   // 0x00799750, left by address on purpose: only cleared, never read in our code, so it has no name
    (*(short*)((unsigned char*)&g_0x00799750 + 0x2)) = (short)zero;   // 0x00799752, left by address on purpose: only cleared, never read in our code, so it has no name
    g_TurnLeftSpeed = (short)zero;   // 0x00799754
    g_TurnRightSpeed = (short)zero;   // 0x00799756
    (*(short*)((unsigned char*)&g_0x0079977c + 0x0)) = (short)zero;   // 0x0079977c, left by address on purpose: only cleared, never read in our code, so it has no name
    (*(short*)((unsigned char*)&g_0x0079977c + 0x2)) = (short)zero;   // 0x0079977e, left by address on purpose: only cleared, never read in our code, so it has no name
    g_0x00798684 = zero;
    g_0x00798688 = zero;
    g_ControlledPositionChanged = (char)zero;   // 0x00799774
    g_SelfPositionChanged = (char)zero;   // 0x00799775
    g_0x00798ac4 = (char)zero;
    g_MouseForward = (char)zero;   // 0x00798570
    g_0x0079868c = 0x96;
    g_0x00798690 = zero;
    g_0x00798600 = zero;
    g_0x00798608 = zero;
    g_0x00798604 = zero;
    g_0x00798694 = 0x4b;
    g_0x007cf1e4 = zero;
    g_0x00798698 = 0x26;
    g_0x0079869c = 0x26;
    g_0x007986a0 = 0x52;
    g_0x007986a4 = 0x37;
    g_0x007986a8 = 0xa4;
    g_0x007989d8 = zero;

    int* p;
    int* endP = (int*)0x798ab4;
    for (p = (int*)0x798a24; (int)p < (int)endP; p++) {
        if (*p != zero) {
            ::operator delete((void*)*p);  // 0x005c63b3
            *p = zero;
        }
    }
    // STOSD x 4 from 0x798ab4 — reuse endP
    {
        int* q = endP;
        int i = 4;
        do { *q++ = 0; } while (--i);
    }

    strcpy(InputBuffer, (const char*)0x62ffe0);  // 0x005c63c0

    g_TypedLineIndex |= 0xffff;   // 0x007cd64c
    g_0x007985f4 = zero;
    g_0x007985f8 = zero;
    strafe_speed = 0.0f;   // 0x00799780
    g_0x007985fc = zero;
    g_0x007986b0 = 0xb;
    g_0x00798624 = zero;
    g_0x0079862c = zero;
    g_0x00798628 = zero;
    g_0x00798630 = zero;
    g_DuelTarget = (short)zero;
    g_DuelChallenger = (short)zero;
    g_0x0079867c = zero;
    g_InDuel = (char)zero;
    g_VehicleFound = (char)zero;   // 0x007ce44c
    g_OnVehicle = (char)zero;   // 0x007ce44d
    g_0x0079874c = zero;
    g_ZoneRequestStatus = 1;
    g_ZoneRequestId = zero;

    // dec entry/mov byte/jnz — store zero to byte at 0x007cd64c 0x14 times
    int n = 0x14;
    do {
        n--;
        *(char*)0x007cd64c = (char)zero;
    } while (n != 0);

    g_0x007b9640 = zero;

    // sprintf loop (declare cursor first so it gets EBP)
    short* cursor = &g_0x007b9258;   // 0x007b9258
    char* tp = (g_0x00799b90 + 509);   // 0x00799d8d
    do {
        sprintf(tp, "@");  // 0x005c5f6c; 0x005fc4e8
        *cursor = (short)zero;
        tp += 0x100;
        cursor++;
    } while ((int)tp < (int)(g_0x00799d90 + 127997));   // 0x007b918d

    if (g_bNewUI == (char)zero) {
        EQ_TextIO* tio = g_pTextIO;
        if (tio != 0) {
            tio->ClearRawTextBuffer(); // 0x0049bc70
        } else {
            EQTRACE(strings_TextIOIsNULLCanTClearRawTextBuffer);   // 0x00402314; 0x00612b84
        }
    }

    // Pointer-setup loop
    int* a = &g_0x007b91f4;   // 0x007b91f4
    short* b = &g_0x007b9258;   // 0x007b9258
    char* c = (g_0x00799b90 + 509);   // 0x00799d8d
    do {
        *(char**)(a - 0x19) = c;
        *(short**)a = b;
        c += 0x100;
        b++;
        a++;
    } while ((int)c < (int)(g_0x00799d90 + 6397));   // 0x0079b68d

    g_ChatBufferLineCount = (short)zero;   // 0x007cd64e
    memset((void*)g_0x007ce04c, 0, 0x100 * 4);   // 0x007ce04c

    // Loop: byte=1, dword=0
    {
        int idx = 0;
        do {
            *(volatile char*)&g_DoAbilityAvailable[idx] = 1;   // 0x007cd7e0
            *(volatile int*)&g_0x007cd650[idx] = zero;
            idx++;
        } while (idx < 100);
    }


    g_NetStatusToggle = 1;   // 0x007985ec
    (*(char*)((unsigned char*)&g_0x007985ec + 0x1)) = (char)zero;   // 0x007985ed, left by address on purpose: only cleared here; nothing in our code reads it, so it has no name
    (*(char*)((unsigned char*)&g_0x00798734 + 0x2)) = (char)zero;   // 0x00798736, left by address on purpose: only written, never read in our code, so it has no name
    (*(char*)((unsigned char*)&g_0x00798734 + 0x1)) = (char)zero;   // 0x00798735, left by address on purpose: only written, never read in our code, so it has no name
    g_0x00798734 = 1;
    g_DefaultChannel = 8;
    g_DefaultChannelTell[0] = (char)zero;

    GetPrivateProfileStringA((const char*)0x5fb6b4, "DefaultChannel", "*NULL*", // 0x005e3218; 0x0060229c; 0x005fbec0
          configBuffer, 0x20, ".\\eqclient.ini");   // 0x005fb6d8

    if (configBuffer[0] == '*') {
        WritePrivateProfileStringA((const char*)0x5fb6b4, "DefaultChannel", strings_24 + 8, ".\\eqclient.ini"); // 0x005e3224; 0x0060229c; 0x005fb6d8; 0x0060c100
    } else {
        g_DefaultChannel = (char)atoi(configBuffer);  // 0x005c67f6
    }

    if (g_DefaultChannel == 7) {
        GetPrivateProfileStringA((const char*)0x5fb6b4, "DefaultChannelTell", "*NULL*", // 0x005e3218; 0x0060c950; 0x005fbec0
              g_DefaultChannelTell, 0x20, ".\\eqclient.ini");   // 0x005fb6d8
        if (g_DefaultChannelTell[0] == '*') {
            g_DefaultChannel = 8;
            g_DefaultChannelTell[0] = (char)zero;
        }
    }

    g_DefaultLanguage = (short)zero;   // 0x0079859a
    GetPrivateProfileStringA((const char*)0x5fb6b4, "DefaultLanguage", "*NULL*", // 0x005e3218; 0x005fc4cc; 0x005fbec0
          configBuffer, 0x20, ".\\eqclient.ini");   // 0x005fb6d8
    if (configBuffer[0] == '*') {
        g_DefaultLanguage = (short)zero;   // 0x0079859a
        WritePrivateProfileStringA((const char*)0x5fb6b4, "DefaultLanguage", g_0x005fba28, ".\\eqclient.ini"); // 0x005e3224; 0x005fba28; 0x005fc4cc; 0x005fb6d8
    } else {
        g_DefaultLanguage = (short)atoi(configBuffer);  // 0x005c67f6
    }

    // Loop: dword[-0x28]=0, dword[0]=0
    {
        int* entry = g_0x00798708;   // 0x00798708
        do {
            *(int*)((char*)entry - 0x28) = zero;
            *entry = zero;
            entry++;
        } while ((int)entry < (int)(g_0x00798708 + 10));   // 0x00798730
    }

    g_0x00798730 = zero;
    g_0x007986d4 = zero;
    g_0x007986dc = zero;
    g_0x007986d8 = zero;
    g_0x007985e0 = zero;
    g_0x007985e4 = zero;

    g_EverQuestinfo.SetAutoAttack(zero);

    g_0x0079856c = (char)zero;
    (*(char*)((unsigned char*)&g_0x007ce458 + 0x0)) = 1;   // 0x007ce458, left by address on purpose: only set here; nothing in our code reads it, so it has no name
    g_CollisionsOn = 1;   // 0x0079856e
    g_GroupLeader[0] = (char)zero;

    // Final triple loop
    {
        int idx = 0;
        do {
        // Left on purpose (measured): the three clears go through qualified casts, which keep them as three separate stores
        // in this order; written plainly, the code differs.
            *(volatile char*)&g_GroupIsValidList[idx] = (char)zero;
            *(volatile int*)&g_GroupMembers[idx] = zero;
            *(volatile char*)&g_GroupNames[idx][0] = (char)zero;   // 0x007912b5
            idx++;
        } while (idx < 5);
    }
}

#include "EQ_Bag.h"
#include "Packets.h"   // the constants this file now names
#include "EQ_Main.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CXWnd.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include <string.h>  // strlen, memset, strcmp (the real C runtime header)
extern int g_0x0063be84; // bFullScreenMode
extern int g_0x0063beb0; // oldScreenMode
#include "CMerchantWnd.h"   // g_pMerchantWnd
extern int g_0x0079831c; // ZoneUnavailable
extern "C" int g_0x00798528; // InWorldBool; C, decided for this address
extern int g_0x00798538; // ZoneAddrRecvd
extern int g_0x00798544;
extern int g_0x00809470; // frame counter
// 0x00543cb9 CEverQuest_ProcessGameLoop (ours; Mac, PPC and MMOBUGS EQClasses.h:1784 ProcessGame, a note: ours says it is the
// game loop, while (GameState != 0xff)). Mac, PPC and MMOBUGS take (HWND__*, HINSTANCE__*); kept int: struct HINSTANCE__ declared
// in CEverQuest.h renames MainThread's (0x005589d1) and EventThread's (0x00558d39) $T scope tables, which link_facts/scope_tables.txt pins.
#include "CDisplay.h"
#include "EQPlayer.h"
typedef void* HWND;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(HWND, const char*);
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" {
    // each "extern" line below that names a data file is defined there
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)
class CEverQuest;
#pragma bss_seg(".datz$00798424")
extern "C" { char g_0x00798424[0x80]; }   // 0x00798424 zero-fill: placed by its section name; g_ServerHost (EQMisc.h): the 0x80-byte host-name buffer ExecuteEverQuest fills, to the next named address 0x007984a4
#pragma bss_seg()
    extern unsigned char g_0x008092d8;  // is_new_ui (CEverQuest_data.cpp)


    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
    unsigned int __cdecl _control87(unsigned int, unsigned int);   // 0x005c864a __control87 (the library_names.h prototype)
   // 0x0055eca0


    extern "C++" int load_guilds();   // 0x0054c6c3
    extern "C++" int GuildFileChecksum();   // 0x0054c7c1
    void send_message(int, int, char*, int, int);   // 0x0054e51a
    int SendSpellChecksum();   // 0x004f2cf6

   // 0x0055eac0
extern "C" int __cdecl _strnicmp(const char*, const char*, unsigned int);   // real library name; 0x005d6660
extern "C" char* __cdecl strcpy(char*, const char*);   // real library name; 0x005c63c0

extern "C" int __cdecl sprintf(char*, const char*, ...);   // real library name; 0x005c5f6c
   // 0x0055ed80
}
void __cdecl EmptyFunction();   // 0x0043777e: the definer's free name ?EmptyFunction@@YAXXZ (the folded empty function), called below with this file's argument
void __cdecl net_shutdown(struct connection_t* conn);   // definer's C++ declaration; 0x0054d0d8
int __cdecl SendExeChecksum();   // definer's C++ declaration; 0x004f2ed0
int __cdecl GetPlayerName(char* name);   // definer's C++ declaration; 0x0054cddf
int WorldAuthenticate(struct HWND__* hwnd, struct HINSTANCE__* showErrorDialogs);   // definer's C++ declaration; 0x0054c9ac
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10






#include "CEverQuest.h"

int ExecuteCmd(int nCmd, int Down, int keyId);   // the definer's C++ declaration (0x0054050c_ExecuteCmd.cpp) // 0x0054050c


#define SELF      (g_pSelf)   // LocalPlayer

__inline int WorldConnected()
{
    if (g_world == 0) return 0;
    return connection_connected((connection_t*)(g_world));   // 0x0055eca0
 // connection_connected
}

#include "EQWorldData.h"
#include "CRaid.h"
#include "EQPMInfo.h"
extern "C" char g_0x00795274[];   // 0x00795274, its own symbol
extern "C" char strings_EQGAMESENTCHECKSUM[];   // 0x00609390 (the block; uses below at offsets into it)
extern "C" char strings_ProcessGameExitingNormally[];   // 0x00613754
extern "C" char g_0x00798324[];   // 0x00798324
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4
void CEverQuest::ProcessGameLoop(int param1, int param2)   // 0x00543cb9
{
    int zero = 0;
    int one = 1;
    char screenModeBuffer[0x20];
    char errorMessageBuffer[128];
    char disconnectReasonBuffer[128];
    disconnect_info_t disconnectInfoBuffer;
    int w;
    char playerNameBuffer[128];
    int guildChecksum;
    int t;

    char* playerName;
    char* emptyStr = g_0x0062ffe0;   // 0x0062ffe0

    g_0x00798544 = param2;
    GameState = zero;
    g_GameLoopExit = zero;
    fdebug(strings_ProcessGameExitingNormally + 1188);   // 0x00564b10; 0x00613bf8
 // fdebug
    memset(g_GroupIsValidList, zero, 0x19c);  // 0x005c6810; the whole group block, IsValidList .. LeaderName (EQMisc.h)

    while (GameState != 0xff) {
        {
            playerName = (char*)g_0x00795274;   // 0x00795274
            _control87(0xa031f, 0xf031f);  // 0x005c864a
            g_0x00809470++;
            if (passed_solo == 0) {
                if (passed_tutorial != 0) goto lab_543fe2;
                if (strcmp(playerName, emptyStr) == 0) {  // 0x005c6940
                    if (g_world != 0) t = connection_connected((connection_t*)(g_world));   // 0x0055eca0
 // connection_connected
                    else t = 0;
                    if (t == 0) {
                        g_0x00798528 = one;
                        g_world = WorldAuthenticate(0, 0);   // 0x0054c9ac
 // WorldAuthenticate
                        if (g_world != 0) {
                            GetPlayerName((char*)((unsigned int*)playerName));   // 0x0054cddf
 // GetPlayerName
                        } else {
                            if (g_pEverQuest->AbortRequested == 1) {
                                fdebug(strings_ProcessGameExitingNormally + 148);   // 0x00564b10; 0x006137e8
 // fdebug
                                goto lab_54484e;
                            }
                        }
                    }
                    guildChecksum = 0;
                    if (load_guilds() != 0) guildChecksum = GuildFileChecksum();   // 0x0054c7c1; 0x0054c6c3
 // load_guilds // GuildFileChecksum
                    send_message((int)&g_world, OP_GuildsList, (char*)&guildChecksum, 4, one);   // 0x0054e51a
                    this->StartNetworkGame(param1, param2, (char*)((int)playerName)); // 0x0053cad1
                    goto lab_543fb9;
                } else {
                    if (SendSpellChecksum() == 0) {   // 0x004f2cf6
 // SendSpellChecksum
                        fdebug(strings_EQGAMESENTCHECKSUM + 24);   // 0x00564b10; 0x006093a8
 // fdebug
                        Unknown38E48 = one;
                        GameState = 0xff;
                        g_GameLoopExit = 0xca;
                        AbortRequested = one;
                        if (g_world != 0) {
                            connection_close((connection_t*)g_world, 1000, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
 // connection_close
                            g_world = 0;
                        }
                    }
                    if (SendExeChecksum() == 0) {   // 0x004f2ed0
 // SendExeChecksum
                        fdebug(strings_ProcessGameExitingNormally + 1140);   // 0x00564b10; 0x00613bc8
 // fdebug
                        Unknown38E48 = one;
                        GameState = 0xff;
                        g_GameLoopExit = 0xca;
                        AbortRequested = one;
                        if (g_world != 0) {
                            connection_close((connection_t*)g_world, 1000, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
 // connection_close
                            g_world = 0;
                        }
                    }
                    send_message((int)&g_world, OP_EnterWorld, playerName, strlen(playerName) + 1, one);  // 0x0054e51a; 0x005c69d0
                    GameState = 3;
                    g_0x00798538 = zero;
                    g_0x0079831c = zero;
                    if (g_pCharInfo != 0) { delete g_pCharInfo; g_pCharInfo = (EQ_PC*)zero; }
                    g_pCharInfo = new EQ_PC(0);
                    t = EqGetTime();
                    int deadline = t + 0x1d4c0;
                    while (GameState == 3) {
                        this->ProcessMBox(); // 0x0052864f
                        if (g_0x00798538 != 0) { GameState = 0xfd; break; }
                        if (g_0x0079831c != 0) {
                            this->StartNetworkGame(param1, param2, (char*)((int)playerName)); // 0x0053cad1
                        } else {
                            int cs;
                            w = g_world;
                            if (w != 0) { cs = connection_connected((connection_t*)(w)); w = g_world; }   // 0x0055eca0
 // connection_connected
                            else cs = 0;
                            if (cs == 0) goto lab_544777;
                        }
                        Sleep(10);
                        t = EqGetTime();
                        if ((unsigned)t > (unsigned)deadline) goto lab_5447d6;
                    }
                }
                lab_543fb9:
                if (AbortRequested == 1) goto lab_544848;
                if (GameState == 0xff) goto lab_544848;
                goto lab_544160;
            } else {
                if (passed_tutorial != 0) {
                    lab_543fe2:
                    if (g_pCharInfo != 0) { delete g_pCharInfo; g_pCharInfo = (EQ_PC*)zero; }
                    g_pCharInfo = new EQ_PC(0);
                    g_pCharInfo->BindZoneId[0] = 0xb7;
                    g_pCharInfo->ZoneId = 0xb7;
                    strcpy(g_pCharInfo->Name, strings_ProcessGameExitingNormally + 1132); // g_strcpy; 0x00613bc0
                    goto lab_544160;
                }
                EQTRACE(strings_ProcessGameExitingNormally + 1076);   // 0x00402314; 0x00613b88
 // EQTRACE
                SetWindowTextA((HWND)param1, strings_ProcessGameExitingNormally + 1020);   // 0x00613b50
                if (g_pCharInfo != 0) { delete g_pCharInfo; g_pCharInfo = (EQ_PC*)zero; }
                g_pCharInfo = new EQ_PC(0);
                char* serverName = g_0x00798424;   // 0x00798424
                if (g_ServerHost[0] == 0 ||   // 0x00798424
                    _strnicmp(serverName, "eqworld", 7) == 0) { // strnicmp_; 0x005fbb6c
                    g_pCharInfo->BindZoneId[0] = one;
                    g_pCharInfo->ZoneId = one;
                    strcpy(serverName, "qeynos"); // g_strcpy; 0x0060c6c8
                    goto lab_54414b;
                } else {
                    g_pCharInfo->BindZoneId[0] = g_pEQWorldData->GetIndexFromZoneName(serverName); // 0x00523fa4
                    g_pCharInfo->ZoneId = g_pEQWorldData->GetIndexFromZoneName(serverName); // 0x00523fa4
                }
                lab_54414b:
                strcpy(g_pCharInfo->Name, g_0x00798324); // g_strcpy; 0x00798324
            }

            lab_544160:
            this->DoLoadScreen(1); // 0x0054498e
            int screenMode;
            if (g_bNewUI == 0) {
                int sm;
                GetPrivateProfileStringA(g_0x005fb6b4, strings_ProcessGameExitingNormally + 1008, "*NULL*",   // 0x005fb6b4; 0x005fbec0; 0x00613b44
                                         screenModeBuffer, 0x20, ".\\eqclient.ini");   // 0x005fb6d8
                if (screenModeBuffer[0] == '*') {
                    sm = 0;
                    WritePrivateProfileStringA(g_0x005fb6b4, strings_ProcessGameExitingNormally + 1008, "NORMAL", ".\\eqclient.ini");   // 0x005fb6b4; 0x0060ca64; 0x005fb6d8; 0x00613b44
                } else {
                    if (screenModeBuffer[0] == 'F' || screenModeBuffer[0] == 'f' ||
                        screenModeBuffer[0] == '1' || g_bNewUI != 0) {
                        sm = one;
                    } else {
                        sm = 0;
                    }
                }
                screenMode = (sm == one) + 1;
            } else {
                screenMode = 2;
            }
            g_ScreenMode = screenMode;
            g_0x0063beb0 = screenMode;
            if (passed_solo == 0 && passed_tutorial == 0 && g_pDisplay->is_3dON() != 0) {
                g_pDisplay->StopWorldDisplay();
            }

            lab_544212_loop:
            while (GameState != 0xff) {
                if (g_ZoneServer != 0) {   // 0x00799776
                    fdebug(strings_ProcessGameExitingNormally + 964);   // 0x00564b10; 0x00613b18
 // fdebug
                    g_0x00798528 = one;
                    int retries = 4;
                    while (1) {
                        fdebug(strings_ProcessGameExitingNormally + 916, retries);   // 0x00564b10; 0x00613ae8
 // fdebug
                        int wa = WorldAuthenticate(0, 0);   // 0x0054c9ac
 // WorldAuthenticate
                        g_world = wa;
                        if (wa != 0) break;
                        g_pEverQuest->AbortRequested = zero;
                        Sleep(0x9c4);
                        if (retries-- == 0) break;
                    }
                    g_ZoneServer = 0;   // 0x00799776
                    playerNameBuffer[0] = 0;
                    if (g_world != 0) {
                        GetPlayerName((char*)((unsigned int*)playerNameBuffer));   // 0x0054cddf
 // GetPlayerName
                    } else {
                        fdebug(strings_ProcessGameExitingNormally + 848);   // 0x00564b10; 0x00613aa4
 // fdebug
                    }
                    if (strcmp(playerName, emptyStr) != 0) {  // 0x005c6940
                    GameState = 3;
                    g_0x00798538 = zero;
                    g_0x0079831c = zero;
                    EqGetTime();
                    if (SendSpellChecksum() == 0) {   // 0x004f2cf6
 // SendSpellChecksum
                        fdebug(strings_EQGAMESENTCHECKSUM + 24);   // 0x00564b10; 0x006093a8
 // fdebug
                        Unknown38E48 = one;
                        GameState = 0xff;
                        g_GameLoopExit = 0xca;
                        AbortRequested = one;
                        if (g_world != 0) {
                            connection_close((connection_t*)g_world, 1000, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
 // connection_close
                            g_world = 0;
                        }
                    }
                    if (SendExeChecksum() == 0) {   // 0x004f2ed0
 // SendExeChecksum
                        fdebug(strings_EQGAMESENTCHECKSUM + 24);   // 0x00564b10; 0x006093a8
 // fdebug
                        Unknown38E48 = one;
                        GameState = 0xff;
                        g_GameLoopExit = 0xca;
                        AbortRequested = one;
                        if (g_world != 0) {
                            connection_close((connection_t*)g_world, 1000, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
 // connection_close
                            g_world = 0;
                        }
                    }
                    EqGetTime();
                    send_message((int)&g_world, OP_EnterWorld, playerName, strlen(playerName) + 1, one);  // 0x0054e51a; 0x005c69d0
                    EQTRACE((const char*)one, strings_ProcessGameExitingNormally + 812);   // 0x00402314; 0x00613a80
 // EQTRACE
                    if (g_pCharInfo != 0) {
                        fdebug(strings_ProcessGameExitingNormally + 768, (int)g_pCharInfo->Name);   // 0x00564b10; 0x00613a54
 // fdebug
                    } else {
                        fdebug(strings_ProcessGameExitingNormally + 736);   // 0x00564b10; 0x00613a34
 // fdebug
                    }
                    while (GameState == 3) {
                        fdebug(strings_ProcessGameExitingNormally + 700);   // 0x00564b10; 0x00613a10
 // fdebug
                        this->ProcessMBox(); // 0x0052864f
                        if (g_0x00798538 != 0) {
                            EQTRACE((const char*)one, strings_ProcessGameExitingNormally + 660);   // 0x00402314; 0x006139e8
 // EQTRACE
                            GameState = 5;
                            EqGetTime();
                            break;
                        }
                        if (g_0x0079831c != 0) {
                            fdebug(strings_ProcessGameExitingNormally + 616);   // 0x00564b10; 0x006139bc
 // fdebug
                            g_GameLoopExit = 0xcb;
                            GameState = 5;
                            net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
 // net_shutdown
                            g_world = 0;
                            g_pDisplay->StopWorldDisplay();
                            break;
                        }
                        int cs;
                        w = g_world;
                        if (w != 0) { cs = connection_connected((connection_t*)(w)); w = g_world; }   // 0x0055eca0
 // connection_connected
                        else cs = 0;
                        if (cs == 0) goto lab_54485d;
                        Sleep(10);
                    }
                    } else {
                        fdebug(strings_ProcessGameExitingNormally + 36, (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x6cea);   // 0x00564b10; 0x00613778; 0x00612ae0
 // fdebug
                        net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
 // net_shutdown
                        g_world = 0;
                        goto lab_5448f9;
                    }
                }
                this->GetZoneInfoFromNetwork(playerName); // 0x0053d026
                if (AbortRequested == 1) {
                    fdebug(strings_ProcessGameExitingNormally + 356, (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x6cfc);   // 0x00564b10; 0x006138b8; 0x00612ae0
 // fdebug
                    break;
                }
                fdebug(strings_ProcessGameExitingNormally + 580);   // 0x00564b10; 0x00613998
 // fdebug
                this->EnterZone((HWND__*)param1); // 0x0053d2c4
                g_pEverQuest->CreateIniFilenames(); // 0x0053c821
                fdebug(strings_ProcessGameExitingNormally + 544);   // 0x00564b10; 0x00613974
 // fdebug
                if (g_bNewUI != 0) {
                    if (g_pMerchantWnd == 0) {   // 0x0063d664
                        g_pDisplay->ReloadUI(1);
                    } else {
                        g_pDisplay->ActivateMainUI(0);
                    }
                } else {
                    // handled below
                }
                this->DoMainLoop((HWND__*)param1); // 0x0053df6e
                if (g_bNewUI != 0) {
                    g_pDisplay->DeactivateMainUI();
                } else {
                    fdebug(strings_ProcessGameExitingNormally + 500);   // 0x00564b10; 0x00613948
 // fdebug
                    EQ_HSlider2* w1 = g_pHSlider2;
                    if (w1 != 0 && w1->Active != 0) {
                        w1->Deactivate();
                    }
                    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                        g_pHSlider->Cancelled = one;
                        g_pHSlider->Deactivate();
                    }
                    if (g_pBag2 != 0 && g_pBag2->Active != 0) {
                        g_pBag2->Container->isOpen = 0;
                        g_pBag2->Deactivate();
                        g_pBag2->Container = (EQ_Container*)zero;
                    }
                    if (g_pBag1 != 0 && g_pBag1->Active != 0) {
                        g_pBag1->Container->isOpen = 0;
                        g_pBag1->Deactivate();
                        g_pBag1->Container = (EQ_Container*)zero;
                    }
                }
                ExecuteCmd(0xd2, one, one);   // 0x0054050c
                in_game = zero;
                EQTRACE(strings_ProcessGameExitingNormally + 460);   // 0x00402314; 0x00613920
 // EQTRACE
                int st = g_GameLoopExit;
                if (st == 0xca || st == 0xcb) {
                    fdebug(strings_ProcessGameExitingNormally + 424);   // 0x00564b10; 0x006138fc
 // fdebug
                    if (g_pEQMain != 0) {
                        EQPMInfo* a = g_pSelf->ActorInfo;
                        a->GroupIndex = 0xffffffff;
                        g_InvitePending = 0;   // 0x007f6afa
                    }
                    SELF->SetInvited(0); // 0x0050c216
                    g_pEverQuest->Disband(); // 0x00530829
                    CRaid* raid = &g_RaidInfo;
                    if (raid->IsInRaid() != 0) { // 0x0049d260
                        raid->SetTargetRaidPlayer(0); // 0x0049d2c2
                        raid->RemoveRaidMember(); // 0x0049e0a6
                    }
                    raid->ResetRaid(); // 0x0049e76b
                }
                fdebug(strings_ProcessGameExitingNormally + 384);   // 0x00564b10; 0x006138d4
 // fdebug
                g_pDisplay->StopWorldDisplay();
                st = g_GameLoopExit;
                if (st == 0xca || st == 0xcb) break;
            }

            strcpy(playerName, emptyStr); // g_strcpy
            if (g_GameLoopExit == 0xcb) {
                if (g_pCharInfo != 0) {
                    fdebug(strings_ProcessGameExitingNormally + 324);   // 0x00564b10; 0x00613898
 // fdebug
                    delete g_pCharInfo;
                    g_pCharInfo = (EQ_PC*)zero;
                }
                fdebug(strings_ProcessGameExitingNormally + 288);   // 0x00564b10; 0x00613874
 // fdebug
                send_message((int)&g_world, OP_LogoutPlayer, 0, 0, one);   // 0x0054e51a
                if (g_0x0063be84 == 0) {
                    ((void (__cdecl*)(int))::EmptyFunction)(-1);   /* 0x0043777e; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660) */   // 0x0043777e
                }
            }
            if (g_GameLoopExit == 0xca) goto lab_544935;
        }
    }
    lab_544746:
    fdebug(strings_ProcessGameExitingNormally + 232);   // 0x00564b10; 0x0061383c
 // fdebug
    return;

    lab_544848:
    AbortRequested = zero;
    lab_54484e:
    GameState = 0xff;
    return;

    lab_5447d6:
    this->DisplayScreen("Respond.bmp"); // 0x00538ce6; 0x00609644
    Sleep(2000);
    playerName = strings_ProcessGameExitingNormally + 76;   // 0x006137a0
    EQTRACE(playerName);   // 0x00402314
 // EQTRACE
    fdebug(playerName);   // 0x00564b10
 // fdebug
    Unknown38E48 = one;
    GameState = 0xff;
    g_GameLoopExit = 0xca;
    AbortRequested = one;
    if (g_world != 0) {
        connection_close((connection_t*)g_world, 1000, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
 // connection_close
        g_world = 0;
    }
    return;

    lab_544777:
    if (w != 0) {
        connection_get_disconnect_info((connection_t*)(w), &disconnectInfoBuffer, 0xc);   // 0x0055ed80
 // connection_get_disconnect_info
        sprintf(errorMessageBuffer, "reason = %d", disconnectInfoBuffer.disconnect_reason); // g_sprintf; 0x00612b18
    } else {
        strcpy(errorMessageBuffer, "g_world is NULL"); // g_strcpy; 0x00612b08
    }
    fdebug(strings_ProcessGameExitingNormally + 112, (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x6b7c, errorMessageBuffer);   // 0x00564b10; 0x006137c4; 0x00612ae0
 // fdebug
    goto lab_5448b3;

    lab_54485d:
    if (w != 0) {
        connection_get_disconnect_info((connection_t*)(w), &disconnectInfoBuffer, 0xc);   // 0x0055ed80
 // connection_get_disconnect_info
        sprintf(disconnectReasonBuffer, "reason = %d", disconnectInfoBuffer.disconnect_reason); // g_sprintf; 0x00612b18
    } else {
        strcpy(disconnectReasonBuffer, "g_world is NULL"); // g_strcpy; 0x00612b08
    }
    fdebug("disconnected at %s:%u %s\n", (int)"C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x6cd1, disconnectReasonBuffer);   // 0x00564b10; 0x00612ac4; 0x00612ae0
 // fdebug

    lab_5448b3:
    if (g_pCharInfo != 0) fdebug("Character is %s.\n", (int)g_pCharInfo->Name);   // 0x00564b10; 0x00609714
 // fdebug
    goto lab_5448f9;

    lab_5448f9:
    Unknown38E48 = one;
    this->DisplayScreen("Discon.bmp"); // 0x00538ce6; 0x00612ab0
    Sleep(3000);
    GameState = 0xff;
    g_GameLoopExit = 0xca;
    AbortRequested = one;
    return;

    lab_544935:
    AbortRequested = zero;
    GameState = 0xff;
    fdebug(strings_ProcessGameExitingNormally);   // 0x00564b10; 0x00613754
 // fdebug
}

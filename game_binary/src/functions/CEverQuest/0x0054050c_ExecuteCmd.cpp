#include "EQ_Guide.h"
#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
#include "CEditWnd.h"
#include "CVideoModesWnd.h"
#include "CPlayerWnd.h"
#include "CHotButtonWnd.h"
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x00799750[];   // container of the data around 0x00799750
extern "C" unsigned char g_0x00798570[];   // container of the data around 0x00798570
extern "C" unsigned char g_0x00799b90[];   // container of the data around 0x00799b90
extern "C" unsigned char g_0x0079974c[];   // container of the data around 0x0079974c
extern "C" unsigned char g_0x00799754[];   // container of the data around 0x00799754
extern "C" unsigned char g_0x00798614[];   // container of the data around 0x00798614
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include <string.h>  // _strnicmp, strchr, strcmp, strcpy, strlen (the real C runtime header)
#include <ctype.h>  // isprint (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CXWnd.h"
#include "CSelectorWnd.h"
#include "CPetInfoWnd.h"
#include "CInventoryWnd.h"
#include "CGroupWnd.h"
#include "CFriendsWnd.h"
#include "CFacePick.h"
#include "CContainerWnd.h"
#include "CCompassWnd.h"
#include "CBuffWindow.h"
#include "CHelpWnd.h"
#include "CMusicPlayerWnd.h"
#include "CCastSpellWnd.h"
#include "EQ_3DView.h"
#include "CBazaarSearchWnd.h"
#include "CPetitionQWnd.h"
#include "CActionsWnd.h"
#include "CChatWindow.h"
#include "CBazaarWnd.h"
#include "CGemsGameWnd.h"
#include "CChatManager.h"
#include "CRaidWnd.h"
#include "EQ_Columns.h"
#include "CAAWnd.h"
#include "CSpellBookWnd.h"
#include "EQ_PC.h"
// 0x0054050c ExecuteCmd (a free function: Mac __Z10ExecuteCmdiii, PPC ExecuteCmd__Fiii, MMOBUGS __ExecuteCmd 0x54050C)
// Source shape: a SOURCE-ORDER switch. Handler VAs sorted ascending give the SOURCE
// order of case groups (63,13,59,100,60/61,9,10,...); the jump-table idx is
// assigned separately by ascending nCmd, so the two-level table survives.

// CXStr recipe copied from solved twin
// functions/0x0042e021_CPetitionQWnd_AddGMText.cpp
#include "CXStr.h"
#include "CTargetWnd.h"

#include "EQPlayer.h"
#include "EQ_Main.h"
#include "CDisplay.h"
#include "COptionsWnd.h"
#include "EQ_TextIO.h"
#include "EQMisc.h"   // _EverQuestinfo, g_EverQuestinfo; allowslashcommand 0x004f3cbb
#include "StringTable.h"

class EQPlayer;
#include "CEverQuest.h"
#include "EQPMInfo.h"

struct ZoneName_ag { char name[0x40]; };

__declspec(nothrow) int __cdecl ConvertScanCodeToChar(int scanCode);   // ConvertScanCodeToChar (nothrow: as the extern "C" stand-in it replaces, /GX treats C functions as not throwing) -- the definer's C++ declaration, at the old declaration's place; 0x00524e76
extern "C" {
    void CycleNamesInTellList(int);                      // 0x004f8531; CycleNamesInTellList
    void do_consider(EQPlayer*, char*);         // 0x004f6364; /consider
    char g_0x0062ffe0[];
    void do_hail(EQPlayer*, char*);               // 0x004f7ddd; /hail
    __declspec(selectany) extern const float g_0x005e577c = 0.01f;
    ZoneName_ag g_LastTell[];
    extern char g_0x0079856c;   // defined in CEverQuest_data.cpp
    extern unsigned char g_0x008092d8;   // defined in CEverQuest_data.cpp
#pragma bss_seg(".datz$0063d6ac")
extern "C" { CPetitionQWnd* g_0x0063d6ac; }   // 0x0063d6ac zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f9524")
extern "C" { EQ_Guide* g_0x007f9524; }   // 0x007f9524 zero-fill: placed by its section name
#pragma bss_seg()
}

struct AAInfoT   { char pad[0x3b0]; char f_3b0; };
#include "EQ_Overlay.h"
int IsPlaying();   // the definer's declaration (?IsPlaying@@YAHXZ, 0x00485184)

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" int g_0x007cd84c[];  // 0x7cd84c
extern "C" unsigned short g_0x00799788;  // 0x799788
extern "C" int g_0x007d0258;
extern "C" short g_0x007cd64c;
extern "C" __declspec(dllimport) int __stdcall CopyRect(void*, void*);      // 0x005e32ac CopyRect
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
extern "C" char g_0x007985ec;
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)
extern "C" char    g_0x005fb6b4[];
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA
extern "C" char g_0x00798ac4;
extern "C" int g_0x007f94f4;
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
void    UpdateKeyRepeat();                                  // 0x005404d8
extern "C" int g_0x00798b28;
extern "C" float g_0x00799660;
extern "C" float g_0x005e6208;
// g_0x005e6204: read as 0.1f (data placement: the literal sits at 0x005e6204)
extern "C" __declspec(dllimport) int __stdcall PostMessageA(int, unsigned int, unsigned int, long);  // 0x005e3274 PostMessageA (the window as the int g_HWnd is)
extern int g_0x00602240; // best guess: g_maxChatHistoryItems
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
extern int g_0x007985f8; // best guess: g_playerStatusTimer
extern int g_0x00798600; // best guess: AutoRunBoolean_Numlock
extern int g_0x007986b0; // best guess: g_maxHotbarButtons
extern int g_0x00798748; // best guess: g_transparentPolygonsEnabled
extern int g_0x00798b18; // best guess: g_useVertexShaders
extern int g_0x007b9640; // best guess: g_chatHistoryIndex
extern int g_0x007ce04c[];
extern int g_0x007ce054; // best guess: g_inspectTargetID
extern int g_0x007ce058; // g_KeyInputForward (EQMisc.h): Zeal's KeyInput.forward
extern int g_0x007ce05c; // g_KeyInputBack (EQMisc.h): Zeal's KeyInput.back
extern int g_0x007ce060; // g_KeyInputRight (EQMisc.h): Zeal's KeyInput.right
extern int g_0x007ce064; // g_KeyInputLeft (EQMisc.h): Zeal's KeyInput.left
extern int g_0x007ce068;
extern int g_0x007ce088; // best guess: g_pageUpPressed
extern int g_0x007ce08c; // best guess: PageUpBoolean
extern int g_0x007ce090; // best guess: PageDownBoolean
extern int g_0x007ce09c; // best guess: g_viewToggleFlag
extern int g_0x007ce0a0;
extern int g_0x007ce218; // best guess: g_cameraViewPrimaryFlag
extern int g_0x007ce21c; // best guess: g_cameraViewSecondaryFlag
extern int g_0x007ce364; // best guess: g_mouseMovementEnabled
extern int g_0x007ce368; // best guess: g_cameraMouseControlEnabled
extern int g_0x007cf22c; // best guess: g_lockWindows
extern int g_0x007cf230; // best guess: g_hidePlayerWindow
extern int g_0x007cf234; // best guess: g_hideGroupWindow
extern int g_0x007cf238; // best guess: g_hideTargetWindow
extern int g_0x007cf23c; // best guess: g_hideSpellsWindow
extern int g_0x007cf240; // best guess: g_hideBuffWindow
extern int g_0x007cf244; // best guess: g_hideHotbuttonWindow
extern int g_0x007cf248; // best guess: g_hideChatWindow
extern int g_0x007cf24c; // best guess: g_hideMainMenuWindow
extern int g_0x007cf250; // best guess: g_waterEffectsEnabled
extern int g_0x007cf258; // best guess: g_smokeEffectsEnabled
extern "C" int g_0x007d0254;  // best guess: g_actionInProgress
extern int g_0x007f94f0; // best guess: pCamActor_




// 0x0054050c ExecuteCmd
int ExecuteCmd(int nCmd, int Down, int keyId)   // 0x0054050c
{
    char buf[0x100];
    int kidx; int allow;
    int* pv = &kidx;
    union { int (__cdecl* f)(); int (EQ_Main::*m)(); } ub;   // 0x00485184: the definer's free function IsPlaying, called with the target window in ECX as before (function level, as row 85)
    ub.f = &::IsPlaying;   // 0x00485184

    allow = 1;
    if (g_pCharSelS != 0) return 1;
    if (g_SafelockPassword[0] != 0) allow = 0;
    if ((char)g_pCharInfo->StunnedState > 2 || (g_pSelf != 0 && (char)g_pSelf->StandingState == 0x66))
        allow = 0;
    if (passed_solo != 0 || passed_tutorial != 0)
        allow = 1;

    kidx = nCmd * 4;
    int sc = ConvertScanCodeToChar(g_PrimaryKeyMap[nCmd] & 0xff);   // 0x00524e76; 0x007cd84c
    if (isprint(sc) && g_pEverQuest->TypingMode() != 0)  // 0x005c85f4; 0x0054042d
        return 1;


    int stateFlags;
    if (g_ScreenMode == 2) {
        if (g_mouse_screen_res_x == 0x320) stateFlags = 2;
        else if (g_mouse_screen_res_x == 0x400) stateFlags = 3;
        else if (g_mouse_screen_res_x == 0x500) stateFlags = 4;
        else stateFlags = (((g_mouse_screen_res_x != 0x640) - 1) & 4) + 1;
    } else {
        stateFlags = 0;
    }

    switch (nCmd) {
    case 63:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_pEverQuest->TypingMode() == 2) break;  // 0x0054042d
        {
            EQPlayer* tgt = g_pTarget;
            EQPlayer* self = g_pSelf;
            EQPlayer* newT;
            if (tgt == self) {
                unsigned short id = g_0x00799788;
                if (id > 0 && id < 0x1388) newT = g_EntityArray[id];
                else newT = 0;
                if (newT == 0) goto L_end;
                g_pTarget = newT;
                EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
                if (w == 0) goto L_end;
                w->NeedsRedraw = 1;
                break;
            } else {
                if (tgt != 0) g_0x00799788 = tgt->SpawnId;
                newT = self;
                g_pTarget = newT;
                EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
                if (w == 0) goto L_end;
                w->NeedsRedraw = 1;
                goto L_end;
            }
        }
        break;
    case 13:
        if (g_0x0079856c == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pChatManager == 0) break;   // 0x0063d5d0
            CChatWindow* cw = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (cw == 0) break;
            char* pname;
            if (g_pPetitionQWnd != 0 &&   // 0x0063d6ac
                (pname = g_pPetitionQWnd->GetCurrentPetitionersName()) != 0) // 0x0063d6ac; 0x0042e727
                sprintf(buf, "%s %s ",  // 0x005c5f6c; 0x005fc6dc
                             g_pStringTable->getString(STR_TELL_COMMAND, 0), pname); // 0x007f9490; 0x00550efe
            else
                sprintf(buf, "%s ",  // 0x005c5f6c; 0x0060c8e8
                             g_pStringTable->getString(STR_TELL_COMMAND, 0)); // 0x007f9490; 0x00550efe
            cw->GetInputWnd()->SetWindowTextA(CXStr(buf));   // 0x00414ce4
            cw->CWChatInput->SetFocus(); // 0x00572290
            g_0x0079856c = 0;
            break;
        } else {
            EQ_Guide* p = g_pGuide;
            if (p != 0 && p->Active != 0 && p->Page == 2)
                sprintf(g_pEverQuest->InputBuffer, "/tell %s ", p->Petition.char_name);  // 0x005c5f6c; 0x00613748
            else
                strcpy(g_pEverQuest->InputBuffer, "/tell ");  // 0x005c63c0; 0x00613740
            g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
            g_0x0079856c = 0;
        }
        break;
    case 59:
        if (g_0x0079856c == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pChatManager == 0) break;   // 0x0063d5d0
            CChatWindow* cw = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (cw == 0) break;
            if (g_LastTell[last_tell_index].name[0] == 0) {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                goto L_end;
            } else {
                if (strchr(g_LastTell[last_tell_index].name, '.') != 0) {  // 0x005c7cf0
                    if (g_LastTell[last_tell_index].name[0] == '.')
                        sprintf(buf, ";tell %s ",  // 0x005c5f6c; 0x00613734
                                     g_LastTell[last_tell_index].name + 1);
                    else
                        sprintf(buf, ";tell %s ",  // 0x005c5f6c; 0x00613734
                                     g_LastTell[last_tell_index].name);
                } else {
                    sprintf(buf, "%s %s ",  // 0x005c5f6c; 0x005fc6dc
                                 g_pStringTable->getString(STR_TELL_COMMAND, 0), // 0x007f9490; 0x00550efe
                                 g_LastTell[last_tell_index].name);
                }
                cw->GetInputWnd()->SetWindowTextA(CXStr(buf));   // 0x00414ce4
                cw->CWChatInput->SetFocus(); // 0x00572290
                g_0x0079856c = 0;
                break;
            }
        } else {
            if (g_LastTell[last_tell_index].name[0] == 0) {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                goto L_end;
            } else {
                sprintf(g_pEverQuest->InputBuffer, "/tell %s ",  // 0x005c5f6c; 0x00613748
                             g_LastTell[last_tell_index].name);
                g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
                g_0x0079856c = 0;
            }
        }
        break;
    case 100:
        if (g_0x0079856c == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pChatManager == 0) break;   // 0x0063d5d0
            CChatWindow* cw = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (cw == 0) break;
            if (g_LastTell[last_tell_index].name[0] == 0) {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS_KEY, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                goto L_end;
            } else {
                char* p = strchr(g_LastTell[last_tell_index].name, '.');  // 0x005c7cf0
                if (p != 0)
                    sprintf(buf, "%s %s ",  // 0x005c5f6c; 0x005fc6dc
                                 g_pStringTable->getString(STR_RTARGET, 0), p + 1); // 0x007f9490; 0x00550efe
                else
                    sprintf(buf, "%s %s ",  // 0x005c5f6c; 0x005fc6dc
                                 g_pStringTable->getString(STR_RTARGET, 0), g_LastTell[last_tell_index].name); // 0x007f9490; 0x00550efe
                cw->GetInputWnd()->SetWindowTextA(CXStr(buf));   // 0x00414ce4
                cw->CWChatInput->SetFocus(); // 0x00572290
                g_0x0079856c = 0;
                break;
            }
        } else {
            if (g_LastTell[last_tell_index].name[0] == 0) {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS_KEY, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                goto L_end;
            } else {
                sprintf(g_pEverQuest->InputBuffer, "/rtarget %s ",  // 0x005c5f6c; 0x00613724
                             g_LastTell[last_tell_index].name);
                g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
                g_0x0079856c = 0;
            }
        }
        break;
    case 60: case 61:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        if (g_bNewUI != 0) {
            if (g_pChatManager == 0) break;   // 0x0063d5d0
            CChatWindow* cw = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (cw == 0) break;
            buf[0] = 0;
            char* s1 = g_pStringTable->getString(STR_TELL_COMMAND, 0); // 0x007f9490; 0x00550efe
            char* s2 = g_pStringTable->getString(STR_RTARGET, 0); // 0x007f9490; 0x00550efe
            CXStr text = cw->GetInputText();
            char m;
            m = (text.CompareN(s1, strlen(s1), 0) == 0);  // 0x005c69d0
            if (m) {
                CycleNamesInTellList(nCmd != 60);   // 0x004f8531
                if (g_LastTell[last_tell_index].name[0] == 0) {
                    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                    break;
                } else if (strchr(g_LastTell[last_tell_index].name, '.') != 0) {  // 0x005c7cf0
                    if (g_LastTell[last_tell_index].name[0] == '.')
                        sprintf(buf, ";tell %s ", g_LastTell[last_tell_index].name + 1);  // 0x005c5f6c; 0x00613734
                    else
                        sprintf(buf, ";tell %s ", g_LastTell[last_tell_index].name);  // 0x005c5f6c; 0x00613734
                } else {
                    sprintf(buf, "%s %s ", s1, g_LastTell[last_tell_index].name);  // 0x005c5f6c; 0x005fc6dc
                }
            } else {
                m = (text.CompareN(s2, strlen(s2), 0) == 0);  // 0x005c69d0
                if (m) {
                    CycleNamesInTellList(nCmd != 60);   // 0x004f8531
                    if (g_LastTell[last_tell_index].name[0] == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS_KEY, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                        break;
                    } else {
                        char* p = strchr(g_LastTell[last_tell_index].name, '.');  // 0x005c7cf0
                        if (p != 0) p = p + 1;
                        else p = g_LastTell[last_tell_index].name;
                        sprintf(buf, "%s %s ", s2, p);  // 0x005c5f6c; 0x005fc6dc
                    }
                } else {
                    m = (text.CompareN(";tell", 5, 0) == 0);   // 0x0061371c
                    if (m) {
                        CycleNamesInTellList(nCmd != 60);   // 0x004f8531
                        if (g_LastTell[last_tell_index].name[0] == 0) {
                            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS_KEY, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                            break;
                        } else if (strchr(g_LastTell[last_tell_index].name, '.') != 0) {  // 0x005c7cf0
                            if (g_LastTell[last_tell_index].name[0] == '.')
                                sprintf(buf, ";tell %s ", g_LastTell[last_tell_index].name + 1);  // 0x005c5f6c; 0x00613734
                            else
                                sprintf(buf, ";tell %s ", g_LastTell[last_tell_index].name);  // 0x005c5f6c; 0x00613734
                        } else {
                            sprintf(buf, "%s %s ", s1, g_LastTell[last_tell_index].name);  // 0x005c5f6c; 0x005fc6dc
                        }
                    }
                }
            }
            if (buf[0] != 0) {
                cw->GetInputWnd()->SetWindowTextA(CXStr(buf));   // 0x00414ce4
                cw->CWChatInput->SetFocus(); // 0x00572290
                g_0x0079856c = 0;
            }
        } else {
            if (_strnicmp((g_pEverQuest->InputBuffer), "/tell", 5) == 0) {  // 0x005d6660; 0x0060c004
                CycleNamesInTellList(nCmd != 60);   // 0x004f8531
                if (g_LastTell[last_tell_index].name[0] == 0) {
                    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                    goto L_end;
                }
                sprintf((g_pEverQuest->InputBuffer), "/tell %s ", g_LastTell[last_tell_index].name);  // 0x005c5f6c; 0x00613748
                g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
            }
            if (_strnicmp((g_pEverQuest->InputBuffer), "/rtarget", 8) != 0) break;  // 0x005d6660; 0x0060b784
            CycleNamesInTellList(nCmd != 60);   // 0x004f8531
            if (g_LastTell[last_tell_index].name[0] == 0) {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_HAVE_NOT_RECEIVED_ANY_TELLS_KEY, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                goto L_end;
            }
            sprintf((g_pEverQuest->InputBuffer), "/rtarget %s ", g_LastTell[last_tell_index].name);  // 0x005c5f6c; 0x00613724
            g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
        }
        break;
    case 9:
        if (allow == 0) break;
        if (Down == 0) break;
        do_consider(0, g_0x0062ffe0);   // 0x004f6364
        break;
    case 10:
        if (allow == 0) break;
        if (Down == 0) break;
        {
            EQPlayer* pc = g_pControlledPlayer;
            if (pc->Race == 0x8f) break;   // a race id without a client text (GetRaceDesc names none): stays a number
            if (pc->Race == 0x8e) break;   // a race id without a client text (GetRaceDesc names none): stays a number
            if (pc->Race == RACE_HORSE) break;
            if (g_0x007985f8 != 0) break;
            if (pc->StandingState == 0x64) { pc->ChangeStance(0x6f); goto L_end; } // 0x0050be3c
            else if (pc->StandingState == 0x6f) { pc->ChangeStance(0x64); goto L_end; } // 0x0050be3c
        }
        break;
    case 12:
        if (allow == 0) break;
        if (g_ScreenMode == 3) break;
        if (Down == 0) break;
        if (is_right_mouse_down_from_dinput != 0) break;   // 0x00798616
        if (is_left_mouse_down_from_dinput != 0) break;   // 0x00798617
        if (g_WaitingForServerAck != 0) break;
        if (g_bNewUI != 0) {
            CInventoryWnd* iw = g_pInventoryWnd;   // 0x0063d650
            if (iw == 0) break;
            if (iw->Activated == 0) iw->Activate(); // 0x004214aa
            else iw->Deactivate();
            break;
        }
        if (g_WaitingForNPC != 0) break;
        {
            EQ_Main* d = g_pEQMain;  // EQ_Main (classic UI)
            if (d->CurrentScreen >= 6) break;
            if (d->CurrentScreen == 5) {
                d->Meditating = 0;
                g_pEQMain->SpellbookOpenTime = 0;  // EQ_Main (classic UI)
                g_pEQMain->Deactivate();  // EQ_Main (classic UI)
                g_pEQMain->CursorObject = 0;  // EQ_Main (classic UI)
                if (g_pCharInfo->Inventory[0] == 0) g_pDisplay->CursorHasItem = 0;
                g_pEQMain->ReturnScreen = 0;  // EQ_Main (classic UI)
                g_pEQMain->MemorizingSpellId = -1;  // EQ_Main (classic UI)
                g_pEQMain->LearningSpellId = -1;  // EQ_Main (classic UI)
                g_pEQMain->CurrentScreen = 4;  // EQ_Main (classic UI)
                g_pEQMain->LastActionCode = -1;  // EQ_Main (classic UI)
                g_pEQMain->PressedAction = -1;  // EQ_Main (classic UI)
                g_pEQMain->ReleasedAction = -1;  // EQ_Main (classic UI)
                g_pEQMain->NeedsRedraw = 1;  // EQ_Main (classic UI)
                g_pEQMain->Activate();  // EQ_Main (classic UI)
                g_pSelf->ChangeStance(0x64);  // 0x0050be3c
                break;
            }
            if (d->CurrentScreen == 4) {
                if (g_0x0063beb0 == 2) {
                    g_ScreenMode = 2;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                    break;
                }
                d->Deactivate();
                g_pEQMain->CurrentScreen = 0;  // EQ_Main (classic UI)
                g_pEQMain->Activate();  // EQ_Main (classic UI)
                break;
            }
            if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                g_0x0063beb0 = g_ScreenMode;
                g_ScreenMode = 1;
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            }
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->CurrentScreen = 4;  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
        }
        break;
    case 62:
        if (allow == 0) break;
        if (g_0x0079856c == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) break;
        if (g_0x00798748 != 0) {
            g_0x00798748 = 0;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FULLSCREEN_TRANSPARENT_POLYGONS_ARE_NOW_ON, 0), 0xd, 1);  // 0x007f9490; 0x00550efe ; 0x00537f99
        } else {
            g_0x00798748 = 1;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FULLSCREEN_TRANSPARENT_POLYGONS_ARE_NOW_OFF, 0), 0xd, 1);  // 0x007f9490; 0x00550efe ; 0x00537f99
        }
        break;
    case 14:
        if (allow == 0) break;
        if (g_0x0079856c == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pEverQuest->TypingMode() != 0) break;  // 0x0054042d
            {
                int x = (g_viewport_right + g_viewport_left) >> 1;
                int y = (g_viewport_bottom + g_viewport_top) >> 1;   // 0x0079854e
                int p = (int)g_pEverQuest->ClickedPlayer(x, y);  // 0x00547182
                if (p != 0) {
                    g_pEverQuest->LeftClickedOnPlayer((EQPlayer*)p);  // 0x0053271e
                    if (g_pTarget != 0 && g_pTarget->Type != 1) break;
                    g_pEverQuest->RightClickedOnPlayer((EQPlayer*)p);  // 0x00532949
                } else {
                    g_pEverQuest->ClickedSwitch(x, y);  // 0x00547034
                }
            }
        } else {
            if (g_p3DView == 0) break;
            if (g_pEverQuest->TypingMode() != 0) break;  // 0x0054042d
            {
                int x = (g_viewport_right + g_viewport_left) >> 1;
                int y = (g_viewport_bottom + g_viewport_top) >> 1;   // 0x0079854e
                g_p3DView->MouseUp(0, x, y); // 0x0043c8af
                if (g_pTarget != 0 && g_pTarget->Type != 1) break;
                g_p3DView->MouseUp(1, x, y); // 0x0043c8af
            }
        }
        break;
    case 87: case 88: case 129: case 130:
        if (g_0x0079856c == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pChatManager == 0) break;   // 0x0063d5d0
            CChatWindow* cw = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (cw == 0) break;
            char cmdbuf[4];
            switch (nCmd) {
            case 87:  strcpy(cmdbuf, "'"); break;  // 0x005c63c0; 0x0060c00c
            case 88:  strcpy(cmdbuf, ":"); break;  // 0x005c63c0; 0x005fe858
            case 129: strcpy(cmdbuf, ";"); break;  // 0x005c63c0; 0x00613718 ";"
            case 130: strcpy(cmdbuf, "/"); break;  // 0x005c63c0; 0x006001c4
            }
            cw->GetInputWnd()->SetWindowTextA(CXStr(cmdbuf));   // 0x00414ce4
            cw->CWChatInput->SetFocus(); // 0x00572290
            g_0x0079856c = 0;
            break;
        } else {
            switch (nCmd) {
            case 87:  strcpy(g_pEverQuest->InputBuffer, "'"); break;  // 0x005c63c0; 0x0060c00c
            case 88:  strcpy(g_pEverQuest->InputBuffer, ":"); break;  // 0x005c63c0; 0x005fe858
            case 129: strcpy(g_pEverQuest->InputBuffer, ";"); break;  // 0x005c63c0; 0x00613718;"
            case 130: strcpy(g_pEverQuest->InputBuffer, "/"); break;  // 0x005c63c0; 0x006001c4
            }
            g_0x0079856c = 0;
            g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
        }
        break;
    case 11:
        if (Down == 0) break;
        do_hail(g_pSelf, 0);   // 0x004f7ddd
        break;
    case 22:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_WaitingForNPC != 0) break;
        if (g_WaitingForServerAck != 0) break;
        {
            EQPlayer* self = g_pSelf;
            if (g_pTarget == self) {
                EQPlayer* e;
                for (e = g_pEntityList; e != 0; e = e->Next) {
                    if ((char)e->Unknown15C == 0 && e->PetOwnerSpawnId == self->SpawnId) break;
                }
                if (e != 0) g_pTarget = e;
            } else {
                g_pTarget = self;
                self->ActorInfo->GroupIndex = -1;
            }
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w == 0) goto L_end;
            w->NeedsRedraw = 1;
        }
        goto L_end;
    case 23: case 24: case 25: case 26: case 27:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_WaitingForNPC != 0) break;
        if (g_WaitingForServerAck != 0) break;
        {
            int idx = nCmd - 23;
            if (g_GroupNames[idx][0] == 0) break;   // 0x007912b5
            g_pSelf->ActorInfo->GroupIndex = idx;
            EQPlayer* p = g_GroupMembers[idx];
            EQPlayer* cur = g_pTarget;
            if (p != 0) {
                g_pTarget = p;
                if (cur == p) {
                    EQPMInfo* s = p->ActorInfo;
                    if (s != 0) {
                        unsigned short id = (unsigned short)s->PetID;
                        if (id != 0xffff) {
                            EQPlayer* n;
                            if (id > 0 && id < 0x1388) n = g_EntityArray[id];
                            else n = 0;
                            if (n != 0) g_pTarget = n;
                        }
                    }
                }
            } else {
                g_pTarget = 0;
            }
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w == 0) goto L_end;
            w->NeedsRedraw = 1;
        }
        goto L_end;
    case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pHotButtonWnd == 0) break;   // 0x0063d628
            g_pHotButtonWnd->DoHotButton(nCmd - 31, 0);   // 0x0063d628; 0x004209bd
            break;
        }
        g_pEQMain->doHotButton(nCmd + 0xa9, 0); // 0x00495861 (EQ_Main, the classic UI)
        g_pEQMain->NeedsRedraw = 1;  // EQ_Main (classic UI)
        goto L_end;
    case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
        if (allow == 0) break;
        if (Down == 0) break;
        g_HotkeyPage = (char)(nCmd - 41);   // 0x007f69f6
        if (g_bNewUI != 0) {
            if (g_pHotButtonWnd == 0) break;   // 0x0063d628
            g_pHotButtonWnd->UpdatePage(); // 0x0063d628; 0x00420969
            break;
        }
        g_pEQMain->NeedsRedraw = 1;  // EQ_Main (classic UI)
        goto L_end;
    case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58:
        if (allow == 0) break;
        if (Down == 0) break;
        {
            int idx = nCmd - 51;
            if (g_bNewUI != 0) {
                if (g_pCastSpellWnd == 0) break;   // 0x0063d648
                g_pCastSpellWnd->HandleSpellLeftClick(idx); // 0x0063d648; 0x0040a4f5
                break;
            }
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w->SpellGemState[idx] == 0 && g_pSelf->ActorInfo->CastingSpellId == -1) {
                short spellId = (unsigned short)g_pCharInfo->MemorizedSpell[idx];
                if (spellId == -1) break;
                if (w->CursorObject != 0) break;
                if (g_WaitingForServerAck != 0) break;
                if (g_WaitingForNPC != 0) break;
                if ((g_pCharInfo->*(char (EQ_Character::*)(int, short, int, short))&EQ_Character::CastSpell)(idx, spellId, 0, -1) == 0) break;  // 0x004c483b (re-typed: the caller's types kept)
                for (int i = 0; i < 8; i++) {
                    if (g_pEQMain->SpellGemState[i] == 0) g_pEQMain->SpellGemState[i] = 1;  // EQ_Main (classic UI)
                    g_pEQMain->SpellGemRecastReady[i] = 0;  // EQ_Main (classic UI)
                }
                break;
            }
            if ((w->*ub.m)() != 0)
                g_pCharInfo->StopSpellCast2(0);  // 0x004cb4e8
            else
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SPELL_NOT_RECOVERED, 0), 0x108, 1);  // 0x007f9490; 0x00550efe ; 0x00537f99
        }
        break;
    case 64:
        if (allow == 0) break;
        if (Down == 0) break;
        if (allowslashcommand() == 0) break;
        if (g_bNewUI != 0) {
            CSpellBookWnd* w = g_pSpellBookWnd;   // 0x0063d64c
            if (w == 0) break;
            if (w->Activated == 0) w->Activate();   // 0x0043441f
            else w->Deactivate();
            break;
        }
        if (g_pEQMain->CurrentScreen == 5) break;  // EQ_Main (classic UI)
        if (g_pCharInfo->IsSpellcaster() == 0) break;  // 0x004b8ea1
        {
            EQPlayer* p = g_pControlledPlayer;
            if (p != 0 && p->MovementSpeed > g_0x005e577c) {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_BE_COMPLETELY_STOPPED_BEFORE, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
                break;
            }
        }
        if ((char)g_pSelf->StandingState == 0x69) break;
        g_pEQMain->ReturnScreen = g_pEQMain->CurrentScreen;  // EQ_Main (classic UI)
        if (g_ScreenMode == 2) {
            g_0x0063beb0 = 2;
            g_ScreenMode = 1;
            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            g_pEQMain->ExecuteCmd_sit();  // EQ_Main (classic UI); 0x0048002c
            break;
        }
        if (g_pEQMain->CurrentScreen == 4) { g_pEQMain->ExecuteCmd_sit(); break; }  // EQ_Main (classic UI); 0x0048002c
        g_pEQMain->SpellbookOpenTime = g_pDisplay->GameTimeMs;  // EQ_Main (classic UI)
        break;
    case 65:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pActionsWnd == 0) break;   // 0x0063d660
            g_pActionsWnd->Activate(1); // 0x0063d660; 0x00402ae1
            g_pActionsWnd->StoreIniVis(); // 0x0063d660; 0x005701e0
            break;
        }
        if (g_pEQMain->CurrentScreen == 1) break;  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        g_pEQMain->CurrentScreen = 1;  // EQ_Main (classic UI)
        g_pEQMain->LastActionCode = -1;  // EQ_Main (classic UI)
        g_pEQMain->PressedAction = -1;  // EQ_Main (classic UI)
        g_pEQMain->ReleasedAction = -1;  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        break;
    case 66:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pActionsWnd == 0) break;   // 0x0063d660
            g_pActionsWnd->Activate(2); // 0x0063d660; 0x00402ae1
            g_pActionsWnd->StoreIniVis(); // 0x0063d660; 0x005701e0
            break;
        }
        if (g_pEQMain->CurrentScreen == 2) break;  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        g_pEQMain->CurrentScreen = 2;  // EQ_Main (classic UI)
        g_pEQMain->LastActionCode = -1;  // EQ_Main (classic UI)
        g_pEQMain->PressedAction = -1;  // EQ_Main (classic UI)
        g_pEQMain->ReleasedAction = -1;  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        break;
    case 67:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pActionsWnd == 0) break;   // 0x0063d660
            g_pActionsWnd->Activate(3); // 0x0063d660; 0x00402ae1
            g_pActionsWnd->StoreIniVis(); // 0x0063d660; 0x005701e0
            break;
        }
        if (g_pEQMain->CurrentScreen == 3) break;  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        g_pEQMain->CurrentScreen = 3;  // EQ_Main (classic UI)
        g_pEQMain->LastActionCode = -1;  // EQ_Main (classic UI)
        g_pEQMain->PressedAction = -1;  // EQ_Main (classic UI)
        g_pEQMain->ReleasedAction = -1;  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        break;
    case 68:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pActionsWnd == 0) break;   // 0x0063d660
            g_pActionsWnd->Activate(0); // 0x0063d660; 0x00402ae1
            g_pActionsWnd->StoreIniVis(); // 0x0063d660; 0x005701e0
            break;
        }
        if (g_pEQMain->CurrentScreen == 0) break;  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        g_pEQMain->CurrentScreen = 0;  // EQ_Main (classic UI)
        g_pEQMain->LastActionCode = -1;  // EQ_Main (classic UI)
        g_pEQMain->PressedAction = -1;  // EQ_Main (classic UI)
        g_pEQMain->ReleasedAction = -1;  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        break;
    case 74:
        if (allow == 0) break;
        if (Down == 0) break;
        g_RunMode ^= 1;   // 0x0079856d
        break;
    case 77:
        if (g_Voice == 0) break;
        PostMessageA(g_HWnd,0x4c8, 0, 0); // 0x005e3274
        break;
    case 69:
        if (allow == 0) break;
        if (Down == 0) break;
        g_pEverQuest->Who(g_0x0062ffe0);  // 0x0052f614
        break;
    case 70:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_InvitePending == 0 && g_pSelf->IsInvited() == 0)  // 0x0050c209
            g_pEverQuest->Invite();  // 0x005302c1
        else
            g_pEverQuest->AcceptGroupInvite();  // 0x0053069c
        break;
    case 71:
        if (allow == 0) break;
        if (Down == 0) break;
        g_pEverQuest->Disband();  // 0x00530829
        break;
    case 72:
        if (allow == 0) break;
        if (Down == 0) break;
        g_pEverQuest->Camp();  // 0x00530c7b
        break;
    case 73:
        if (allow == 0) break;
        if (Down == 0) break;
        if (allowslashcommand() == 0) break;
        g_pEverQuest->Sit();  // 0x00530bd1
        break;
    case 75:
        if (Down == 0) break;
        if (g_0x0079856c == 0) break;
        if (g_ClipPlane > 0) g_ClipPlane--;   // 0x00798b28
        g_0x00799660 = g_ClipPlane * g_0x005e6208;   // 0x00798b28
        if (g_0x00799660 < (0.1f)) g_0x00799660 = (0.1f);
        g_pEverQuest->saveOptions();  // 0x0053698a
        g_pEverQuest->saveOptions2();  // 0x00536b25
        break;
    case 76:
        if (Down == 0) break;
        if (g_0x0079856c == 0) break;
        if (g_ClipPlane < 0x14) g_ClipPlane++;   // 0x00798b28
        g_0x00799660 = g_ClipPlane * g_0x005e6208;   // 0x00798b28
        if (g_0x00799660 > 4.0f) g_0x00799660 = 4.0f;   // 0x005e44d8
        g_pEverQuest->saveOptions();  // 0x0053698a
        g_pEverQuest->saveOptions2();  // 0x00536b25
        break;
    case 127: case 128:
        if (Down == 0) break;
        if (g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        g_pEverQuest->InputBuffer[0] = 0;
        g_pEverQuest->UpdateChatIndex(0);  // 0x00536bae
        PostMessageA(g_HWnd,0x4c9, 0, 0); // 0x005e3274
        break;
    case 209:
        if (g_0x0079856c != 0) break;
        if (g_pTarget == 0) break;
        sprintf(g_pEverQuest->InputBuffer, "%s %s", g_pEverQuest->InputBuffer, g_pTarget->Name);  // 0x005c5f6c; 0x005fc4c4
        g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
        PostMessageA(g_HWnd,0x4ca, 0, 0); // 0x005e3274
        break;
    case 79:
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_0x0079856c == 0) break;
            if (g_pChatManager == 0) break;   // 0x0063d5d0
            CChatWindow* w = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (w == 0) break;
            w->HistoryBack(); // 0x0041487d
            w->CWChatInput->SetFocus(); // 0x00572290
            g_0x0079856c = 0;
            break;
        }
        if (g_pEverQuest->TypingMode() != 0 && g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        if (g_0x0079856c != 0) {
            g_0x0079856c = 0;
            g_pEverQuest->TextIORedrawPending = 1;
            g_pEverQuest->InputBuffer[0] = 0x2f;
            g_pEverQuest->InputBuffer[1] = 0;
        }
        if (g_TypedLineIndex < 0x27 && g_TypedLines[g_TypedLineIndex + 1][0] != 0) {   // 0x007cd64c
            g_TypedLineIndex++;   // 0x007cd64c
            strcpy(g_pEverQuest->InputBuffer, g_TypedLines[g_TypedLineIndex]);  // 0x007cd64c; 0x005c63c0
        }
        g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
        break;
    case 80:
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_0x0079856c == 0) break;
            if (g_pChatManager == 0) break;   // 0x0063d5d0
            CChatWindow* w = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (w == 0) break;
            w->HistoryForward(); // 0x004148fb
            w->CWChatInput->SetFocus(); // 0x00572290
            g_0x0079856c = 0;
            break;
        }
        if (g_pEverQuest->TypingMode() != 0 && g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        if (g_0x0079856c != 0) {
            g_0x0079856c = 0;
            g_pEverQuest->TextIORedrawPending = 1;
            g_pEverQuest->InputBuffer[0] = 0x2f;
            g_pEverQuest->InputBuffer[1] = 0;
        }
        if (g_TypedLineIndex > 0) {   // 0x007cd64c
            g_TypedLineIndex--;   // 0x007cd64c
            strcpy(g_pEverQuest->InputBuffer, g_TypedLines[g_TypedLineIndex]);  // 0x007cd64c; 0x005c63c0
        } else {
            g_pEverQuest->InputBuffer[0] = 0;
        }
        g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
        break;
    case 85:
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            CChatWindow* w = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (w == 0) break;
            w->PageUp(); // 0x00414ad9
            break;
        }
        {
            int lim = (g_ScreenMode == 2) ? g_0x007b9640 + g_0x00602240 - 2 : g_0x007986b0 + g_0x007b9640 - 2;
            Down = g_0x007b9640;
            nCmd = lim;
            if (Down <= lim) {
                do {
                    if (Down < 0x1f3 &&
                        strcmp(g_ChatBuffer[Down], "@") != 0)  // 0x00799D8D + Down*0x100; 0x005c6940; 0x005fc4e8
                        g_0x007b9640 = Down;
                    Down++;
                } while (Down <= (int)nCmd);
            }
        }
    up_display:
        g_pTextIO->up_display(); // 0x0049b7c6
        {
            int d = g_ChatBufferLineCount - 1;   // 0x007cd64e
            int off;
            if (d != 0) off = g_pTextIO->ThumbTravel * g_0x007b9640 / d;
            else off = 0;
            if (g_pTextIO->ThumbRect != 0) {
                g_pTextIO->ThumbRect[1] = g_pTextIO->ThumbMaxY - off;
                g_pTextIO->ThumbRect[3] = g_pTextIO->ThumbHeight + g_pTextIO->ThumbRect[1];
                CopyRect(g_pTextIO->ThumbDestRect, g_pTextIO->ThumbRect); // 0x005e32ac
            }
            g_pTextIO->NeedsRedraw = 1;
        }
        break;
    case 86:
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            CChatWindow* w = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (w == 0) break;
            w->PageDown(); // 0x00414b17
            break;
        }
        {
            int v = ((g_ScreenMode == 2) ? g_0x007b9640 - g_0x00602240 : g_0x007b9640 - g_0x007986b0) + 2;
            g_0x007b9640 = 0;
            if (v >= 0) g_0x007b9640 = v;
        }
        goto up_display;
    case 28:
        if (allow == 0) break;
        if (Down == 0) break;
        {
            EQPlayer* e = (EQPlayer*)(g_pDisplay->GetNearestPlayerInView(500.0f, 0)); // 0x004ac17f; 0x005e7370
            if (e == 0) goto L_end;
            g_pTarget = e;
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w == 0) goto L_end;
            w->NeedsRedraw = 1;
        }
        goto L_end;
    case 29:
        if (allow == 0) break;
        if (Down == 0) break;
        {
            EQPlayer* e = (EQPlayer*)(g_pDisplay->GetNearestPlayerInView(500.0f, 1)); // 0x004ac17f; 0x005e7370
            if (e == 0) break;
            EQPlayer* prev = g_pTarget;
            g_pTarget = e;
            if (e->Race < 0x8cd) {
                int r = e->BodyType;
                if (r == 0xb || r == 0x41 || r == 0x43 || r == 0x3c)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                    g_pTarget = prev;
            }
            if (e->Race == RACE_HORSE) {
                EQPMInfo* s = e->ActorInfo;
                if (s != 0) {
                    EQPlayer* t = s->Rider;
                    if (t != 0) g_pTarget = t;
                }
            }
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w == 0) goto L_end;
            w->NeedsRedraw = 1;
        }
        goto L_end;
    case 30:
        if (allow == 0) break;
        if (Down == 0) break;
        g_NetStatusToggle ^= 1;   // 0x007985ec
        break;
    case 8:
        if (allow == 0) break;
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            if (g_pSpellBookWnd->Activated != 0 && g_EverQuestinfo.AutoAttack == 0) {   // 0x0063d64c; 0x007f6ffe
                g_pEverQuest->dsp_chat(  // 0x00537f99
                    g_pStringTable->getString(STR_YOU_CANT_ATTACK_WITH_YOUR_SPELL, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                break;
            }
        } else {
            if (g_pEQMain->CurrentScreen == 5 && g_EverQuestinfo.AutoAttack == 0) break;  // EQ_Main (classic UI)
        }
        if (g_pMerchant != 0) break;
        if (g_pGMSpawn != 0) break;
        if (g_pBanker != 0) break;
        if ((char)g_pSelf->StandingState != 0x64 && g_EverQuestinfo.AutoAttack == 0) {
            if ((char)g_pSelf->StandingState == 0x66)
                g_pEverQuest->dsp_chat(  // 0x00537f99
                    g_pStringTable->getString(STR_NOT_IN_CONTROL, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            else
                g_pEverQuest->dsp_chat(  // 0x00537f99
                    g_pStringTable->getString(STR_YOU_MUST_BE_STANDING_TO_ATTACK, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            break;
        }
        g_EverQuestinfo.SetAutoAttack(g_EverQuestinfo.AutoAttack == 0);   // 0x005493b5
        if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;  // EQ_Main (classic UI)
        if (g_EverQuestinfo.AutoAttack != 0)   // 0x00798540 + 0x5EABE; 0x007f6ffe
            g_pEverQuest->dsp_chat(  // 0x00537f99
                g_pStringTable->getString(STR_AUTO_ATTACK_IS_ON, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        else
            g_pEverQuest->dsp_chat(  // 0x00537f99
                g_pStringTable->getString(STR_AUTO_ATTACK_IS_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        break;
    case 2:
        if (allow == 0) break;
        if (Down == 0) break;
        g_0x007ce054 = Down;
        break;
    case 1:
        if (allow == 0) break;
        if (Down == 0) break;
        g_0x00798600 ^= 1;
        if (g_0x00798600 == 0) break;
        g_KeyInputBack = 0;   // 0x007CE05C
        (*(short*)((unsigned char*)&g_0x00799750 + 0x2)) = 0;   // 0x00799752, left by address on purpose: only cleared, never read in our code, so it has no name
        break;
    case 3:
        if (g_bNewUI != 0) {
            CGemsGameWnd* w = g_pGemsGameWnd;   // 0x0063d6a4
            if (w != 0 && w->GameActive != 0 && w->IsPaused == 0) {
                w->ProcessMoveCurBlock(0); // 0x0041dbec
                break;
            }
        } else {
            EQ_Columns* c = g_pColumns;
            if (c != 0 && c->Active != 0 && c->IsPaused() == 0) { // 0x004cbd2c
                g_pColumns->MoveCurBlock(0); // 0x004ccb10
                break;
            }
        }
        if (allow == 0) break;
        g_KeyInputForward = Down;   // 0x007CE058
        if (Down == 0) { (*(short*)((unsigned char*)&g_0x00799750 + 0x0)) = 0; break; }   // 0x00799750, left by address on purpose: only cleared, never read in our code, so it has no name
        g_0x00798600 = 0;
        g_KeyInputBack = 0;   // 0x007CE05C
        (*(short*)((unsigned char*)&g_0x00799750 + 0x2)) = 0;   // 0x00799752, left by address on purpose: only cleared, never read in our code, so it has no name
        goto L_end;
    case 4:
        if (g_bNewUI != 0) {
            CGemsGameWnd* w = g_pGemsGameWnd;   // 0x0063d6a4
            if (w != 0 && w->GameActive != 0 && w->IsPaused == 0) {
                if (Down == 0) { w->ProcessMoveCurBlock(0); break; } // 0x0041dbec
                w->ProcessMoveCurBlock(0x3e8); // 0x0041dbec
                break;
            }
            if (allow == 0) break;
            g_KeyInputBack = Down;   // 0x007CE05C
            if (Down == 0) {
                (*(short*)((unsigned char*)&g_0x00799750 + 0x2)) = 0;   // 0x00799752, left by address on purpose: only cleared, never read in our code, so it has no name, left by address on purpose: only cleared, never read in our code, so it has no name
                break;
            }
            goto L_c4tail;
        } else {
            EQ_Columns* c; c = g_pColumns;
            if (c != 0 && c->Active != 0 && c->IsPaused() == 0) { // 0x004cbd2c
                if (Down == 0) { g_pColumns->MoveCurBlock(0); break; } // 0x004ccb10
                g_pColumns->MoveCurBlock(0x3e8); // 0x004ccb10
                break;
            }
            if (allow == 0) break;
            g_KeyInputBack = Down;   // 0x007CE05C
            if (Down == 0) {
                (*(short*)((unsigned char*)&g_0x00799750 + 0x2)) = 0;   // 0x00799752, left by address on purpose: only cleared, never read in our code, so it has no name, left by address on purpose: only cleared, never read in our code, so it has no name
                goto L_end;
            }
L_c4tail:
            g_0x00798600 = 0;
            g_KeyInputForward = 0;   // 0x007CE058
            (*(short*)((unsigned char*)&g_0x00799750 + 0x0)) = 0;   // 0x00799750, left by address on purpose: only cleared, never read in our code, so it has no name
            break;
        }
    case 5:
        if (g_bNewUI != 0) {
            CGemsGameWnd* w = g_pGemsGameWnd;   // 0x0063d6a4
            if (w != 0 && w->GameActive != 0 && w->IsPaused == 0) {
                if (Down == 0) break;
                w->ProcessMoveCurBlock(1); // 0x0041dbec
                break;
            }
        } else {
            EQ_Columns* c = g_pColumns;
            if (c != 0 && c->Active != 0 && c->IsPaused() == 0) { // 0x004cbd2c
                if (Down == 0) break;
                g_pColumns->MoveCurBlock(1); // 0x004ccb10
                break;
            }
        }
        if (allow == 0) break;
        g_0x007ce364 = 0;
        g_KeyInputRight = Down;   // 0x007CE060
        g_0x007ce368 = 0;
        if (Down != 0) {
            g_KeyInputLeft = 0;   // 0x007CE064
            g_TurnLeftSpeed = 0;   // 0x00799754
            break;
        }
        g_TurnRightSpeed = 0;   // 0x00799756
        break;
    case 6:
        if (g_bNewUI != 0) {
            CGemsGameWnd* w = g_pGemsGameWnd;   // 0x0063d6a4
            if (w != 0 && w->GameActive != 0 && w->IsPaused == 0) {
                if (Down == 0) break;
                w->ProcessMoveCurBlock(-1); // 0x0041dbec
                break;
            }
            if (allow == 0) break;
            g_0x007ce364 = 0;
            g_KeyInputLeft = Down;   // 0x007CE064
            g_0x007ce368 = 0;
            if (Down == 0) {
                g_TurnLeftSpeed = 0;   // 0x00799754
                break;
            }
            goto L_c6tail;
        } else {
            EQ_Columns* c; c = g_pColumns;
            if (c != 0 && c->Active != 0 && c->IsPaused() == 0) { // 0x004cbd2c
                if (Down == 0) break;
                g_pColumns->MoveCurBlock(-1); // 0x004ccb10
                break;
            }
            if (allow == 0) break;
            g_0x007ce364 = 0;
            g_KeyInputLeft = Down;   // 0x007CE064
            g_0x007ce368 = 0;
            if (Down == 0) {
                g_TurnLeftSpeed = 0;   // 0x00799754
                goto L_end;
            }
L_c6tail:
            g_KeyInputRight = 0;   // 0x007CE060
            g_TurnRightSpeed = 0;   // 0x00799756
            break;
        }
    case 198:
        if (allow == 0) break;
        g_0x007ce364 = Down;
        break;
    case 199:
        if (allow == 0) break;
        g_0x007ce368 = Down;
        break;
    case 18: case 19: case 111: case 112: case 113: case 114: case 115: case 116: case 205:
        *(int*)((char*)g_0x007ce04c + *pv) = Down;
        break;
    case 15:
        g_0x007ce088 = Down;
        if (g_bNewUI == 0) {
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w != 0 && w->CurrentScreen == 0xc) {
                if (Down == 0) break;
                w->NeedsRedraw = 1;
                g_pEQMain->ManualTopLine -= 0x12;  // EQ_Main (classic UI)
                if (g_pEQMain->ManualTopLine < 0) g_pEQMain->ManualTopLine = 0;  // EQ_Main (classic UI)
                break;
            }
        }
        if (Down != 0) {
            g_0x007ce08c = 0;
            g_PitchDownSpeed = 0;   // 0x0079974e
        } else {
            g_PitchUpSpeed = 0;   // 0x0079974c
        }
        break;
    case 16:
        g_0x007ce08c = Down;
        if (g_bNewUI == 0) {
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w != 0 && w->CurrentScreen == 0xc) {
                if (Down == 0) break;
                w->NeedsRedraw = 1;
                g_pEQMain->ManualTopLine += 0x12;  // EQ_Main (classic UI)
                if (g_pEQMain->ManualTopLine > g_pEQMain->ManualLineCount)  // EQ_Main (classic UI)
                    g_pEQMain->ManualTopLine = g_pEQMain->ManualLineCount;  // EQ_Main (classic UI)
                break;
            }
        }
        if (Down != 0) {
            g_0x007ce088 = 0;
            g_PitchUpSpeed = 0;   // 0x0079974c
        } else {
            g_PitchDownSpeed = 0;   // 0x0079974e
        }
        break;
    case 206:
        if (Down == 0) break;
        if (g_pEverQuest->TypingMode() != 0 && g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        if (g_bNewUI != 0) {
            if (g_pChatManager != 0) {   // 0x0063d5d0
                CChatWindow* w = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
                if (w != 0) {
                    if (g_0x0079856c == 0) {
                        strcpy(g_pEverQuest->InputBuffer, w->CWChatInput->GetWindowTextA().operator char*());  // 0x005c63c0
                        g_pEverQuest->InterpretCmd(g_pSelf, g_pEverQuest->InputBuffer);  // 0x0054572f
                        w->CWChatInput->ClrFocus(); // 0x005722c0
                        g_0x0079856c = 1;
                    } else {
                        w->CWChatInput->SetFocus(); // 0x00572290
                        g_0x0079856c = 0;
                    }
                }
            }
        } else {
            if (g_0x0079856c == 0)
                g_pEverQuest->InterpretCmd(g_pSelf, g_pEverQuest->InputBuffer);  // 0x0054572f
            g_0x0079856c ^= 1;
            g_pEverQuest->UpdateChatIndex(0);  // 0x00536bae
        }
        PostMessageA(g_HWnd, 0x4c9, 0, 0); // 0x005e3274
        break;
    case 20:
        if (allow == 0) break;
        if (Down == 0) break;
        g_0x007ce09c = Down;
        g_pDisplay->ToggleView(); // 0x004adc80
        break;
    case 17:
        if (allow == 0) break;
        if (Down == 0) break;
        g_0x007ce090 = Down;
        {
            int v = camera_view;   // 0x0063be68
            if (v != 0) {
                if (v == 1) g_Cameras[1].pitch = -100.0f;   // 0x007996B4
                else g_Cameras[v].pitch = 0.001f;   // 0x00799698 + v*0x1C
            } else {
                unsigned short k = g_pControlledPlayer->Race;
                if (k == RACE_HORSE || k == RACE_BOAT) g_pSelf->Pitch = 0.0f;
                else g_pControlledPlayer->Pitch = 0.0f;
            }
        }
        g_0x007ce088 = 0;
        g_0x007ce218 = 0;
        g_PitchUpSpeed = 0;   // 0x0079974c
        g_0x007ce08c = 0;
        g_0x007ce21c = 0;
        g_PitchDownSpeed = 0;   // 0x0079974e
        break;
    case 82:
        if (Down == 0) break;
        if (g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        if (g_pTextIO == 0) break;
        g_pEverQuest->UpdateChatIndex(g_pTextIO->CursorPos + 1);  // 0x00536bae
        UpdateKeyRepeat();   // 0x005404d8
        break;
    case 84:
        if (Down == 0) break;
        if (g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        g_pEverQuest->UpdateChatIndex(0xf4240);  // 0x00536bae
        break;
    case 83:
        if (Down == 0) break;
        if (g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        g_pEverQuest->UpdateChatIndex(0);  // 0x00536bae
        break;
    case 81:
        if (Down == 0) break;
        if (g_pEverQuest->TypingMode() != 2) break;  // 0x0054042d
        if (g_pTextIO == 0) break;
        g_pEverQuest->UpdateChatIndex(g_pTextIO->CursorPos - 1);  // 0x00536bae
        UpdateKeyRepeat();   // 0x005404d8
        break;
    case 7:
        if (allow == 0) break;
        if (Down == 0) break;
        g_MouseLookEnabled ^= 1;   // 0x00798571
        g_0x007ce068 = Down;
        g_MouseLook = (unsigned char)g_MouseLookEnabled;   // 0x00798b18; 0x00798571
        if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;  // EQ_Main (classic UI)
        if (g_MouseLookEnabled == 0)   // 0x00798571
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_MOUSE_CONTROL_DEACTIVATED, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
        else
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_MOUSE_CONTROL_ACTIVATED_USE_RIGHT_MOUSE, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
        break;
    case 21:
        if (Down == 0) break;
        g_0x007ce0a0 = Down;
        if (g_bNewUI != 0) {
            g_ScreenMode = (g_ScreenMode == 3) ? 2 : 3;
            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            goto L_end;
        }
        {
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w == 0) break;
            if (g_WaitingForNPC != 0) break;
            if (g_WaitingForServerAck != 0) break;
            if (w->CurrentScreen == 8) break;
            if (w->MenuPage != 0) {
                g_pEverQuest->saveOptions();  // 0x0053698a
                w = g_pEQMain;
            }
            w->MenuPage = 0;
            if (g_ScreenMode == 3) g_ScreenMode = 1;
            else g_ScreenMode++;
            if (g_ScreenMode != 3) g_0x0063beb0 = g_ScreenMode;
        }
        g_pEQMain->NeedsRedraw = 1;  // EQ_Main (classic UI)
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        goto L_end;
    case 78:
        if (allow == 0) break;
        if (Down == 0) break;
        g_0x00798ac4 = 1;
        g_pEverQuest->dsp_chat(  // 0x00537f99
            g_pStringTable->getString(STR_TAKING_A_SCREENSHOT, 0), 0xf, 1); // 0x007f9490; 0x00550efe
        break;
    case 202:
        fdebug("ExecuteCmd has received a CMD_EXITGAME.\n");   // 0x00564b10; 0x006136ec
        g_LeaveWorld = 1;   // 0x00799777
        break;
    case 200:
        if (Down == 0) break;
        if (allow == 0) break;
        g_pTarget = 0;
        g_0x007f94f4 = 0;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_NO_LONGER_HAVE_A_TARGET, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
        if (g_bNewUI != 0) {
            g_pDisplay->NewUIProcessEscape(); // 0x004a7a7c
            break;
        }
        {
            EQ_Main* w = g_pEQMain;  // EQ_Main (classic UI)
            if (w == 0) break;
            g_0x007f94f0 = 0;
            w->ProcessEscape(); // 0x00494ed4
        }
        break;
    case 119:
        if (g_bNewUI == 0) break;
        {
            CPetitionQWnd* p = g_pPetitionQWnd;   // 0x0063d6ac
            if (p == 0) break;
            if (Down == 0) break;
            if (p->Activated == 0) {
                if (g_pSelf == 0) break;
                if ((char)g_pSelf->IsGameMaster == 0) break;
                p->Activate(); // 0x0042d7c8
            } else {
                p->UndoCheckout(); // 0x0042e24a
                g_pPetitionQWnd->Deactivate();   // 0x0063d6ac
            }
        }
        g_pPetitionQWnd->StoreIniVis(); // 0x0063d6ac; 0x005701e0
        break;
    case 89:
        if (Down == 0) break;
        if (g_bNewUI != 0) break;
        if (g_LockWindows != 0) {   // 0x007cf22c
            g_LockWindows = 0;   // 0x007cf22c
            WritePrivateProfileStringA(g_0x005fb6b4, "LockWindows", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x006121b8; 0x00603da4
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FULLVIEW_WINDOWS_ARE_UNLOCKED, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
        } else {
            g_LockWindows = 1;   // 0x007cf22c
            WritePrivateProfileStringA(g_0x005fb6b4, "LockWindows", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x006121b8; 0x00603d60
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FULLVIEW_WINDOWS_ARE_LOCKED, 0));  // 0x007f9490; 0x00550efe ; 0x005380fd
        }
        break;
    case 90:
        if (Down == 0) break;
        if (g_HidePlayerWin != 0) {   // 0x007cf230
            g_HidePlayerWin = 0;   // 0x007cf230
            WritePrivateProfileStringA(g_0x005fb6b4, "HidePlayerWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x006121a8; 0x00603da4
            if (g_bNewUI != 0) {
                CPlayerWnd* w = g_pPlayerWnd;   // 0x0063d630
                if (w == 0) break;
                w->Activate();   // 0x0042edc7
                g_pPlayerWnd->StoreIniVis(); // 0x0063d630; 0x005701e0
                break;
            }
            { InitializeOverlayProperties_t* b = &g_pEQMain->PlayerWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->PlayerWin = g_pEQMain->PlayerWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
            break;
        }
        g_HidePlayerWin = 1;   // 0x007cf230
        WritePrivateProfileStringA(g_0x005fb6b4, "HidePlayerWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x006121a8; 0x00603d60
        if (g_bNewUI != 0) {
            CPlayerWnd* w = g_pPlayerWnd;   // 0x0063d630
            if (w == 0) break;
            w->Deactivate();
            g_pPlayerWnd->StoreIniVis(); // 0x0063d630; 0x005701e0
            break;
        }
        { InitializeOverlayProperties_t* b = &g_pEQMain->PlayerWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->PlayerWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        goto L_end;
    case 108:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CCompassWnd* w = g_pCompassWnd;   // 0x0063d69c
            if (w == 0) break;
            if (w->Activated == 0) w->Activate(); // 0x0041562a
            else w->Deactivate();
        }
        g_pCompassWnd->StoreIniVis(); // 0x0063d69c; 0x005701e0
        break;
    case 91:
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            CGroupWnd* w = g_pGroupWnd;   // 0x0063d608
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x0041f006
            g_pGroupWnd->StoreIniVis(); // 0x0063d608; 0x005701e0
            break;
        }
        if (g_HidePartyWin != 0) {   // 0x007cf234
            g_HidePartyWin = 0;   // 0x007cf234
            WritePrivateProfileStringA(g_0x005fb6b4, "HidePartyWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612198; 0x00603da4
            { InitializeOverlayProperties_t* b = &g_pEQMain->PartyWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->PartyWin = g_pEQMain->PartyWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
            break;
        }
        g_HidePartyWin = 1;   // 0x007cf234
        WritePrivateProfileStringA(g_0x005fb6b4, "HidePartyWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612198; 0x00603d60
        { InitializeOverlayProperties_t* b = &g_pEQMain->PartyWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->PartyWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        goto L_end;
    case 92:
        if (Down == 0) break;
        if (g_HideTargetWin != 0) {   // 0x007cf238
            g_HideTargetWin = 0;   // 0x007cf238
            WritePrivateProfileStringA(g_0x005fb6b4, "HideTargetWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612188; 0x00603da4
            if (g_bNewUI != 0) {
                CTargetWnd* w = g_pTargetWnd;   // 0x0063d624
                if (w == 0) break;
                w->Activate();   // Activate 0x0043777f
                g_pTargetWnd->StoreIniVis(); // 0x0063d624; 0x005701e0
                break;
            }
            { InitializeOverlayProperties_t* b = &g_pEQMain->TargetWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->TargetWin = g_pEQMain->TargetWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
            break;
        }
        g_HideTargetWin = 1;   // 0x007cf238
        WritePrivateProfileStringA(g_0x005fb6b4, "HideTargetWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612188; 0x00603d60
        if (g_bNewUI != 0) {
            CTargetWnd* w = g_pTargetWnd;   // 0x0063d624
            if (w == 0) break;
            w->Deactivate();
            g_pTargetWnd->StoreIniVis(); // 0x0063d624; 0x005701e0
            break;
        }
        { InitializeOverlayProperties_t* b = &g_pEQMain->TargetWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->TargetWin;  // EQ_Main (classic UI)
          b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        goto L_end;
    case 93:
        if (Down == 0) break;
        if (g_HideSpellsWin != 0) {   // 0x007cf23c
            g_HideSpellsWin = 0;   // 0x007cf23c
            WritePrivateProfileStringA(g_0x005fb6b4, "HideSpellsWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612178; 0x00603da4
            if (g_bNewUI != 0) {
                CCastSpellWnd* w = g_pCastSpellWnd;   // 0x0063d648
                if (w == 0) break;
                w->Activate(); // 0x0040a267
                g_pCastSpellWnd->StoreIniVis(); // 0x0063d648; 0x005701e0
                break;
            }
            { InitializeOverlayProperties_t* b = &g_pEQMain->SpellsWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->SpellsWin = g_pEQMain->SpellsWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
            break;
        }
        g_HideSpellsWin = 1;   // 0x007cf23c
        WritePrivateProfileStringA(g_0x005fb6b4, "HideSpellsWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612178; 0x00603d60
        if (g_bNewUI != 0) {
            CCastSpellWnd* w = g_pCastSpellWnd;   // 0x0063d648
            if (w == 0) break;
            w->Deactivate();
            g_pCastSpellWnd->StoreIniVis(); // 0x0063d648; 0x005701e0
            break;
        }
        { InitializeOverlayProperties_t* b = &g_pEQMain->SpellsWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->SpellsWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        goto L_end;
    case 94:
        if (Down == 0) break;
        if (g_HideBuffWin != 0) {   // 0x007cf240
            g_HideBuffWin = 0;   // 0x007cf240
            WritePrivateProfileStringA(g_0x005fb6b4, "HideBuffWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0061216c; 0x00603da4
            if (g_bNewUI != 0) {
                CBuffWindow* w = g_pBuffWindow;   // 0x0063d638
                if (w == 0) break;
                w->Activate(); // 0x00408f83
                g_pBuffWindow->StoreIniVis(); // 0x0063d638; 0x005701e0
                break;
            }
            { InitializeOverlayProperties_t* b = &g_pEQMain->AffectWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->AffectWin = g_pEQMain->AffectWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
            break;
        }
        g_HideBuffWin = 1;   // 0x007cf240
        WritePrivateProfileStringA(g_0x005fb6b4, "HideBuffWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0061216c; 0x00603d60
        if (g_bNewUI != 0) {
            CBuffWindow* w = g_pBuffWindow;   // 0x0063d638
            if (w == 0) break;
            w->Deactivate();
            g_pBuffWindow->StoreIniVis(); // 0x0063d638; 0x005701e0
            break;
        }
        { InitializeOverlayProperties_t* b = &g_pEQMain->AffectWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->AffectWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        goto L_end;
    case 95:
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            CHotButtonWnd* w = g_pHotButtonWnd;   // 0x0063d628
            if (w != 0) {
                if (w->Activated != 0) { w->Deactivate(); g_HideHotboxWin = 1; }   // 0x007cf244
                else { w->Activate(); g_HideHotboxWin = 0; } // 0x007cf244; 0x0041fac6
                g_pHotButtonWnd->StoreIniVis(); // 0x0063d628; 0x005701e0
            }
        } else if (g_HideHotboxWin != 0) {   // 0x007cf244
            g_HideHotboxWin = 0;   // 0x007cf244
            { InitializeOverlayProperties_t* b = &g_pEQMain->HotButtonWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->HotButtonWin = g_pEQMain->HotButtonWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
        } else {
            g_HideHotboxWin = 1;   // 0x007cf244
            { InitializeOverlayProperties_t* b = &g_pEQMain->HotButtonWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            { InitializeOverlayProperties_t* b = &g_pEQMain->HotButtonWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
        }
        if (g_HideHotboxWin == 1)   // 0x007cf244
            WritePrivateProfileStringA(g_0x005fb6b4, "HideHotboxWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0061215c; 0x00603d60
        else
            WritePrivateProfileStringA(g_0x005fb6b4, "HideHotboxWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0061215c; 0x00603da4
        goto L_end;
    case 96:
        if (Down == 0) break;
        if (g_bNewUI != 0) break;
        if (g_HideChatWin != 0) {   // 0x007cf248
            g_HideChatWin = 0;   // 0x007cf248
            WritePrivateProfileStringA(g_0x005fb6b4, "HideChatWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612150; 0x00603da4
            { InitializeOverlayProperties_t* b = &g_pEQMain->ChatWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->ChatWin = g_pEQMain->ChatWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
            break;
        }
        g_HideChatWin = 1;   // 0x007cf248
        WritePrivateProfileStringA(g_0x005fb6b4, "HideChatWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612150; 0x00603d60
        { InitializeOverlayProperties_t* b = &g_pEQMain->ChatWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->ChatWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        goto L_end;
    case 97:
        if (Down == 0) break;
        if (g_bNewUI != 0) {
            CActionsWnd* w = g_pActionsWnd;   // 0x0063d660
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else g_pActionsWnd->Activate(w->GetCurrentPageEnum()); // 0x0063d660; 0x00402d20 ; 0x00402ae1
            g_pActionsWnd->StoreIniVis(); // 0x0063d660; 0x005701e0
            break;
        }
        if (g_HideMainMenuWin != 0) {   // 0x007cf24c
            g_HideMainMenuWin = 0;   // 0x007cf24c
            WritePrivateProfileStringA(g_0x005fb6b4, "HideMainMenuWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612140; 0x00603da4
            { InitializeOverlayProperties_t* b = &g_pEQMain->MainMenuWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->MainMenuWin = g_pEQMain->MainMenuWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
            break;
        }
        g_HideMainMenuWin = 1;   // 0x007cf24c
        WritePrivateProfileStringA(g_0x005fb6b4, "HideMainMenuWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x00612140; 0x00603d60
        { InitializeOverlayProperties_t* b = &g_pEQMain->MainMenuWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->MainMenuWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        goto L_end;
    case 98:
        if (Down == 0) break;
        if ((g_pCharInfo->Expansions & 4) == 0 && g_pCharInfo->IsGameMaster == 0) break;
        if (g_bNewUI != 0) {
            CAAWnd* w = g_pAAWnd;   // 0x0063d604
            if (w != 0) {
                if (w->Activated == 0) { w->Activate(); g_0x007cf250 = 0; } // 0x00401db9
                else { w->Deactivate(); g_0x007cf250 = 1; }
                g_pAAWnd->StoreIniVis(); // 0x0063d604; 0x005701e0
            }
        } else if (g_0x007cf250 != 0) {
            g_0x007cf250 = 0;
            { InitializeOverlayProperties_t* b = &g_pEQMain->AltAdvWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->AltAdvWin = g_pEQMain->AltAdvWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
        } else {
            g_0x007cf250 = 1;
            { InitializeOverlayProperties_t* b = &g_pEQMain->AltAdvWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            { InitializeOverlayProperties_t* b = &g_pEQMain->AltAdvWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
        }
        if (g_0x007cf250 == 1)
            WritePrivateProfileStringA(g_0x005fb6b4, "HideAltAdvWin", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x006136dc; 0x00603d60
        else
            WritePrivateProfileStringA(g_0x005fb6b4, "HideAltAdvWin", "FALSE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x006136dc; 0x00603da4
        goto L_end;
    case 210:
        if (Down == 0) break;
        if (g_pCharInfo == 0) break;
        if (g_pSelf == 0) break;
        if (g_pSelf->ActorInfo == 0) break;
        if (g_pSelf->ActorInfo->Prototype == 0) break;
        if ((g_pCharInfo->Expansions & 0xc) == 0 && g_pCharInfo->IsGameMaster == 0) break;
        if (((AAInfoT*)g_pSelf->ActorInfo->Prototype)->f_3b0 == 0) {
            if (keyId != 0) break;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THIS_COMMAND_DOES_NOT_WORK_FOR, 0), 0xd, 1);  // 0x007f9490; 0x00550efe ; 0x00537f99
            break;
        }
        if (g_0x007cf258 != 0) {
            if (keyId != 0) break;
            if (g_bNewUI != 0) {
                CFacePick* w = g_pFacePick;   // 0x0063d5dc
                if (w == 0) break;
                w->Activate(); // 0x0041a316
                break;
            }
            if (g_pCharCreateS == 0) {
                g_pCharCreateS = new EQ_CharCreateS;
                g_pCharCreateS->Deactivate();
            }
            g_pCharCreateS->FeatureType = 1;
            if (g_ScreenMode != 2) {
                g_ScreenMode = 2;
                g_pEQMain->NeedsRedraw = 1;  // EQ_Main (classic UI)
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            }
            camera_view = 3;   // 0x0063be68
            g_pDisplay->SetCCreateCamera(0x64); // 0x0049fa4e
            { int k = camera_view;   // 0x0063be68
              g_Cameras[k].autoHeading = 0.001f;   // 0x00799694 + k*0x1C
              g_Cameras[k].heading = g_pSelf->Heading;   // 0x0079968C + k*0x1C
              float* pf = &g_Cameras[k].zoom; *pf = *pf + 1.5f;   // 0x00799688 + k*0x1C
              float* pg = &g_Cameras[k].pitch; *pg = 0.0f; }   // 0x00799698 + k*0x1C
            g_0x007cf258 = 0;
            g_pEQMain->FacePickerOptions = -1;  // EQ_Main (classic UI)
            { InitializeOverlayProperties_t* b = &g_pEQMain->FacePickerWin; b->Changed = 1; b->Visible = 1; }  // EQ_Main (classic UI)
            g_pEQMain->Deactivate();  // EQ_Main (classic UI)
            g_pEQMain->FacePickerWin = g_pEQMain->FacePickerWinLayout[stateFlags];  // EQ_Main (classic UI)
            g_pEQMain->Activate();  // EQ_Main (classic UI)
            break;
        }
        if (g_bNewUI != 0) {
            CFacePick* w = g_pFacePick;   // 0x0063d5dc
            if (w == 0) break;
            w->Deactivate();
            break;
        }
        if (g_pCharCreateS != 0) {
            g_pCharCreateS->FeatureType = 0;
            if (g_pCharCreateS != 0) delete g_pCharCreateS;
            g_pCharCreateS = 0;
        }
        g_pDisplay->SwitchToDefaultCameraMode(); // 0x004aca74
        g_Cameras[3].zoom = 30.0f;   // 0x007996DC
        g_Cameras[3].autoHeading = (0.001f);   // 0x007996E8
        g_Cameras[3].pitch = (0.001f);   // 0x007996EC
        g_Cameras[3].heading = 192.0f;   // 0x007996E0
        g_Cameras[3].height = 15.0f;   // 0x007996E4
        g_Cameras[3].viewAngle = 90.0f;   // 0x007996F0
        g_Cameras[3].userTurns = 1;   // 0x007996F4
        g_0x007cf258 = 1;
        g_pEQMain->FacePickerOptions = 0;  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->FacePickerWin; b->Changed = 1; b->Visible = 0; }  // EQ_Main (classic UI)
        g_pEQMain->Deactivate();  // EQ_Main (classic UI)
        { InitializeOverlayProperties_t* b = &g_pEQMain->FacePickerWin; b->Changed = 1; b->X = 0x7d0; b->Y = 0x7d0; }  // EQ_Main (classic UI)
        g_pEQMain->Activate();  // EQ_Main (classic UI)
        goto L_end;
    case 101:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CFriendsWnd* w = g_pFriendsWnd;   // 0x0063d600
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x0041c641
        }
        g_pFriendsWnd->StoreIniVis(); // 0x0063d600; 0x005701e0
        break;
    case 102:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CPetInfoWnd* w = g_pPetInfoWnd;   // 0x0063d5f0
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x0042cd0e
        }
        g_pPetInfoWnd->StoreIniVis(); // 0x0063d5f0; 0x005701e0
        break;
    case 103:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            COptionsWnd* w = g_pOptionsWnd;   // 0x0063d634
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x0042b25f
        }
        g_pOptionsWnd->StoreIniVis(); // 0x0063d634; 0x005701e0
        break;
    case 104:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CHelpWnd* w = g_pHelpWnd;   // 0x0063d5e8
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else {
                w->SetFile("help\\help.html"); // 0x0041f6ef; 0x00604524
                ((CContainerWnd*)(g_pHelpWnd))->Activate(); // 0x0063d5e8; 0x0041f6d3
            }
        }
        g_pHelpWnd->StoreIniVis(); // 0x0063d5e8; 0x005701e0
        break;
    case 105:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CSelectorWnd* w = g_pSelectorWnd;   // 0x0063d66c
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x0043210d
        }
        g_pSelectorWnd->StoreIniVis(); // 0x0063d66c; 0x005701e0
        break;
    case 106:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CVideoModesWnd* w = g_pVideoModesWnd;   // 0x0063d690
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate();   // 0x0043b943
        }
        g_pVideoModesWnd->StoreIniVis(); // 0x0063d690; 0x005701e0
        break;
    case 99:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CBazaarWnd* w = g_pBazaarWnd;   // 0x0063d670
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x00407550
        }
        g_pBazaarWnd->StoreIniVis(); // 0x0063d670; 0x005701e0
        break;
    case 107:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CBazaarSearchWnd* w = g_pBazaarSearchWnd;   // 0x0063d674
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x00405686
        }
        g_pBazaarSearchWnd->StoreIniVis(); // 0x0063d674; 0x005701e0
        break;
    case 110:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        {
            CMusicPlayerWnd* w = g_pMusicPlayerWnd;   // 0x0063d614
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x00428834
        }
        g_pMusicPlayerWnd->StoreIniVis(); // 0x0063d614; 0x005701e0
        break;
    case 109:
        if (Down == 0) break;
        if (g_bNewUI == 0) break;
        if ((g_pCharInfo->Expansions & 8) == 0 && g_test_server == 0) break;
        {
            CRaidWnd* w = g_pRaidWnd;   // 0x0063d618
            if (w == 0) break;
            if (w->Activated != 0) w->Deactivate();
            else w->Activate(); // 0x0042ffbc
        }
        g_pRaidWnd->StoreIniVis(); // 0x0063d618; 0x005701e0
        break;
    default:
L_end:
        break;
    }
    return 1;
}

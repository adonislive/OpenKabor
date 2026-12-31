#include "EQ_TextIO.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "EqSoundManager.h"
#include "EQMissile.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00798584[];   // container of the data around 0x00798584
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
// 0x004aaa1b CDisplay_RealRender_World -- full reconstruction (replaces asm stub)
// this = EBX (thiscall), /Os base, EBP frame, EDI = zero cache, ESI = const-1 cache

// ---- global scalars / pointers ----
#include <stdio.h>  // sprintf (the real C runtime header)
#include <float.h>  // _control87 (the real C runtime header)
#include "CDisplay.h"
#include "EQPlayer.h"
extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
#include "EQSwitch.h"
#include "EQEffect.h"   // g_pEffectList
extern "C" EQEffect* g_0x007f94b4;   // g_pEffectList; pinstEQEffect
extern "C" int g_0x005e8530;   // float const (dist clamp 600)
extern "C" float g_0x007f6f74;   // zoom factor float

// weather

// target

// ---- indirect (global function pointers) ----
extern "C" __declspec(dllimport) void __stdcall Sleep(int);// 0x005e315c Sleep

// ---- entity / actor structs (from twin 0x004aa9e2) ----
#include "EQ_Overlay.h"
#include "EQ_Main.h"

// process_physics / EqGetTime / missile helpers (cdecl frees)
struct EffectData;   // the definer's parameter type
void __cdecl process_physics(EQPlayer* ent, struct EQMissile* missile, EffectData* effectData);   // keeps the definer's parameter type (its link name)   // definer's C++ declaration (?process_physics@@YAXPAVEQPlayer@@PAUEQMissile@@PAUEffectData@@@Z) // 0x0054d964
#include "EQMisc.h"   // EqGetTime 0x004f35e0
class Util {   // the definer's class (?IsVoiceRecognitionActive@Util@@QAEHXZ, 0x0055833d)
public:
    int IsVoiceRecognitionActive();   // 0x0055833d
};



extern "C" int   g_0x007952fc; // g_world (int: rdplib.h's globals block says why)
extern "C" int   g_0x00621af8; // ambient light table base

// ---- net-status HUD ----
extern "C" unsigned char g_0x007985ec;   // g_NetStatusToggle (EQMisc.h; the byte it is)
extern "C" int   g_0x00805ca8; // g_rdp (int: rdplib.h's globals block says why)
// connection_get_perf_stats 0x0055ecd0 (rdplib.h)
// rdp_get_input_rate 0x0055e080 (rdplib.h)
void __cdecl DrawNetStatus(int, int, int, unsigned short, unsigned short, struct connection_t*, unsigned short, unsigned __int64, unsigned int);   // definer's C++ declaration (?DrawNetStatus@@YAXHHHGGPAUconnection_t@@G_KI@Z) // 0x0054d3ae


// ---- UI draw block (0x004ab1f3 - 0x004ab6d0) ----
extern "C" int g_0x0079856c;   // InChatMode (byte)
extern "C" __declspec(dllimport) void __stdcall SetRect(int* lprc, int l, int t, int r, int b); // 0x005e32b0 SetRect
extern int g_0x00602604; // UseVisActorList
extern int g_0x0063beb0; // oldScreenMode
extern short g_0x0063d6e0; // TargetSpawnID (word)
extern int g_0x0079867c; // g_movementStateFlags
extern int g_0x007986ac; // g_screenResolutionMode
extern int g_0x007986b8; // g_WeatherType (int, -1 sentinel)
extern int g_0x007986bc; // g_WeatherDensity (sprintf arg)
extern int g_0x007989d8; // security/toggle dword (XOR ESI)
extern int g_0x00798ad4; // g_shadowsEnabled
extern int g_0x007f9480; // g_bCallingRenderWorldSpecial
extern int g_0x007f9514; // 0x007f9514: the 128x32 net status overlay (CEverQuest::InitOverlays 0x00544b75 creates it; this function passes it to DrawNetStatus 0x0054d3ae and applies it)

#include "StringTable.h"
#include "CEverQuest.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)

// ---- render scene / DDrawUpdateDisplay 0x004ac9ed / distance (0x004ab6d0 - 0x004ab882) ----
extern "C" int g_0x00798ac4;   // g_isTargetWindowMinimized (byte)
extern "C" int g_0x0063b920;   // sky struct
void __cdecl CaptureScreenshot(void);   // definer's C++ declaration (?CaptureScreenshot@@YAXXZ) // 0x004aa6d1

// ---- trade / bag / bank / merchant / death (0x004ab882 - 0x004abc44) ----
extern int g_0x007f949c;       // EQItemList
extern "C" int g_0x007f950c;   // GuildChest

// 0x004aaa1b
#include "EQ_Character.h"
#include "EQ_Columns.h"
#include "EQ_ItemData.h"
#include "EQ_3DView.h"
#include "EQ_Guide.h"
#include "EQ_HSlider2.h"
// (AutoHelp pair; a trace of link 8447: copies fold only within one COMDAT selection type): eqgame keeps
// EQ_HSlider::AutoHelp 0x004979bc and EQ_HSlider2::AutoHelp 0x00498404 apart, so one was inline (pick any). EQ_HSlider2's
// is inline here, in its only caller, which emits the copy; the ordinary definer EQ_HSlider2/0x00498404 is retired.
// The definer's views (its own type names, so nothing clashes with this file's headers):
#include <string.h>  // strcpy
struct ah2_POINT { long x; long y; };
struct ah2_RECT { long left; long top; long right; long bottom; };
extern "C" __declspec(dllimport) int __stdcall PtInRect(ah2_RECT* lprc, ah2_POINT pt);  // 0x005e32a8
extern "C" short g_0x00798580;   // mouse_client_x
#include "EQ_Button.h"
inline void EQ_HSlider2::AutoHelp()   // 0x00498404
{
    char helpText[128];
    ah2_POINT pt;
    short hoveredId = -1;

    if (g_0x00798ad4 != 0 && g_pEQMain->HelpHoverFrames >= 3) {
        pt.x = (long)mouse_client_x;   // 0x00798580
        helpText[0] = '\0';
        pt.y = (long)mouse_client_y;   // 0x00798582

        if (Active != 0) {
            EQ_Button* button = Buttons;
            for (; button != 0; button = button->Next) {
                if (PtInRect((ah2_RECT*)button->Rect, pt) != 0) {   // 0x005e32a8
                    hoveredId = button->Id;
                    break;
                }
            }

            g_pEQMain->HoveredElementId = hoveredId;

            if (hoveredId != -1) {
                switch (hoveredId) {
                case 1: strcpy(helpText, "Finish quantity selection"); break;   // 0x006021d8
                case 2: strcpy(helpText, "Decrease quantity"); break;   // 0x006021f4
                case 3: strcpy(helpText, "Increase quantity"); break;   // 0x00602208
                case 4: strcpy(helpText, "Dragable slider to choose quantity"); break;   // 0x0060221c
                default:
                    g_pEQMain->HoveredElementId = (short)0xffff;
                    return;
                }
                g_pEQMain->DisplayAutoHelpText(   // 0x004891d5
                    pt.x, pt.y + 0x14, helpText, 10);
            }
        }
    }
}
#include "EQ_DragItem.h"
#include "EQItemList.h"
#include "EQ_Bag.h"
#include "EQ_Book.h"
#include "EQ_HSlider.h"
#include "EQ_Requestor.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // t3dParticleSystemSetNearClipPlane, t3dSetWorldTime, t3dGetCameraLocation, ...
extern "C" char string_RepopToHomeAtDeath[];   // 0x00604d90
extern "C" char g_0x005fba28[];   // 0x005fba28
void CDisplay::RealRender_World()
{
    char weatherBuffer[0x80];
    int sourceRect[4];
    perf_stats_t perfStats;
    int viewportRect[4];
    g_0x007989d8 ^= 1;
    UpdateMobileEmitterLocations();   // 0x004aa9e2 (the class's own member)
    SetupEmitterEnvironment(); // 0x004aa957
    g_pEqSoundManager->GetListenerEnvironment(); // 0x004d60e5
    if (SpecialEnvironment == 0) {
        SetGenericEnvironment(); // 0x004aa8ea
    }
    EQPlayer* self = g_pSelf;
    if (self != 0) {
        int cam = Camera;
        g_pEqSoundManager->SetListenerLocation( // 0x004d618f
            self->Y, self->X, self->Z, *(float*)(cam + 0x14));
    }
    g_pEqSoundManager->GiveTime(); // 0x004d54e4
    if (LightningFlash != 0) {
        LightningFlash = 0;
    }
    unsigned int now = (unsigned int)EqGetTime();
    GameTimeMs = now;
    t3dParticleSystemSetNearClipPlane(g_SpellParticleNearClipPlane);   // 0x007f9c4c; 0x007f6f74
    union { int (Util::*m)(); int (__cdecl* f)(); } nc;   // 0x0055833d: the member, called as before (no ECX set)
    nc.m = &Util::IsVoiceRecognitionActive;   // 0x0055833d
    if (nc.f() != 0) {
        Sleep(g_VRDelay); // 0x005e315c
    }
    if (g_bNewUI == 0 && g_0x00798ad4 != 0 && g_pEQMain != 0) {
        if (g_MouseDeltaX == 0 && g_MouseDeltaY == 0) {   // 0x00798588; 0x00798586
            now = GameTimeMs;
            if (now - (unsigned int)g_0x0079867c > 500) {
                g_0x0079867c = now;
                short uiCounter = g_pEQMain->HelpHoverFrames;
                if (uiCounter < 3) {
                    g_pEQMain->HelpHoverFrames = uiCounter + 1;
                }
            }
        } else {
            g_pEQMain->HelpHoverFrames = 0;
            if (g_pEQMain->HoveredElementId >= 0) {
                g_pEQMain->NeedsRedraw = 1;
            }
        }
    }
    t3dSetWorldTime(World, GameTimeMs);   // 0x007f9bb0
    if (g_pSwitchList != 0) {
        ProcessSwitches();   // 0x004a3237
    }
    if (g_pControlledPlayer != 0) {
        EQPMInfo* actor = g_pControlledPlayer->ActorInfo;
        actor->LastRenderTime = GameTimeMs;
    }
    UpdatePlayerVisibility(g_pSelf); // 0x004af894

    if (g_0x00602604 == 0) {
        for (EQPlayer* cur = g_pEntityList; cur != 0; cur = cur->Next) {
            if (cur == g_pControlledPlayer
                || (unsigned int)(GameTimeMs - (int)cur->ActorInfo->LastRenderTime) <= 0x2ee0
                || (cur->Type >= 1 && cur->MovementSpeed == 0.0f)   // 0x005e6f4c
                || cur->Race == RACE_SHIP) {
                ((int (__cdecl*)(int, int, int))process_physics)((int)cur, 0, 0);   // 0x0054d964; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                MovePlayer((EQPlayer*)((int)cur)); // 0x00504765
            }
        }
    } else {
        EQPlayer* ctrl = g_pControlledPlayer;
        if (((EQPMInfo*)ctrl->ActorInfo) != 0) {
            int att = (int)ctrl->ActorInfo->AttachedEntity;
            if (att != 0) {
                float savedZ = ((EQPlayer*)att)->Z;
                ((int (__cdecl*)(int, int, int))process_physics)(att, 0, 0);   // 0x0054d964; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                EQPlayer* att2 = g_pControlledPlayer->ActorInfo->AttachedEntity;
                if (att2->Z != savedZ && att2->Race != RACE_BOAT) {
                    att2->Z = savedZ;
                    g_pControlledPlayer->ActorInfo->AttachedEntity->MovementSpeedZ = 0.0f;
                    g_pControlledPlayer->ActorInfo->AttachedEntity->Pitch = 0.0f;
                }
                MovePlayer((EQPlayer*)((int)g_pControlledPlayer->ActorInfo->AttachedEntity)); // 0x00504765
                EQPlayer* att3 = g_pControlledPlayer->ActorInfo->AttachedEntity;
                if (att3->Z != savedZ && att3->Race != RACE_BOAT) {
                    att3->Z = savedZ;
                    g_pControlledPlayer->ActorInfo->AttachedEntity->MovementSpeedZ = 0.0f;
                }
            }
        }
        if (g_0x007f9480 == 0) {
            ((int (__cdecl*)(int, int, int))process_physics)((int)g_pControlledPlayer, 0, 0);   // 0x0054d964; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            MovePlayer(g_pControlledPlayer); // 0x00504765
            if (g_pSelf != g_pControlledPlayer) {
                ((int (__cdecl*)(int, int, int))process_physics)((int)g_pSelf, 0, 0);   // 0x0054d964; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                MovePlayer(g_pSelf); // 0x00504765
            }
        }
        int lastRefresh = NearbyActorsTime;
        if (lastRefresh == 0 || (unsigned int)(GameTimeMs - lastRefresh) > 0xfa) {
            NearbyActorsTime = GameTimeMs;
            t3dGetCameraLocation(Camera, &CameraY);   // 0x007f99d4
            if (Unknown0138 != 0) {
                t3dFreeMemory(Unknown0138);   // 0x007f99a8
                Unknown0138 = 0;
            }
            float dist = t3dGetCameraYon(Camera);   // 0x007f99e0
            if (dist > *(float*)&g_0x005e8530) dist = *(float*)&g_0x005e8530;
            int lst = s3dGetWorldVisibleActorList(World, 0, &CameraY, dist, 0x11, &NearbyActors);   // 0x007f9850
            NearbyActorCount = lst;
        }
        int idx = 0;
        int* entry = NearbyActors.List;
        while ((unsigned int)idx < (unsigned int)NearbyActorCount) {
            {
                if (*entry != 0) {
                    int att = *(int*)(*entry + 0x60);
                    if ((unsigned int)att > 0x10
                        && ((EQPlayer*)att)->StructType == 3
                        && att != (int)g_pControlledPlayer
                        && att != (int)g_pSelf
                        && att != (int)g_pControlledPlayer->ActorInfo->AttachedEntity
                        && ((unsigned int)(GameTimeMs - (int)((EQPlayer*)att)->ActorInfo->LastRenderTime) > 0x2ee0
                            ? ((((EQPlayer*)att)->Type >= 1
                                && ((EQPlayer*)att)->MovementSpeed == 0.0f)   // 0x005e6f4c
                               || passed_tutorial != 0)
                            : true)) {
                        ((int (__cdecl*)(int, int, int))process_physics)(att, 0, 0);   // 0x0054d964; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                        MovePlayer((EQPlayer*)(att)); // 0x00504765
                    }
                }
            }
            idx++;
            entry++;
        }
    }

    // missile loop
    EQMissile* m = g_pMissileList;
    while (m != 0) {
        EQMissile* nextM = m->Next;
        if (m->ActorInfo->ActorInstance == 0) {
            m->ProcessMissile();   // 0x0050315e
            if ((char)m->ActorInfo->MissileFinished == 1 && m != 0) {
                m->~EQMissile();   // 0x00502dfa
                ::operator delete(m);  // 0x005c63b3
            }
        } else if ((unsigned int)(GameTimeMs - (int)m->ActorInfo->PhysicsTimer) >= 0x21) {
            m->MissileAI();   // 0x00503582
            process_physics(0, m, 0);   // 0x0054d964 process_physics
            MoveMissile((char*)m); // 0x00503b12
        }
        m = nextM;
    }
    if (g_pEffectList != 0) {   // 0x007f94b4
        ProcessEffects(); // 0x004ac3ba
    }
    if (g_0x007f9480 == 0) {
        g_pCharInfo->DoPassageOfTime(); // 0x004c131d
    }

    // weather
    if (g_WeatherType != -1) {   // 0x007986b8
        sprintf((char*)((int)weatherBuffer), "%d", g_WeatherIntensity);  // 0x007986bc; 0x005c5f6c; 0x005fb348
        if (g_WeatherType == 1) {   // 0x007986b8
            do_snow(0, weatherBuffer);   // 0x004faf6c
            do_rain(0, g_0x005fba28);   // 0x004fabac; 0x005fba28
        } else {
            do_rain(0, weatherBuffer);   // 0x004fabac
            do_snow(0, g_0x005fba28);   // 0x004faf6c; 0x005fba28
        }
        g_WeatherType = -1;   // 0x007986b8
    }

    // target name-sprite tint
    unsigned short tsid = (unsigned short)g_0x0063d6e0;
    if (g_pTarget != 0) {
        if (tsid != 0 && tsid != g_pTarget->SpawnId) {
            EQPlayer* e;
            if (tsid > 0 && tsid < 0x1388) e = g_EntityArray[tsid];
            else e = 0;
            if (e != 0) SetNameSpriteTint(e); // 0x004b114d
            g_0x0063d6e0 = 0;
        }
        SetNameSpriteTint(g_pTarget); // 0x004b114d
        g_0x0063d6e0 = (short)g_pTarget->SpawnId;
    } else {
        if (tsid != 0) {
            EQPlayer* e;
            if (tsid > 0 && tsid < 0x1388) e = g_EntityArray[tsid];
            else e = 0;
            if (e != 0) SetNameSpriteTint(e); // 0x004b114d
            g_0x0063d6e0 = 0;
        }
    }

    // sky / ambient by TimeType
    char tt = g_ZoneInfo.TimeType;   // 0x0079892C
    if (tt == 2 || tt == 1 || tt == 5) {
        if (WeatherActive != 0) ProcessWeather(); // 0x004abfda
        ProcessSky(); // 0x004b1c47
    } else {
        SetAmbientLight(*(float*)((char*)&g_0x00621af8 // 0x004b234b
            + (unsigned)(SkyStep) * 4));
    }

    _control87(0xa031f, 0xf031f);  // 0x005c864a

    // ---- net-status HUD ----
    if (g_world != 0 && g_NetStatusToggle != 0) {   // 0x007985ec
        connection_get_perf_stats((connection_t*)g_world, &perfStats);   // 0x0055ecd0
        if (LastPerfStat != (int)perfStats.time_last_arrival
            || (unsigned int)((unsigned int)EqGetTime() - perfStats.time_last_arrival) > 1000) {
            int xPos = 0x186;
            int yPos = 0x12b;
            if (g_bNewUI != 0) {
                xPos = (int)g_viewport_left + 5;
                yPos = (int)g_viewport_top + 5;   // 0x0079854a
            } else if (g_ScreenMode == 2) {
                xPos = 5;
                yPos = 5;
            }
            if (g_ScreenMode != 3 && g_ScreenMode != 5) {
                ((int (__cdecl*)(int, int, int, int, int, int, int, unsigned __int64, int))DrawNetStatus)(g_0x007f9514, 0, 0, xPos, yPos, g_world,   // 0x0054d3ae (called in this file's own argument form)
                             *(int*)&perfStats.highest_seqnum_received, perfStats.recent_seqnum_history,   // label: the seqnum is passed with its padding word, as the callee's int parameter takes it
                             rdp_get_input_rate((rdp_t*)g_rdp));   // 0x0055e080
            }
            LastPerfStat = perfStats.time_last_arrival;
        }
        viewportRect[0] = 0; viewportRect[1] = 0; viewportRect[2] = 0x80; viewportRect[3] = 0x20;
        if (g_bNewUI == 0) {
            if (g_ScreenMode == 1) {
                if (g_0x007986ac == 4) {
                    t3dOverlayApply(g_0x007f9514, 0x366, 0x293, viewportRect);   // 0x007f9a7c
                } else if (g_0x007986ac == 3) {
                    t3dOverlayApply(g_0x007f9514, 0x2c6, 0x23b, viewportRect);   // 0x007f9a7c
                } else if (g_0x007986ac == 2) {
                    t3dOverlayApply(g_0x007f9514, 0x246, 0x1bb, viewportRect);   // 0x007f9a7c
                } else if (g_0x007986ac == 1) {
                    t3dOverlayApply(g_0x007f9514, 0x1d6, 0x167, viewportRect);   // 0x007f9a7c
                } else if (g_0x007986ac == 0) {
                    t3dOverlayApply(g_0x007f9514, 0x186, 0x12b, viewportRect);   // 0x007f9a7c
                }
            } else if (g_ScreenMode == 2) {
                t3dOverlayApply(g_0x007f9514, 5, 5, viewportRect);   // 0x007f9a7c
            }
        } else if (g_ScreenMode == 1 || g_ScreenMode == 2) {
            t3dOverlayApply(g_0x007f9514, (int)g_viewport_left + 5, (int)g_viewport_top + 5, viewportRect);   // 0x007f9a7c; 0x0079854a
        }
    }

    // ---- UI draw (0x004ab1f3) ----
    if (g_bNewUI == 0) {
        if (g_ScreenMode == 1) {
            if (g_pEverQuest->GameState == 5) {
                if (g_pEQMain != 0 && g_pEQMain->CurrentScreen >= 8) {
                    if (g_pDragItem != 0) g_pDragItem->CalcRedraw(); // 0x0044bdb9
                    if (g_pEQMain != 0) g_pEQMain->draw(); // 0x00454aa1
                    if (g_pDragItem != 0) g_pDragItem->draw(); // 0x0044c2fe
                } else {
                    if (g_pDragItem != 0) g_pDragItem->CalcRedraw(); // 0x0044bdb9
                    if (g_pEverQuest->TextIORedrawPending != 0) {
                        g_pEverQuest->TextIORedrawPending = 0;
                        if (g_pTextIO != 0) g_pTextIO->NeedsRedraw = 1;
                    }
                    if (g_pEQMain != 0) {
                        if (g_pEQMain->ShowCharacterDoll != 0
                            && g_pControlledPlayer->ActorInfo->IsBlind == 0) {
                            renderDoll(); // 0x0049f61b
                        }
                        if (g_pEQMain != 0) {
                            g_pEQMain->draw(); // 0x00454aa1
                            g_pEQMain->FrameFlip ^= 1;
                        }
                    }
                    if (g_pColumns != 0) g_pColumns->draw(); // 0x004cbe5f
                    if (g_pTextIO != 0
                        && (g_pEQMain == 0 || g_pEQMain->SocialEditOpen == 0)) {
                        if (*(unsigned char*)&g_0x0079856c != 0) {
                            short cnt = g_pTextIO->InputSlide;
                            if (cnt > 0) {
                                g_pTextIO->InputSlide = cnt - 1;
                                g_pTextIO->NeedsRedraw = 1;
                            }
                        } else {
                            short cnt = g_pTextIO->InputSlide;
                            if (cnt < 3) {
                                g_pTextIO->InputSlide = cnt + 1;
                                g_pTextIO->NeedsRedraw = 1;
                            }
                        }
                        g_pEverQuest->dsp_chat_input(); // 0x00537f34
                    }
                    if (g_pGuide != 0) g_pGuide->draw(); // 0x0044dd0b
                    if (g_pItemData != 0) g_pItemData->draw(); // 0x0044fe20
                    if (g_pBook != 0) g_pBook->draw(); // 0x0043f48a
                    if (g_p3DView != 0 && g_pEQMain != 0
                        && g_pEQMain->CurrentScreen < 5
                        && g_pBook->Active == 0) {
                        g_p3DView->DisplaySpells(); // 0x0043c1a7
                    }
                    if (g_pBag1 != 0) g_pBag1->draw(); // 0x0043e1b5
                    if (g_pBag2 != 0) g_pBag2->draw(); // 0x0043e1b5
                    if (g_pHSlider != 0) g_pHSlider->draw(); // 0x00497aad
                    if (g_pHSlider2 != 0) g_pHSlider2->draw(); // 0x004984f5
                    if (g_pRequestor != 0) g_pRequestor->draw(); // 0x004967a6
                    if (g_pDragItem != 0) g_pDragItem->draw(); // 0x0044c2fe
                    if (g_pEQMain != 0) {
                        g_pEQMain->HoveredElementId = -1;
                        if (g_pHSlider2 != 0 && g_pEQMain->HoveredElementId == -1)
                            g_pHSlider2->AutoHelp(); // 0x00498404
                        if (g_pHSlider != 0 && g_pEQMain->HoveredElementId == -1)
                            g_pHSlider->AutoHelp(); // 0x004979bc
                        if (g_pBag2 != 0 && g_pEQMain->HoveredElementId == -1)
                            g_pBag2->AutoHelp(); // 0x0043d63d
                        if (g_pBag1 != 0 && g_pEQMain->HoveredElementId == -1)
                            g_pBag1->AutoHelp(); // 0x0043d63d
                        if (g_pBook != 0 && g_pEQMain->HoveredElementId == -1)
                            g_pBook->AutoHelp(); // 0x0043f382
                        if (g_pEQMain->HoveredElementId == -1)
                            g_pEQMain->AutoHelp(); // 0x0048977a
                    }
                }
            }
        } else if (g_ScreenMode == 2) {
            if (g_pEverQuest->GameState == 5) {
                if (g_pDragItem != 0) g_pDragItem->CalcRedraw(); // 0x0044bdb9
                if (g_pEQMain != 0) {
                    g_pEQMain->draw(); // 0x00454aa1
                    g_pEQMain->FrameFlip ^= 1;
                }
                if (g_pColumns != 0) g_pColumns->draw(); // 0x004cbe5f
                if (g_pTextIO != 0
                    && (g_pEQMain == 0 || g_pEQMain->SocialEditOpen == 0)) {
                    if (*(unsigned char*)&g_0x0079856c != 0) {
                        short cnt = g_pTextIO->InputSlide;
                        if (cnt > 0) {
                            g_pTextIO->InputSlide = cnt - 1;
                            g_pTextIO->NeedsRedraw = 1;
                        }
                    } else {
                        short cnt = g_pTextIO->InputSlide;
                        if (cnt < 3) {
                            g_pTextIO->InputSlide = cnt + 1;
                            g_pTextIO->NeedsRedraw = 1;
                        }
                    }
                    g_pEverQuest->dsp_chat_input(); // 0x00537f34
                }
                if (g_pGuide != 0) g_pGuide->draw(); // 0x0044dd0b
                if (g_p3DView != 0 && g_pEQMain != 0
                    && g_pEQMain->CurrentScreen < 5) {
                    g_p3DView->DisplaySpells(); // 0x0043c1a7
                }
                if (g_pBag1 != 0) g_pBag1->draw(); // 0x0043e1b5
                if (g_pBag2 != 0) g_pBag2->draw(); // 0x0043e1b5
                if (g_pEQMain != 0) g_pEQMain->ShowAltPopupNames(); // 0x004893f9
                if (g_pHSlider != 0) g_pHSlider->draw(); // 0x00497aad
                if (g_pHSlider2 != 0) g_pHSlider2->draw(); // 0x004984f5
                if (g_pRequestor != 0) g_pRequestor->draw(); // 0x004967a6
                if (g_pDragItem != 0) g_pDragItem->draw(); // 0x0044c2fe
                if (g_pItemData != 0) g_pItemData->draw(); // 0x0044fe20
            }
        } else if (g_ScreenMode == 3) {
            void (__stdcall *setRect)(int*, int, int, int, int) = SetRect; // 0x005e32b0
            setRect(viewportRect, (int)g_viewport_right / 2 - 10, (int)g_viewport_bottom / 2 - 10, (int)g_viewport_right / 2 + 10, (int)g_viewport_bottom / 2 + 10);   // 0x0079854e
            setRect(sourceRect, 0x78, 0, 0x8c, 0x14);
            g_pEQMain->drawExplicit(g_pEQMain->OverlayHandle, // 0x0046a109
                                                 (int)sourceRect, (int*)((int)viewportRect));
        }
        if (g_pEQMain != 0) g_pEQMain->NeedsFullRedraw = 0;
        if (g_pTextIO != 0) g_pTextIO->NeedsFullRedraw = 0;
    } else {
        if (g_ScreenMode == 2 && g_pEverQuest->GameState == 5 && g_pGuide != 0) {
            g_pGuide->draw(); // 0x0044dd0b
        }
    }

    // ---- render scene (0x004ab6d0) ----
    if (g_bNewUI == 0 && g_pEQMain != 0
        && g_pEQMain->CurrentScreen == 5) {
      if (g_ScreenMode == 1) {
      } else {
        if (g_0x007986ac != -1) {
            OffsetRenderWindow(); // 0x0049f494
        }
        if (SkyMode != 0 && WeatherActive == 0) {
            t3dSetSky((int)&g_0x0063b920, SkyType);   // 0x007f9ba0
            t3dRenderPartialScene(World, RenderContext, Camera, &g_0x0063b920);   // 0x007f9aa8
        } else {
            t3dRenderPartialScene(World, RenderContext, Camera, 0);   // 0x007f9aa8
        }
        if (g_pSelf->ActorInfo->IsBlind != 0) {
            t3dClearRenderToBlack(0);   // 0x007f98ac
        }
        if (g_0x007986ac != -1) {
            ResetRenderWindow(); // 0x0049f5d8
        }
      }
    } else {
        if (g_0x007986ac != -1) {
            OffsetRenderWindow(); // 0x0049f494
        }
        if (SkyMode != 0 && WeatherActive == 0) {
            t3dSetSky((int)&g_0x0063b920, SkyType);   // 0x007f9ba0
            t3dRenderPartialScene(World, RenderContext, Camera, &g_0x0063b920);   // 0x007f9aa8
        } else {
            t3dRenderPartialScene(World, RenderContext, Camera, 0);   // 0x007f9aa8
        }
        if (g_pSelf->ActorInfo->IsBlind != 0) {
            t3dClearRenderToBlack(0);   // 0x007f98ac
        }
        if (g_0x007986ac != -1) {
            ResetRenderWindow(); // 0x0049f5d8
        }
    }
    if (*(unsigned char*)&g_0x00798ac4 != 0) {
        CaptureScreenshot();   // 0x004aa6d1
        *(unsigned char*)&g_0x00798ac4 = 0;
    }
    DDrawUpdateDisplay(); // 0x004ac9ed

    // ---- distance / proximity checks (0x004ab7a2) ----
    if (g_bNewUI == 0 && g_pEQMain != 0
        && g_pEQMain->CurrentScreen != 8) {
        if (g_pBanker != 0
            && g_pDisplay->PlayerDistance(g_pBanker, g_pSelf, 1.0f) // 0x004b1f80
               > 20.0f) {   // 0x005e3840
            g_pEverQuest->LeaveBankMode(true); // 0x00528c88
        }
        if (g_pGMSpawn != 0
            && g_pDisplay->PlayerDistance(g_pGMSpawn, g_pSelf, 1.0f) // 0x004b1f80
               > 20.0f) {   // 0x005e3840
            g_pEverQuest->LeaveGuildMaster(); // 0x00528b99
        }
        if (g_pCorpse != 0) {
            float threshold = g_pCorpse->ModelHeightOffset;
            threshold *= 1.5f;   // 0x005e4f50
            threshold += 20.0f;   // 0x005e3840
            float dist = g_pDisplay->PlayerDistance( // 0x004b1f80
                             g_pCorpse, g_pSelf, 0.0f);
            if (dist > threshold) {
                g_pEQMain->ClearLoot(); // 0x0047f279
            }
        }
        if (g_pEQMain->TradeOpen != 0 && g_pTradeTarget != 0
            && g_pDisplay->TrueDistance( // 0x004b1ed3
                   g_pSelf->Y, g_pSelf->X,
                   g_pSelf->Z, g_pTradeTarget->Y,
                   g_pTradeTarget->X,
                   g_pTradeTarget->Z, 1.0f)
               > g_pTradeTarget->ModelHeightOffset + 25.0f) {
            g_pEQMain->cancelTrade(); // 0x00470ee3
        }
        if (g_pEQMain->WorldContainer != 0 && g_pBag1 != 0
            && (int)g_pBag1->Container == (int)g_pEQMain->WorldContainer) {
            int item = ((EQItemList*)g_pEQItemList)->get_item(g_pEQMain->WorldContainerId); // 0x007f949c; 0x004eeec7
            if (item != 0
                && TrueDistance( // 0x004b1ed3
                       g_pControlledPlayer->Y, g_pControlledPlayer->X,
                       g_pControlledPlayer->Z, *(float*)(item + 0x98),
                       *(float*)(item + 0x94), *(float*)(item + 0x90), 1.0f)
                   > 20.0f) {   // 0x005e3840
                g_pBag1->Deactivate();
            }
        }
        if (g_pEQMain->WorldContainer != 0 && g_pBag2 != 0
            && (int)g_pBag2->Container == (int)g_pEQMain->WorldContainer) {
            int item = ((EQItemList*)g_pEQItemList)->get_item(g_pEQMain->WorldContainerId); // 0x007f949c; 0x004eeec7
            if (item != 0
                && TrueDistance( // 0x004b1ed3
                       g_pControlledPlayer->Y, g_pControlledPlayer->X,
                       g_pControlledPlayer->Z, *(float*)(item + 0x98),
                       *(float*)(item + 0x94), *(float*)(item + 0x90), 1.0f)
                   > 20.0f) {   // 0x005e3840
                g_pBag2->Deactivate();
            }
        }
        if (g_pEQMain->Active != 0
            && g_pEQMain->BankOpen != 0
            && g_pEQMain->HouseBankOpen != 0
            && g_0x007f950c != 0
            && g_pDisplay->TrueDistance( // 0x004b1ed3
                   g_pSelf->Y, g_pSelf->X,
                   g_pSelf->Z, *(float*)(g_0x007f950c + 0x34),
                   *(float*)(g_0x007f950c + 0x38), *(float*)(g_0x007f950c + 0x3c), 1.0f)
               > 20.0f) {   // 0x005e3840
            g_pEQMain->ClearHouseBank(); // 0x00494e20
        }
        if (g_pEQMain->IsActive() != 0 // 0x0049cdab
            && g_pEQMain->MerchantOpen != 0
            && g_pMerchant != 0
            && g_pDisplay->PlayerDistance(g_pMerchant, g_pSelf, 1.0f) // 0x004b1f80
               > 20.0f) {   // 0x005e3840
            g_pEQMain->ClearItems(); // 0x0047f0bb
        }
        if (g_pEQMain->InspectActive != 0) {
            int att = (int)g_pEQMain->InspectTarget;
            if (att == 0 || ((EQPlayer*)att)->Type != 0
                || g_pDisplay->PlayerDistance((EQPlayer*)att, g_pSelf, 1.0f) // 0x004b1f80
                   > 20.0f) {   // 0x005e3840
                if (g_0x0063beb0 == 2) {
                    g_ScreenMode = 2;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                    g_pEQMain->PreviousScreen = 0;
                }
                g_pEQMain->Deactivate();   // vtable[2]
                g_pEQMain->CurrentScreen =
                    g_pEQMain->PreviousScreen;
                g_pEQMain->Activate();   // vtable[1]
            }
        }
    }

    // ---- death / repop (0x004abb89) ----
    if (g_pSelf->Type > 1) {
        int dt = (int)g_pSelf->ActorInfo->DeathTimer;
        if (dt != 0) {
            if (dt == 1) {
                if (g_pEQMain != 0) {
                    g_pEQMain->NeedsRedraw = 1;
                }
                g_pSelf->ActorInfo->DeathTimer = 0;
                g_pEverQuest->PrepareLocalPCForRepop(); // 0x0052b067
                g_pEverQuest->MoveToZone( // 0x00546081
                    g_pCharInfo->BindZoneId[0], string_RepopToHomeAtDeath, 1, 0xa);   // 0x00604d90
                SwitchToDefaultCameraMode(); // 0x004aca74
            } else if ((unsigned int)(GameTimeMs - dt) > 0x7d0) {
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_RETURNING_TO_HOME_POINT_PLEASE_WAIT, 0)), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
                g_pSelf->ActorInfo->DeathTimer = 1;
            }
        }
    }
}

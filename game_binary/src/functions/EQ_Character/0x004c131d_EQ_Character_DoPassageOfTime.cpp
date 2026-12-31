extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQ_Bag.h"
#include "Packets.h"   // the message records this file uses
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_ItemData.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern "C" const float g_0x005e577c;   // 0.01f at 0x005e577c (data placement: eqgame reads this one; the literal is 0x005e6200)
extern "C" unsigned char g_0x00606578[];   // container of the data around 0x00606578
extern "C" unsigned char g_0x0063d744[];   // container of the data around 0x0063d744
extern "C" unsigned char g_0x0063db28[];   // container of the data around 0x0063db28
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x00798614[];   // container of the data around 0x00798614
// 0x004c131d EQ_Character_DoPassageOfTime  [real_cpp reconstruction, front-to-back]
// FPO frameless, this=ESI, member fn (ECX=this), /Os base. EBP=0 const, EBX=1 const (compiler hoist).

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
}
#include <stdlib.h>  // _itoa, atoi (the real C runtime header)
#include <string.h>  // _strnicmp, strcpy, strlen, strstr (the real C runtime header)
#include <math.h>  // cos, fabs, sin (the real C runtime header)
#include <time.h>  // time (the real C runtime header)
#include "EQMisc.h"   // EqGetTime 0x004f35e0; EQSOCIAL, g_Socials
#include "SkillManager.h"
extern "C" {
    void send_message(void* world, int op, void* buf, int sz, int flag);  // 0x0054e51a; send_message/OpCode
    bool IsValidSpellIndex(int);                                // 0x004d79ea; IsValidSpellIndex



    void HandleMyHitsMode(char*, char*, char*, char*, int); // 0x00500f86; HandleMyHitsMode
    void HandleOtherHitsMeMode(char*, char*, char*, char*, int); // 0x00501077; HandleOtherHitsMeMode
    void HandleOtherHitsOtherMode(char*, char*, char*, char*, int); // 0x00501168; HandleOtherHitsOtherMode
    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
}
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char*, const char*, int);  // 0x005e32a0 wsprintfA
extern const double g_0x005e86f8;   // 0x005e86f8 .rdata 0.0010000000474974513 (double const; const: the binary holds it in .rdata; defined in EQ_Character_data.cpp)
extern int g_0x00605438; // best guess: CurrentSocial
extern short g_0x006065dc; // best guess: null_FFFFh_006065dc
extern int g_0x0063d740; // best guess: g_lastSpecialStateUpdateTime
extern int g_0x0063d8c4; // best guess: g_lastCampingMessageTime
extern int g_0x0063d8e0; // best guess: RunWalkState
extern int g_0x0063db18; // best guess: g_lastSocialCommandTime
extern int g_0x0063db20; // best guess: g_vehicleUpdateCounter
extern int g_0x0063db2c; // best guess: g_mountedState
extern unsigned char g_0x0063db30; // best guess: g_previousMeditateState
extern int g_0x007985dc; // best guess: g_lastWorldUpdateTime
extern int g_0x00798604; // best guess: g_poisonEffectTimer
extern int g_0x00798608; // best guess: g_activePoisonEffect
extern int g_0x00798624; // best guess: g_rightClickProcessed
extern int g_0x00798628; // best guess: g_leftClickProcessed
extern int g_0x0079862c; // best guess: EQ_MOUSE_TIMER_RIGHT_CLICK
extern int g_0x00798630; // best guess: EQ_MOUSE_TIMER_LEFT_CLICK
extern "C" int g_0x00798738; // best guess: CampingInProgress (the C name 0x00530829 defines -- SH)
extern int g_0x00798768; // best guess: g_lastHidingPositionX
extern int g_0x0079876c; // best guess: g_lastHidingPositionY
extern int g_0x00798770; // best guess: g_lastHidingPositionZ
extern int g_0x007989e8; // best guess: g_trackingTimeout
extern int g_0x007989ec; // best guess: g_lastTrackingUpdateTime
extern "C" int g_0x00799770;  // best guess: languageId
extern int g_0x00799784; // best guess: g_campExitCode
extern int g_0x007cd6c4; // best guess: hideExpirationTime
extern int g_0x007cd6d0; // best guess: meditationExpirationTime
extern "C" int g_0x007d0254;  // best guess: g_actionInProgress
extern int g_0x007f95bc; // best guess: CampToDesktopBoolean
extern "C" {
}

#include "EQ_Overlay.h"
#include "EQPlayer.h"



// globals
struct Flags63d8a6 { unsigned char b0:1; unsigned char b17:7; };
extern "C" char g_0x0079859c[64];
extern "C" unsigned char g_0x008092d8;
#include "CContainerMgr.h"
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
#include "CInvSlotMgr.h"
#include "CChatManager.h"
#include "CChatWindow.h"   // ChatWindows[0]'s DefaultLang / ChannelType / ChannelData / ChannelName (were read at +0x188 / +0x140 / +0x144 / +0x148)
extern "C" unsigned char g_0x007cd844;
#include "EQ_Main.h"
// g_0x005e6f4c: the literal 0.0f at 0x005e6f4c, read by its address (data placement)
extern "C" int g_0x007d0258;
extern "C" short         g_0x00798580;   // mouse x
class EQ_Equipment;
extern "C" unsigned char g_0x007cd7e0[];
extern "C" unsigned char g_0x00798780;
extern "C" unsigned char g_0x00799774;
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
extern "C" unsigned char g_0x00798598;

#define WORLD ((void*)&g_world)

#include "CEverQuest.h"


int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration; 0x0054050c

#include "StringTable.h"
#include "ChannelServerApi.h"   // GetChannelName 0x0049cde1


int IsPlaying();   // the definer's declaration (?IsPlaying@@YAHXZ, 0x00485184)
char __stdcall EQ_Character_LaunchSpell(int, int, int);   // the definer's declaration (?EQ_Character_LaunchSpell@@YGDHHH@Z, 0x004c62b8)

#include "EQ_Character.h"
#include "EQPMInfo.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x0063d760[];   // 0x0063d760 (the data after AltAdvManager_c_tiEmpty; split)
extern "C" char strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND[];   // 0x0060679c (the block; uses below at offsets into it)
extern "C" char g_0x00806154[];   // 0x00806154
// 0x004c131d
void EQ_Character::DoPassageOfTime()   // EQ_Character::DoPassageOfTime
{
    int curHP;
    int d2c;
    int d30;
    int sendVal;
    int alive;
    int leaveVehicle;
    int attackDelay;
    int g42;
    int skillIndex;
    int idleDelta;
    spawnAppearance m;   // message 0x40F5: our hit points
    Action_Struct dm;   // the hit that killed us, message 0x4046's record, for IAmDead 0x004bfcfc
    char msg[0x200];
    char emoteBuf[0x40];
    char cmdBuf[0x40];
    char saveBuf[0x40];
    float d;
    int  value;

    if (0 == (*(Flags63d8a6*)((unsigned char*)g_0x0063d760 + 0x146)).b0) {   // was g_0x0063d8a6, left by address on purpose: the init guard bit of g_RunWalkState (this function's local static, set from g_RunMode once); a guard has no name of its own
        int v = (unsigned char)g_RunMode;   // 0x0079856d
        (*(Flags63d8a6*)((unsigned char*)g_0x0063d760 + 0x146)).b0 = 1;   // 0x0063d8a6
        g_RunWalkState = v;   // 0x0063d8e0
    }

    leaveVehicle = 0;
    d = 0.0f;
    alive = 1;
    d2c = 0;
    d30 = 0;

    int curTime = EqGetTime();

    if (g_bReloadNewUI != 0) {   // 0x008092d9
        g_pDisplay->ReloadUI(g_bReloadWithINI); // 0x004a1465
        g_bReloadNewUI = 0;   // 0x008092d9
    }

    if (g_bNewUI != 0) {
        g_pContainerMgr->Process(); // 0x0063d6b8; 0x0041647a
        g_pInvSlotMgr->Process();   // 0x0063d6b4; 0x0043777e (empty)
        g_pChatManager->Process();   // 0x0063d5d0; 0x0043777e (empty, as above)
    }

    char f6a = g_EverQuestinfo.AutoAttack;   // 0x007f6ffe
    if (f6a != 0 && g_PrimaryAttackReady != 0) {   // 0x007cd844
        g_PrimaryAttackReady = 0;   // 0x007cd844
        g_SecondaryAttackReady = 0;   // 0x007cd845
        SpawnInfo->ActorInfo->PrimaryAttackTimer = EqGetTime();
        SpawnInfo->ActorInfo->SecondaryAttackTimer = EqGetTime();
        SpawnInfo->ActorInfo->LastAimTime = EqGetTime();
    }

    if (g_RunWalkState != (unsigned char)g_RunMode) {   // 0x0063d8e0; 0x0079856d
        g_RunWalkState = (unsigned char)g_RunMode;   // 0x0063d8e0; 0x0079856d
        sendVal = (unsigned char)g_RunMode;   // 0x0079856d
        if ((unsigned char)g_RunMode > 1) sendVal = 0;   // 0x0079856d
        send_message(WORLD, OP_SetRunMode, &sendVal, 4, 1);   // 0x0054e51a
    }

    if (g_pTarget == g_pPreviousTarget) goto L14dc;
    {
    ClientTarget_Struct tword;   // message 0x4162: our target
    if ((int)g_pTarget < 0x10) { if (g_pTarget == 0) goto L14b6; } else if ((int)g_pTarget < 0x18) { if (g_pTarget == 0) goto L14b6; } else { if (g_pTarget == 0) goto L14b6; }
    {
        int temp = g_pTarget->BodyType;
        if (temp == 0xb || temp == 0x41 || temp == 0x43 || temp == 0x3c) goto L14af;   // a body type without a client text (GetBodyTypeDesc names none): stays a number
        temp = (int)g_pTarget->ActorInfo;
        if (temp == 0) goto L14a1;
        temp = (int)((EQPMInfo*)temp)->Rider;
        if (temp == 0) goto L14a1;
        g_pTarget = (EQPlayer*)temp;
    }
L14a1:
    tword.new_target = (short)g_pTarget->SpawnId;
    goto L14bb;
L14af:
    g_pTarget = 0;
L14b6:
    tword.new_target = 0;
L14bb:
    g_pPreviousTarget = g_pTarget;
    send_message(WORLD, OP_TargetMouse, &tword, sizeof(tword), 1);   // 0x0054e51a
    }

L14dc:
    char f6b = g_EverQuestinfo.AutoAttack;   // 0x007f6ffe
    if ((unsigned char)f6b != g_PrimaryToggleSent) {   // 0x0063db28
        int b = (unsigned char)f6b;
        g_PrimaryToggleSent = (unsigned char)f6b;   // 0x0063db28
        send_message(WORLD, OP_AutoAttack2, &b, 4, 1);   // 0x0054e51a
    }
    char f6c = g_EverQuestinfo.AutoAttack;   // 0x007f6ffe
    if ((unsigned char)f6c != g_SecondaryToggleSent) {   // 0x0063db29
        int b = (unsigned char)f6c;
        g_SecondaryToggleSent = (unsigned char)f6c;   // 0x0063db29
        send_message(WORLD, OP_AutoAttack, &b, 4, 1);   // 0x0054e51a
    }

    if (g_pEQMain != 0) {
        unsigned char db30 = g_0x0063db30;
        if (g_pEQMain->Meditating != db30) {
            g_0x0063db30 = (unsigned char)g_pEQMain->Meditating;
            int val = g_pEQMain->Meditating;
            send_message(WORLD, OP_Medding, &val, 4, 1);   // 0x0054e51a
        }
    }

    // 0x004c1581 - delta check
    if ((unsigned)(curTime - g_0x007985dc) > 0xea60) {
        g_0x007985dc = curTime;
        ++((EQ_PC*)this)->MinutesPlayed;
        if ((unsigned char)g_RunMode > 1) {   // 0x0079856d
            send_message(WORLD, 0x416d, (void*)((char*)g_0x0079856c + 1), 1, 1);   // 0x0054e51a; 0x0079856d; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        }
    }

    // 0x004c15c4 - 0xd74 float check
    dm.misc_info = 0;
    {
        int p = (int)SpawnInfo;
        if (p != 0 && ((EQPlayer*)p)->Type == 0) {
            int q = (int)((EQPlayer*)p)->ActorInfo;
            if (q != 0) {
                int r = (int)((EQPMInfo*)q)->Mount;
                if (r != 0) {
                    if (((EQPlayer*)r)->MovementSpeed == 0.0f) {   // 0x005e6f4c
                        ((EQPMInfo*)q)->Unknown434 = 1;
                    }
                }
            }
        }
    }

    // the two definers below are free functions, called with the object in ECX as before; one union each at function level (a union declared in an inner scope changes the block layout after the spell-gem loop)
    union { int (__cdecl* f)(); int (EQ_Main::*m)(); } ub;   // 0x00485184 IsPlaying
    ub.f = &::IsPlaying;   // 0x00485184
    union { char (__stdcall* f)(int, int, int); char (EQ_Character::*m)(unsigned char, unsigned short, void*); } uc;   // 0x004c62b8
    uc.f = &::EQ_Character_LaunchSpell;   // 0x004c62b8
    // 0x004c160a - is_new_ui gates spell-gem loop
    if (g_bNewUI == 0) {
        short i;
        i = 0;
        do {
            unsigned int st = (unsigned int)g_pEQMain->SpellGemState[i];
            if (st > 0 && st < 6) {
                if (g_pEQMain->FrameFlip != 0) goto Lnext;
                if (g_pEQMain->CastingGem == -1) {
                    if (g_pSelf != 0) {
                        EQPMInfo* o = g_pSelf->ActorInfo;
                        if (o != 0 && g_pEQMain->SpellGemRecastReady[i] != 0
                                && o->CastingSpellId == -1) {
                            if ((g_pEQMain->*ub.m)() == 0) {
                                g_pEQMain->SpellGemState[i] = 5;
                            }
                        }
                    }
                }
            }
            if (g_pEQMain->FrameFlip != 0) goto Lnext;
            {
                int* ps = &g_pEQMain->SpellGemState[i];
                if (*ps == 0) goto Lnext;
                if (*ps != 4) {
                    *ps = *ps + 1;
                    g_pEQMain->NeedsRedraw = 1;
                }
            }
            if (g_pEQMain->SpellGemState[i] == 4) {
                if (g_pEQMain->CastingGem == i) {
                    if (g_pCharInfo != 0) {
                        short gemSpell = g_pCharInfo->MemorizedSpell[i];
                        if (IsValidSpellIndex(gemSpell)) {   // 0x004d79ea
                            int gemSpellId = g_pCharInfo->MemorizedSpell[i];
                            EQ_Spell* sptr;
                            if (gemSpellId >= 0 && gemSpellId < 0xfa0) sptr = g_pSpellManager->Spells[gemSpellId];
                            else sptr = g_pSpellManager->DefaultSpell;
                            if (sptr->Name != 0) {
                                EQ_Spell* sptr2;
                                if (gemSpellId >= 0 && gemSpellId < 0xfa0) sptr2 = g_pSpellManager->Spells[gemSpellId];
                                else sptr2 = g_pSpellManager->DefaultSpell;
                                build_token_string_PARAM(msg, (int)(STR_YOU_FORGET), sptr2->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                                g_pEverQuest->dsp_chat(msg, 0x108, 1); // 0x00537f99
                            }
                            g_pCharInfo->MemorizedSpell[i] |= -1;
                            g_pEQMain->CastingGem |= -1;
                            g_pEQMain->SpellGemState[i] = 0;
                            if ((g_pEQMain->*ub.m)()) {
                                g_pCharInfo->StopSpellCast2(0); // 0x004cb4e8
                            }
                            g_pEQMain->NeedsRedraw = 1;
                        }
                    }
                }
            }
            if ((unsigned)g_pEQMain->SpellGemState[i] >= 8) {
                g_pEQMain->CastingGem |= -1;
                g_pEQMain->SpellGemState[i] = 0;
                g_pEQMain->NeedsRedraw = 1;
            }
        Lnext:
            i++;
        } while (i < 8);
    }

    // 0x004c1810 - block 21/22
    if (StunnedState == 4) goto Lend;
    {
        EQPlayer* spawn = SpawnInfo;
        if (spawn != 0 && (int)(spawn)->ActorInfo != 0) {
            if (spawn->Type != 0) goto Lend;
            if (fabs((double)(spawn)->MovementSpeed) > g_0x005e86f8) {  // 0x005c92f7
                int p = (int)SpawnInfo->ActorInfo;
                ((EQPMInfo*)p)->Unknown18E = 0;
            }
        } else {
            goto Ltrace;
        }
    }

    // 0x004c1874 - block 23: AFK / camp inactivity timer
    if (this == 0) goto Lend;
    {
        EQPMInfo* o84 = SpawnInfo->ActorInfo;
        idleDelta = curTime - (int)(o84)->RegenTimer;   // [ESP+0x28]
        if (g_0x00798604 != 0 && g_CampingInProgress == 0   // 0x00798738
                && g_WaitingForNPC == 0 && g_WaitingForServerAck == 0) {
            int thr = 0x2710;
            int ab = GetAbility(0x67);
            if (ab != 0) {
                if (ab == 1) thr = 0x1d4c;
                else if (ab == 2) thr = 0x1388;
                else if (ab == 3) thr = 0x9c4;
            }
            if ((unsigned)g_0x00798604 > (unsigned)curTime) g_0x00798604 = curTime;
            if ((unsigned)(curTime - g_0x00798604) > (unsigned)thr) {
                int result = -1;
                short idx = 0;             // [ESP+0x1c]
                do {
                    int temp = idx;
                    int m = (int)Inventory[temp];
                    if (temp < 0x10) { if (m == 0) goto Lscan_nx; } else if (temp < 0x18) { if (m == 0) goto Lscan_nx; } else { if (m == 0) goto Lscan_nx; }
                    {
                        if (temp < 0x10) { if (((EQ_Item*)m)->InstanceId != g_0x00798608) goto Lscan_b2; }
                        else { if (((EQ_Item*)m)->InstanceId != g_0x00798608) goto Lscan_b2; }
                        result = temp;
                        if (result != temp) goto Lscan_b2;
                        goto Lscan_nx;
                        Lscan_b2:
                        {
                            if (temp < 0x10) { if (((EQ_Item*)m)->Type != 1) goto Lscan_nx; }
                            else { if (((EQ_Item*)m)->Type != 1) goto Lscan_nx; }
                            int cnt = ((EQ_Container*)m)->Capacity;
                            for (int j = 0; j < cnt; j++) {
                                int e = (int)((EQ_Container*)m)->items[j];
                                if (e != 0 && ((EQ_Item*)e)->InstanceId == g_0x00798608) {
                                    result = j + temp * 10 + 30;
                                    break;
                                }
                            }
                        }
                    }
                    Lscan_nx:
                    if (result >= 0) break;
                    idx++;
                } while (idx < 0x1e);
                if (result >= 0) {
                    ApplyPoison_Struct buf; buf.inventorySlot = result;   // message 0x41BA: apply the poison in this slot
                    g_WaitingForNPC = 1;
                    g_WaitingForServerAck = 1;
                    send_message(WORLD, OP_ApplyPoison, &buf, sizeof(buf), 1);   // 0x0054e51a
                } else {
                    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOUR_ATTEMPT_TO_APPLY_POISON_HAS, 0)), 0x10e, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
                }
                g_0x00798604 = 0;
                g_0x00798608 = 0;
            }
        }
    }

    // 0x004c1a00 - old-UI idle autorun (skip entirely under new UI)
    if (g_bNewUI == 0) {
        // first idle feature (798617)
        if (is_left_mouse_down_from_dinput != 0 && (unsigned)(curTime - g_0x00798630) > 0x2ee) {   // 0x00798617
            if (is_right_mouse_look_down == 0 && g_WaitingForServerAck == 0 && g_WaitingForNPC == 0   // 0x007985ea
                    && g_pHSlider->Active == 0
                    && g_pHSlider2->Active == 0
                    && g_pItemData->Active == 0) {
                if (g_0x00798628 == 0) {
                    g_0x00798628 = 1;
                    if (g_pBag2->MouseUp(0, mouse_client_x, mouse_client_y) == 0 // 0x00798582; 0x00798580; 0x0046a224
                            && g_pBag1->MouseUp(0, mouse_client_x, mouse_client_y) == 0 // 0x00798582; 0x00798580; 0x0046a224
                            && g_pEQMain->MouseUp(0, mouse_client_x, mouse_client_y) != 0) { // 0x00798582; 0x00798580; 0x0046a224
                        g_pEQMain->PressedAction |= -1;
                    }
                }
            } else {
                g_0x00798628 = 0;
            }
        }
        // second idle feature (798616)
        if (is_right_mouse_down_from_dinput != 0 && (unsigned)(curTime - g_0x0079862c) > 0x2ee) {   // 0x00798616
            if (is_right_mouse_look_down == 0 && g_WaitingForServerAck == 0   // 0x007985ea
                    && g_pHSlider->Active == 0
                    && g_pHSlider2->Active == 0
                    && g_pItemData->Active == 0) {
                if (g_0x00798624 == 0) {
                    g_0x00798624 = 1;
                    if (g_pBag2->MouseUp(1, mouse_client_x, mouse_client_y) == 0 // 0x00798582; 0x00798580; 0x0046a224
                            && g_pBag1->MouseUp(1, mouse_client_x, mouse_client_y) == 0 // 0x00798582; 0x00798580; 0x0046a224
                            && g_pEQMain->MouseUp(1, mouse_client_x, mouse_client_y) != 0) { // 0x00798582; 0x00798580; 0x0046a224
                        g_pEQMain->PressedAction |= -1;
                    }
                }
            } else {
                g_0x00798624 = 0;
            }
        }

        // 0x004c1bd4 - recast-timer loop
        if (g_pEQMain != 0) {
            int gemOffset = EQ_OFFSET(EQ_Main, SpellGemRecastReady); int e2 = EQ_OFFSET(EQ_Main, SpellGemState);   // gemOffset walks EQ_Main::SpellGemRecastReady[0..7] and, less its offset, EQPMInfo::RecastTimeout[0..7]; e2 walks SpellGemState[0..7] -- shared byte offsets on purpose (measured): RecastTimeout[8 - k] changes the code; the EQ_Main reads through gemOffset / e2 below too (measured): g_pEQMain->SpellGemRecastReady[8 - k] / SpellGemState[8 - k] (with e2 kept or removed) and int* walkers over the two arrays each change the register allocation from the function's start
            for (int k = 8; k != 0; k--, gemOffset += 4, e2 += 4) {
                if ((unsigned)curTime > (unsigned) *(int*)((int)SpawnInfo->ActorInfo + gemOffset - (EQ_OFFSET(EQ_Main, SpellGemRecastReady) - EQ_OFFSET(EQPMInfo, RecastTimeout)))
                        && (unsigned)curTime > (unsigned) (int)SpawnInfo->ActorInfo->FizzleTimeout) {
                    if (*(int*)((char*)g_pEQMain + gemOffset) == 0) {
                        if ((g_pEQMain->*ub.m)() == 0) {
                            *(int*)((char*)g_pEQMain + e2) = 5;
                            g_pEQMain->NeedsRedraw = 1;
                        }
                        *(int*)((char*)g_pEQMain + gemOffset) = 1;
                    }
                } else {
                    if (*(int*)((char*)g_pEQMain + gemOffset) != 0) {
                        *(int*)((char*)g_pEQMain + e2) = 4;
                        *(int*)((char*)g_pEQMain + gemOffset) = 0;
                        g_pEQMain->NeedsRedraw = 1;
                    }
                }
            }
        }
    }

    // 0x004c1c77 - block 36/37: HP regen / death / KO
    curHP = Cur_HP(0);
    {
        EQPlayer* spawn = SpawnInfo;
        if (spawn->Type == 0) {
            unsigned int* p = &spawn->ActorInfo->StunEndTime;
            int t = (int)*p;
            if (t != 0 && (unsigned)curTime > (unsigned)t) {
                *p = 0;
                StunnedState = 0;
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_ARE_UNSTUNNED, 0)), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
                g_pDisplay->SetGenericEnvironment(); // 0x004aa8ea
            }
            // 0x004c1ce3
            if (curHP > 0 && StunnedState == 3) {
                SpawnInfo->GetConscious(); // 0x0050b52b
            }
            // 0x004c1cfb
            if (curHP < 1 && (char)StunnedState < 3) {
                SpawnInfo->KnockedOut(); // 0x0050b5a7
            }
        } else {
            // 0x004c1d16
            if ((unsigned short)((EQ_PC*)this)->Deity == DEITY_MNPC && curHP < 1) {
                StunnedState = 4;
            }
        }
    }

    // 0x004c1d2d
    {
        EQPlayer* attackSpawn = SpawnInfo;
        if (attackSpawn == 0) goto L20e5;
        if (attackSpawn->StandingState != 0x64 && g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
            ExecuteCmd(8, 1, 0);   // 0x0054050c
        }
    }
    attackDelay = 0;
    // 0x004c1d5a - block 40/41: buff +0xdac haste modifier
    {
        int b = (int)Inventory[13];
        if (b != 0 && ((EQ_Equipment*)b)->AttackDelay < 1) b = 0;
        if (b == 0) {
            b = (int)g_pUnarmedWeapon;
            ((EQ_Equipment*)b)->Skill = 0x16;
            ((EQ_Equipment*)b)->AttackDelay = 0x1c;
        }
        if (b != 0) {
            unsigned char skillB = ((EQ_Equipment*)b)->Skill;
            if (skillB <= 5 || skillB == 0xd || skillB == 0x16) {
                int v = ((EQ_Equipment*)b)->AttackDelay;
                if (skillB == 0x16) v = SkillDict[v]->ReuseTimer;
                else v = v * 0x64;
                attackDelay = SpawnInfo->ModifyAttackSpeed(v, 0); // 0x0050a039
            }
        }
    }

    // 0x004c1dcb - block 42-45: buff +0xda4 haste modifier
    {
        int c = (int)Inventory[11];
        if (c != 0 && ((EQ_Equipment*)c)->AttackDelay < 1) c = 0;
        g42 = 0;
        if (c != 0) {
            unsigned char skillC = ((EQ_Equipment*)c)->Skill;
            if (skillC <= 5 || skillC == 0xd || skillC == 0x16) {
                int v = ((EQ_Equipment*)c)->AttackDelay;
                if (skillC == 0x16) v = SkillDict[v]->ReuseTimer;
                else v = v * 0x64;
                if (((EQ_Equipment*)c)->Skill == 5)
                    g42 = SpawnInfo->ModifyAttackSpeed(v, 1); // 0x0050a039
                else
                    g42 = SpawnInfo->ModifyAttackSpeed(v, 0); // 0x0050a039
            }
        }
    }

    // 0x004c1e3d - block 46: idle-delta flag updates
    {
        EQPMInfo* inner = SpawnInfo->ActorInfo;
        int delta = curTime - (int)(inner)->PrimaryAttackTimer;
        if (inner->LastAttack == 0xb && g42 != 0) attackDelay = g42;
        if ((unsigned)delta >= (unsigned)attackDelay) {
            EQ_Main* eqMain = g_pEQMain;
            if (g_PrimaryAttackReady == 0) {   // 0x007cd844
                if (eqMain != 0) { eqMain->NeedsRedraw = 1; eqMain = g_pEQMain; }
                g_PrimaryAttackReady = 1;   // 0x007cd844
            }
            if (eqMain != 0 && eqMain->Unknown0E5C == 0) {
                eqMain->NeedsRedraw = 1;
                g_pEQMain->Unknown0E5C = 1;
            }
        }
    }

    // 0x004c1ea6 - blocks 47-52: per-skill recast timer scan (DI = 0..0x49)
    for (skillIndex = 0; (short)skillIndex < 0x4a; skillIndex++) {
        if ((short)skillIndex == 0x20) {
            if ((unsigned)curTime >= (unsigned)g_0x007cd6d0 && g_DoAbilityAvailable[0x20] == 0) {   // 0x007cd800 (0x007cd7e0 + 0x20)
                g_DoAbilityAvailable[0x20] = 1;   // 0x007cd800 (0x007cd7e0 + 0x20)
                if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;
            }
        } else if ((short)skillIndex == 0x1d) {
            if ((unsigned)curTime >= (unsigned)g_0x007cd6c4 && g_DoAbilityAvailable[0x1d] == 0) {   // 0x007cd7fd (0x007cd7e0 + 0x1d)
                if (g_0x00798780 == 0) g_DoAbilityAvailable[0x1d] = 1;   // 0x007cd7fd (0x007cd7e0 + 0x1d)
                if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;
            }
        } else {
            int idx = (short)skillIndex;
            int t = *(int*)(idx * 4 + 0x7cd650);
            int e;
            if (t == -1 || (unsigned)t < (unsigned)curTime) e = curTime - t;
            else e = 0;
            if ((unsigned)e > (unsigned)SkillDict[idx]->ReuseTimer
                    && g_DoAbilityAvailable[idx] == 0) {   // 0x007cd7e0
                unsigned char* pf = &g_DoAbilityAvailable[idx];   // 0x007cd7e0
                int doStore = 1;
                if ((short)skillIndex == 0x2a && SpawnInfo->IsSneaking != 0)
                    doStore = 0;
                if (doStore) *pf = 1;
                if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;
            }
        }
    }

    // 0x004c1f84 - block 53: buff +0xdb0 haste modifier
    {
        int b = (int)Inventory[14];
        if (b != 0 && ((EQ_Equipment*)b)->AttackDelay < 1) b = 0;
        if (b == 0) {
            b = (int)g_pUnarmedWeapon;
            ((EQ_Equipment*)b)->Skill = 0x16;
            ((EQ_Equipment*)b)->AttackDelay = 0x1c;
        }
        if (b != 0) {
            unsigned char skillB = ((EQ_Equipment*)b)->Skill;
            if (skillB <= 5 || skillB == 0xd || skillB == 0x16) {
                int v = ((EQ_Equipment*)b)->AttackDelay;
                if (skillB == 0x16) v = SkillDict[v]->ReuseTimer;
                else v = v * 0x64;
                attackDelay = SpawnInfo->ModifyAttackSpeed(v, 0); // 0x0050a039
            }
        }
    }

    // 0x004c1ff3 - block 54: 7cd845 flag
    {
        EQPMInfo* inner = SpawnInfo->ActorInfo;
        if ((unsigned)(curTime - (int)(inner)->SecondaryAttackTimer) >= (unsigned)attackDelay) {
            if (g_SecondaryAttackReady == 0) {   // 0x007cd845
                if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;
            }
            g_SecondaryAttackReady = 1;   // 0x007cd845
        }
    }
    // 0x004c2030 - buff +0xda4 modifier (again)
    {
        int c = (int)Inventory[11];
        if (c != 0 && ((EQ_Equipment*)c)->AttackDelay < 1) c = 0;
        if (c != 0) {
            unsigned char skillB = ((EQ_Equipment*)c)->Skill;
            if (skillB <= 5 || skillB == 0xd || skillB == 0x16) {
                int v = ((EQ_Equipment*)c)->AttackDelay;
                if (skillB == 0x16) v = SkillDict[v]->ReuseTimer;
                else v = v * 0x64;
                if (((EQ_Equipment*)c)->Skill == 5)
                    SpawnInfo->ModifyAttackSpeed(v, 1); // 0x0050a039
                else
                    SpawnInfo->ModifyAttackSpeed(v, 0); // 0x0050a039
            }
        }
    }
    // 0x004c208f - inner +0x168 / +0x164 timer
    {
        EQPMInfo* inner = SpawnInfo->ActorInfo;
        int t168 = (int)(inner)->AbilityDelay;
        int r = SpawnInfo->ModifyAttackSpeed(t168, 0); // 0x0050a039
        EQPMInfo* inner2 = SpawnInfo->ActorInfo;
        if ((unsigned)(curTime - (int)(inner2)->LastAbilityTime) >= (unsigned)r) {
            if (g_pEQMain != 0 && g_AltTimerReady == 0) g_pEQMain->NeedsRedraw = 1;   // 0x007cd846
            g_AltTimerReady = 1;   // 0x007cd846
        }
    }

    // 0x004c20e5 - blocks 60-71: heading auto-face + bearing FPU cascade
    L20e5:
    if (*(unsigned short*)((char*)g_0x007989e0 + 2) == 0x35) {   // 0x007989e2
        int trackTarget = (int)g_pTrackingHiddenTarget;
        if (trackTarget == 0) {
            g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_HAVE_LOST_OR_DO_NOT, 0)), 0x10e, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            *(short*)((char*)g_0x007989e0 + 2) |= -1;   // 0x007989e2
        } else {
            // 0x004c212e - throttle gate (2 sec) + mana check
            int t = g_pDisplay->GameTimeMs;
            if ((unsigned)(t - g_0x007989ec) > 0x7d0) {
                g_0x007989ec = t;
                RandNbr();
                if (g_pCharInfo->Skills[SKILL_TRACKING] >= 0) {
                    int selfSpawn = (int)SpawnInfo;
                    float bearing = get_bearing(((EQPlayer*)selfSpawn)->Y, ((EQPlayer*)selfSpawn)->X,
                                                 ((EQPlayer*)trackTarget)->Y, ((EQPlayer*)trackTarget)->X);
                    int gemSpellId = (int)SpawnInfo;
                    float head = ((EQPlayer*)gemSpellId)->Heading;
                    if (bearing == head) {
                        d = 0.0f;
                        if (trackTarget < 0x10e) goto Lp1; else goto Lp1;
                    } else if (bearing > head) {
                        if (bearing - head > 256.0f) d = 512.0f - bearing + head;
                        else d = bearing - head;
                    } else if (head > bearing) {
                        if (head - bearing > 256.0f) d = 512.0f - head + bearing;
                        else d = head - bearing;
                    }
                    Lp1:
                    // 0x004c2211 - facing vector vs target delta
                    double ang = (float)(((EQPlayer*)gemSpellId)->Heading * 6.28f) * 0.001953125f + 1.57f;
                    float dir[2]; dir[0] = (float)(cos(ang) * 100.0);  // 0x005c9474
                    dir[1] = (float)(sin(ang) * 100.0);  // 0x005c93c4
                    EQPlayer* bearingSpawn = SpawnInfo;
                    float dv[2]; dv[0] = ((EQPlayer*)trackTarget)->Y - bearingSpawn->Y;
                    dv[1] = ((EQPlayer*)trackTarget)->X - bearingSpawn->X;
                    int rel;
                    if (dv[1] * dir[1] + dv[0] * dir[0] < 0.0f)
                        rel = (int)g_pStringTable->getString(STR_RIGHT, 0); // 0x007f9490; 0x00550efe
                    else
                        rel = (int)g_pStringTable->getString(STR_LEFT, 0); // 0x007f9490; 0x00550efe
                    // 0x004c228e
                    char relBuf[0x10];
                    strcpy(relBuf, (const char*)rel);  // 0x005c63c0
                    char* nm = g_pEverQuest->trimName(((EQPlayer*)trackTarget)->Name); // 0x00537d39
                    // 0x004c22b3 - direction sector cascade
                    if (d >= 0.0f && d <= 32.0f)
                        build_token_string_PARAM(msg, (int)(STR_IS_STRAIGHT_AHEAD), (char*)((int)nm), 0, 0, 0, 0, 0, 0, 0, 0);
                    else if (d > 32.0f && d <= 96.0f)
                        build_token_string_PARAM(msg, (int)(STR_IS_AHEAD_AND_TO_THE), (char*)((int)nm), (char*)((int)relBuf), 0, 0, 0, 0, 0, 0, 0);
                    else if (d > 96.0f && d <= 160.0f)
                        build_token_string_PARAM(msg, (int)(STR_IS_TO_THE), (char*)((int)nm), (char*)((int)relBuf), 0, 0, 0, 0, 0, 0, 0);
                    else if (d > 160.0f && d <= 224.0f)
                        build_token_string_PARAM(msg, (int)(STR_IS_BEHIND_AND_TO_THE), (char*)((int)nm), (char*)((int)relBuf), 0, 0, 0, 0, 0, 0, 0);
                    else if (d > 224.0f && d <= 256.0f)
                        build_token_string_PARAM(msg, (int)(STR_IS_BEHIND_YOU), (char*)((int)nm), 0, 0, 0, 0, 0, 0, 0, 0);
                    g_pEverQuest->dsp_chat(msg, 0x10e, 1); // 0x00537f99
                }
            }
            // 0x004c23be - tracking-target timeout
            if (g_pDisplay->GameTimeMs > (unsigned)g_0x007989e8) {
                g_SkillInUse |= -1;   // 0x007989e2
                g_pTrackingHiddenTarget = 0;
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_TRACK_LOST_TARGET, 0)), 0x10e, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            }
        }
    }

    // 0x004c2403 - blocks 72-77: position-change / hide-state reset
    if (g_0x00798780 != 0 || *(unsigned short*)((char*)g_0x007989e0 + 2) == 0x1d) {   // 0x007989e2
        int mySpawn = (int)SpawnInfo;
        if (g_0x00798768 != (int)((EQPlayer*)mySpawn)->Y
                || g_0x0079876c != (int)((EQPlayer*)mySpawn)->X
                || g_0x00798770 != (int)((EQPlayer*)mySpawn)->Z) {
            if (Class != CLASS_ROGUE || mySpawn == 0
                    || ((EQPlayer*)mySpawn)->IsSneaking == 0) {
                if (*(unsigned short*)((char*)g_0x007989e0 + 2) == 0x1d)   // 0x007989e2
                    *(short*)((char*)g_0x007989e0 + 2) |= -1;   // 0x007989e2
                g_0x00798780 = 0;
                UpdateMyVisibleStatus();
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_HAVE_MOVED_AND_ARE_NO, 0)), 0x10e, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            }
        }
    }

    // 0x004c24aa - blocks 78-82: camp/quit countdown
    {
        int t738 = g_CampingInProgress;   // 0x00798738
        if (t738 != 0) {
            int selfSpawn = (int)SpawnInfo;
            if (selfSpawn != 0) {
                if (((EQPlayer*)selfSpawn)->StandingState == 0x6e) goto Lno318b;
            } else if ((char)StunnedState <= 0) goto Lno318b;
            {
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOUR_ATTEMPT_TO_CAMP_HAS_BEEN, 0)), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
                g_0x007f95bc = 0;
                g_CampingInProgress = 0;   // 0x00798738
            }
        Lno318b:
            t738 = g_CampingInProgress;   // 0x00798738
            if (t738 != 0) {
                if ((unsigned)curTime >= (unsigned)t738) {
                    fdebug(strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 164);   // 0x00564b10; 0x00606840
                    g_0x00799784 = 8;
                    send_message(WORLD, OP_Logout, 0, 0, 1);   // 0x0054e51a
                    g_LeaveWorld = 1;   // 0x00799777
                    goto Lend;
                }
                int prev = g_0x0063d8c4;
                unsigned secs = (unsigned)(t738 - curTime) / 0x3e8;
                g_0x0063d8c4 = secs;
                if (secs != 0 && (unsigned)prev != secs && secs % 5 == 0) {
                    build_token_string_PARAM(msg, (int)(STR_IT_WILL_TAKE_ABOUT_MORE_SECONDS), (char*)((int)_itoa(secs, g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;   // 0x00806154
                    g_pEverQuest->dsp_chat(msg, 0x111, 1); // 0x00537f99
                }
            }
        }
    }

    // 0x004c25c4 - blocks 83-93: 1-sec tick (HP/mana updates, fishing, pet name)
    {
        EQPMInfo* inner = SpawnInfo->ActorInfo;
        int tnow = curTime;
        if ((unsigned)(tnow - (int)(inner)->LastTick) > 0x3e8) {
            inner->LastTick = tnow;
            int selfSpawn = (int)SpawnInfo;
            if (((EQPlayer*)selfSpawn)->Type == 0) {
                short r = TotalSpellAffects(0x63, 1, (short*)(0));
                if (r >= 0) r = TotalSpellAffects(3, 1, (short*)(0));
                eqspa_movement_rate(r);
                g_pDisplay->UpdatePlayerVisibility(0); // 0x004af894
                int hp = Cur_HP(0);
                if ((short)hp != g_LastHPSent) {   // 0x006065da
                    g_LastHPSent = (short)hp;   // 0x006065da

                    m.spawn_id = (short)SpawnInfo->SpawnId;
                    m.value = (short)hp;
                    m.type = 0x11;
                    send_message(WORLD, OP_SpawnAppearance, &m, sizeof(m), 1);   // 0x0054e51a
                }
                int mhp = Max_HP(0);
                if ((short)mhp != g_0x006065dc) g_0x006065dc = (short)mhp;
                g_SelfPositionChanged = 1;   // 0x00799775
                if (g_pControlledPlayer != g_pSelf) g_ControlledPositionChanged = 1;   // 0x00799774
                ((EQ_PC*)(this))->ProcessAirSupply();
                ProcessEnvironment();
                DoIntimidationEvent();
                if (SpawnInfo->ActorInfo->FishingEvent != 0)
                    DoFishingEvent();
                EQPlayer* pn = SpawnInfo->ActorInfo->AttachedEntity;
                if (pn == 0) {
                    g_0x0063db20 = g_0x0063db20 + 1;
                    if (g_0x0063db20 >= 2) {
                        g_0x0063db20 = 0;
                        VehicleName[0] = 0;
                        leaveVehicle = 1;
                    }
                } else {
                    strcpy(VehicleName, pn->Name);  // 0x005c63c0
                    g_0x0063db20 = 0;
                }
                EQPlayer* pn2 = SpawnInfo->ActorInfo->AttachedEntity;
                if (pn2 == 0) {
                    if (leaveVehicle != 0) {
                        if (g_0x0063db2c != 0)
                            send_message(WORLD, OP_LeaveBoat, 0, 0, 1);   // 0x0054e51a
                        g_0x0063db2c = 0;
                    }
                } else {
                    if (g_0x0063db2c == 0) {
                        char* nm2 = pn2->Name;
                        int nlen = strlen(nm2) + 4;  // 0x005c69d0
                        send_message(WORLD, OP_BoardBoat, nm2, nlen, 1);   // 0x0054e51a
                    }
                    g_0x0063db2c = 1;
                }
            }
        }
    }

    // 0x004c27a9 - blocks 94-100: combat-log flush + 6-sec tick
    {
        int selfSpawn = (int)SpawnInfo;
        if (selfSpawn == 0) goto Lend;
        EQPMInfo* inner = ((EQPlayer*)selfSpawn)->ActorInfo;
        if (inner == 0) goto Lend;
        if (g_bNewUI == 0 && (unsigned)(curTime - (int)(inner)->Last6000msTick) > 0x7d0) {
            if (g_EverQuestinfo.AutoAttack == 0)   // 0x007f6ffe
                HandleMyHitsMode(strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 144, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 152,   // 0x00500f86; 0x0060682c; 0x00606834
                             strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 160, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 136, -0x2b);   // 0x0060683c; 0x00606824
            HandleOtherHitsMeMode(strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 144, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 152,   // 0x00501077; 0x0060682c; 0x00606834
                         strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 160, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 136, -0x2b);   // 0x0060683c; 0x00606824
            HandleOtherHitsOtherMode(strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 144, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 152,   // 0x00501168; 0x0060682c; 0x00606834
                         strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 160, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 136, -0x2b);   // 0x0060683c; 0x00606824
        }
        // 0x004c282c
        int gemSpellId = (int)SpawnInfo;
        EQPMInfo* inner2 = ((EQPlayer*)gemSpellId)->ActorInfo;
        if ((unsigned)(curTime - (int)(inner2)->Last6000msTick) > 0x1770) {
            if (((EQPlayer*)gemSpellId)->Type == 0) {
                g_AutoSaveTicks = g_AutoSaveTicks + 1;   // 0x007cd847
                if (g_AutoSaveTicks > 0xb4)   // 0x007cd847
                    g_pEverQuest->SavePC(1, 1, 0xf); // 0x00535eca
                ((EQ_PC*)(this))->ProcessFatigue();
                // 0x004c287d - blocks 101-113: HP regen tick
                int hp0 = Cur_HP(SpawnInfo->Type);
                alive = (hp0 >= 1);
                d30 = hp0;
                int ta = (short)TotalSpellAffects(0x64, 1, (short*)(0));
                if (ta != 0) ModifyCurHP(ta, 0);
                int hpNow = (short)TotalSpellAffects(0, 0, (short*)(0));
                int mod = TotalItemSpellAffects(0);   // 0x004c1235
                int lim = 0x1e;
                if (Level > 0x3c)
                    lim = Level - 0x1e;
                if (mod > lim) mod = lim;
                hpNow = hpNow + mod;
                if (hpNow < 0) {
                    unsigned short caster = (unsigned short)((int)WhoPutThisEffectOnMe(0, -1));
                    int who;
                    if (caster > 0 && caster < 0x1388) who = (int)g_EntityArray[caster];
                    else who = 0;
                    if (who != 0 && ((EQPlayer*)who)->Type == 0) {
                        d2c = caster;
                        EQPlayer* msp = SpawnInfo;
                        if (msp != 0 && msp->Type == 0) {
                            int v;
                            if ((int)msp == who) { v = hpNow * 0x4b / 0x64; hpNow = v; }
                            else { v = hpNow * 0x46 / 0x64; hpNow = v; }
                            if (hpNow > -1) hpNow = -1;
                        }
                    }
                    int aff = ((int)GetPCSpellAffect(0x1f, (short*)(0)));
                    if (aff != 0) {
                        RemovePCAffect(aff);
                        UnStunMe(); // 0x004c0102
                    }
                }
                // 0x004c297a
                int regen;
                if (hpNow != 0) EQTRACE(strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 120, hpNow);   // 0x00402314; 0x00606814
                if (hpNow < 0x10) regen = hpNow; else regen = hpNow;
                ModifyCurHP(hpNow, 0);
                hpNow = Cur_HP(SpawnInfo->Type);
                int hpMax = Max_HP(SpawnInfo->Type);
                if (hpNow < hpMax) {
                    // 0x004c29ca - mana/endurance regen rate
                    unsigned char b64 = (unsigned char)StandingState;
                    int rate = (b64 == 0x6e) ? 2 : 1;
                    if (g_LocaleIndex == 1 && Level < 0x15)
                        rate = (b64 == 0x6e) ? 10 : 6;
                    if (Class == CLASS_MONK) {
                        EQPlayer* rsp = SpawnInfo;
                        if (rsp != 0) {
                            EQPMInfo* rin = rsp->ActorInfo;
                            if (rin != 0 && Level > 0x32
                                    && rin->Unknown18E != 0)
                                rate = 2;
                        }
                    }
                    if (Hunger == 0 || Thirst == 0)
                        rate = 0;
                    if ((Expansions & 0x1f) != 0) {
                        unsigned char lv = Level;
                        if (lv > 0x32) rate++;
                        if (lv > 0x37) rate++;
                        if (lv > 0x3b) rate++;
                        if (lv > 0x3c) rate++;
                        if (lv > 0x3e) rate++;
                        if (lv > 0x40) rate++;
                    }
                    // 0x004c2a6d
                    if ((unsigned short)Innates[10] != 0xff) {
                        unsigned char lv = Level;
                        if (lv > 0x32) rate++;
                        if (lv > 0x37) rate++;
                        rate = rate + rate;
                    }
                    // 0x004c2a8a
                    {
                        int q = (int)SpawnInfo;
                        if (q != 0 && (int)((EQPlayer*)q)->ActorInfo != 0 && ((EQPlayer*)q)->Type == 0)
                            rate = rate + GetAbility(0xe1);
                    }
                    // 0x004c2ab3
                    {
                        int q = (int)SpawnInfo;
                        if (q != 0 && (int)((EQPlayer*)q)->ActorInfo != 0 && ((EQPlayer*)q)->Type == 0) {
                            if (GetAbility(0x1d) != 0) {
                                rate = rate + GetAbility(0x1d);
                                if (GetAbility(0x77) != 0) rate++;
                            }
                        }
                    }
                    // 0x004c2af4
                    if (StunnedState == 3) {
                        int h = Cur_HP(SpawnInfo->Type);
                        if (h < -5 || rate < 1) {
                            rate = -1;
                            g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_ARE_BLEEDING_TO_DEATH, 0)), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
                        }
                    }
                    // 0x004c2b40
                    if ((unsigned char)StandingState == 0x6e) {
                        unsigned char lv = Level;
                        if (lv > 0x13) {
                            if ((unsigned)(g_pDisplay->GameTimeMs - (int)SpawnInfo->ActorInfo->StanceChangeTime) > 0xea60) {
                                rate++;
                                if (lv > 0x31) rate++;
                                if ((unsigned short)Innates[10] != 0xff) {
                                    rate++;
                                    if (lv > 0x31) rate++;
                                }
                            }
                        }
                    }
                    // 0x004c2b8d
                    if (SpawnInfo->Type == 0) {
                        if (rate + regen == 0) {
                            if (Cur_HP(0) <= 0) rate--;
                        }
                    }
                    if (rate != 0) ModifyCurHP(rate, 0);
                    // 0x004c2bbd
                    int h2;
                    do { h2 = Cur_HP(SpawnInfo->Type); } while (0);
                    if (h2 > 0 && StunnedState == 3)
                        SpawnInfo->GetConscious(); // 0x0050b52b
                }
            }
            // 0x004c2bea
            DoMeditation();
            ProcessAffects();
            SpawnInfo->ActorInfo->Last6000msTick = EqGetTime();
        }
        // 0x004c2c10
        if ((unsigned)idleDelta > 0x4650) {
            if (Unknown0D40 > 0) {
                int q = (int)SpawnInfo;
                if (q != 0 && (int)((EQPlayer*)q)->ActorInfo != 0) {
                    int tv = time(0);  // 0x005c664d
                    unsigned int* pc8 = &SpawnInfo->ActorInfo->LastRealTime;
                    if ((unsigned)(tv - *pc8) > 0x12c) {
                        *pc8 = curTime;
                        Unknown0D40 = Unknown0D40 - 1;
                    }
                }
            }
            SpawnInfo->ActorInfo->RegenTimer = EqGetTime();
        }
        // 0x004c2c76
        if (SpawnInfo == 0) goto Lend;
    }

    // 0x004c2c82 - blocks 126-136: drunkenness decay
    if ((unsigned)(curTime - g_0x0063d740) > 0x1770 && passed_solo == 0) {
        g_0x0063d740 = curTime;
        short drunk = ((EQ_PC*)this)->Drunkness;
        if (drunk > 0) {
            drunk = (short)(drunk - 1);
            ((EQ_PC*)this)->Drunkness = drunk;
            if (drunk >= 0x28) {
                short* pw = &SpawnInfo->ActorInfo->DrunkMovementCounter;
                if (*pw == -1) *pw = 0;
                SpawnInfo->ActorInfo->DrunkMovementModifier =
                    (float)(short)(((EQ_PC*)this)->Drunkness >> 2) * g_0x005e577c + 0.35f;
                SpawnInfo->ActorInfo->DrunkMovementSize =
                    (short)((((EQ_PC*)this)->Drunkness >> 3) + 1);
                g_pDisplay->SetSpecialEnvironment(0x17); // 0x004aa8cd
            } else {
                SpawnInfo->ActorInfo->DrunkMovementCounter |= -1;
                SpawnInfo->ActorInfo->DrunkMovementModifier = 0.35f;
                SpawnInfo->ActorInfo->DrunkMovementSize = 1;
                g_pDisplay->SetGenericEnvironment(); // 0x004aa8ea
            }
        }
        // 0x004c2d80
        if (((EQ_PC*)this)->Drunkness >= 0x46) {
            camera_view = 0;   // 0x0063be68
            g_pDisplay->SetViewAngle( // 0x004acaa6
                (int)g_Cameras[0].viewAngle + ((EQ_PC*)this)->Drunkness - 0x46);   // 0x0079969C
        }
        // 0x004c2db1
        if (((EQ_PC*)this)->Drunkness >= 0x64) {
            int q = (int)SpawnInfo;
            if (((EQPlayer*)q)->MovementSpeedY == 0.0f) ((EQPlayer*)q)->MovementSpeedY = 0.001f;
            EQPlayer* q2 = SpawnInfo;
            if (q2->MovementSpeedX == 0.0f) q2->MovementSpeedX = 0.001f;
        }
    }
    // 0x004c2df3
    ProcessHungerandThirst(curTime);

    // 0x004c2dfb - blocks 137-145: death detection + IAmDead 0x004bfcfc
    if (passed_solo == 0 && passed_tutorial == 0) {
        int thresh = ((unsigned short)((EQ_PC*)this)->Deity == DEITY_MNPC) ? 1 : -10;
        int hp = Cur_HP(SpawnInfo->Type);
        if (hp < thresh) {
            int q = (int)SpawnInfo;
            if (((EQPlayer*)q)->ActorInfo->DeathTimer == 0) {
                int dmg = d30 - hp;
                dm.target = (short)((EQPlayer*)q)->SpawnId;
                dm.source = 0;
                dm.level = 0;
                if (dmg < -0x7fff) dmg = -0x7fff;
                if (dmg > 0x7fff) dmg = 0x7fff;
                dm.spell = -1;
                dm.force = 0.0f;
                dm.base_damage = dmg;
                dm.type = 0x17;
                dm.hit_heading = 0.0f;
                dm.pushup_angle = 0.0f;
                if (alive != 0) dm.source = (short)d2c;
                IAmDead(&dm, 0);   // 0x004bfcfc
                if (SpawnInfo == 0) goto Lend;
            }
        }
    }

    // 0x004c2ed3 - blocks 146-160: spell cast completion
    {
    char lspell;
    {
        int selfSpawn = (int)SpawnInfo;
        if (selfSpawn == 0) goto Lend;
        EQPMInfo* inner = ((EQPlayer*)selfSpawn)->ActorInfo;
        if (inner == 0) goto Lend;
        short spellId = inner->CastingSpellId;
        if (spellId != -1 && (unsigned)curTime > (unsigned)(int)(inner)->CastingTimeout
                && (passed_solo != 0 || passed_tutorial != 0)) {
            int gi = inner->CastingItemSlot;
            int okflag = 0;
            lspell = 0;
            if (CastingRequirementsMet(spellId)) {
                EQPMInfo* in2 = SpawnInfo->ActorInfo;
                int tgt = (int)(in2)->CastingSpellCastTime;
                if (tgt != 0 && gi > 0 && gi < 0x1e) {
                    EQ_Item* mem = Inventory[gi];
                    if ((int)mem != 0 && mem->Type == 0 && (int)mem == tgt)
                        okflag = 1;
                }
                if ((int)(in2)->CastingSpellCastTime != 0 && okflag == 0) {
                    StopSpellCast2(1);
                    SpawnInfo->ActorInfo->CastingTimeout = 0;
                    SpawnInfo->ActorInfo->CastingSpellCastTime = 0;
                    SpawnInfo->ActorInfo->CastingSpellId |= -1;
                    SpawnInfo->ActorInfo->CastingItemSlot |= 0xffffffff;
                    goto Lend;
                }
                if (tgt == 0) {
                    if ((this->*uc.m)(in2->CastingSpellGemNumber, (unsigned short)(in2)->CastingSpellId, 0))
                        lspell = 1;
                } else {
                    if ((this->*uc.m)(in2->CastingSpellGemNumber, (unsigned short)(in2)->CastingSpellId,
                                           &Inventory[gi]))
                        lspell = 1;
                }
                // 0x004c300d
                EQPlayer* s3 = SpawnInfo;
                if (s3 == 0) goto Lend;
                EQPMInfo* in3 = s3->ActorInfo;
                if (in3 == 0) goto Lend;
                in3->CastingSpellCastTime = 0;
                SpawnInfo->ActorInfo->CastingItemSlot |= 0xffffffff;
                if (Class == CLASS_BARD) {
                    if (IsValidSpellIndex(SpawnInfo->ActorInfo->CastingSpellId)) {   // 0x004d79ea
                        int idx = SpawnInfo->ActorInfo->CastingSpellId;
                        EQ_Spell* spr;
                        if (idx >= 0 && idx < 0xfa0) spr = g_pSpellManager->Spells[idx];
                        else spr = g_pSpellManager->DefaultSpell;
                        if (spr != 0 && spr->Mana != 0
                                && spr->ClassLevel[8] < 0xff)
                            StopSpellCast2(1);
                    }
                }
            }

    // 0x004c30b9 - blocks 161-166: bard song cleanup
    {
        EQPMInfo* inner = SpawnInfo->ActorInfo;
        inner->CastingTimeout = 0;
        int idx = SpawnInfo->ActorInfo->CastingSpellId;
        EQ_Spell* spr;
        if (idx >= 0 && idx < 0xfa0) spr = g_pSpellManager->Spells[idx];
        else spr = g_pSpellManager->DefaultSpell;
        if (BardCastBard(spr, Class) == 0) {
            StopSpellCast2(0);
        } else if (lspell == 0) {
            StopSpellCast2(1);
        } else {
            EQPMInfo* in2 = SpawnInfo->ActorInfo;
            int idx2 = in2->CastingSpellId;
            EQ_Spell* spr2;
            if (idx2 >= 0 && idx2 < 0xfa0) spr2 = g_pSpellManager->Spells[idx2];
            else spr2 = g_pSpellManager->DefaultSpell;
            in2->CastingTimeout = g_pDisplay->GameTimeMs + 0x1770;
            if (spr2 != 0 && (unsigned)spr2->RecastTime > 0) StopSpellCast2(0);
        }
    }
        }
    }
    }

    // 0x004c317d - blocks 167-181: queued social macro / emote channel
    if (g_CurrentSocial == -1) goto Lend;   // 0x00605438
    {
        int saveChan = g_DefaultLanguage;   // 0x0079859a
        unsigned char mode = g_DefaultChannel;
        int saveMode = mode;
        if (mode == 7 || mode == 0x13) {
            strcpy(saveBuf, g_DefaultChannelTell);  // 0x005c63c0
            mode = g_DefaultChannel;
        }
        emoteBuf[0] = 0;
        value = g_DefaultLanguage;   // 0x0079859a
        int newMode = mode;
        int who = 1;
        if (g_bNewUI != 0) {
            void* w = g_pChatManager;   // 0x0063d5d0; left on purpose: one local for the chat manager, then its first chat window; a CChatManager* and a CChatWindow* local change the code (measured)
            if (w != 0) {
                w = ((CChatManager*)w)->ChatWindows[0];
                if (w != 0) {
                    value = ((CChatWindow*)w)->DefaultLang;
                    newMode = ((CChatWindow*)w)->ChannelType;
                    who = ((CChatWindow*)w)->ChannelData;
                    strcpy(emoteBuf, ((CChatWindow*)w)->ChannelName);  // 0x005c63c0
                }
            }
        }
        g_DefaultLanguage = (short)value;   // 0x0079859a
        g_DefaultChannel = (unsigned char)newMode;
        char* src = 0;
        if (newMode == 7) {
            src = emoteBuf; goto Lcpy;
        } else if (newMode == 0x13) {
            if (g_pEverQuest->ChatServerName != 0)
                src = g_pEverQuest->ChatServerApi->GetChannelName(who);   // 0x0049cde1
        }
        if (src != 0) { Lcpy: strcpy(g_DefaultChannelTell, src); }  // 0x005c63c0

        int packed, page, i;
        // 0x004c3256
        packed = g_CurrentSocial;   // 0x00605438
        page = packed >> 3;
        value = packed >> 16;
        page = page & 0x1fff;
        i = packed & 7;
        if ((unsigned)(curTime - g_0x0063db18) > 0x64) {
            g_0x0063db18 = curTime;
            if (value > 0) {
                value--;
                goto Lpack;
            } else if (page >= 0x78) {
                page = page - 0x78;
                wsprintfA(cmdBuf, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 100, page); // 0x005e32a0; 0x00606800
                g_pEverQuest->InterpretCmd(g_pSelf, cmdBuf); // 0x0054572f
                g_CurrentSocial |= 0xffffffff;   // 0x00605438
            } else {
                int off; char* line;
                off = (page % 12) + (page / 12) * 12;   // the social
                line = g_Socials[off].Line[i];
                do {
                    if (strlen(line) >= 1) break;  // 0x005c69d0
                    i++;
                    line = line + 0x100;
                } while (i <= 4);
                if (i < 5) {
                    line = g_Socials[off].Line[i];
                    if (_strnicmp(line, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 92, 4) == 0) {  // 0x005d6660; 0x006067f8
                        value = atoi(&g_Socials[off].Line[i][7]);  // 0x005c67f6
                        if (value > 0x258) value = 0x258;
                        if (value < 1) value = 1;
                        char* fnd = strstr(line, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 88);  // 0x005c7100; 0x006067f4
                        if (fnd != 0 && strlen(fnd) > 1) {  // 0x005c69d0
                            fnd = fnd + 1;
                            g_pEverQuest->InterpretCmd(g_pSelf, fnd); // 0x0054572f
                        }
                    } else {
                        value = 1;
                        g_pEverQuest->InterpretCmd(g_pSelf, line); // 0x0054572f
                    }
                    i++;
                }
                // 0x004c33dc
                Lpack:
                if (i > 4) {
                    g_CurrentSocial |= 0xffffffff;   // 0x00605438
                } else {
                    if (value < 0) value = 0;
                    if (page < 0 || i < 0) g_CurrentSocial |= 0xffffffff;   // 0x00605438
                    else g_CurrentSocial = ((value << 13 | page) << 3) | i;   // 0x00605438
                }
            }
        }
        // 0x004c32d1
        g_DefaultLanguage = (short)saveChan;   // 0x0079859a
        g_DefaultChannel = (unsigned char)saveMode;
        if ((unsigned char)saveMode == 7 || (unsigned char)saveMode == 0x13)
            strcpy(g_DefaultChannelTell, saveBuf);  // 0x005c63c0
    }
    goto Lend;

Ltrace:
    EQTRACE(strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 52);   // 0x00402314; 0x006067d0
Lend:
    ;
}

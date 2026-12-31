#include "EqSoundManager.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
extern "C" int g_0x00798738; // CampingInProgress (the C name 0x00530829 defines -- SH)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
extern int g_0x007f94f0; // _pCamActor
#include "CEverQuest.h"
// 0x0043c8af EQ_3DView_MouseUp - monster mouse-up dispatcher
// member function, ECX=this, RET 0xc cleans 3 stack args, returns int

#include "EQ_Overlay.h"
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
class EQPlayer;



class EQPlayer;


#include "EQ_Main.h"


#include "StringTable.h"








#include "EQBBoard.h"   // g_pBBoardList
extern "C" {
    // each "extern" line below is defined in the named data file
#pragma bss_seg(".datz$007f94f4")
extern "C" { void* g_0x007f94f4; }   // 0x007f94f4 zero-fill: placed by its section name
#pragma bss_seg()
    extern EQBBoard* g_0x007f94b0; // pintEQBoard (EQ_Main_data.cpp)
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World base (CEverQuest_data.cpp)
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
    extern char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])
    extern int g_0x007d0258;     // g_characterStatusEffect (CEverQuest_data.cpp)
    extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
    void send_message(void* world, int op, void* data, int len, int flag);   // 0x0054e51a
    void do_consider(EQPlayer* e, char* s);  // 0x004f6364
}


#include "EQ_3DView.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8; _EverQuestinfo, g_EverQuestinfo
#include "EQPMInfo.h"
#include "EQSwitch.h"
#include "Packets.h"   // controlRequest 0x4126, eq_exception 0x4148, req_merchant 0x400B, req_guildmaster 0x409C (out)
struct EQBBoard_l { public: ~EQBBoard_l(); };   // definer's destructor (??1EQBBoard_l@@QAE@XZ, 0x0049c1c7)
int EQ_3DView::MouseUp(short mouseButton, short mouseX, short mouseY)   // 0x0043c8af
{
    EQPlayer* leftClickTarget;
    EQPlayer* rightClickTarget;
    EQPlayer* rce;
    EQSwitch* clickedSwitch;
    int clickedObject;
    MBRetrieveMessages_Struct msg4108;   // message 0x4108: the posts on this board
    char messageBuffer[128];
    eq_exception clientErr;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count when an NPC is clicked while one is pending
    req_guildmaster trainBuf;   // message 0x409C: open this guildmaster's training window
    req_merchant msg400b;   // message 0x400B: open this merchant
    unsigned char cls;
    float pd;

    if (IsActive() == 0) return 0; // 0x0049cdab

    leftClickTarget = 0;
    clickedSwitch = 0;
    clickedObject = 0;
    rightClickTarget = 0;

    if (mouseX > g_viewport_right) return 0;
    if (mouseY > g_viewport_bottom) return 0;   // 0x0079854e
    if (mouseX < g_viewport_left) return 0;
    if (mouseY < g_viewport_top) return 0;   // 0x0079854a

    if (mouseButton == 0)
        leftClickTarget = (EQPlayer*)g_pEverQuest->ClickedPlayer(mouseX, mouseY); // 0x00547182
    if (mouseButton == 1) {
        rightClickTarget = (EQPlayer*)g_pEverQuest->ClickedPlayer(mouseX, mouseY); // 0x00547182
    }

    CDisplay* disp = g_pDisplay;
    if (leftClickTarget != 0) {
        if (((EQPMInfo*)leftClickTarget->ActorInfo) == 0 ||
            ((unsigned int)(disp->GameTimeMs - (int)leftClickTarget->ActorInfo->LastRenderTime) >= 12000 &&
             ((leftClickTarget->Type < 1 && leftClickTarget->HpCurrent >= 1) ||
              leftClickTarget->MovementSpeed != 0.0f))) {   // 0x005e6f4c
            if (leftClickTarget != g_pControlledPlayer)
                leftClickTarget = 0;
        }
    }
    if (rightClickTarget != 0) {
        if (((EQPMInfo*)rightClickTarget->ActorInfo) == 0 ||
            ((unsigned int)(disp->GameTimeMs - (int)rightClickTarget->ActorInfo->LastRenderTime) >= 12000 &&
             ((rightClickTarget->Type < 1 && rightClickTarget->HpCurrent >= 1) ||
              rightClickTarget->MovementSpeed != 0.0f))) {   // 0x005e6f4c
            if (rightClickTarget != g_pControlledPlayer) {
                rightClickTarget = 0;
            }
        }
    }

    if (leftClickTarget != 0) {
        g_pTarget = leftClickTarget;
        g_pEQMain->NeedsRedraw = 1;
        g_pEQMain->Unknown98B86 = -1;
        if (g_pEQMain->InspectActive != 0) {
            g_pEQMain->Deactivate();
            g_pEQMain->CurrentScreen = g_pEQMain->PreviousScreen;
            g_pEQMain->Activate();
        }
    }

    if (rightClickTarget != 0 && rightClickTarget->Race == RACE_BOAT &&
        rightClickTarget->Type == 1) {
        controlRequest msg4126;   // message 0x4126: give up (granted 0) or ask for (1) control of this spawn
        msg4126.spawn_id = rightClickTarget->SpawnId;
        if (g_pControlledPlayer == rightClickTarget) {
            msg4126.granted = 0;
            send_message(&g_world, OP_ControlBoat, &msg4126, sizeof(msg4126), 1);   // 0x0054e51a
            g_pControlledPlayer = g_pSelf;
            rightClickTarget->MovementSpeed = 0.0f;
            rightClickTarget->MovementSpeedHeading = 0.0f;
            goto ret1;
        }
        {
            EQPlayer* att = g_pSelf->ActorInfo->AttachedEntity;
            if (att == 0) goto ret1;
            if (att != rightClickTarget) goto ret1;
        }
        msg4126.granted = 1;
        send_message(&g_world, OP_ControlBoat, &msg4126, sizeof(msg4126), 1);   // 0x0054e51a
        goto ret1;
    }

    if (leftClickTarget != 0 && passed_solo == 0 && passed_tutorial == 0 &&
        leftClickTarget->Type == 0 && g_GroupLeader[0] != 0) {
        int idx = 0;
        int* memberPtr = (int*)g_GroupMembers;
        char* memberName = g_GroupNames[0];   // 0x007912b5
        do {
            if (*memberName != 0 && (EQPlayer*)*memberPtr != 0 &&
                leftClickTarget == (EQPlayer*)*memberPtr) {
                g_pSelf->ActorInfo->GroupIndex = (unsigned char)idx;
                g_pEQMain->NeedsRedraw = 1;
            }
            idx++;
            memberName += 0x40;
            memberPtr++;
        } while ((short)idx < 5);
    }

    if (mouseButton == 0 && leftClickTarget == 0) {
        clickedSwitch = g_pEverQuest->ClickedSwitch(mouseX, mouseY); // 0x00547034
        if (clickedSwitch != 0) {
            if (clickedSwitch->SwitchType == 0x37 && g_pEQMain->BoardRequestPending == 0) {
                float d = g_pDisplay->TrueDistance( // 0x004b1ed3
                    g_pSelf->Y, g_pSelf->X, g_pSelf->Z,
                    clickedSwitch->Y,
                    clickedSwitch->X,
                    clickedSwitch->Z, 1.0f);
                if (d < 20.0f) {   // 0x005e3840
                    EQBBoard* b;
                    while ((b = g_pBBoardList) != 0) {   // 0x007f94b0
                        ((EQBBoard_l*)(b))->EQBBoard_l::~EQBBoard_l();   // 0x0049c1c7
                        ::operator delete(b);  // 0x005c63b3
                    }
                    {
                        int idx = 0;
                        int arrayIndex = 0x14;
                        do {
                            g_pEQMain->BoardEntries[idx] = 0;
                            idx++;
                            arrayIndex--;
                        } while (arrayIndex != 0);
                    }
                    g_pEQMain->BoardTopIndex = 0;
                    g_pEQMain->BoardPostIsMine = 0;
                    g_pEQMain->BoardEntryCount = 0;
                    g_pEQMain->BoardSelectedIndex = 0;
                    g_pEQMain->BoardCategory = 0xb;
                    g_pEQMain->BoardRequestPending = 1;
                    msg4108.category = (char)(g_pEQMain->BoardCategory - 9);
                    msg4108.entityID = g_pSelf->SpawnId;
                    send_message(&g_world, OP_MBRetrievalRequest, &msg4108, sizeof(msg4108), 1);   // 0x0054e51a
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_RETRIEVING_MESSAGES_PLEASE_WAIT, 0), 0xf, 1); // 0x007f9490; 0x00550efe
                } else {
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_MUST_GET_CLOSER_TO_THE, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                }
            }
            g_0x007f94f4 = clickedSwitch;
        } else {
            clickedObject = g_pEverQuest->ClickedObject(mouseX, mouseY); // 0x0054714e
            if (clickedObject != 0)
                g_0x007f94f0 = clickedObject;
        }
    }

    if (rightClickTarget != 0) {
    if (mouseButton != 1) goto ret1;

    rce = rightClickTarget;
    if (rce->Type >= 2) {
        if (g_pEverQuest->LootCorpse(rce, 0) != 0) goto ret1; // 0x00547808
        if (g_ScreenMode == 3) goto ret1;
        if (g_pEQMain == 0) goto ret1;
        if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
        if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
        if (g_WaitingForNPC != 0) goto ret1;
        if (g_WaitingForServerAck != 0) goto ret1;
        if (g_pDisplay->CursorHasItem != 0 || rightClickTarget == g_pSelf)
            goto redraw;
        do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
        goto redraw;
    } else {
        cls = rce->Class;
        if (rce != g_pControlledPlayer) { if (cls == CLASS_BANKER) goto banker_body; } else { if (cls == CLASS_BANKER) goto banker_body; }
        goto not_banker;
banker_body:
        {
            pd = g_pDisplay->PlayerDistance(rightClickTarget, g_pSelf, 1.0f); // 0x004b1f80
            if (pd <= 20.0f && g_pSelf->Deity != DEITY_MNPC) {   // 0x005e3840
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pBanker != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xc;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                    g_0x0063beb0 = 2;
                    g_ScreenMode = 1;
                    if (g_pEQMain != 0)
                        g_pEQMain->NeedsRedraw = 1;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                }
                g_pEQMain->Deactivate();
                g_pEQMain->PreviousScreen = g_pEQMain->CurrentScreen;
                g_pEQMain->CurrentScreen = 4;
                g_pEQMain->BankOpen = 1;
                g_pEQMain->Activate();
                g_pBanker = rightClickTarget;
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_WELCOME_TO_MY_BANK), (char*)(g_pEverQuest->trimName(rightClickTarget->Name)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x00537d39
                g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                g_pEqSoundManager->SetMusicSelection(3, 1); // 0x004d54c1
                goto ret1;
            }
            if (g_ScreenMode == 3) goto ret1;
            if (g_pEQMain == 0) goto ret1;
            if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
            if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
            if (g_WaitingForNPC != 0) goto ret1;
            if (g_WaitingForServerAck != 0) goto ret1;
            if (g_pDisplay->CursorHasItem != 0 || rightClickTarget == g_pSelf)
                goto redraw;
            do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
            goto redraw;
        }
not_banker:
        if (cls < 0x11 || cls > 0x1f) {
            if (cls == CLASS_MERCHANT) {
            rce = rightClickTarget;
            pd = g_pDisplay->PlayerDistance(rce, g_pSelf, 1.0f); // 0x004b1f80
            if (pd <= 20.0f) {   // 0x005e3840
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pMerchant != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xe;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                msg400b.merchant = rce->SpawnId;
                msg400b.me = g_pSelf->SpawnId;
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                send_message(&g_world, OP_ShopRequest, &msg400b, sizeof(msg400b), 1);   // 0x0054e51a
                goto ret1;
            }
            } else goto default_class;
        } else {
            rce = rightClickTarget;
            if (g_pDisplay->PlayerDistance(rce, g_pSelf, 1.0f) // 0x004b1f80
                    <= 20.0f) {   // 0x005e3840
                unsigned char ec = rce->Class;
                if ((g_pCharInfo->Class + 0x10) == ec) {
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pGMSpawn != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xd;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                trainBuf.guildmaster = rce->SpawnId;
                trainBuf.me = g_pSelf->SpawnId;
                {
                    int* p = (int*)trainBuf.skill;   // skill[100] cleared as 50 ints
                    for (int n = 0x32; n != 0; n--)
                        *p++ = 0;
                }
                trainBuf.greed = 0.0f;
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                send_message(&g_world, OP_GMTraining, &trainBuf, sizeof(trainBuf), 1);   // 0x0054e51a
                goto ret1;
                }
                {
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_ARE_NOT_A_MEMBER_OF), (char*)(g_pEverQuest->GetClassDesc(ec - 0x10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x0052d5f1 */;
                g_pEverQuest->dsp_chat(messageBuffer, 0xa, 1); // 0x00537f99
                goto ret1;
                }
            } else {
                if (g_ScreenMode == 3) goto ret1;
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pDisplay->CursorHasItem != 0 || rce == g_pSelf)
                    goto redraw;
                do_consider(rce, " ");   // 0x004f6364; 0x005fbefc
                goto redraw;
            }
        }
        if (g_ScreenMode == 3) goto ret1;
        if (g_pEQMain == 0) goto ret1;
        if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
        if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
        if (g_WaitingForNPC != 0) goto ret1;
        if (g_WaitingForServerAck != 0) goto ret1;
        if (g_pDisplay->CursorHasItem != 0 || rce == g_pSelf)
            goto redraw_d;
consider_target:
        do_consider(rce, " ");   // 0x004f6364; 0x005fbefc
        goto redraw_d;
    }

default_class:
    if (g_ScreenMode == 3) goto ret1;
    if (g_pEQMain == 0) goto ret1;
    if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
    if ((int)rce != 1) { if (g_CampingInProgress != 0) goto ret1; } else { if (g_CampingInProgress != 0) goto ret1; }   // 0x00798738
    if (g_WaitingForNPC != 0) goto ret1;
    if (g_WaitingForServerAck != 0) goto ret1;
    if (g_pDisplay->CursorHasItem != 0) goto redraw_e;
    if (rce != g_pSelf)
        do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
    if (g_InspectOthers == 0) goto redraw_e;
    if (g_pSelf->Deity != DEITY_MNPC) g_pEverQuest->doInspect(rightClickTarget); // 0x0054390e

redraw:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;
redraw_d:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;
redraw_e:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;

    }

    if (leftClickTarget != 0) goto ret1;
    if (clickedSwitch != 0) goto ret1;
    if (clickedObject != 0) goto ret1;
    return 0;

ret1:
    return 1;
}

// the second functions at 0x0043c8af -- CEverQuest::RMouseUp 0x00546b71 (EQ_3DView_R2) and CEverQuest::LMouseUp 0x00531614 (View3D)
// call a distinct function here at the identical tails they keep apart (one name lets c2 merge them; identical code folded at one address);
// the callers' stand-in names, the definer's parameters, the same code; fold lines
struct EQ_3DView_R2 : EQ_3DView {
    int MouseUp(short mouseButton, short mouseX, short mouseY);   // 0x0043c8af
};
int EQ_3DView_R2::MouseUp(short mouseButton, short mouseX, short mouseY)   // 0x0043c8af
{
    EQPlayer* leftClickTarget;
    EQPlayer* rightClickTarget;
    EQPlayer* rce;
    EQSwitch* clickedSwitch;
    int clickedObject;
    MBRetrieveMessages_Struct msg4108;   // message 0x4108: the posts on this board
    char messageBuffer[128];
    eq_exception clientErr;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count when an NPC is clicked while one is pending
    req_guildmaster trainBuf;   // message 0x409C: open this guildmaster's training window
    req_merchant msg400b;   // message 0x400B: open this merchant
    unsigned char cls;
    float pd;

    if (IsActive() == 0) return 0; // 0x0049cdab

    leftClickTarget = 0;
    clickedSwitch = 0;
    clickedObject = 0;
    rightClickTarget = 0;

    if (mouseX > g_viewport_right) return 0;
    if (mouseY > g_viewport_bottom) return 0;   // 0x0079854e
    if (mouseX < g_viewport_left) return 0;
    if (mouseY < g_viewport_top) return 0;   // 0x0079854a

    if (mouseButton == 0)
        leftClickTarget = (EQPlayer*)g_pEverQuest->ClickedPlayer(mouseX, mouseY); // 0x00547182
    if (mouseButton == 1) {
        rightClickTarget = (EQPlayer*)g_pEverQuest->ClickedPlayer(mouseX, mouseY); // 0x00547182
    }

    CDisplay* disp = g_pDisplay;
    if (leftClickTarget != 0) {
        if (((EQPMInfo*)leftClickTarget->ActorInfo) == 0 ||
            ((unsigned int)(disp->GameTimeMs - (int)leftClickTarget->ActorInfo->LastRenderTime) >= 12000 &&
             ((leftClickTarget->Type < 1 && leftClickTarget->HpCurrent >= 1) ||
              leftClickTarget->MovementSpeed != 0.0f))) {   // 0x005e6f4c
            if (leftClickTarget != g_pControlledPlayer)
                leftClickTarget = 0;
        }
    }
    if (rightClickTarget != 0) {
        if (((EQPMInfo*)rightClickTarget->ActorInfo) == 0 ||
            ((unsigned int)(disp->GameTimeMs - (int)rightClickTarget->ActorInfo->LastRenderTime) >= 12000 &&
             ((rightClickTarget->Type < 1 && rightClickTarget->HpCurrent >= 1) ||
              rightClickTarget->MovementSpeed != 0.0f))) {   // 0x005e6f4c
            if (rightClickTarget != g_pControlledPlayer) {
                rightClickTarget = 0;
            }
        }
    }

    if (leftClickTarget != 0) {
        g_pTarget = leftClickTarget;
        g_pEQMain->NeedsRedraw = 1;
        g_pEQMain->Unknown98B86 = -1;
        if (g_pEQMain->InspectActive != 0) {
            g_pEQMain->Deactivate();
            g_pEQMain->CurrentScreen = g_pEQMain->PreviousScreen;
            g_pEQMain->Activate();
        }
    }

    if (rightClickTarget != 0 && rightClickTarget->Race == RACE_BOAT &&
        rightClickTarget->Type == 1) {
        controlRequest msg4126;   // message 0x4126: give up (granted 0) or ask for (1) control of this spawn
        msg4126.spawn_id = rightClickTarget->SpawnId;
        if (g_pControlledPlayer == rightClickTarget) {
            msg4126.granted = 0;
            send_message(&g_world, OP_ControlBoat, &msg4126, sizeof(msg4126), 1);   // 0x0054e51a
            g_pControlledPlayer = g_pSelf;
            rightClickTarget->MovementSpeed = 0.0f;
            rightClickTarget->MovementSpeedHeading = 0.0f;
            goto ret1;
        }
        {
            EQPlayer* att = g_pSelf->ActorInfo->AttachedEntity;
            if (att == 0) goto ret1;
            if (att != rightClickTarget) goto ret1;
        }
        msg4126.granted = 1;
        send_message(&g_world, OP_ControlBoat, &msg4126, sizeof(msg4126), 1);   // 0x0054e51a
        goto ret1;
    }

    if (leftClickTarget != 0 && passed_solo == 0 && passed_tutorial == 0 &&
        leftClickTarget->Type == 0 && g_GroupLeader[0] != 0) {
        int idx = 0;
        int* memberPtr = (int*)g_GroupMembers;
        char* memberName = g_GroupNames[0];   // 0x007912b5
        do {
            if (*memberName != 0 && (EQPlayer*)*memberPtr != 0 &&
                leftClickTarget == (EQPlayer*)*memberPtr) {
                g_pSelf->ActorInfo->GroupIndex = (unsigned char)idx;
                g_pEQMain->NeedsRedraw = 1;
            }
            idx++;
            memberName += 0x40;
            memberPtr++;
        } while ((short)idx < 5);
    }

    if (mouseButton == 0 && leftClickTarget == 0) {
        clickedSwitch = g_pEverQuest->ClickedSwitch(mouseX, mouseY); // 0x00547034
        if (clickedSwitch != 0) {
            if (clickedSwitch->SwitchType == 0x37 && g_pEQMain->BoardRequestPending == 0) {
                float d = g_pDisplay->TrueDistance( // 0x004b1ed3
                    g_pSelf->Y, g_pSelf->X, g_pSelf->Z,
                    clickedSwitch->Y,
                    clickedSwitch->X,
                    clickedSwitch->Z, 1.0f);
                if (d < 20.0f) {   // 0x005e3840
                    EQBBoard* b;
                    while ((b = g_pBBoardList) != 0) {   // 0x007f94b0
                        ((EQBBoard_l*)(b))->EQBBoard_l::~EQBBoard_l();   // 0x0049c1c7
                        ::operator delete(b);  // 0x005c63b3
                    }
                    {
                        int idx = 0;
                        int arrayIndex = 0x14;
                        do {
                            g_pEQMain->BoardEntries[idx] = 0;
                            idx++;
                            arrayIndex--;
                        } while (arrayIndex != 0);
                    }
                    g_pEQMain->BoardTopIndex = 0;
                    g_pEQMain->BoardPostIsMine = 0;
                    g_pEQMain->BoardEntryCount = 0;
                    g_pEQMain->BoardSelectedIndex = 0;
                    g_pEQMain->BoardCategory = 0xb;
                    g_pEQMain->BoardRequestPending = 1;
                    msg4108.category = (char)(g_pEQMain->BoardCategory - 9);
                    msg4108.entityID = g_pSelf->SpawnId;
                    send_message(&g_world, OP_MBRetrievalRequest, &msg4108, sizeof(msg4108), 1);   // 0x0054e51a
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_RETRIEVING_MESSAGES_PLEASE_WAIT, 0), 0xf, 1); // 0x007f9490; 0x00550efe
                } else {
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_MUST_GET_CLOSER_TO_THE, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                }
            }
            g_0x007f94f4 = clickedSwitch;
        } else {
            clickedObject = g_pEverQuest->ClickedObject(mouseX, mouseY); // 0x0054714e
            if (clickedObject != 0)
                g_0x007f94f0 = clickedObject;
        }
    }

    if (rightClickTarget != 0) {
    if (mouseButton != 1) goto ret1;

    rce = rightClickTarget;
    if (rce->Type >= 2) {
        if (g_pEverQuest->LootCorpse(rce, 0) != 0) goto ret1; // 0x00547808
        if (g_ScreenMode == 3) goto ret1;
        if (g_pEQMain == 0) goto ret1;
        if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
        if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
        if (g_WaitingForNPC != 0) goto ret1;
        if (g_WaitingForServerAck != 0) goto ret1;
        if (g_pDisplay->CursorHasItem != 0 || rightClickTarget == g_pSelf)
            goto redraw;
        do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
        goto redraw;
    } else {
        cls = rce->Class;
        if (rce != g_pControlledPlayer) { if (cls == CLASS_BANKER) goto banker_body; } else { if (cls == CLASS_BANKER) goto banker_body; }
        goto not_banker;
banker_body:
        {
            pd = g_pDisplay->PlayerDistance(rightClickTarget, g_pSelf, 1.0f); // 0x004b1f80
            if (pd <= 20.0f && g_pSelf->Deity != DEITY_MNPC) {   // 0x005e3840
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pBanker != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xc;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                    g_0x0063beb0 = 2;
                    g_ScreenMode = 1;
                    if (g_pEQMain != 0)
                        g_pEQMain->NeedsRedraw = 1;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                }
                g_pEQMain->Deactivate();
                g_pEQMain->PreviousScreen = g_pEQMain->CurrentScreen;
                g_pEQMain->CurrentScreen = 4;
                g_pEQMain->BankOpen = 1;
                g_pEQMain->Activate();
                g_pBanker = rightClickTarget;
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_WELCOME_TO_MY_BANK), (char*)(g_pEverQuest->trimName(rightClickTarget->Name)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x00537d39
                g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                g_pEqSoundManager->SetMusicSelection(3, 1); // 0x004d54c1
                goto ret1;
            }
            if (g_ScreenMode == 3) goto ret1;
            if (g_pEQMain == 0) goto ret1;
            if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
            if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
            if (g_WaitingForNPC != 0) goto ret1;
            if (g_WaitingForServerAck != 0) goto ret1;
            if (g_pDisplay->CursorHasItem != 0 || rightClickTarget == g_pSelf)
                goto redraw;
            do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
            goto redraw;
        }
not_banker:
        if (cls < 0x11 || cls > 0x1f) {
            if (cls == CLASS_MERCHANT) {
            rce = rightClickTarget;
            pd = g_pDisplay->PlayerDistance(rce, g_pSelf, 1.0f); // 0x004b1f80
            if (pd <= 20.0f) {   // 0x005e3840
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pMerchant != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xe;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                msg400b.merchant = rce->SpawnId;
                msg400b.me = g_pSelf->SpawnId;
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                send_message(&g_world, OP_ShopRequest, &msg400b, sizeof(msg400b), 1);   // 0x0054e51a
                goto ret1;
            }
            } else goto default_class;
        } else {
            rce = rightClickTarget;
            if (g_pDisplay->PlayerDistance(rce, g_pSelf, 1.0f) // 0x004b1f80
                    <= 20.0f) {   // 0x005e3840
                unsigned char ec = rce->Class;
                if ((g_pCharInfo->Class + 0x10) == ec) {
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pGMSpawn != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xd;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                trainBuf.guildmaster = rce->SpawnId;
                trainBuf.me = g_pSelf->SpawnId;
                {
                    int* p = (int*)trainBuf.skill;   // skill[100] cleared as 50 ints
                    for (int n = 0x32; n != 0; n--)
                        *p++ = 0;
                }
                trainBuf.greed = 0.0f;
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                send_message(&g_world, OP_GMTraining, &trainBuf, sizeof(trainBuf), 1);   // 0x0054e51a
                goto ret1;
                }
                {
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_ARE_NOT_A_MEMBER_OF), (char*)(g_pEverQuest->GetClassDesc(ec - 0x10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x0052d5f1 */;
                g_pEverQuest->dsp_chat(messageBuffer, 0xa, 1); // 0x00537f99
                goto ret1;
                }
            } else {
                if (g_ScreenMode == 3) goto ret1;
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pDisplay->CursorHasItem != 0 || rce == g_pSelf)
                    goto redraw;
                do_consider(rce, " ");   // 0x004f6364; 0x005fbefc
                goto redraw;
            }
        }
        if (g_ScreenMode == 3) goto ret1;
        if (g_pEQMain == 0) goto ret1;
        if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
        if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
        if (g_WaitingForNPC != 0) goto ret1;
        if (g_WaitingForServerAck != 0) goto ret1;
        if (g_pDisplay->CursorHasItem != 0 || rce == g_pSelf)
            goto redraw_d;
consider_target:
        do_consider(rce, " ");   // 0x004f6364; 0x005fbefc
        goto redraw_d;
    }

default_class:
    if (g_ScreenMode == 3) goto ret1;
    if (g_pEQMain == 0) goto ret1;
    if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
    if ((int)rce != 1) { if (g_CampingInProgress != 0) goto ret1; } else { if (g_CampingInProgress != 0) goto ret1; }   // 0x00798738
    if (g_WaitingForNPC != 0) goto ret1;
    if (g_WaitingForServerAck != 0) goto ret1;
    if (g_pDisplay->CursorHasItem != 0) goto redraw_e;
    if (rce != g_pSelf)
        do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
    if (g_InspectOthers == 0) goto redraw_e;
    if (g_pSelf->Deity != DEITY_MNPC) g_pEverQuest->doInspect(rightClickTarget); // 0x0054390e

redraw:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;
redraw_d:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;
redraw_e:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;

    }

    if (leftClickTarget != 0) goto ret1;
    if (clickedSwitch != 0) goto ret1;
    if (clickedObject != 0) goto ret1;
    return 0;

ret1:
    return 1;
}

struct View3D : EQ_3DView {
    int MouseUp(short mouseButton, short mouseX, short mouseY);   // 0x0043c8af
};
int View3D::MouseUp(short mouseButton, short mouseX, short mouseY)   // 0x0043c8af
{
    EQPlayer* leftClickTarget;
    EQPlayer* rightClickTarget;
    EQPlayer* rce;
    EQSwitch* clickedSwitch;
    int clickedObject;
    MBRetrieveMessages_Struct msg4108;   // message 0x4108: the posts on this board
    char messageBuffer[128];
    eq_exception clientErr;   // message 0x4148, sent with oldNum -4 and the g_WaitingForNPC count when an NPC is clicked while one is pending
    req_guildmaster trainBuf;   // message 0x409C: open this guildmaster's training window
    req_merchant msg400b;   // message 0x400B: open this merchant
    unsigned char cls;
    float pd;

    if (IsActive() == 0) return 0; // 0x0049cdab

    leftClickTarget = 0;
    clickedSwitch = 0;
    clickedObject = 0;
    rightClickTarget = 0;

    if (mouseX > g_viewport_right) return 0;
    if (mouseY > g_viewport_bottom) return 0;   // 0x0079854e
    if (mouseX < g_viewport_left) return 0;
    if (mouseY < g_viewport_top) return 0;   // 0x0079854a

    if (mouseButton == 0)
        leftClickTarget = (EQPlayer*)g_pEverQuest->ClickedPlayer(mouseX, mouseY); // 0x00547182
    if (mouseButton == 1) {
        rightClickTarget = (EQPlayer*)g_pEverQuest->ClickedPlayer(mouseX, mouseY); // 0x00547182
    }

    CDisplay* disp = g_pDisplay;
    if (leftClickTarget != 0) {
        if (((EQPMInfo*)leftClickTarget->ActorInfo) == 0 ||
            ((unsigned int)(disp->GameTimeMs - (int)leftClickTarget->ActorInfo->LastRenderTime) >= 12000 &&
             ((leftClickTarget->Type < 1 && leftClickTarget->HpCurrent >= 1) ||
              leftClickTarget->MovementSpeed != 0.0f))) {   // 0x005e6f4c
            if (leftClickTarget != g_pControlledPlayer)
                leftClickTarget = 0;
        }
    }
    if (rightClickTarget != 0) {
        if (((EQPMInfo*)rightClickTarget->ActorInfo) == 0 ||
            ((unsigned int)(disp->GameTimeMs - (int)rightClickTarget->ActorInfo->LastRenderTime) >= 12000 &&
             ((rightClickTarget->Type < 1 && rightClickTarget->HpCurrent >= 1) ||
              rightClickTarget->MovementSpeed != 0.0f))) {   // 0x005e6f4c
            if (rightClickTarget != g_pControlledPlayer) {
                rightClickTarget = 0;
            }
        }
    }

    if (leftClickTarget != 0) {
        g_pTarget = leftClickTarget;
        g_pEQMain->NeedsRedraw = 1;
        g_pEQMain->Unknown98B86 = -1;
        if (g_pEQMain->InspectActive != 0) {
            g_pEQMain->Deactivate();
            g_pEQMain->CurrentScreen = g_pEQMain->PreviousScreen;
            g_pEQMain->Activate();
        }
    }

    if (rightClickTarget != 0 && rightClickTarget->Race == RACE_BOAT &&
        rightClickTarget->Type == 1) {
        controlRequest msg4126;   // message 0x4126: give up (granted 0) or ask for (1) control of this spawn
        msg4126.spawn_id = rightClickTarget->SpawnId;
        if (g_pControlledPlayer == rightClickTarget) {
            msg4126.granted = 0;
            send_message(&g_world, OP_ControlBoat, &msg4126, sizeof(msg4126), 1);   // 0x0054e51a
            g_pControlledPlayer = g_pSelf;
            rightClickTarget->MovementSpeed = 0.0f;
            rightClickTarget->MovementSpeedHeading = 0.0f;
            goto ret1;
        }
        {
            EQPlayer* att = g_pSelf->ActorInfo->AttachedEntity;
            if (att == 0) goto ret1;
            if (att != rightClickTarget) goto ret1;
        }
        msg4126.granted = 1;
        send_message(&g_world, OP_ControlBoat, &msg4126, sizeof(msg4126), 1);   // 0x0054e51a
        goto ret1;
    }

    if (leftClickTarget != 0 && passed_solo == 0 && passed_tutorial == 0 &&
        leftClickTarget->Type == 0 && g_GroupLeader[0] != 0) {
        int idx = 0;
        int* memberPtr = (int*)g_GroupMembers;
        char* memberName = g_GroupNames[0];   // 0x007912b5
        do {
            if (*memberName != 0 && (EQPlayer*)*memberPtr != 0 &&
                leftClickTarget == (EQPlayer*)*memberPtr) {
                g_pSelf->ActorInfo->GroupIndex = (unsigned char)idx;
                g_pEQMain->NeedsRedraw = 1;
            }
            idx++;
            memberName += 0x40;
            memberPtr++;
        } while ((short)idx < 5);
    }

    if (mouseButton == 0 && leftClickTarget == 0) {
        clickedSwitch = g_pEverQuest->ClickedSwitch(mouseX, mouseY); // 0x00547034
        if (clickedSwitch != 0) {
            if (clickedSwitch->SwitchType == 0x37 && g_pEQMain->BoardRequestPending == 0) {
                float d = g_pDisplay->TrueDistance( // 0x004b1ed3
                    g_pSelf->Y, g_pSelf->X, g_pSelf->Z,
                    clickedSwitch->Y,
                    clickedSwitch->X,
                    clickedSwitch->Z, 1.0f);
                if (d < 20.0f) {   // 0x005e3840
                    EQBBoard* b;
                    while ((b = g_pBBoardList) != 0) {   // 0x007f94b0
                        ((EQBBoard_l*)(b))->EQBBoard_l::~EQBBoard_l();   // 0x0049c1c7
                        ::operator delete(b);  // 0x005c63b3
                    }
                    {
                        int idx = 0;
                        int arrayIndex = 0x14;
                        do {
                            g_pEQMain->BoardEntries[idx] = 0;
                            idx++;
                            arrayIndex--;
                        } while (arrayIndex != 0);
                    }
                    g_pEQMain->BoardTopIndex = 0;
                    g_pEQMain->BoardPostIsMine = 0;
                    g_pEQMain->BoardEntryCount = 0;
                    g_pEQMain->BoardSelectedIndex = 0;
                    g_pEQMain->BoardCategory = 0xb;
                    g_pEQMain->BoardRequestPending = 1;
                    msg4108.category = (char)(g_pEQMain->BoardCategory - 9);
                    msg4108.entityID = g_pSelf->SpawnId;
                    send_message(&g_world, OP_MBRetrievalRequest, &msg4108, sizeof(msg4108), 1);   // 0x0054e51a
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_RETRIEVING_MESSAGES_PLEASE_WAIT, 0), 0xf, 1); // 0x007f9490; 0x00550efe
                } else {
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_MUST_GET_CLOSER_TO_THE, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                }
            }
            g_0x007f94f4 = clickedSwitch;
        } else {
            clickedObject = g_pEverQuest->ClickedObject(mouseX, mouseY); // 0x0054714e
            if (clickedObject != 0)
                g_0x007f94f0 = clickedObject;
        }
    }

    if (rightClickTarget != 0) {
    if (mouseButton != 1) goto ret1;

    rce = rightClickTarget;
    if (rce->Type >= 2) {
        if (g_pEverQuest->LootCorpse(rce, 0) != 0) goto ret1; // 0x00547808
        if (g_ScreenMode == 3) goto ret1;
        if (g_pEQMain == 0) goto ret1;
        if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
        if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
        if (g_WaitingForNPC != 0) goto ret1;
        if (g_WaitingForServerAck != 0) goto ret1;
        if (g_pDisplay->CursorHasItem != 0 || rightClickTarget == g_pSelf)
            goto redraw;
        do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
        goto redraw;
    } else {
        cls = rce->Class;
        if (rce != g_pControlledPlayer) { if (cls == CLASS_BANKER) goto banker_body; } else { if (cls == CLASS_BANKER) goto banker_body; }
        goto not_banker;
banker_body:
        {
            pd = g_pDisplay->PlayerDistance(rightClickTarget, g_pSelf, 1.0f); // 0x004b1f80
            if (pd <= 20.0f && g_pSelf->Deity != DEITY_MNPC) {   // 0x005e3840
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pBanker != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xc;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                    g_0x0063beb0 = 2;
                    g_ScreenMode = 1;
                    if (g_pEQMain != 0)
                        g_pEQMain->NeedsRedraw = 1;
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                }
                g_pEQMain->Deactivate();
                g_pEQMain->PreviousScreen = g_pEQMain->CurrentScreen;
                g_pEQMain->CurrentScreen = 4;
                g_pEQMain->BankOpen = 1;
                g_pEQMain->Activate();
                g_pBanker = rightClickTarget;
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_TELLS_YOU_WELCOME_TO_MY_BANK), (char*)(g_pEverQuest->trimName(rightClickTarget->Name)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x00537d39
                g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                g_pEqSoundManager->SetMusicSelection(3, 1); // 0x004d54c1
                goto ret1;
            }
            if (g_ScreenMode == 3) goto ret1;
            if (g_pEQMain == 0) goto ret1;
            if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
            if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
            if (g_WaitingForNPC != 0) goto ret1;
            if (g_WaitingForServerAck != 0) goto ret1;
            if (g_pDisplay->CursorHasItem != 0 || rightClickTarget == g_pSelf)
                goto redraw;
            do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
            goto redraw;
        }
not_banker:
        if (cls < 0x11 || cls > 0x1f) {
            if (cls == CLASS_MERCHANT) {
            rce = rightClickTarget;
            pd = g_pDisplay->PlayerDistance(rce, g_pSelf, 1.0f); // 0x004b1f80
            if (pd <= 20.0f) {   // 0x005e3840
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pMerchant != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xe;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                msg400b.merchant = rce->SpawnId;
                msg400b.me = g_pSelf->SpawnId;
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                send_message(&g_world, OP_ShopRequest, &msg400b, sizeof(msg400b), 1);   // 0x0054e51a
                goto ret1;
            }
            } else goto default_class;
        } else {
            rce = rightClickTarget;
            if (g_pDisplay->PlayerDistance(rce, g_pSelf, 1.0f) // 0x004b1f80
                    <= 20.0f) {   // 0x005e3840
                unsigned char ec = rce->Class;
                if ((g_pCharInfo->Class + 0x10) == ec) {
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pSelf->ActorInfo->AttachedEntity != 0) goto ret1;
                if (g_pGMSpawn != 0) goto ret1;
                g_pCharInfo->MakeMeVisible(0); // 0x004c0a0f
                g_WaitingForNPC = g_WaitingForNPC + 1;
                if (g_WaitingForNPC != 1) {
                    clientErr.oldNum = 0xfffffffc;
                    clientErr.newNum = g_WaitingForNPC;
                    clientErr.msg = 0xd;
                    send_message(&g_world, OP_ClientError, &clientErr, sizeof(clientErr), 1);   // 0x0054e51a
                }
                g_WaitingForNPC = 1;
                trainBuf.guildmaster = rce->SpawnId;
                trainBuf.me = g_pSelf->SpawnId;
                {
                    int* p = (int*)trainBuf.skill;   // skill[100] cleared as 50 ints
                    for (int n = 0x32; n != 0; n--)
                        *p++ = 0;
                }
                trainBuf.greed = 0.0f;
                if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
                    g_EverQuestinfo.SetAutoAttack(0);
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_AUTO_ATTACK_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                    g_pEQMain->NeedsRedraw = 1;
                }
                send_message(&g_world, OP_GMTraining, &trainBuf, sizeof(trainBuf), 1);   // 0x0054e51a
                goto ret1;
                }
                {
                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_ARE_NOT_A_MEMBER_OF), (char*)(g_pEverQuest->GetClassDesc(ec - 0x10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x0052d5f1 */;
                g_pEverQuest->dsp_chat(messageBuffer, 0xa, 1); // 0x00537f99
                goto ret1;
                }
            } else {
                if (g_ScreenMode == 3) goto ret1;
                if (g_pEQMain == 0) goto ret1;
                if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
                if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
                if (g_WaitingForNPC != 0) goto ret1;
                if (g_WaitingForServerAck != 0) goto ret1;
                if (g_pDisplay->CursorHasItem != 0 || rce == g_pSelf)
                    goto redraw;
                do_consider(rce, " ");   // 0x004f6364; 0x005fbefc
                goto redraw;
            }
        }
        if (g_ScreenMode == 3) goto ret1;
        if (g_pEQMain == 0) goto ret1;
        if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
        if (g_CampingInProgress != 0) goto ret1;   // 0x00798738
        if (g_WaitingForNPC != 0) goto ret1;
        if (g_WaitingForServerAck != 0) goto ret1;
        if (g_pDisplay->CursorHasItem != 0 || rce == g_pSelf)
            goto redraw_d;
consider_target:
        do_consider(rce, " ");   // 0x004f6364; 0x005fbefc
        goto redraw_d;
    }

default_class:
    if (g_ScreenMode == 3) goto ret1;
    if (g_pEQMain == 0) goto ret1;
    if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto ret1;
    if ((int)rce != 1) { if (g_CampingInProgress != 0) goto ret1; } else { if (g_CampingInProgress != 0) goto ret1; }   // 0x00798738
    if (g_WaitingForNPC != 0) goto ret1;
    if (g_WaitingForServerAck != 0) goto ret1;
    if (g_pDisplay->CursorHasItem != 0) goto redraw_e;
    if (rce != g_pSelf)
        do_consider(rightClickTarget, " ");   // 0x004f6364; 0x005fbefc
    if (g_InspectOthers == 0) goto redraw_e;
    if (g_pSelf->Deity != DEITY_MNPC) g_pEverQuest->doInspect(rightClickTarget); // 0x0054390e

redraw:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;
redraw_d:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;
redraw_e:
    g_pEQMain->NeedsRedraw = 1;
    goto ret1;

    }

    if (leftClickTarget != 0) goto ret1;
    if (clickedSwitch != 0) goto ret1;
    if (clickedObject != 0) goto ret1;
    return 0;

ret1:
    return 1;
}

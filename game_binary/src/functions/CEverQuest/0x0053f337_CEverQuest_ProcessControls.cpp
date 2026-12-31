#include "EQ_TextIO.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x00799754[];   // container of the data around 0x00799754
extern "C" unsigned char g_0x0079974c[];   // container of the data around 0x0079974c
#include <string.h>  // strcpy (the real C runtime header)
extern const float g_0x005e8da4;   // 0x005e8da4 .rdata -20001.1f (const; defined in CEverQuest_data.cpp)
extern const float g_0x005e8da8;   // 0x005e8da8 .rdata -2.0f (const; defined in CEverQuest_data.cpp)
extern const float g_0x005e8dac;   // 0x005e8dac .rdata -12.0f (const; defined in CEverQuest_data.cpp)
extern const float g_0x005e8db0;   // 0x005e8db0 .rdata 1.242006f (const; defined in CEverQuest_data.cpp)
extern const float g_0x005e8db4;   // 0x005e8db4 .rdata 1.192006f (const; defined in CEverQuest_data.cpp)
extern const float g_0x005e8db8;   // 0x005e8db8 .rdata 1.142006f (const; defined in CEverQuest_data.cpp)
extern const float g_0x005e8dbc;   // 0x005e8dbc .rdata 1.092006f (const; defined in CEverQuest_data.cpp)
extern int g_0x007985f8; // best guess: g_playerStatusTimer
extern int g_0x007985fc; // best guess: JumpingValue
extern int g_0x00798600; // best guess: AutoRunBoolean_Numlock
extern int g_0x00798760; // best guess: g_lastBackspaceTime
extern int g_0x00798b14; // best guess: g_useAnisotropicFiltering
extern int g_0x0079973c; // best guess: CTRLisPressed
extern float g_0x00799780; // best guess: strafe_speed
extern int g_0x007ce054; // best guess: g_inspectTargetID
extern int g_0x007ce058; // g_KeyInputForward (EQMisc.h): Zeal's KeyInput.forward
extern int g_0x007ce05c; // g_KeyInputBack (EQMisc.h): Zeal's KeyInput.back
extern int g_0x007ce060; // g_KeyInputRight (EQMisc.h): Zeal's KeyInput.right
extern int g_0x007ce064; // g_KeyInputLeft (EQMisc.h): Zeal's KeyInput.left
extern int g_0x007ce088; // best guess: g_pageUpPressed
extern int g_0x007ce08c; // best guess: PageUpBoolean
extern int g_0x007ce094; // best guess: ZoominginTheCameraBoolean_Insert
extern int g_0x007ce098; // best guess: ZoomingoutTheCameraBoolean_Delete
extern int g_0x007ce190; // best guess: g_chatCommandMode1
extern int g_0x007ce194; // best guess: g_chatCommandMode2
extern int g_0x007ce208; // best guess: g_cameraVerticalEnabled
extern int g_0x007ce20c; // best guess: g_cameraVerticalDownEnabled
extern int g_0x007ce210; // best guess: g_cameraHorizontalEnabled2
extern int g_0x007ce214; // best guess: g_cameraHorizontalEnabled1
extern int g_0x007ce218; // best guess: g_cameraViewPrimaryFlag
extern int g_0x007ce21c; // best guess: g_cameraViewSecondaryFlag
extern int g_0x007ce364; // best guess: g_mouseMovementEnabled
extern int g_0x007ce368; // best guess: g_cameraMouseControlEnabled
extern int g_0x007ce380; // best guess: BackspacePressed
extern int g_0x007cf294; // 0x007cf294: key repeat, the game time (ms) of the next repeat (UpdateKeyRepeat 0x005404d8)
extern float g_0x007f95c8; // best guess: g_lastMovementSpeed
extern float g_0x007f95cc; // best guess: g_lastHeading
// 0x0053f337 CEverQuest::ProcessControls
// member function, ECX=this (CEverQuest*), no stack args, LEAVE;RET

// g_0x005e44d0: 12.0f -- the literal (data placement)
// g_0x005e5368: read as 0.2f (data placement: the literal sits at 0x005e5368)
// g_0x005e6f58: the literal 10.0f at 0x005e6f58, read by its address (data placement)
// g_0x005e7378: -1.0f -- the literal (data placement)
// g_0x005e794c: 8.0f -- the literal (data placement)
extern "C" int g_0x005e7950;   // double 0.01
extern "C" int g_0x005e8d94;   // -128.0f

#include "EQPlayer.h"
#define kNeg12  (g_0x005e8dac)
#define kNeg2   (g_0x005e8da8)
#define K1000N  ((-1.0e+03f))   // 0x005e8d1c
#define KZERO   (0.0f)   // 0x005e6f4c
#define K05     (0.5f)   // 0x005e60ec
#define K025    (0.25f)   // 0x005e620c
#define K12     (12.0f)   // 0x005e44d0
#define K8      (8.0f)   // 0x005e794c
#define K400    (400.0f)   // 0x005e44cc
#define K128    (128.0f)   // 0x005e8500
#define K128N   (*(float*)&g_0x005e8d94)
#define K10     (*(float*)0x005e6f58)   // the literal 10.0f at 0x005e6f58, read by its address on purpose (measured): as (10.0f) ProcessControls is 20 bytes longer
#define K10N    ((-10.0f))   // 0x005e8730
#define K2      (2.0f)   // 0x005e84e0
#define K02     ((0.2f))
#define K1092   (g_0x005e8dbc)
#define K1142   (g_0x005e8db8)
#define K1192   (g_0x005e8db4)
#define K1242   (g_0x005e8db0)
#define K001D   (*(double*)&g_0x005e7950)
#define K20001N (g_0x005e8da4)
#define KNEG1   ((-1.0f))   // 0x005e7378
static const short C8 = 8;
static const short C3 = 3;
static const short CC = 12;


// Left on purpose (measured): a view of EQPlayer from &Y (+0x48). The bytes reach these four fields as [base + disp]
// from Y; with EQPlayer* ent = g_pControlledPlayer and the EQPlayer names (Heading, MovementSpeed, MovementSpeedHeading,
// Pitch) the object's code differs, and so it does with EQPlayer* ent = (EQPlayer*)((char*)&g_pControlledPlayer->Y - offsetof(EQPlayer, Y))
// (the compiler folds that back to the spawn; pack_physics can use that form only because its &Y comes in as a parameter).
struct SpawnMove {
    char m0[0x0c];
    float heading;              // EQPlayer+0x54
    char m1[0x14 - 0x10];
    float movementSpeed;        // EQPlayer+0x5c
    char m2[0x24 - 0x18];
    float movementSpeedHeading; // EQPlayer+0x6c
    char m3[0x2c - 0x28];
    float pitch;                // EQPlayer+0x74
};


#include "StringTable.h"


#include "CEverQuest.h"

extern "C" int    send_message(int, int, void*, int, int);   // 0x0054e51a
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration (was extern "C" void (int, int, int)) // 0x0054050c

#include "EQ_Main.h"
#include "EQ_PC.h"
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
extern "C" int    g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" char   g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" char   g_0x007cd844;
extern "C" char   g_0x00798570;
extern "C" char   g_0x00799774;



extern "C" float  g_0x007d01dc;


extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)


#include "EQ_Character.h"
#include "AltAdvManager.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_SafelockPassword
#include "Packets.h"   // controlRequest, message 0x4126 out
extern "C" __declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);   // 0x005e3274 PostMessageA
void CEverQuest::ProcessControls()   // 0x0053f337
{
    float movementSpeed = 0.0f;
    int canMove = 1;
    float oldAccel;

    EQ_Main* classicUI = g_pEQMain;
    if (classicUI != 0 && classicUI->CurrentScreen >= 8) return;

    if ((char)g_pCharInfo->StunnedState > 0 || g_pControlledPlayer->StandingState == 0x66) canMove = 0;

    if (g_SafelockPassword[0] != 0) return;
    if (passed_solo != 0 || passed_tutorial != 0) canMove = 1;

    if (g_pControlledPlayer != g_pSelf && g_pControlledPlayer->Race == RACE_BOAT &&
        (int)g_pSelf->ActorInfo->AttachedEntity != (int)g_pControlledPlayer) {
        controlRequest msg;   // message 0x4126: give up control of this spawn (granted 0)
        msg.spawn_id = g_pControlledPlayer->SpawnId;
        msg.granted = 0;
        send_message((int)&g_world, OP_ControlBoat, &msg, sizeof(msg), 1);   // 0x0054e51a
        g_pControlledPlayer->MovementSpeed = 0.0f;
        g_pControlledPlayer->MovementSpeedHeading = 0.0f;
        g_pControlledPlayer = g_pSelf;
    }

    char ss = g_pControlledPlayer->StandingState;
    if (ss != 0x64 && ss != 0x6f) canMove = 0;
    strafe_direction = 0;   // 0x007985eb
    SpawnMove* ent = (SpawnMove*)&g_pControlledPlayer->Y;
    EQPMInfo* actorPtr;
    EQPMInfo** pap = &actorPtr;
    *pap = (EQPMInfo*)g_pControlledPlayer->ActorInfo;

    if (canMove != 0) {
        movementSpeed = -20001.1f;
        ent->movementSpeedHeading = 0.0f;
        if (g_pControlledPlayer != g_pSelf) {
            EQPMInfo* sa = (EQPMInfo*)g_pSelf->ActorInfo;
            if ((int)g_pControlledPlayer != (int)sa->Mount) goto L484;
            g_pControlledPlayer->ActorInfo->Following = (EQPlayer*)((int)sa->Following);
            g_pControlledPlayer->FollowPlayerAI(); // 0x00507b08
        } else {
            g_pSelf->FollowPlayerAI(); // 0x00507b08
        }
    }
L484:
    if ((*pap)->MovementSpeedModifier < K1000N) {
        ent->movementSpeedHeading = 0.0f;
        ent->movementSpeed = 0.0f;
    } else {
        if (K1092 < (*pap)->MovementSpeedModifier) {
            oldAccel = K1092;
            int lvl = g_pAltAdvManager->CalculateFleetOfFoot(g_pCharInfo); // 0x004b7a4c
            float run;
            if (lvl == 1) run = K1142;
            else if (lvl == 2) run = K1192;
            else if (lvl == 3) run = K1242;
            else run = oldAccel;
            if ((*pap)->MovementSpeedModifier > run) (*pap)->MovementSpeedModifier = run;
        }
    }

    if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
        if (canMove != 0 && g_pSelf != 0 && g_PrimaryAttackReady != 0) {   // 0x007cd844
            g_PrimaryAttackReady = 0;   // 0x007cd844
            g_pSelf->DoAttack(0xd, 0, g_pTarget); // 0x0050a0f8
            if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;
        }
        if (g_EverQuestinfo.AutoAttack != 0 && canMove != 0 && g_pSelf != 0 && g_SecondaryAttackReady != 0) {   // 0x007cd845; 0x007f6ffe
            g_SecondaryAttackReady = 0;   // 0x007cd845
            g_pSelf->DoAttack(0xe, 0, g_pTarget); // 0x0050a0f8
            if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;
        }
    }

    int ci = camera_view;   // 0x0063be68
    if (ci != 0 && g_0x007ce214 != 0 && g_Cameras[ci].userTurns != 0) {   // 0x007996A0 + ci*0x1C
        int co = ci;
        float delta = g_0x007d01dc;
        float* ph = &g_Cameras[co].heading;   // 0x0079968C + co*0x1C
        strafe_direction = 0;   // 0x007985eb
        float r = (float)((double)delta * kNeg12 + *ph);
        g_Cameras[co].heading = r;   // 0x0079968C + co*0x1C
        g_Cameras[camera_view].heading = g_pDisplay->FixHeading(r); // 0x0079968C + camera_view*0x1C; 0x0063be68; 0x004a2eed
    }

    // ---- TurningLeft ----
    if (g_KeyInputLeft != 0) {   // 0x007CE064
        g_pSelf->TurnOffAutoFollow(); // 0x00507e0a
        if (g_pControlledPlayer->Race != RACE_BOAT &&
            (g_0x0079973c != 0 || (is_right_mouse_look_down != 0 && camera_view <= 2))) {   // 0x0063be68; 0x007985ea
            if (canMove != 0 && (*pap)->MovementSpeedModifier >= K1000N) {
                strafe_direction = 1;   // 0x007985eb
                float ef = (g_pControlledPlayer == g_pSelf) ? g_pCharInfo->encum_factor() : 1.0f; // 0x004bb9c7
                strafe_speed = ef + ef;   // 0x00799780
                if (g_pControlledPlayer->IsSneaking != 0 || (*pap)->MovementSpeedModifier < KZERO ||
                    g_pControlledPlayer->StandingState == 0x6f)
                    { float s = strafe_speed; strafe_speed = s * K05; }   // 0x00799780
                if (g_pControlledPlayer->ActorInfo != 0 && (int)g_pControlledPlayer->ActorInfo->Rider != 0)
                    { float s = strafe_speed; strafe_speed = s * K025; }   // 0x00799780
            }
            if ((*pap)->MovementSpeedModifier < K1000N) { strafe_direction = 0; strafe_speed = 0.0f; }   // 0x00799780; 0x007985eb
        } else {
            if (canMove != 0) {
                g_TurnLeftSpeed++;   // 0x00799754
                short race = (short)g_pControlledPlayer->Race;
                if (race == RACE_HORSE) { if (g_TurnLeftSpeed <= 8) goto NC1; g_TurnLeftSpeed = C8; }   // 0x00799754
                else if (race == RACE_BOAT) { if (g_TurnLeftSpeed <= 3) goto NC1; g_TurnLeftSpeed = C3; }   // 0x00799754
                else { if (g_TurnLeftSpeed <= 0xc) goto NC1; g_TurnLeftSpeed = CC; }   // 0x00799754
            NC1: ;
                ent->movementSpeedHeading = (float)(int)g_TurnLeftSpeed;   // 0x00799754
            }
        }
    }

    // ---- MouseMovement strafe (g_0x007ce364) ----
    if (g_0x007ce364 != 0) {
        g_pSelf->TurnOffAutoFollow(); // 0x00507e0a
        if (g_pControlledPlayer->Race != RACE_BOAT) {
            if (canMove != 0 && (*pap)->MovementSpeedModifier >= K1000N) {
                strafe_direction = 1;   // 0x007985eb
                float ef = (g_pControlledPlayer == g_pSelf) ? g_pCharInfo->encum_factor() : 1.0f; // 0x004bb9c7
                strafe_speed = ef + ef;   // 0x00799780
                if (g_pControlledPlayer->IsSneaking != 0 || (*pap)->MovementSpeedModifier < KZERO ||
                    g_pControlledPlayer->StandingState == 0x6f)
                    { float s = strafe_speed; strafe_speed = s * K05; }   // 0x00799780
                if (g_pControlledPlayer->ActorInfo != 0 && (int)g_pControlledPlayer->ActorInfo->Mount != 0)
                    { float s = strafe_speed; strafe_speed = s * K025; }   // 0x00799780
            }
            if ((*pap)->MovementSpeedModifier < K1000N) { strafe_direction = 0; strafe_speed = 0.0f; }   // 0x00799780; 0x007985eb
        }
    }

    // ---- Backspace / chat scroll ----
    if (g_0x007ce380 != 0) {
        if ((g_0x00798760 == g_pDisplay->GameTimeMs ||
             (unsigned int)(g_pDisplay->GameTimeMs - g_0x00798760) > 500) &&
            g_pTextIO != 0 && TypingMode() == 2) {   // 0x0054042d
            int n = g_pTextIO->CursorPos;
            if (n != 0) {
            char buf[2048];
            strcpy(buf, g_pEverQuest->InputBuffer);  // 0x005c63c0
            strcpy(buf + n - 1, g_pEverQuest->InputBuffer + n);  // 0x005c63c0
            strcpy(g_pEverQuest->InputBuffer, buf);  // 0x005c63c0
            UpdateChatIndex(g_pTextIO->CursorPos - 1);   // 0x00536bae
            PostMessageA(g_HWnd, 0x4ca, 0, 0);   // 0x005e3274
            }
        }
    } else {
        g_0x00798760 = 0;
    }

    // ---- FixHeading block 2 ----
    {
        int ci2 = camera_view;   // 0x0063be68
        if (ci2 != 0 && g_0x007ce210 != 0 && g_Cameras[ci2].userTurns != 0) {   // 0x007996A0 + ci2*0x1C
            int co = ci2;
            float delta = g_0x007d01dc * K12;
            float* ph = &g_Cameras[co].heading;   // 0x0079968C + co*0x1C
            strafe_direction = 0;   // 0x007985eb
            float r = (float)(delta + *ph);
            g_Cameras[co].heading = r;   // 0x0079968C + co*0x1C
            g_Cameras[camera_view].heading = g_pDisplay->FixHeading(r); // 0x0079968C + camera_view*0x1C; 0x0063be68; 0x004a2eed
        }
    }

    // ---- ExecuteCmd ----
    if (g_0x007ce194 != 0) {
        if (g_pEverQuest->TypingMode() == 2 && // 0x0054042d
            g_pDisplay->GameTimeMs > (unsigned int)g_0x007cf294) {
            ExecuteCmd(0x52, 1, 0);   // 0x0054050c
        }
    } else if (g_0x007ce190 != 0) {
        if (g_pEverQuest->TypingMode() == 2 && // 0x0054042d
            g_pDisplay->GameTimeMs > (unsigned int)g_0x007cf294) {
            ExecuteCmd(0x51, 1, 0);   // 0x0054050c
        }
    }

    // ---- TurningRight ----
    if (g_KeyInputRight != 0) {   // 0x007CE060
        g_pSelf->TurnOffAutoFollow(); // 0x00507e0a
        EQPlayer* c1 = g_pControlledPlayer;   // 0x007f94e0
        if (c1->Race != RACE_BOAT &&
            (g_0x0079973c != 0 || (is_right_mouse_look_down != 0 && camera_view <= 2))) {   // 0x0063be68; 0x007985ea
            if (canMove != 0 && (*pap)->MovementSpeedModifier >= K1000N) {
                strafe_direction = 2;   // 0x007985eb
                float ef = (c1 == g_pSelf) ? g_pCharInfo->encum_factor() : 1.0f; // 0x004bb9c7
                strafe_speed = ef + ef;   // 0x00799780
                if (g_pControlledPlayer->IsSneaking != 0 || (*pap)->MovementSpeedModifier < KZERO ||
                    g_pControlledPlayer->StandingState == 0x6f)
                    { float s = strafe_speed; strafe_speed = s * K05; }   // 0x00799780
                if (g_pControlledPlayer->ActorInfo != 0 && (int)g_pControlledPlayer->ActorInfo->Rider != 0)
                    { float s = strafe_speed; strafe_speed = s * K025; }   // 0x00799780
            }
            if ((*pap)->MovementSpeedModifier < K1000N) { strafe_direction = 0; strafe_speed = 0.0f; }   // 0x00799780; 0x007985eb
        } else {
            if (canMove != 0) {
                g_TurnRightSpeed++;   // 0x00799756
                short race = (short)c1->Race;
                if (race == RACE_HORSE) { if (g_TurnRightSpeed <= 8) goto NC2; g_TurnRightSpeed = C8; }   // 0x00799756
                else if (race == RACE_BOAT) { if (g_TurnRightSpeed <= 3) goto NC2; g_TurnRightSpeed = C3; }   // 0x00799756
                else { if (g_TurnRightSpeed <= 0xc) goto NC2; g_TurnRightSpeed = CC; }   // 0x00799756
            NC2: ;
                ent->movementSpeedHeading = (float)-(int)g_TurnRightSpeed;   // 0x00799756
            }
        }
    }

    // ---- cameraMouseControl strafe (g_0x007ce368) ----
    if (g_0x007ce368 != 0) {
        g_pSelf->TurnOffAutoFollow(); // 0x00507e0a
        if (g_pControlledPlayer->Race != RACE_BOAT) {
            if (canMove != 0 && (*pap)->MovementSpeedModifier >= K1000N) {
                strafe_direction = 2;   // 0x007985eb
                float ef = (g_pControlledPlayer == g_pSelf) ? g_pCharInfo->encum_factor() : 1.0f; // 0x004bb9c7
                EQPlayer* cs = g_pControlledPlayer;
                strafe_speed = ef + ef;   // 0x00799780
                if (cs->IsSneaking != 0 || (*pap)->MovementSpeedModifier < KZERO ||
                    cs->StandingState == 0x6f)
                    { float s = strafe_speed; strafe_speed = s * K05; }   // 0x00799780
                if (cs->ActorInfo != 0 && (int)cs->ActorInfo->Mount != 0)
                    { float s = strafe_speed; strafe_speed = s * K025; }   // 0x00799780
            }
            if ((*pap)->MovementSpeedModifier < K1000N) { strafe_direction = 0; strafe_speed = 0.0f; }   // 0x00799780; 0x007985eb
        }
    }

    // ---- MouseLook / pitch ease / procMouse ----
    {
        EQPlayer* controlled = g_pControlledPlayer;
        if (is_right_mouse_look_down != 0) {   // 0x007985ea
        if (camera_view != 0 || controlled->StandingState == 0x64 ||   // 0x0063be68
            controlled->StandingState == 0x6f) {
            procMouse(canMove);
        }
        } else {
        if (g_LookSpring != 0 && camera_view == 0 && g_0x007ce088 == 0 &&   // 0x00798b14; 0x0063be68
            g_0x007ce08c == 0) {
            float ten;
            if (ent->pitch > KZERO) {
                ten = K10;
                ent->pitch = (ten < ent->pitch) ? (ent->pitch - ten) : 0.0f;
            } else ten = K10;
            if (ent->pitch < KZERO) {
                if (ent->pitch < K10N) { float pp = ent->pitch; ent->pitch = pp + ten; }
                else goto PZERO;
            }
        }
        }
    }
PJOIN2: ;

    // ---- Jump ----
    EQPlayer* controlled;
    int t;
    if (canMove != 0) {
    if (g_pControlledPlayer->LevitationState == 0 && g_pControlledPlayer->Race != RACE_BOAT &&
        (*pap)->MovementSpeedModifier >= K1000N && g_0x007ce054 != 0 && (*pap)->BodyEnvironment == 0 &&
        (g_pControlledPlayer->StandingState == 0x64 || g_pControlledPlayer->StandingState == 0x6f) &&
        g_0x007985f8 == 0) {
        if ((unsigned int)g_0x007985fc > g_pDisplay->GameTimeMs)
            g_0x007985fc = 0;
        if (g_pControlledPlayer->MyFeetAreOnGround() != 0) { // 0x0050ba07
            t = g_pDisplay->GameTimeMs;
            if ((unsigned int)(t - g_0x007985fc) > 0x5dc) {
                if (g_pCharInfo->Fatigue < 0x5a) {
                    g_0x007985f8 = t;
                } else {
                    if (0) { PZERO: ent->pitch = 0.0f; goto PJOIN2; }
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        g_pStringTable->getString(STR_YOU_ARE_TOO_FATIGUED_TO_JUMP, 0), 0xf, 1); // 0x007f9490; 0x00550efe
                }
            }
        }
    }
    }
    g_0x007ce054 = 0;

    // ---- camera zoom in ----
    int aar = camera_view;   // 0x0063be68
    if (g_0x007ce094 != 0) {
        int co = aar;
        if (g_Cameras[co].userTurns != 0) {   // 0x007996A0 + co*0x1C
            float delta = g_0x007d01dc;
            g_Cameras[co].zoom += (float)((double)delta * kNeg2);   // 0x00799688 + co*0x1C
            if (g_Cameras[co].zoom < g_pControlledPlayer->ModelHeightOffset) g_Cameras[co].zoom = g_pControlledPlayer->ModelHeightOffset;   // 0x00799688 + co*0x1C
        }
    }
    // ---- camera zoom out ----
    if (g_0x007ce098 != 0 && g_Cameras[aar].userTurns != 0) {   // 0x007996A0 + aar*0x1C
        int co = aar;
        float delta = g_0x007d01dc;
        g_Cameras[co].zoom += delta + delta;   // 0x00799688 + co*0x1C
        if (g_Cameras[co].zoom > K400) g_Cameras[co].zoom = 400.0f;   // 0x00799688 + co*0x1C
    }
    // ---- camera vertical ----
    if (aar != 0 && g_0x007ce208 != 0) {
        int co = aar;
        float delta = g_0x007d01dc;
        g_Cameras[co].height += delta;   // 0x00799690 + co*0x1C
    }

    // ---- Forward movement ----
    if ((g_KeyInputForward != 0 || g_0x00798600 != 0 || g_MouseForward != 0) && canMove != 0) {   // 0x007CE058; 0x00798570
        EQPlayer* controlled = g_pControlledPlayer;
        if (controlled->Race == RACE_BOAT) {
            ent->movementSpeed = controlled->WalkSpeed;
            if ((*pap)->MovementSpeedModifier < K1000N) ent->movementSpeed = 0.0f;
            movementSpeed = ent->movementSpeed;
        } else {
            if (controlled->IsSneaking != 0) {
                movementSpeed = controlled->ActorInfo->SneakModifier * controlled->WalkSpeed;
                if (controlled == g_pSelf)
                    movementSpeed = g_pCharInfo->encum_factor() * movementSpeed; // 0x004bb9c7
            } else if (controlled->StandingState == 0x6f) {
                { float bm = controlled->WalkSpeed; movementSpeed = bm * K05; }
                if (controlled == g_pSelf)
                    movementSpeed = g_pCharInfo->encum_factor() * movementSpeed; // 0x004bb9c7
            } else {
                if (g_RunMode != 0)   // 0x0079856d
                    movementSpeed = (float)(int)(unsigned char)g_RunMode *   // 0x0079856d
                                    controlled->RunSpeed;
                else
                    movementSpeed = controlled->WalkSpeed;
                if (controlled == g_pSelf)
                    movementSpeed = g_pCharInfo->encum_factor() * movementSpeed; // 0x004bb9c7
                if ((*pap)->BodyEnvironment >= 5) {
                    movementSpeed = (float)(g_pCharInfo->IHaveSkill(SKILL_SWIMMING) * K001D + // 0x004bfff5
                                            movementSpeed);
                    if (ent->pitch > KZERO)
                        g_pDisplay->DoSwimJump(g_pControlledPlayer, 1); // 0x004b3dcb
                }
            }
            if ((*pap)->MovementSpeedModifier < K1000N) {
                movementSpeed = 0.0f;
            } else {
                movementSpeed = movementSpeed + (*pap)->MovementSpeedModifier;
                if (movementSpeed < KZERO) movementSpeed = 0.01f;
            }
            g_pControlledPlayer->SetAccel(movementSpeed, 0); // 0x00520074
        }
    }

    // ---- camera vertical down ----
    if (camera_view != 0 && g_0x007ce20c != 0) {   // 0x0063be68
        int co = camera_view;   // 0x0063be68
        float delta = g_0x007d01dc * KNEG1;
        g_Cameras[co].height += delta;   // 0x00799690 + co*0x1C
    }

    // ---- Backward movement ----
    if (g_KeyInputBack != 0) {   // 0x007CE05C
        g_pSelf->TurnOffAutoFollow(); // 0x00507e0a
        if (canMove != 0) {
            EQPlayer* controlled = g_pControlledPlayer;
            if (controlled->Race == RACE_BOAT) {
                ent->movementSpeed = -controlled->WalkSpeed;
                if ((*pap)->MovementSpeedModifier < K1000N) ent->movementSpeed = 0.0f;
                movementSpeed = ent->movementSpeed;
            } else {
                float as;
                if (controlled->IsSneaking != 0) {
                    { float bm = controlled->WalkSpeed; as = bm * K05; }
                    movementSpeed = -as;
                    if (controlled == g_pSelf)
                        movementSpeed = g_pCharInfo->encum_factor() * movementSpeed; // 0x004bb9c7
                } else if (controlled->StandingState == 0x6f) {
                    { float bm = controlled->WalkSpeed; as = bm * K05; }
                    movementSpeed = -as;
                    if (controlled == g_pSelf)
                        movementSpeed = g_pCharInfo->encum_factor() * movementSpeed; // 0x004bb9c7
                } else if ((*pap)->BodyEnvironment == 0) {
                    as = controlled->WalkSpeed;
                    movementSpeed = -as;
                    if (controlled == g_pSelf)
                        movementSpeed = g_pCharInfo->encum_factor() * movementSpeed; // 0x004bb9c7
                } else {
                    movementSpeed = 0.0f;
                }
                if ((*pap)->MovementSpeedModifier < K1000N) {
                    movementSpeed = 0.0f;
                } else {
                    movementSpeed = movementSpeed - (*pap)->MovementSpeedModifier;
                    if (movementSpeed > KZERO) movementSpeed = -0.01f;
                }
                g_pControlledPlayer->SetAccel(movementSpeed, 0); // 0x00520074
            }
        }
    }

    // ---- camera pitch up (8.0) ----
    float f128 = K128;
    if (camera_view != 0 && g_0x007ce218 != 0) {   // 0x0063be68
        int co = camera_view;   // 0x0063be68
        float delta = g_0x007d01dc * K8;
        g_Cameras[co].pitch += delta;   // 0x00799698 + co*0x1C
        if (g_Cameras[co].pitch > f128) g_Cameras[co].pitch = f128;   // 0x00799698 + co*0x1C
    }

    // ---- PageUp pitch ----
    if (g_0x007ce088 != 0) {
        EQPlayer* controlled = g_pControlledPlayer;
        if (controlled->Race == RACE_HORSE || controlled->Race == RACE_BOAT) {
            g_PitchUpSpeed++;   // 0x0079974c
            if (g_PitchUpSpeed > 0xc) g_PitchUpSpeed = 0xc;   // 0x0079974c
            g_pSelf->Pitch += (float)(int)g_PitchUpSpeed * g_0x007d01dc;   // 0x0079974c
            if (g_pSelf->Pitch > f128) g_pSelf->Pitch = f128;
        } else {
            g_PitchUpSpeed++;   // 0x0079974c
            if (g_PitchUpSpeed > 0xc) g_PitchUpSpeed = 0xc;   // 0x0079974c
            ent->pitch += (float)(int)g_PitchUpSpeed * g_0x007d01dc;   // 0x0079974c
            if (ent->pitch > f128) ent->pitch = f128;
        }
    }

    // ---- camera pitch down (8.0) ----
    float f128n = K128N;
    if (camera_view != 0 && g_0x007ce21c != 0) {   // 0x0063be68
        int co = camera_view;   // 0x0063be68
        float delta = g_0x007d01dc * K8;
        g_Cameras[co].pitch -= delta;   // 0x00799698 + co*0x1C
        if (g_Cameras[co].pitch < f128n) g_Cameras[co].pitch = f128n;   // 0x00799698 + co*0x1C
    }

    // ---- PageDown pitch ----
    if (g_0x007ce08c != 0) {
        EQPlayer* controlled = g_pControlledPlayer;
        if (controlled->Race == RACE_HORSE || controlled->Race == RACE_BOAT) {
            g_PitchDownSpeed++;   // 0x0079974e
            if (g_PitchDownSpeed > 0xc) g_PitchDownSpeed = 0xc;   // 0x0079974e
            g_pSelf->Pitch -= (float)(int)g_PitchDownSpeed * g_0x007d01dc;   // 0x0079974e
            if (g_pSelf->Pitch < f128n) g_pSelf->Pitch = f128n;
        } else {
            g_PitchDownSpeed++;   // 0x0079974e
            if (g_PitchDownSpeed > 0xc) g_PitchDownSpeed = 0xc;   // 0x0079974e
            ent->pitch -= (float)(int)g_PitchDownSpeed * g_0x007d01dc;   // 0x0079974e
            if (ent->pitch < f128n) ent->pitch = f128n;
        }
    }

    if (movementSpeed == K20001N) g_pControlledPlayer->SetAccel(0.0f, 0); // 0x00520074

    float headingDelta = g_0x007f95cc - ent->heading;
    float absDelta = (headingDelta < KZERO) ? -headingDelta : headingDelta;
    if (absDelta >= K2) {
        if (g_pSelf == g_pControlledPlayer) g_SelfPositionChanged = 1;   // 0x00799775
        else g_ControlledPositionChanged = 1;   // 0x00799774
        g_0x007f95cc = ent->heading;
    }
    float dm0 = g_0x007f95c8 - ent->movementSpeed;
    float dm = (dm0 < KZERO) ? -dm0 : dm0;
    if (dm >= K02) {
        if (g_pSelf == g_pControlledPlayer) g_SelfPositionChanged = 1;   // 0x00799775
        else g_ControlledPositionChanged = 1;   // 0x00799774
        g_0x007f95c8 = ent->movementSpeed;
    }
    if (strafe_direction != 0) {   // 0x007985eb
        if (g_pSelf == g_pControlledPlayer) g_SelfPositionChanged = 1;   // 0x00799775
        else g_ControlledPositionChanged = 1;   // 0x00799774
    }
}

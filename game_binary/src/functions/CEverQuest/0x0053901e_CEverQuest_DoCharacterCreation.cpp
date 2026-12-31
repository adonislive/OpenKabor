#include "EQ_CreateBS6.h"
#include "EQ_CreateBS5.h"
#include "EQ_CreateBS4.h"
#include "EQ_CreateBS3.h"
#include "EQ_CreateBS2.h"
#include "EQ_CreateBS.h"
#include "EQ_Requestor.h"
#include "CDisplay.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
extern "C" unsigned char g_0x00798598[];   // container of the data around 0x00798598
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x00798584[];   // container of the data around 0x00798584
#include <stdlib.h>  // atoi (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x0053901e CEverQuest_DoCharacterCreation
// member function, ECX=this (kept in ESI), __EH_prolog SEH frame (scope table 0x5db264)

// ---- data globals (value storage; cast as needed) ----
#include "EQ_TextO.h"
#include "EQPlayer.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (pointer value)
extern int g_0x00798ad4;  // shadows enabled
extern int g_0x0079867c;  // movement state timer
extern int g_0x0079975c;  // zoneWeatherType
extern int g_0x0079861c;  // isZoneLoading
extern "C" float g_0x007d01dc;  // frameTimeMultiplier
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)

// image pointers
extern "C" int g_0x0079552c, g_0x00795528, g_0x00795588, g_0x00795590, g_0x00795594;
extern "C" int g_0x0079558c, g_0x00795420, g_0x00795430, g_0x0079542c, g_0x00795434;
extern "C" int g_0x00795424, g_0x00795428, g_0x00795438, g_0x00795448, g_0x00795444;

// string constants
extern "C" char g_0x005fb6b4[];
extern int g_0x0063d3b8;  // FontArial16

// ---- free-function callees ----
#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
int FlushMouse();   // 0x0055b5b9
int FlushKey();   // 0x0055afb3
int __cdecl ProcessInput();   // definer's C++ declaration; 0x0052437f
const char* __cdecl RaceDefaultLang(short raceID);   // definer's C++ declaration; 0x004ef62b
extern "C" int send_message(int, int, void*, int, int);   // 0x0054e51a
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(dllimport) void __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int);

// ---- thiscall stub structs ----

#include "StringTable.h"

struct Img {
};
// connection_connected 0x0055eca0 (rdplib.h)
// connection_get_disconnect_info 0x0055ed80 (rdplib.h)

// ---- heap classes (real ctors for EH state) ----

// overlay with vtable (for the (**(code**)(*ptr+N))() destroy/reset calls)

// ---- the function ----
#include "CEverQuest.h"


#include "EQ_Character.h"
#include "EQ_CharSelS.h"
#include "EQ_CharCreateS.h"
#include "EQ_DragItem.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "EQPMInfo.h"
void CEverQuest::DoCharacterCreation()   // 0x0053901e
{
    EqGetTime();
    int currentIndex = 0xe;
    short eligibleClassCount = 0;
    g_pDisplay->SetViewAngle(0x5a); // 0x004acaa6
    Unknown38E44 = 1;

    if (g_pCreateBS == 0) g_pCreateBS = new EQ_CreateBS();
    if (g_pCreateBS2 == 0) g_pCreateBS2 = new EQ_CreateBS2();
    if (g_pCreateBS3 == 0) g_pCreateBS3 = new EQ_CreateBS3();
    if (g_pCreateBS4 == 0) g_pCreateBS4 = new EQ_CreateBS4();
    if (g_pCreateBS5 == 0) g_pCreateBS5 = new EQ_CreateBS5();
    if (g_pCreateBS6 == 0) g_pCreateBS6 = new EQ_CreateBS6();
    if (g_pCharCreateS == 0) {
        g_pCharCreateS = new EQ_CharCreateS();   // 0x0043fdd4 EQ_CharCreateS.h ctor
        if (g_pCharCreateS == 0) EQTRACE("O_CharCreateS is NULL\n");   // 0x00402314; 0x00612b40
    }
    g_pCharCreateS->Character = new EQ_PC(0);

    if (g_pDisplay->BmpWad[5] != 0) {
        g_pCharCreateS->RaceIndex = (short)(RandNbr() % 0xe);
        if (g_pCharCreateS->RaceIndex == 0xc) g_pCharCreateS->RaceIndex = 0x7f;
        else if (g_pCharCreateS->RaceIndex == 0xd) g_pCharCreateS->RaceIndex = 0x81;
        currentIndex = 0xf;
    } else if (g_pDisplay->BmpWad[2] != 0) {
        g_pCharCreateS->RaceIndex = (short)(RandNbr() % 0xd);
        if (g_pCharCreateS->RaceIndex == 0xc) g_pCharCreateS->RaceIndex = 0x7f;
    } else {
        g_pCharCreateS->RaceIndex = (short)(RandNbr() % 0xc);
    }

    {
    short classList[16];
    short classId = 0;
    int n;
    if (currentIndex > 0) {
        for (classId = 0; classId < currentIndex; classId = classId + 1) {
            char ok = g_pCharCreateS->Character->CheckClass((unsigned char)g_pCharCreateS->RaceIndex, classId); // 0x004bc730
            if ((short)currentIndex != eligibleClassCount) { if (ok == 0) continue; } else { if (ok == 0) continue; }
            classList[eligibleClassCount] = classId; eligibleClassCount = eligibleClassCount + 1;
        }
        if (eligibleClassCount != 0) eligibleClassCount = eligibleClassCount - 1;
        n = eligibleClassCount;
    }
    else n = eligibleClassCount;
    int sel;
    if ((short)currentIndex != eligibleClassCount) { if (n <= 0) sel = 0; else sel = RandNbr() % (n + 1); } else { if (n <= 0) sel = 0; else sel = RandNbr() % (n + 1); }

    g_pCharCreateS->ClassIndex = (char)classList[sel];
    }
    g_pCharCreateS->Gender = (char)(RandNbr() % 2);
    g_pCharCreateS->Face = (char)(RandNbr() % 8);
    g_pCharCreateS->CreationState = 0;
    g_pCharCreateS->ExitRequested = 0;
    g_pCharCreateS->ApprovalRequested = 0;
    g_pCharCreateS->Unknown1BC0 = 0;

    short s10;
    for (s10 = 0; s10 < 0x11; s10 = s10 + 1) {
        int r1 = (unsigned short)g_pCharCreateS->RaceIndex + 1;
        char isEligible;
        if (r1 == RACE_HUMAN) isEligible = g_pCharCreateS->Character->HumanCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bc8ee
        else if (r1 == RACE_HIGH_ELF) isEligible = g_pCharCreateS->Character->HighElfCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bc9de
        else if (r1 == RACE_DARK_ELF) isEligible = g_pCharCreateS->Character->DarkElfCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bca0a
        else if (r1 == RACE_HALF_ELF) isEligible = g_pCharCreateS->Character->HalfElfCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bca36
        else if (r1 == RACE_DWARF) isEligible = g_pCharCreateS->Character->DwarfCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bca71
        else if (r1 == RACE_OGRE) isEligible = g_pCharCreateS->Character->OgreCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bcac9
        else if (r1 == RACE_TROLL) isEligible = g_pCharCreateS->Character->TrollCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bca9d
        else if (r1 == RACE_ERUDITE) isEligible = g_pCharCreateS->Character->EruditeCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bc96c
        else if (r1 == RACE_GNOME) isEligible = g_pCharCreateS->Character->GnomeCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bcb27
        else if (r1 == RACE_HALFLING) isEligible = g_pCharCreateS->Character->HalflingCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bcaf5
        else if (r1 == RACE_WOOD_ELF) isEligible = g_pCharCreateS->Character->ElfCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bc9ac
        else if (r1 == RACE_BARBARIAN) isEligible = g_pCharCreateS->Character->BarbarianCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bc92a
        else if (r1 == RACE_IKSAR) isEligible = g_pCharCreateS->Character->IksarCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bcb53
        else if (r1 == RACE_VAH_SHIR) isEligible = g_pCharCreateS->Character->VahShirCanWorship(g_pCharCreateS->ClassIndex, s10); // 0x004bcb7f
        else continue;
        if (isEligible != 0) { g_pCharCreateS->Deity = s10; break; }
    }

    for (s10 = 0; s10 < 0xe; s10 = s10 + 1) {
        char ok = g_pCharCreateS->Character->CityCanStart(s10, g_pCharCreateS->RaceIndex, // 0x004bcbe9
            g_pCharCreateS->Deity, g_pCharCreateS->ClassIndex);
        if (ok) { g_pCharCreateS->StartCity = s10; break; }
    }

    if ((unsigned short)g_pCharCreateS->RaceIndex + 1 == 1
        && g_pCharCreateS->Character->CityCanStart(1, g_pCharCreateS->RaceIndex, g_pCharCreateS->Deity, g_pCharCreateS->ClassIndex) // 0x004bcbe9
        && g_pCharCreateS->Character->CityCanStart(4, g_pCharCreateS->RaceIndex, g_pCharCreateS->Deity, g_pCharCreateS->ClassIndex)) { // 0x004bcbe9
        if (RandNbr() % 100 + 1 < 0x33) g_pCharCreateS->StartCity = 1;
        else g_pCharCreateS->StartCity = 4;
    }
    if ((unsigned short)g_pCharCreateS->RaceIndex + 1 == 7
        && g_pCharCreateS->Character->CityCanStart(1, g_pCharCreateS->RaceIndex, g_pCharCreateS->Deity, g_pCharCreateS->ClassIndex) // 0x004bcbe9
        && g_pCharCreateS->Character->CityCanStart(4, g_pCharCreateS->RaceIndex, g_pCharCreateS->Deity, g_pCharCreateS->ClassIndex) // 0x004bcbe9
        && g_pCharCreateS->Character->CityCanStart(9, g_pCharCreateS->RaceIndex, g_pCharCreateS->Deity, g_pCharCreateS->ClassIndex) // 0x004bcbe9
        && g_pCharCreateS->Character->CityCanStart(10, g_pCharCreateS->RaceIndex, g_pCharCreateS->Deity, g_pCharCreateS->ClassIndex)) { // 0x004bcbe9
        int r = RandNbr() % 100 + 1;
        if (r < 0x1a) g_pCharCreateS->StartCity = 1;
        else if (r < 0x33) g_pCharCreateS->StartCity = 4;
        else if (r < 0x4c) g_pCharCreateS->StartCity = 9;
        else g_pCharCreateS->StartCity = 10;
    }

    g_pCharSelS->SwitchModel(g_pCharCreateS->Gender,   // 0x00448875
        g_pCharCreateS->RaceIndex, g_pCharCreateS->Face,
        g_pCharCreateS->ClassIndex);
    char isEvil = g_pCharSelS->IsEvil( // 0x00449893
        (unsigned short)g_pCharCreateS->RaceIndex + 1,
        g_pCharCreateS->ClassIndex + 1, (int)g_pCharCreateS->Deity);
    if (isEvil != 0) {
        g_pSelf->Y = 0.0f;
        g_pSelf->X = -315.0f;  // 0x005e44c8
        g_pSelf->Z = 6.0f;  // 0x005e44c4
    } else {
        g_pSelf->Y = 0.0f;
        g_pSelf->X = 0.0f;
        g_pSelf->Z = 7.0f;   // 0x005e44bc
    }
    g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
    g_pSelf->SetDefaultFacialFeaturesByFace(-1, 1, 1); // 0x005204ee
    g_pDisplay->UpdateAppearance(g_pSelf); // 0x004a0233

    // base attributes -> EQ_PC (unrolled, matching emission order)
    ((EQ_PC*)g_pCharCreateS->Character)->BaseSTR = (unsigned short)((g_pCharCreateS->Character->ClassMin(g_pCharCreateS->ClassIndex, g_pCharCreateS->RaceIndex, 0)) + (unsigned char)g_pCharCreateS->Character->BaseAttr(g_pCharCreateS->RaceIndex, 0)); // 0x004bc677 ; 0x004bcdf1
    ((EQ_PC*)g_pCharCreateS->Character)->BaseDEX = (unsigned short)((g_pCharCreateS->Character->ClassMin(g_pCharCreateS->ClassIndex, g_pCharCreateS->RaceIndex, 1)) + (unsigned char)g_pCharCreateS->Character->BaseAttr(g_pCharCreateS->RaceIndex, 1)); // 0x004bc677 ; 0x004bcdf1
    ((EQ_PC*)g_pCharCreateS->Character)->BaseAGI = (unsigned short)((g_pCharCreateS->Character->ClassMin(g_pCharCreateS->ClassIndex, g_pCharCreateS->RaceIndex, 2)) + (unsigned char)g_pCharCreateS->Character->BaseAttr(g_pCharCreateS->RaceIndex, 2)); // 0x004bc677 ; 0x004bcdf1
    ((EQ_PC*)g_pCharCreateS->Character)->BaseSTA = (unsigned short)((g_pCharCreateS->Character->ClassMin(g_pCharCreateS->ClassIndex, g_pCharCreateS->RaceIndex, 3)) + (unsigned char)g_pCharCreateS->Character->BaseAttr(g_pCharCreateS->RaceIndex, 3)); // 0x004bc677 ; 0x004bcdf1
    ((EQ_PC*)g_pCharCreateS->Character)->BaseINT = (unsigned short)((g_pCharCreateS->Character->ClassMin(g_pCharCreateS->ClassIndex, g_pCharCreateS->RaceIndex, 4)) + (unsigned char)g_pCharCreateS->Character->BaseAttr(g_pCharCreateS->RaceIndex, 4)); // 0x004bc677 ; 0x004bcdf1
    ((EQ_PC*)g_pCharCreateS->Character)->BaseWIS = (unsigned short)((g_pCharCreateS->Character->ClassMin(g_pCharCreateS->ClassIndex, g_pCharCreateS->RaceIndex, 5)) + (unsigned char)g_pCharCreateS->Character->BaseAttr(g_pCharCreateS->RaceIndex, 5)); // 0x004bc677 ; 0x004bcdf1
    ((EQ_PC*)g_pCharCreateS->Character)->BaseCHA = (unsigned short)((g_pCharCreateS->Character->ClassMin(g_pCharCreateS->ClassIndex, g_pCharCreateS->RaceIndex, 6)) + (unsigned char)g_pCharCreateS->Character->BaseAttr(g_pCharCreateS->RaceIndex, 6)); // 0x004bc677 ; 0x004bcdf1
    // mirror PC stats to overlay (unrolled)
    g_pCharCreateS->MinStats[0] = ((char)((EQ_PC*)g_pCharCreateS->Character)->BaseSTR);
    g_pCharCreateS->MinStats[1] = ((char)((EQ_PC*)g_pCharCreateS->Character)->BaseDEX);
    g_pCharCreateS->MinStats[2] = ((char)((EQ_PC*)g_pCharCreateS->Character)->BaseAGI);
    g_pCharCreateS->MinStats[3] = ((char)((EQ_PC*)g_pCharCreateS->Character)->BaseSTA);
    g_pCharCreateS->MinStats[4] = ((char)((EQ_PC*)g_pCharCreateS->Character)->BaseINT);
    g_pCharCreateS->MinStats[5] = ((char)((EQ_PC*)g_pCharCreateS->Character)->BaseWIS);
    g_pCharCreateS->MinStats[6] = ((char)((EQ_PC*)g_pCharCreateS->Character)->BaseCHA);
    // cap = stat + 0x19 (unrolled)
    g_pCharCreateS->MaxStats[0] = (char)(((char)((EQ_PC*)g_pCharCreateS->Character)->BaseSTR) + 0x19);
    g_pCharCreateS->MaxStats[1] = (char)(((char)((EQ_PC*)g_pCharCreateS->Character)->BaseDEX) + 0x19);
    g_pCharCreateS->MaxStats[2] = (char)(((char)((EQ_PC*)g_pCharCreateS->Character)->BaseAGI) + 0x19);
    g_pCharCreateS->MaxStats[3] = (char)(((char)((EQ_PC*)g_pCharCreateS->Character)->BaseSTA) + 0x19);
    g_pCharCreateS->MaxStats[4] = (char)(((char)((EQ_PC*)g_pCharCreateS->Character)->BaseINT) + 0x19);
    g_pCharCreateS->MaxStats[5] = (char)(((char)((EQ_PC*)g_pCharCreateS->Character)->BaseWIS) + 0x19);
    g_pCharCreateS->MaxStats[6] = (char)(((char)((EQ_PC*)g_pCharCreateS->Character)->BaseCHA) + 0x19);
    if (g_pCharCreateS->MaxStats[0] > 0x96) g_pCharCreateS->MaxStats[0] = 0x96;
    if (g_pCharCreateS->MaxStats[1] > 0x96) g_pCharCreateS->MaxStats[1] = 0x96;
    if (g_pCharCreateS->MaxStats[2] > 0x96) g_pCharCreateS->MaxStats[2] = 0x96;
    if (g_pCharCreateS->MaxStats[3] > 0x96) g_pCharCreateS->MaxStats[3] = 0x96;
    if (g_pCharCreateS->MaxStats[4] > 0x96) g_pCharCreateS->MaxStats[4] = 0x96;
    if (g_pCharCreateS->MaxStats[5] > 0x96) g_pCharCreateS->MaxStats[5] = 0x96;
    if (g_pCharCreateS->MaxStats[6] > 0x96) g_pCharCreateS->MaxStats[6] = 0x96;
    for (s10 = 0; s10 < 7; s10++) {
        short* pointsLeft = &g_pCharCreateS->PointsLeft;
        *pointsLeft = (short)(*pointsLeft - (unsigned short)g_pCharCreateS->Character->ClassMin(g_pCharCreateS->ClassIndex, g_pCharCreateS->RaceIndex, s10)); // 0x004bc677
    }

    strcpy(((EQ_PC*)g_pCharCreateS->Character)->Name, "type character name here_");  // 0x005c63c0; 0x00612b24
    GameState = 2;
    FlushMouse();   // 0x0055b5b9
    FlushKey();   // 0x0055afb3
    g_pDisplay->SetLoadZoneWeather(); // 0x004abc45

    while (GameState == 2) {
        is_right_mouse_look_down = 0;   // 0x007985ea
        ProcessInput();   // 0x0052437f
        ProcessMBox(); // 0x0052864f
        int connected;
        if (g_world != 0) connected = connection_connected((connection_t*)(g_world));   // 0x0055eca0
        else connected = 0;

        if (connected == 0) {
            int msg[32];
            if (g_world != 0) {
                disconnect_info_t info;
                connection_get_disconnect_info((connection_t*)(g_world), &info, 0xc);   // 0x0055ed80
                sprintf((char*)msg, "reason = %d", info.disconnect_reason);  // 0x005c5f6c; 0x00612b18
            } else {
                strcpy((char*)msg, "g_world is NULL");  // 0x005c63c0; 0x00612b08
            }
            fdebug("disconnected at %s:%u %s\n", "C:\\EverQuest\\EverQuest\\EverQuest.cpp", 0x4df7, (char*)msg);   // 0x00564b10; 0x00612ac4; 0x00612ae0
            if (g_pCharInfo != 0) {
                fdebug("Character is %s.\n", g_pCharInfo->Name);  // 0x00564b10; 0x00609714
                Unknown38E48 = 1;
            } else {
                Unknown38E48 = 1;
            }
            DisplayScreen("Discon.bmp");  // 0x00538ce6; 0x00612ab0
            Sleep(3000);
            AbortRequested = 1;
            GameState = 0xff;
            g_GameLoopExit = 0xca;
            goto cleanup;
        }

        if (connected != 0x181) { if (g_0x00798ad4 == 0) goto L_ad4; } else { if (g_0x00798ad4 == 0) goto L_ad4; }
        if (g_pCharSelS != 0) {
            if (g_MouseDeltaX == 0 && g_MouseDeltaY == 0) {   // 0x00798588; 0x00798586
                int t = EqGetTime();
                if ((unsigned)(t - g_0x0079867c) > 500) {
                    g_0x0079867c = EqGetTime();
                    short sv = g_pCharSelS->IdleCount;
                    if (sv < 3) g_pCharSelS->IdleCount = sv + 1;
                }
            } else {
                g_pCharSelS->IdleCount = 0;
            }
        }
        L_ad4:
        g_pDragItem->CalcRedraw2(); // 0x0044bd1e
        g_pCharCreateS->draw(); // 0x00443e40

        if (g_pCharCreateS->Page == 0) {
            char camState = (char)g_pCharCreateS->FeatureType;
            if (camState == 0) {
                g_Cameras[camera_view].heading = g_pDisplay->FixHeading( // 0x0079968C + camera_view*0x1C; 0x0063be68; 0x004a2eed
                    g_0x007d01dc * 3.0f + g_Cameras[camera_view].heading);   // 0x0079968C + camera_view*0x1C; 0x0063be68
            } else if (camState == 2) {
                g_pDisplay->SetCCreateCamera(2); // 0x0049fa4e
                if (g_pSelf->HasAttachedHair() == 1) { // 0x0052049a
                    g_Cameras[camera_view].heading = g_pDisplay->FixHeading( // 0x0079968C + camera_view*0x1C; 0x0063be68; 0x004a2eed
                        g_0x007d01dc * 1.5f + g_Cameras[camera_view].heading);   // 0x0079968C + camera_view*0x1C; 0x0063be68
                }
            } else {
                g_Cameras[camera_view].heading = g_pSelf->Heading;   // 0x0079968C + camera_view*0x1C; 0x0063be68
            }
            // image-draw block (camera state 0x19a2)
            int* drawDst;
            int drawImg;
            
            if ((char)g_pCharCreateS->FeatureType == 0) {
                if (g_pCharCreateS->PressedButton == 0x2d)
                    ((EQ_Image*)(((Img*)g_0x0079552c)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[45]), 1);
                else
                    ((EQ_Image*)(((Img*)g_0x00795528)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[45]), 1);
            } else {
                if (g_pCharCreateS->PressedButton == 0x46)
                    ((EQ_Image*)(((Img*)g_0x00795590)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[70]), 1);
                else
                    ((EQ_Image*)(((Img*)g_0x00795588)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[70]), 1);
                if (g_pCharCreateS->PressedButton == 0x47)
                    ((EQ_Image*)(((Img*)g_0x00795594)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[71]), 1);
                else
                    ((EQ_Image*)(((Img*)g_0x0079558c)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[71]), 1);
            int actor;
            if (g_pDisplay->BmpWad[5] != 0
                && (actor = (int)g_pSelf->ActorInfo->Prototype) != 0
                && *(char*)(actor + 0x3b0) == 1) {
                    switch (g_pCharCreateS->FeatureType) {
                    case 1: {
                        ((EQ_Image*)(((Img*)g_0x0079552c)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[45]), 1);
                        ((EQ_Image*)(((Img*)g_0x0079552c)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[88]), 1);
                        char hair = g_pSelf->HasAttachedHair(); // 0x0052049a
                        int img2 = g_0x00795430;
                        if (g_0x00798ad4 != 0x181) { if (hair == 0) goto L_wb; } else { if (hair == 0) goto L_wb; }
                            ((EQ_Image*)(((Img*)g_0x00795420)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[89]), 1);
                        L_wb:;
                        ((EQ_Image*)(((Img*)g_0x00795430)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[90]), 1);
                        if (g_pSelf->HasAttachedBeard() != 0) // 0x00520436
                            ((EQ_Image*)(((Img*)g_0x00795428)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[91]), 1);
                        } break;
                    case 2: {
                        char hair2 = g_pSelf->HasAttachedHair(); // 0x0052049a
                        if (hair2 != 0) {
                            ((EQ_Image*)(((Img*)g_0x00795528)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[88]), 1);
                            ((EQ_Image*)(((Img*)g_0x00795424)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[45]), 1);
                            ((EQ_Image*)(((Img*)g_0x00795424)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[89]), 1);
                            ((EQ_Image*)(((Img*)g_0x00795430)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[90]), 1);
                            char p2 = g_pSelf->HasAttachedBeard(); // 0x00520436
                            if (g_0x00798ad4 != 0x172) { if (p2 == 0) goto L_x2; } else { if (p2 == 0) goto L_x2; }
                                ((EQ_Image*)(((Img*)g_0x00795428)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[91]), 1);
                            L_x2:;
                        } else {
                            g_pCharCreateS->FeatureType = 1;
                        }
                        } break;
                    case 3: {
                        ((EQ_Image*)(((Img*)g_0x00795528)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[88]), 1);
                        if (g_pSelf->HasAttachedHair() != 0) // 0x0052049a
                            ((EQ_Image*)(((Img*)g_0x00795420)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[89]), 1);
                        ((EQ_Image*)(((Img*)g_0x00795434)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[45]), 1);
                        ((EQ_Image*)(((Img*)g_0x00795434)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[90]), 1);
                        char p3 = g_pSelf->HasAttachedBeard(); // 0x00520436
                        if (g_0x00798ad4 != 0x181) { if (p3 == 0) goto L_x3; } else { if (p3 == 0) goto L_x3; }
                            ((EQ_Image*)(((Img*)g_0x00795428)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[91]), 1);
                        L_x3:;
                        } break;
                    case 4: {
                        if (g_pSelf->HasAttachedBeard() == 0) { // 0x00520436
                            g_pCharCreateS->FeatureType = 1;
                        } else {
                            ((EQ_Image*)(((Img*)g_0x00795528)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[88]), 1);
                            char p4 = g_pSelf->HasAttachedHair(); // 0x0052049a
                            if (g_0x00798ad4 != 0x172) { if (p4 == 0) goto L_x4; } else { if (p4 == 0) goto L_x4; }
                                ((EQ_Image*)(((Img*)g_0x00795420)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[89]), 1);
                            L_x4:;
                            ((EQ_Image*)(((Img*)g_0x00795430)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[90]), 1);
                            ((EQ_Image*)(((Img*)g_0x0079542c)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[45]), 1);
                            ((EQ_Image*)(((Img*)g_0x0079542c)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[91]), 1);
                        }
                        } break;
                    }
                // second helmet/beard overlay group
                if (((char)g_pCharCreateS->FeatureType == 2 && g_pSelf->HasAttachedHair() == 1) // 0x0052049a
                    || ((char)g_pCharCreateS->FeatureType == 4 && g_pSelf->HasAttachedBeard() != 0) // 0x00520436
                    || ((char)g_pCharCreateS->FeatureType == 1
                        && (unsigned short)g_pCharCreateS->RaceIndex + 1 == 2)) {
                if (g_pCharCreateS->PressedButton == 0x5c)
                    ((EQ_Image*)(((Img*)g_0x00795590)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[92]), 1);
                else
                    ((EQ_Image*)(((Img*)g_0x00795588)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[92]), 1);
                if (g_pCharCreateS->PressedButton == 0x5d)
                    ((EQ_Image*)(((Img*)g_0x00795594)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[93]), 1);
                else
                    ((EQ_Image*)(((Img*)g_0x0079558c)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[93]), 1);
                int local[4];
                local[1] = g_pCharCreateS->ButtonRects[92][1];
                local[0] = g_pCharCreateS->ButtonRects[45][0];
                local[3] = local[1] + 0x1c;
                local[2] = local[0] + 0x3c;
                ((EQ_Image*)(((Img*)g_0x00795438)))->draw((tagRECT*)(local), 1);
            }
            } else {
                if (g_pCharCreateS->FeatureType > 1) g_pCharCreateS->FeatureType = 1;
                if (g_pCharCreateS->PressedButton == 0x2d)
                    ((EQ_Image*)(((Img*)g_0x00795448)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[45]), 1);
                else
                    ((EQ_Image*)(((Img*)g_0x00795444)))->draw((tagRECT*)(g_pCharCreateS->ButtonRects[45]), 1);
            }
            }
        } else {
            g_pDisplay->GameTimeMs = EqGetTime();
        }

        // state-text switch on 0x1bec
        {
            switch (g_pCharCreateS->CreationState) {
            case 1:
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_NAME_IS_NOT_VALID, 0), 0xb9, 0x181, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 2:
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_MUST_SPEND_ALL_OF_YOUR, 0), 0xa5, 0x172, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_ABILITY_POINTS_BEFORE_CONTINUING, 0), 0x9b, 0x181, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 3:
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_CHOOSE_A_VALID_STARTING_CITY, 0), 0x1e, 0x1b8, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 5:
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_SUBMITTING_NAME_TO_SERVER_FOR_APPROVAL, 0), 0x2a, 0x152, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 7:
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_NAME_HAS_BEEN_REJECTED_PLEASE_CHOOSE, 0), 0x2a, 0x152, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 8:
                strcpy(g_pRequestor->Message,  // 0x005c63c0
                    g_pStringTable->getString(STR_YOU_WILL_NOT_BE_ABLE_TO_CREATE_AN, 0)); // 0x007f9490; 0x00550efe
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_CANNOT_CREATE_AN_IKSAR_UNLESS, 0), 0x91, 0x172, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_GET_THE_RUINS_OF_KUNARK, 0), 0x8c, 0x181, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 9:
                strcpy(g_pRequestor->Message,  // 0x005c63c0
                    g_pStringTable->getString(STR_YOU_WILL_NOT_BE_ABLE_TO_CREATE_A_VAH, 0)); // 0x007f9490; 0x00550efe
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_CANNOT_CREATE_A_VAH_SHIR, 0), 0x91, 0x172, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_GET_THE_SHADOWS_OF_LUCLIN_UPGRADE_VAH_SHIR, 0), 0x8c, 0x181, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 10:
                strcpy(g_pRequestor->Message,  // 0x005c63c0
                    g_pStringTable->getString(STR_YOU_WILL_NOT_BE_ABLE_TO_CREATE_A_BEASTLORD, 0)); // 0x007f9490; 0x00550efe
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_CANNOT_CREATE_A_BEASTLORD_UNLESS, 0), 0x91, 0x172, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_GET_THE_SHADOWS_OF_LUCLIN_UPGRADE_BEASTLORD, 0), 0x8c, 0x181, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 0xb:
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_CAN_ONLY_HAVE_ONE_CHARACTER, 0), 0x2a, 0x152, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            case 0xc:
                g_pTextO->WriteTextHD( // 0x0049bf8c
                    g_pStringTable->getString(STR_YOU_CAN_ONLY_HAVE_THREE_CHARACTERS, 0), 0x2a, 0x152, 0xf, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe
                break;
            }
        }

        g_pDragItem->draw2(); // 0x0044bda4
        g_pCharSelS->AutoHelp(); // 0x00448b44
        g_pDisplay->Render_MinWorld(); // 0x004abe54
        g_pDisplay->DDrawUpdateDisplay(); // 0x004ac9ed

        if (g_pCharCreateS->ExitRequested != 0) {
            ((EQ_PC*)g_pCharCreateS->Character)->Name[0] = 0;
            goto cleanup;
        }
        if (g_pCharCreateS->CreationState == 5) {
            int now = EqGetTime();
            if ((unsigned)(now - g_pCharCreateS->StateTime) > 45000) {
                g_pCharCreateS->CreationState = 7;
                g_pCharCreateS->StateTime = EqGetTime();
            }
        }
        short st = g_pCharCreateS->CreationState;
        // Left on purpose (measured): the same arm both ways; as the plain `if (st == 7) goto stHit;` this function keeps
        // its 0x1E7B bytes but its code differs from eqgame's.
        if ((int)this != 0x172) { if (st == 7) goto stHit; } else { if (st == 7) goto stHit; }
        if (st == 0xb || st == 0xc) {
        stHit:
            int now2 = EqGetTime();
            if ((unsigned)(now2 - g_pCharCreateS->StateTime) > 3000) {
            g_pCharCreateS->WaitingForApproval = 0;
            g_pCharCreateS->ApprovalRequested = 0;
            g_pCharCreateS->CreationState = 0;
            g_pCharCreateS->Deactivate();
            g_pCharCreateS->Page = 0;
            g_pCharCreateS->Activate();
            }
        }

        if (g_pCharCreateS->CreationState == 6) {
            // finalize character
            int i, n;
            int off = 0;
            for (n =0x60; n != 0; n--) { ((EQ_PC*)g_pCharCreateS->Character)->SpellBook[off] = (short)0xffff; off++; }
            off = EQ_OFFSET(EQ_Character, MemorizedSpell);   // the 16 shorts MemorizedSpell[8] + Unknown0B42[8] cleared in one byte-offset loop on purpose (measured): two named loops change the code
            for (n =0x10; n != 0; n--) { *(short*)((char*)g_pCharCreateS->Character + off) = (short)0xffff; off += 2; }
            int actorOk = 0;
            if (g_pDisplay->BmpWad[5] != 0) {
                int actor = (int)g_pSelf->ActorInfo->Prototype;
                if (actor != 0 && *(char*)(actor + 0x3b0) == 1) actorOk = 1;
            }
            if (actorOk) {
                ((EQ_PC*)g_pCharCreateS->Character)->HairStyle = (char)g_pCharCreateS->HairStyle;
                ((EQ_PC*)g_pCharCreateS->Character)->HairColor = (char)g_pCharCreateS->HairColor;
                ((EQ_PC*)g_pCharCreateS->Character)->BeardStyle = (char)g_pCharCreateS->BeardStyle;
                ((EQ_PC*)g_pCharCreateS->Character)->BeardColor = (char)g_pCharCreateS->BeardColor;
                ((EQ_PC*)g_pCharCreateS->Character)->EyeColor1 = (char)g_pCharCreateS->EyeColor1;
                ((EQ_PC*)g_pCharCreateS->Character)->EyeColor2 = (char)g_pCharCreateS->EyeColor2;
            }
            ((EQ_PC*)g_pCharCreateS->Character)->Face = g_pSelf->Face;  // Self->Face
            ((EQ_PC*)g_pCharCreateS->Character)->Class = (char)((char)g_pCharCreateS->ClassIndex + 1);
            ((EQ_PC*)g_pCharCreateS->Character)->Race = (short)(g_pCharCreateS->RaceIndex + 1);
            ((EQ_PC*)g_pCharCreateS->Character)->Gender = (char)g_pCharCreateS->Gender;
            (g_pCharCreateS->Character->*(void (EQ_Character::*)(char, short))&EQ_Character::InitSkills)((char)g_pCharCreateS->ClassIndex + 1,   // 0x004bce1d (re-typed: the caller's types kept)
                g_pCharCreateS->RaceIndex + 1);
            g_pCharCreateS->Character->InitInnates(g_pCharCreateS->RaceIndex + 1, g_pCharCreateS->ClassIndex + 1); // 0x004bd4f5
            ((EQ_PC*)g_pCharCreateS->Character)->PracticePoints = 5;
            g_pCharCreateS->Character->ResetCur_HP(0); // 0x004b910b
            ((EQ_PC*)g_pCharCreateS->Character)->Unknown135C = 0x7f;
            ((EQ_PC*)g_pCharCreateS->Character)->Thirst = 0x1194;
            ((EQ_PC*)g_pCharCreateS->Character)->Unknown135D = 0x7f;
            ((EQ_PC*)g_pCharCreateS->Character)->Hunger = 0x1194;
            ((EQ_PC*)g_pCharCreateS->Character)->Fatigue = 0;
            ((EQ_PC*)g_pCharCreateS->Character)->Mana = 0;
            for (int e10 = 0; (short)e10 < 0xf; e10++) {
                _GAMEBUFFINFO* eff = g_pCharCreateS->Character->GetBuff(e10); // 0x004c465a
                eff->BuffType = 0; eff->CasterLevel = 0; eff->Modifier = 0;
                eff->SpellId = (short)0xffff;
                eff->Ticks = 0;
            }
            int slot = 0;
            for (i =0x1e; i != 0; i--) {
                ((EQ_PC*)g_pCharCreateS->Character)->InventoryItemState[slot].BuffType = 0;
                ((EQ_PC*)g_pCharCreateS->Character)->InventoryItemState[slot].SpellId = (short)0xffff;
                ((EQ_PC*)g_pCharCreateS->Character)->InventoryItemState[slot].CasterLevel = 0;
                ((EQ_PC*)g_pCharCreateS->Character)->InventoryItemState[slot].Ticks = 0;
                ((EQ_PC*)g_pCharCreateS->Character)->InventoryItemState[slot].Modifier = 0;
                slot++;
            }
            int itemOff = 0;   // the bag loop below stores by byte offset on purpose (measured): BagItemState[n].BuffType .. with an element index changes this nested loop's code; itemOff = the record's byte offset (+0 BuffType, +4 SpellId, +1 CasterLevel, +6 Ticks, +2 Modifier)
            for (int r = 9; r != 0; r--) {
                for (int c = 10; c != 0; c--) {
                    ((char*)((EQ_PC*)g_pCharCreateS->Character)->BagItemState)[itemOff] = 0;   // .BuffType by byte offset on purpose (measured, see itemOff above)
                    *(short*)&((char*)((EQ_PC*)g_pCharCreateS->Character)->BagItemState)[4 + itemOff] = (short)0xffff;   // .SpellId by byte offset on purpose (measured, see itemOff above)
                    ((char*)((EQ_PC*)g_pCharCreateS->Character)->BagItemState)[1 + itemOff] = 0;   // .CasterLevel, the same
                    *(short*)&((char*)((EQ_PC*)g_pCharCreateS->Character)->BagItemState)[6 + itemOff] = 0;   // .Ticks by byte offset on purpose (measured, see itemOff above)
                    ((char*)((EQ_PC*)g_pCharCreateS->Character)->BagItemState)[2 + itemOff] = 0;   // .Modifier, the same
                    itemOff += 10;
                }
            }
            int z = 0;
            for (i =10; i != 0; i--) { ((EQ_PC*)g_pCharCreateS->Character)->SpellGemCanUseOffset[z] = 0; z++; }
            g_pCharCreateS->Character->InitMyLanguages(); // 0x004ba03a
            if (g_0x0079975c != 0) {
                WritePrivateProfileStringA(g_0x005fb6b4, "DefaultLanguage",  // 0x005fc4cc
                    (char*)RaceDefaultLang(g_pCharCreateS->RaceIndex + 1), ".\\eqclient.ini");   // 0x004ef62b; 0x005fb6d8
                int target = atoi((char*)RaceDefaultLang(g_pCharCreateS->RaceIndex + 1));  // 0x004ef62b; 0x005c67f6
                int found[32];
                int* languageIdPtr = found;
                int cnt;
                for (cnt = 0x20; cnt != 0; cnt += -1) { *languageIdPtr = -1; languageIdPtr++; }
                int idx = 0;
                int* arrPtr = found;
                do {
                    if (((EQ_PC*)g_pCharCreateS->Character)->Languages[idx] > 0) { *arrPtr = idx; arrPtr++; }
                    idx++;
                } while (idx < 0x20);
                int j = 0;
                int* cur = found;
                do {
                    if (*cur == target) g_DefaultLanguage = (short)j;   // 0x0079859a
                    j++;
                    cur++;
                } while (j < 0x20);
            }
            ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_AGNOSTIC;
            switch (g_pCharCreateS->Deity) {
            case 0: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_AGNOSTIC; break;
            case 1: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_BERTOXXULOUS; break;
            case 2: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_BRISTLEBANE; break;
            case 3: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_CAZIC_THULE; break;
            case 4: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_INNORUUK; break;
            case 5: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_KARANA; break;
            case 6: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_EROLLISI_MARR; break;
            case 7: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_MITHANIEL_MARR; break;
            case 8: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_RODCET_NIFE; break;
            case 9: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_PREXUS; break;
            case 10: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_QUELLIOUS; break;
            case 0xb: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_SOLUSEK_RO; break;
            case 0xc: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_BRELL_SERILIS; break;
            case 0xd: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_THE_TRIBUNAL; break;
            case 0xe: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_TUNARE; break;
            case 0xf: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_VEESHAN; break;
            case 0x10: ((EQ_PC*)g_pCharCreateS->Character)->Deity = DEITY_RALLOS_ZEK; break;
            }
            ((EQ_PC*)g_pCharCreateS->Character)->InitPlayerStart(g_pCharCreateS->RaceIndex + 1, // 0x004cea24
                (char)g_pCharCreateS->ClassIndex + 1, (int)g_pCharCreateS->StartCity);
            send_message((int)&g_world, OP_CharacterCreate, (void*)g_pCharCreateS->Character, 0x2104, 1);   // 0x0054e51a
            g_0x0079861c = 1;
            ((EQ_PC*)g_pCharCreateS->Character)->Name[0] = 0;
            goto cleanup;
        }
        if (g_pCharCreateS->CreationState < 5 && g_pCharCreateS->ApprovalRequested != 0) {
            g_pCharCreateS->CreationState = 5;
            g_pCharCreateS->StateTime = EqGetTime();
            submit approve;   // message 0x408B: the name to approve, with race / class / deity
            strcpy(approve.name, ((EQ_PC*)g_pCharCreateS->Character)->Name);  // 0x005c63c0
            approve.race = (unsigned short)g_pCharCreateS->RaceIndex + 1;
            approve.cclass = g_pCharCreateS->ClassIndex + 1;
            approve.deity = (int)g_pCharCreateS->Deity;
            send_message((int)&g_world, OP_ApproveName, &approve, sizeof(approve), 1);   // 0x0054e51a
            g_pCharCreateS->WaitingForApproval = 1;
        } else {
            g_pCharCreateS->ApprovalRequested = 0;
        }
        Sleep(10);
    }

cleanup:
    {
        if (g_pCharCreateS->Character != 0) { delete (EQ_PC*)g_pCharCreateS->Character; g_pCharCreateS->Character = 0; }
    }
    if (g_pCharCreateS != 0) { delete g_pCharCreateS; g_pCharCreateS = 0; }
    if (g_pCreateBS != 0) { delete g_pCreateBS; g_pCreateBS = 0; }
    if (g_pCreateBS6 != 0) { delete g_pCreateBS6; g_pCreateBS6 = 0; }
    if (g_pCreateBS5 != 0) { delete g_pCreateBS5; g_pCreateBS5 = 0; }
    if (g_pCreateBS4 != 0) { delete g_pCreateBS4; g_pCreateBS4 = 0; }
    if (g_pCreateBS3 != 0) { delete g_pCreateBS3; g_pCreateBS3 = 0; }
    if (g_pCreateBS2 != 0) { delete g_pCreateBS2; g_pCreateBS2 = 0; }
}

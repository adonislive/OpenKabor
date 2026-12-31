#include "CCharacterCreation.h"
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" int g_0x00799770; // global flag; C, decided for this address
#include "CEditBaseWnd.h"
// 0x0040ab77 CCharacterCreation_CCharacterCreation
// Twin: CActionsWnd::CActionsWnd (0x004025c2) -- SEH __EH_prolog + base ctor via temp CXStr,
// if(XMLData) guard, CreateChildren, GetChildItem runs + sprintf loops, const inits, new EQ_PC.




#include "CXStr.h"

#include "EQ_PC.h"

#include "CSidlScreenWnd.h"
#include "CEditWnd.h"
#include "CControlTemplate.h"
#include "EQMisc.h"   // g_LocaleIndex


// 0x0040ab77
CCharacterCreation::CCharacterCreation(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("CharacterCreation"), 0, 0)   // 0x005fc4b0
{
    // (the compiler's vptr store, ??_7CCharacterCreation 0x005e42b0; was the raw number *(int*)this = 0x5e42b0)
    IsInitialized = 0;
    NewPC = 0;
    if (SidlPiece) {
        char buf[0x100];
        int i;
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        for (i = 0; i < 4; i++) {
            sprintf(buf, "CharacterCreationScreen%d", i);  // 0x005c5f6c; 0x005fc494
            CharacterCreationScreen[i] = (CSidlScreenWnd*)GetChildItem(CXStr(buf));
        }
        CharacterCreationScreen0a = (CSidlScreenWnd*)GetChildItem(CXStr("CharacterCreationScreen0a"));   // 0x005fc478
        CharacterCreationScreen0b = (CSidlScreenWnd*)GetChildItem(CXStr("CharacterCreationScreen0b"));   // 0x005fc45c
        CharacterCreationScreen0c = (CSidlScreenWnd*)GetChildItem(CXStr("CharacterCreationScreen0c"));   // 0x005fc440
        BackButton = (CButtonWnd*)GetChildItem(CXStr("CC_Back_Button"));   // 0x005fc430
        NextButton = (CButtonWnd*)GetChildItem(CXStr("CC_Next_Button"));   // 0x005fc420
        RotateButton = (CXWnd*)GetChildItem(CXStr("Rotate_Button"));   // 0x005fc410
        NameInput = (CEditWnd*)GetChildItem(CXStr("CC0_NameInput"));   // 0x005fc400
        if (NameInput) {
            NameInput->FilterMode = 1;
            if (g_LocaleIndex == 0)
                ((CEditBaseWnd*)NameInput)->SetMaxChars(0xf); // 0x0040401c
            else
                ((CEditBaseWnd*)NameInput)->SetMaxChars(0xa); // 0x0040401c
        }
        GetNameButton = (CButtonWnd*)GetChildItem(CXStr("CC0_Get_Name_Button"));   // 0x005fc3ec
        FaceButton = (CButtonWnd*)GetChildItem(CXStr("CC0_Face_Button"));   // 0x005fc3dc
        MaleButton = (CButtonWnd*)GetChildItem(CXStr("CC0_Male_Button"));   // 0x005fc3cc
        FemaleButton = (CButtonWnd*)GetChildItem(CXStr("CC0_Female_Button"));   // 0x005fc3b8
        for (i = 0; i < 7; i++) {
            sprintf(buf, "CC0_Stat%d_Up_Button", i);  // 0x005c5f6c; 0x005fc3a0
            StatUpButton[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
            sprintf(buf, "CC0_Stat%d_Down_Button", i);  // 0x005c5f6c; 0x005fc388
            StatDownButton[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
            sprintf(buf, "CC0_Stat%d_Button", i);  // 0x005c5f6c; 0x005fc374
            StatButton[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
            sprintf(buf, "CC0_Stat%d_Display_Button", i);  // 0x005c5f6c; 0x005fc358
            StatDisplayButton[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        for (i = 0; i < 14; i++) {
            sprintf(buf, "CC0_Race%d_Button", i);  // 0x005c5f6c; 0x005fc344
            RaceButton[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        for (i = 0; i < 15; i++) {
            sprintf(buf, "CC0_Class%d_Button", i);  // 0x005c5f6c; 0x005fc330
            ClassButton[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        PointsLeftButton = (CButtonWnd*)GetChildItem(CXStr("CC0_Points_Left_Button"));   // 0x005fc318
        PointsLeftDisplayButton = (CButtonWnd*)GetChildItem(CXStr("CC0_Points_Left_Display_Button"));   // 0x005fc2f8
        for (i = 0; i < 17; i++) {
            sprintf(buf, "CC1_Deity%d_Button", i);  // 0x005c5f6c; 0x005fc2e4
            DeityButton[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        DeityDescription = (CStmlWnd*)GetChildItem(CXStr("CC1_DeityDescription"));   // 0x005fc2cc
        for (i = 0; i < 14; i++) {
            sprintf(buf, "CC2_City%d_Button", i);  // 0x005c5f6c; 0x005fc2b8
            CityButton[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
        }
        CityText = (CStmlWnd*)GetChildItem(CXStr("CC2_CityText"));   // 0x005fc2a8
        WelcomeText = (CStmlWnd*)GetChildItem(CXStr("CC3_WelcomeText"));   // 0x005fc298
        RaceIds[0] = 2;
        RaceIds[1] = 6;
        RaceIds[2] = 8;
        RaceIds[3] = 3;
        RaceIds[4] = 0xc;
        RaceIds[5] = 7;
        RaceIds[6] = 0xb;
        RaceIds[7] = 5;
        RaceIds[8] = 1;
        RaceIds[9] = 0x80;
        RaceIds[10] = 0xa;
        RaceIds[11] = 9;
        RaceIds[12] = 0x82;
        RaceIds[13] = 4;
        RaceIds[14] = 8;
        RaceIds[15] = 0xf;
        RaceIds[16] = 2;
        RaceIds[17] = 6;
        RaceIds[18] = 0xe;
        RaceIds[19] = 0xd;
        RaceIds[20] = 7;
        RaceIds[21] = 0xb;
        RaceIds[22] = 3;
        RaceIds[23] = 4;
        RaceIds[24] = 9;
        RaceIds[25] = 5;
        RaceIds[26] = 0xa;
        RaceIds[27] = 1;
        RaceIds[28] = 0xc;
        NewPC = (EQ_PC*)(new EQ_PC(0));
        Init();   // 0x0040b19d
    }
}

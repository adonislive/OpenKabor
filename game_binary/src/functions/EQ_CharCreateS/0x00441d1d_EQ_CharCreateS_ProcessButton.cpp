#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x007cf1e8; // g_buffsNeedRefresh
extern int g_0x007cf1f0; // g_skillsNeedRefresh
#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
#include "CDisplay.h"
// 0x00441d1d EQ_CharCreateS_ProcessButton


#include "EQMisc.h"
char* CreateName(short raceId, unsigned char gender);  // CreateName -- the definer's C++ declaration; 0x0050585c
char* GetCharCreateText(char* outputBuffer, int raceIndex, int classIndex, int deityIndex, int cityIndex);  // GetCharCreateText -- the definer's C++ declaration (was extern "C" unsigned int* (unsigned int* buf, int race, int deity, int deityIdx, int city)) // 0x004498f2

#include "EQ_Character.h"

struct ProtoStub { char pad[0x3b0]; char f3b0; };

#include "EQPlayer.h"



#include "CEverQuest.h"
#include "EQPMInfo.h"



void EQ_CharCreateS::ProcessButton(short buttonGroup, short buttonId)   // 0x00441d1d
{
    char isValid;
    short currentState;
    char canStart;
    char result;   // CheckClass returns char
    int value;
    int checkResult;
    char cityOk;
    char check;
    int unused1;
    unsigned char deity;
    unsigned int statIndex;
    int unused2;
    int index;
    short* attrAddr;
    unsigned char* clsPtr;
    char* generatedName;
    unsigned char cameraMode;
    unsigned char statSel;
    unsigned int* charCreateText;
    short page;
    unsigned char classId;
    unsigned short attrValue;
    unsigned short classMin;
    void* buttonData;
    unsigned int textBuffer[640];

    classId = 0;
    if (WaitingForApproval != 0) {
        return;
    }
    g_pCharSelS->IdleCount = 0;
    page = Page;
    if (page == 0) {
        if (MouseDown != 0) {
            if ((0 <= buttonId) && (buttonId <= 0xd)) {
                return;
            }
            if ((0x1f <= buttonId) && (buttonId <= 0x2a)) {
                return;
            }
            if (buttonId == 0x2e) {
                return;
            }
            if (buttonId == 0x30) {
                return;
            }
            if ((buttonGroup == 0) || (buttonGroup == 2)) {
                PressedButton = buttonId;
            }
            return;
        }
        if (((0x1f <= buttonId) && (buttonId <= 0x2a)) ||
            ((buttonId == 0x2e) && ((g_pDisplay->BmpWad[2] != 0) || (g_pDisplay->BmpWad[5] != 0)))) {
    LAB_00441dfc:
            PointsLeft = StartingPoints;
            switch (buttonId) {
            case 0x1f: RaceIndex = 2; break;
            case 0x20: RaceIndex = 6; break;
            case 0x21: RaceIndex = 8; break;
            case 0x22: RaceIndex = 3; break;
            case 0x23: RaceIndex = 0xc; break;
            case 0x24: RaceIndex = 7; break;
            case 0x25: RaceIndex = 0xb; break;
            case 0x26: RaceIndex = 5; break;
            case 0x27: RaceIndex = 1; break;
            case 0x28: RaceIndex = 10; break;
            case 0x29: RaceIndex = 9; break;
            case 0x2a: RaceIndex = 4; break;
            case 0x2e:
                if (gKunarkEnabled == 0) {   // 0x007cf1e8
                    g_pCharCreateS->CreationState = 8;
                }
                RaceIndex = 0x80;
                break;
            case 0x30:
                if (gLuclinEnabled == 0) {   // 0x007cf1f0
                    g_pCharCreateS->CreationState = 9;
                }
                RaceIndex = 0x82;
            }
            if (((8 <= g_pCharCreateS->CreationState) &&
                (g_pCharCreateS->CreationState <= 9)) &&
                (RaceIndex != 0x80) && (RaceIndex != 0x82)) {
                g_pCharCreateS->CreationState = 0;
            }
            g_pSelf->Gender = (char)Gender;
            g_pSelf->Race = RaceIndex;
            RaceIndex = RaceIndex + -1;
            result = Character->CheckClass((unsigned char)RaceIndex, ClassIndex);
            if (result == 0) {
                ClassIndex = ClassIndex & (unsigned char)result;
                clsPtr = &ClassIndex;
                do {
                    if ((char)Character->CheckClass((unsigned char)RaceIndex, *clsPtr) != 0) break;
                    ClassIndex = ClassIndex + 1;
                } while (ClassIndex <= 0xe);
            }
            value = RandNbr();
            FaceVariant = 0;
            Face = (unsigned char)(value % 8);
            g_pCharSelS->SwitchModel(Gender, RaceIndex, Face, ClassIndex);   // 0x00448875
            g_pSelf->SetDefaultFacialFeaturesByFace(-1, 1, 1);
            g_pDisplay->UpdateAppearance(g_pSelf);
            for (index = 0; index < 0x11; index = index + 1) {
                unused2 = (unsigned short)RaceIndex + 1;
                deity = (unsigned char)index;
                if (unused2 == RACE_HUMAN) {
                    isValid = Character->HumanCanWorship(ClassIndex, deity);
    LAB_00442194:
                    if (isValid != 0) {
                        Deity = (short)index;
                        break;
                    }
                }
                else {
                    if (unused2 == RACE_HIGH_ELF) { isValid = (char)Character->HighElfCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_DARK_ELF) { isValid = (char)Character->DarkElfCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_HALF_ELF) { checkResult = Character->HalfElfCanWorship(ClassIndex, deity); isValid = (char)checkResult; goto LAB_00442194; }
                    if (unused2 == RACE_DWARF) { isValid = (char)Character->DwarfCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_OGRE) { isValid = (char)Character->OgreCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_TROLL) { isValid = (char)Character->TrollCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_ERUDITE) { isValid = (char)Character->EruditeCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_GNOME) { isValid = (char)Character->GnomeCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_HALFLING) { isValid = (char)Character->HalflingCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_WOOD_ELF) { isValid = (char)Character->ElfCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_BARBARIAN) { isValid = Character->BarbarianCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_IKSAR) { isValid = (char)Character->IksarCanWorship(ClassIndex, deity); goto LAB_00442194; }
                    if (unused2 == RACE_VAH_SHIR) { isValid = Character->VahShirCanWorship(ClassIndex, deity); goto LAB_00442194; }
                }
            }
            for (value = 0; value < 0xe; value = value + 1) {
                canStart = Character->CityCanStart((short)value, RaceIndex, Deity, ClassIndex);
                if (canStart) {
                    StartCity = (short)value;
                    break;
                }
            }
            if ((((unsigned short)RaceIndex + 1 == 1) &&
                (cityOk = Character->CityCanStart(1, RaceIndex, Deity, ClassIndex), cityOk)) &&
                (cityOk = Character->CityCanStart(4, RaceIndex, Deity, ClassIndex), cityOk)) {
                StartCity = 4;
                value = RandNbr();
                StartCity = (short)((((0x33 <= value % 100 + 1) - 1) & 0xfffd) + 4);
            }
            if ((((unsigned short)RaceIndex + 1 == 7) &&
                (cityOk = Character->CityCanStart(1, RaceIndex, Deity, ClassIndex), cityOk)) &&
                ((cityOk = Character->CityCanStart(4, RaceIndex, Deity, ClassIndex), cityOk &&
                ((cityOk = Character->CityCanStart(9, RaceIndex, Deity, ClassIndex), cityOk &&
                (cityOk = Character->CityCanStart(10, RaceIndex, Deity, ClassIndex), cityOk)))))) {
                StartCity = 10;
                value = RandNbr();
                value = value % 100 + 1;
                if (value < 0x1a) {
                    StartCity = 1;
                }
                else if (value < 0x33) {
                    StartCity = 4;
                }
                else {
                    StartCity = (short)((0x4c <= value) + 9);
                }
            }
            check = g_pCharSelS->IsEvil((unsigned short)RaceIndex + 1, ClassIndex + 1, (int)Deity); // 0x00449893
            if (check != 0) {
                g_pSelf->Y = 0.0f;
                g_pSelf->X = -315.0f;
                g_pSelf->Z = 6.0f;
            }
            else {
                g_pSelf->Y = 0.0f;
                g_pSelf->X = 0.0f;
                g_pSelf->Z = 7.0f;
            }
            g_pDisplay->UpdatePlayerActor(g_pSelf);
            NeedsFullRedraw = 1;
            Character->BaseSTR = (short)(Character->ClassMin(ClassIndex, RaceIndex, 0) + Character->BaseAttr(RaceIndex, 0)); // 0x004bc677 ; 0x004bcdf1
            Character->BaseDEX = (short)(Character->ClassMin(ClassIndex, RaceIndex, 1) + Character->BaseAttr(RaceIndex, 1)); // 0x004bc677 ; 0x004bcdf1
            Character->BaseAGI = (short)(Character->ClassMin(ClassIndex, RaceIndex, 2) + Character->BaseAttr(RaceIndex, 2)); // 0x004bc677 ; 0x004bcdf1
            Character->BaseSTA = (short)(Character->ClassMin(ClassIndex, RaceIndex, 3) + Character->BaseAttr(RaceIndex, 3)); // 0x004bc677 ; 0x004bcdf1
            Character->BaseINT = (short)(Character->ClassMin(ClassIndex, RaceIndex, 4) + Character->BaseAttr(RaceIndex, 4)); // 0x004bc677 ; 0x004bcdf1
            Character->BaseWIS = (short)(Character->ClassMin(ClassIndex, RaceIndex, 5) + Character->BaseAttr(RaceIndex, 5)); // 0x004bc677 ; 0x004bcdf1
            Character->BaseCHA = (short)(Character->ClassMin(ClassIndex, RaceIndex, 6) + Character->BaseAttr(RaceIndex, 6)); // 0x004bc677 ; 0x004bcdf1
            EQ_Character* cpA = Character;
            MinStats[0] = (char)cpA->BaseSTR;
            MinStats[1] = (char)cpA->BaseDEX;
            MinStats[2] = (char)cpA->BaseAGI;
            MinStats[3] = (char)cpA->BaseSTA;
            MinStats[4] = (char)cpA->BaseINT;
            MinStats[5] = (char)cpA->BaseWIS;
            MinStats[6] = (char)cpA->BaseCHA;
            MaxStats[0] = (char)cpA->BaseSTR + 0x19;
            MaxStats[1] = (char)cpA->BaseDEX + 0x19;
            MaxStats[2] = (char)cpA->BaseAGI + 0x19;
            MaxStats[3] = (char)cpA->BaseSTA + 0x19;
            MaxStats[4] = (char)cpA->BaseINT + 0x19;
            MaxStats[5] = (char)cpA->BaseWIS + 0x19;
            MaxStats[6] = (char)cpA->BaseCHA + 0x19;
            if (0x96 < (unsigned char)MaxStats[0]) MaxStats[0] = 0x96;
            if (0x96 < (unsigned char)MaxStats[1]) MaxStats[1] = 0x96;
            if (0x96 < (unsigned char)MaxStats[2]) MaxStats[2] = 0x96;
            if (0x96 < (unsigned char)MaxStats[3]) MaxStats[3] = 0x96;
            if (0x96 < (unsigned char)MaxStats[4]) MaxStats[4] = 0x96;
            if (0x96 < (unsigned char)MaxStats[5]) MaxStats[5] = 0x96;
            if (0x96 < (unsigned char)MaxStats[6]) MaxStats[6] = 0x96;
            value = 0;
            do {
                classMin = Character->ClassMin(ClassIndex, RaceIndex, value);   // 0x004bc677
                PointsLeft = PointsLeft - classMin;
                value = value + 1;
            } while (value < 7);
            return;
        }
        if (buttonId == 0x30) {
            if (g_pDisplay->BmpWad[5] != 0) goto LAB_00441dfc;
        }
        else {
            if (((0 <= buttonId) && (buttonId <= 0xd)) || (buttonId == 0x31)) {
                value = (int)buttonId;
                if (value <= 0x31) {
                    if (value != 0x31) {
                        switch (value) {
                        case 0: classId = 8; break;
                        case 1: classId = 2; break;
                        case 2: classId = 6; break;
                        case 3: classId = 0xe; break;
                        case 4: classId = 0xd; break;
                        case 5: classId = 7; break;
                        case 6: classId = 0xb; break;
                        case 7: classId = 3; break;
                        case 8: classId = 4; break;
                        case 9: classId = 9; break;
                        case 10: classId = 5; break;
                        case 0xb: classId = 10; break;
                        case 0xc: classId = 1; break;
                        case 0xd: classId = 0xc;
                        }
                    }
                    else {
                        classId = 0xf;
                    }
                }
                index = Character->CheckClass((unsigned char)RaceIndex, classId - 1);
                if ((char)index == 0) {
                    return;
                }
                if (value <= 0x31) {
                    if (value != 0x31) {
                        switch (value) {
                        case 0: ClassIndex = 0x8; break;
                        case 1: ClassIndex = 0x2; break;
                        case 2: ClassIndex = 0x6; break;
                        case 3: ClassIndex = 0xe; break;
                        case 4: ClassIndex = 0xd; break;
                        case 5: ClassIndex = 0x7; break;
                        case 6: ClassIndex = 0xb; break;
                        case 7: ClassIndex = 0x3; break;
                        case 8: ClassIndex = 0x4; break;
                        case 9: ClassIndex = 0x9; break;
                        case 10: ClassIndex = 0x5; break;
                        case 0xb: ClassIndex = 0xa; break;
                        case 0xc: ClassIndex = 0x1; break;
                        case 0xd: ClassIndex = 0xc;
                        }
                    }
                    else {
                        if (gLuclinEnabled == 0) {   // 0x007cf1f0
                            g_pCharCreateS->CreationState = 10;
                        }
                        ClassIndex = 0xf;
                    }
                }
                if ((g_pCharCreateS->CreationState == 10) && (ClassIndex != 0xf)) {
                    g_pCharCreateS->CreationState = 0;
                }
                ClassIndex = ClassIndex + -1;
                for (value = 0; value < 0x11; value = value + 1) {
                    unused1 = (unsigned short)RaceIndex + 1;
                    deity = (unsigned char)value;
                    if (unused1 == RACE_HUMAN) {
                        check = Character->HumanCanWorship(ClassIndex, deity);
    LAB_00442a38:
                        if (check != 0) {
                            Deity = (short)value;
                            goto LAB_00442a4f;
                        }
                    }
                    else {
                        if (unused1 == RACE_HIGH_ELF) { check = (char)Character->HighElfCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_DARK_ELF) { check = (char)Character->DarkElfCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_HALF_ELF) { index = Character->HalfElfCanWorship(ClassIndex, deity); check = (char)index; goto LAB_00442a38; }
                        if (unused1 == RACE_DWARF) { check = (char)Character->DwarfCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_OGRE) { check = (char)Character->OgreCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_TROLL) { check = (char)Character->TrollCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_ERUDITE) { check = (char)Character->EruditeCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_GNOME) { check = (char)Character->GnomeCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_HALFLING) { check = (char)Character->HalflingCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_WOOD_ELF) { check = (char)Character->ElfCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_BARBARIAN) { check = Character->BarbarianCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_IKSAR) { check = (char)Character->IksarCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                        if (unused1 == RACE_VAH_SHIR) { check = Character->VahShirCanWorship(ClassIndex, deity); goto LAB_00442a38; }
                    }
                }
    LAB_00442a4f:
                        check = g_pCharSelS->IsEvil((unsigned short)RaceIndex + 1, ClassIndex + 1, (int)Deity); // 0x00449893
                        if (check != 0) {
                            g_pSelf->Y = 0.0f;
                            g_pSelf->X = -315.0f;
                            g_pSelf->Z = 6.0f;
                        }
                        else {
                            g_pSelf->Y = 0.0f;
                            g_pSelf->X = 0.0f;
                            g_pSelf->Z = 7.0f;
                        }
                        g_pDisplay->UpdatePlayerActor(g_pSelf);
                        PointsLeft = StartingPoints;
                        NeedsFullRedraw = 1;
                        Character->BaseSTR = (short)(Character->ClassMin(ClassIndex, RaceIndex, 0) + Character->BaseAttr(RaceIndex, 0)); // 0x004bc677 ; 0x004bcdf1
                        Character->BaseDEX = (short)(Character->ClassMin(ClassIndex, RaceIndex, 1) + Character->BaseAttr(RaceIndex, 1)); // 0x004bc677 ; 0x004bcdf1
                        Character->BaseAGI = (short)(Character->ClassMin(ClassIndex, RaceIndex, 2) + Character->BaseAttr(RaceIndex, 2)); // 0x004bc677 ; 0x004bcdf1
                        Character->BaseSTA = (short)(Character->ClassMin(ClassIndex, RaceIndex, 3) + Character->BaseAttr(RaceIndex, 3)); // 0x004bc677 ; 0x004bcdf1
                        Character->BaseINT = (short)(Character->ClassMin(ClassIndex, RaceIndex, 4) + Character->BaseAttr(RaceIndex, 4)); // 0x004bc677 ; 0x004bcdf1
                        Character->BaseWIS = (short)(Character->ClassMin(ClassIndex, RaceIndex, 5) + Character->BaseAttr(RaceIndex, 5)); // 0x004bc677 ; 0x004bcdf1
                        Character->BaseCHA = (short)(Character->ClassMin(ClassIndex, RaceIndex, 6) + Character->BaseAttr(RaceIndex, 6)); // 0x004bc677 ; 0x004bcdf1
                        EQ_Character* cpB = Character;
                        MinStats[0] = (char)cpB->BaseSTR;
                        MinStats[1] = (char)cpB->BaseDEX;
                        MinStats[2] = (char)cpB->BaseAGI;
                        MinStats[3] = (char)cpB->BaseSTA;
                        MinStats[4] = (char)cpB->BaseINT;
                        MinStats[5] = (char)cpB->BaseWIS;
                        MinStats[6] = (char)cpB->BaseCHA;
                        MaxStats[0] = (char)cpB->BaseSTR + 0x19;
                        MaxStats[1] = (char)cpB->BaseDEX + 0x19;
                        MaxStats[2] = (char)cpB->BaseAGI + 0x19;
                        MaxStats[3] = (char)cpB->BaseSTA + 0x19;
                        MaxStats[4] = (char)cpB->BaseINT + 0x19;
                        MaxStats[5] = (char)cpB->BaseWIS + 0x19;
                        MaxStats[6] = (char)cpB->BaseCHA + 0x19;
                        if (0x96 < (unsigned char)MaxStats[0]) MaxStats[0] = 0x96;
                        if (0x96 < (unsigned char)MaxStats[1]) MaxStats[1] = 0x96;
                        if (0x96 < (unsigned char)MaxStats[2]) MaxStats[2] = 0x96;
                        if (0x96 < (unsigned char)MaxStats[3]) MaxStats[3] = 0x96;
                        if (0x96 < (unsigned char)MaxStats[4]) MaxStats[4] = 0x96;
                        if (0x96 < (unsigned char)MaxStats[5]) MaxStats[5] = 0x96;
                        if (0x96 < (unsigned char)MaxStats[6]) MaxStats[6] = 0x96;
                        value = 0;
                        do {
                            classMin = Character->ClassMin(ClassIndex, RaceIndex, value);   // 0x004bc677
                            PointsLeft = PointsLeft - classMin;
                            value = value + 1;
                        } while (value < 7);
                        return;
            }
            if ((0xe <= buttonId) && (buttonId <= 0x1b)) {
                StatButton = buttonId;
                NeedsFullRedraw = 1;
                statIndex = (buttonId + -0xe) / 2;
                statSel = (unsigned char)statIndex;
                SelectedStat = statSel;
                if ((int)buttonId % 2 != 0) {
                    StatDirection = 1;
                    if (PointsLeft == 0) {
                        return;
                    }
                }
                else {
                    StatDirection = (short)0xffff;
                }
            checkResult = (int)SelectedStat;
                switch (checkResult) {
                case 6:
                    if (0 < StatDirection) {
                        attrValue = (unsigned char)MaxStats[6];
                        currentState = Character->BaseCHA;
                        if (currentState >= (short)attrValue) {
                            return;
                        }
                        Character->BaseCHA = currentState + 1;
                        PointsLeft = PointsLeft + -1;
                        return;
                    }
                    if (0 <= StatDirection) {
                        return;
                    }
                    attrValue = (unsigned char)MinStats[6];
                    currentState = Character->BaseCHA;
                    if (currentState <= (short)attrValue) {
                        return;
                    }
                    Character->BaseCHA = currentState + -1;
                    PointsLeft = PointsLeft + 1;
                    return;
                case 5:
                    if (0 < StatDirection) {
                        attrValue = (unsigned char)MaxStats[4];
                        currentState = Character->BaseINT;
                        if (currentState >= (short)attrValue) {
                            return;
                        }
                        Character->BaseINT = currentState + 1;
                        PointsLeft = PointsLeft + -1;
                        return;
                    }
                    if (0 <= StatDirection) {
                        return;
                    }
                    attrValue = (unsigned char)MinStats[4];
                    currentState = Character->BaseINT;
                    if (currentState <= (short)attrValue) {
                        return;
                    }
                    Character->BaseINT = currentState + -1;
                    PointsLeft = PointsLeft + 1;
                    return;
                case 4:
                    if (0 < StatDirection) {
                        attrValue = (unsigned char)MaxStats[5];
                        currentState = Character->BaseWIS;
                        if (currentState >= (short)attrValue) {
                            return;
                        }
                        Character->BaseWIS = currentState + 1;
                        PointsLeft = PointsLeft + -1;
                        return;
                    }
                    if (0 <= StatDirection) {
                        return;
                    }
                    attrValue = (unsigned char)MinStats[5];
                    currentState = Character->BaseWIS;
                    if (currentState <= (short)attrValue) {
                        return;
                    }
                    Character->BaseWIS = currentState + -1;
                    PointsLeft = PointsLeft + 1;
                    return;
                case 3:
                    if (0 < StatDirection) {
                        attrValue = (unsigned char)MaxStats[1];
                        currentState = Character->BaseDEX;
                        if (currentState >= (short)attrValue) {
                            return;
                        }
                        Character->BaseDEX = currentState + 1;
                        PointsLeft = PointsLeft + -1;
                        return;
                    }
                    if (0 <= StatDirection) {
                        return;
                    }
                    attrValue = (unsigned char)MinStats[1];
                    currentState = Character->BaseDEX;
                    if (currentState <= (short)attrValue) {
                        return;
                    }
                    Character->BaseDEX = currentState + -1;
                    PointsLeft = PointsLeft + 1;
                    return;
                case 2:
                    if (0 < StatDirection) {
                        attrValue = (unsigned char)MaxStats[2];
                        currentState = Character->BaseAGI;
                        if (currentState >= (short)attrValue) {
                            return;
                        }
                        Character->BaseAGI = currentState + 1;
                        PointsLeft = PointsLeft + -1;
                        return;
                    }
                    if (0 <= StatDirection) {
                        return;
                    }
                    attrValue = (unsigned char)MinStats[2];
                    currentState = Character->BaseAGI;
                    if (currentState <= (short)attrValue) {
                        return;
                    }
                    Character->BaseAGI = currentState + -1;
                    PointsLeft = PointsLeft + 1;
                    return;
                case 0:
                    if (0 < StatDirection) {
                        attrValue = (unsigned char)MaxStats[0];
                        currentState = Character->BaseSTR;
                        if (currentState >= (short)attrValue) {
                            return;
                        }
                        Character->BaseSTR = currentState + 1;
                        PointsLeft = PointsLeft + -1;
                        return;
                    }
                    if (0 <= StatDirection) {
                        return;
                    }
                    attrValue = (unsigned char)MinStats[0];
                    attrAddr = &Character->BaseSTR;
                    currentState = *attrAddr;
LAB_DEC_TAIL:
                    if (currentState <= (short)attrValue) {
                        return;
                    }
                    *attrAddr = currentState + -1;
                    PointsLeft = PointsLeft + 1;
                    return;
                case 1:
                    if (0 < StatDirection) {
                        attrValue = (unsigned char)MaxStats[3];
                        currentState = Character->BaseSTA;
                        if (currentState >= (short)attrValue) {
                            return;
                        }
                        Character->BaseSTA = currentState + 1;
                        PointsLeft = PointsLeft + -1;
                        return;
                    }
                    if (0 <= StatDirection) {
                        return;
                    }
                    currentState = Character->BaseSTA;
                    attrAddr = &Character->BaseSTA;
                    attrValue = (unsigned char)MinStats[3];
                    goto LAB_DEC_TAIL;
                }
                return;
            }
        }
        value = (int)buttonId;
        if (value <= 0x2c) {
            if (value != 0x2c) {
            switch (value) {
            case 0x1e:
                generatedName = CreateName((unsigned short)RaceIndex + 1, Gender);   // 0x0050585c
                strcpy(g_pCharCreateS->Character->Name, generatedName);  // 0x005c63c0
                return;
            case 0x1d:
                CreationState = 0;
                ExitRequested = 1;
                NeedsFullRedraw = 1;
                g_pDisplay->SetViewAngle(0x5a);
                return;
            case 0x1c:
                value = g_pEverQuest->IsValidName(Character->Name); // 0x00538f1c
                if (value != 0) {
                    if (0 < PointsLeft) {
                        CreationState = 2;
                        return;
                    }
                    CreationState = 0;
                    Deactivate();
                    Page = 1;
                    NeedsFullRedraw = 1;
                    goto LAB_00443b19;
                }
                CreationState = 1;
                return;
    LAB_2C:
                Gender = GENDER_FEMALE;
                NeedsFullRedraw = 1;
                value = RandNbr();
                FaceVariant = 0;
                Face = (unsigned char)(value % 8);
                g_pCharSelS->SwitchModel(Gender, RaceIndex, Face, ClassIndex);   // 0x00448875
                g_pSelf->SetDefaultFacialFeaturesByFace(-1, 1, 1);
                g_pDisplay->UpdateAppearance(g_pSelf);
                check = g_pCharSelS->IsEvil((unsigned short)RaceIndex + 1, ClassIndex + 1, (int)Deity); // 0x00449893
                if (check != 0) {
                    g_pSelf->Y = 0.0f;
                    g_pSelf->X = -315.0f;
                    g_pSelf->Z = 6.0f;
                }
                else {
                    g_pSelf->Y = 0.0f;
                    g_pSelf->X = 0.0f;
                    g_pSelf->Z = 7.0f;
                }
                g_pDisplay->UpdatePlayerActor(g_pSelf);
                return;
            case 0x2b:
                Gender = GENDER_MALE;
                NeedsFullRedraw = 1;
                value = RandNbr();
                FaceVariant = 0;
                Face = (unsigned char)(value % 8);
                g_pCharSelS->SwitchModel(Gender, RaceIndex, Face, ClassIndex);   // 0x00448875
                g_pSelf->SetDefaultFacialFeaturesByFace(-1, 1, 1);
                g_pDisplay->UpdateAppearance(g_pSelf);
                check = g_pCharSelS->IsEvil((unsigned short)RaceIndex + 1, ClassIndex + 1, (int)Deity); // 0x00449893
                if (check != 0) {
                    g_pSelf->Y = 0.0f;
                    g_pSelf->X = -315.0f;
                    g_pSelf->Z = 6.0f;
                }
                else {
                    g_pSelf->Y = 0.0f;
                    g_pSelf->X = 0.0f;
                    g_pSelf->Z = 7.0f;
                }
                g_pDisplay->UpdatePlayerActor(g_pSelf);
                return;
            }
            return;
            }
            goto LAB_2C;
        }
        if (value != 0x2d) {
            if (0x45 < value) {
                if (0x47 < value) {
                    if (0x57 < value) {
                        if (0x5b < value) {
                            if (0x5d < value) {
                                return;
                            }
                            CycleThroughFHEB(value + -0x5c, 1); // 0x00441978
                            return;
                        }
                        if (((FeatureType != 0) && (g_pDisplay->BmpWad[5] != 0)) &&
                            ((((ProtoStub*)g_pSelf->ActorInfo->Prototype) != 0) && ((((ProtoStub*)g_pSelf->ActorInfo->Prototype))->f3b0 == 1))) {
                            cameraMode = (char)buttonId + -0x57;
                            FeatureType = cameraMode;
                            if (cameraMode == 2) {
                                check = g_pSelf->HasAttachedHair();
                            }
                            else {
                                if (cameraMode != 4) goto LAB_0044338b;
                                check = g_pSelf->HasAttachedBeard();
                            }
                            if (check == 0) {
                                FeatureType = 1;
                            }
                        }
                LAB_0044338b:
                        cameraMode = FeatureType;
                        g_pDisplay->SetCCreateCamera(cameraMode);
                LAB_CAMEND:
                        return;
                    }
                    return;
                }
                CycleThroughFHEB(value + -0x46, 0); // 0x00441978
                return;
            }
            return;
        }
        cameraMode = (FeatureType == 0);
        FeatureType = cameraMode;
        g_pDisplay->SetCCreateCamera(cameraMode);
        goto LAB_CAMEND;
    }
    else if (page == 1) {
        if (MouseDown != 0) {
            if ((buttonGroup == 0) || (buttonGroup == 2)) {
                PressedButton = buttonId;
            }
            return;
        }
        if ((0x32 <= buttonId) && (buttonId <= 0x42)) {
            unused1 = (unsigned short)RaceIndex + 1;
            if (unused1 == RACE_HUMAN) {
                check = Character->HumanCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32));
            }
            else if (unused1 == RACE_HIGH_ELF) { check = (char)Character->HighElfCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_DARK_ELF) { check = (char)Character->DarkElfCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_HALF_ELF) { check = (char)Character->HalfElfCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_DWARF) { check = (char)Character->DwarfCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_OGRE) { check = (char)Character->OgreCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_TROLL) { check = (char)Character->TrollCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_ERUDITE) { check = (char)Character->EruditeCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_GNOME) { check = (char)Character->GnomeCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_HALFLING) { check = (char)Character->HalflingCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_WOOD_ELF) { check = (char)Character->ElfCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_BARBARIAN) { check = Character->BarbarianCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else if (unused1 == RACE_IKSAR) { check = (char)Character->IksarCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32)); }
            else {
                if (unused1 != RACE_VAH_SHIR) goto LAB_004435f0;
                check = Character->VahShirCanWorship(ClassIndex, (unsigned char)(buttonId - 0x32));
            }
            if (check != 0) {
                Deity = buttonId - 0x32;
            }
        }
LAB_004435f0:
        check = g_pCharSelS->IsEvil((unsigned short)RaceIndex + 1, ClassIndex + 1, (int)Deity); // 0x00449893
        if (check != 0) {
            g_pSelf->Y = 0.0f;
            g_pSelf->X = -315.0f;
            g_pSelf->Z = 6.0f;
        }
        else {
            g_pSelf->Y = 0.0f;
            g_pSelf->X = 0.0f;
            g_pSelf->Z = 7.0f;
        }
        g_pDisplay->UpdatePlayerActor(g_pSelf);
        index = (int)buttonId;
        switch (index) {
        case 0x1d:
            CreationState = 0;
            Deactivate();
            Page = 0;
            break;
        case 0x1c:
            Deactivate();
            Page = 2;
            NeedsFullRedraw = 1;
            for (value = 0; value < 0xe; value = value + 1) {
                cityOk = Character->CityCanStart((short)value, RaceIndex, Deity, ClassIndex);
                if (cityOk) {
                    StartCity = (short)value;
                    break;
                }
            }
            if ((((unsigned short)RaceIndex + 1 == 1) &&
                (cityOk = Character->CityCanStart(1, RaceIndex, Deity, ClassIndex), cityOk)) &&
                (cityOk = Character->CityCanStart(4, RaceIndex, Deity, ClassIndex), cityOk)) {
                StartCity = 4;
                value = RandNbr();
                StartCity = (short)((((0x33 <= value % 100 + 1) - 1) & 0xfffd) + 4);
            }
            if ((((unsigned short)RaceIndex + 1 == 7) &&
                (cityOk = Character->CityCanStart(1, RaceIndex, Deity, ClassIndex), cityOk)) &&
                ((cityOk = Character->CityCanStart(4, RaceIndex, Deity, ClassIndex), cityOk &&
                ((cityOk = Character->CityCanStart(9, RaceIndex, Deity, ClassIndex), cityOk &&
                (cityOk = Character->CityCanStart(10, RaceIndex, Deity, ClassIndex), cityOk)))))) {
                StartCity = 10;
                value = RandNbr();
                value = value % 100 + 1;
                if (value < 0x1a) {
                    StartCity = 1;
                }
                else if (value < 0x33) {
                    StartCity = 4;
                }
                else {
                    StartCity = (short)((0x4c <= value) + 9);
                }
            }
            goto LAB_00443b19;
        default:
            return;
        }
    }
    else {
        if (page == 2) {
            if (MouseDown != 0) {
                if ((buttonGroup == 0) || (buttonGroup == 2)) {
                    PressedButton = buttonId;
                }
                return;
            }
            index = (int)buttonId;
            if (index != 0x1c) {
                if (index != 0x1d) {
                    if (index != 0x2f) {
                        if (index != 0x48) {
                            if (index != 0x49) {
                                if ((0x49 < index) && (index <= 0x55)) {
                                    StartCity = buttonId + -0x4a;
                                }
                                goto LAB_00443a72;
                            }
                            value = 0;
                            do {
                                value = value + 1;
                                StartCity = StartCity + -1;
                                if (StartCity < 0) {
                                    StartCity = 0xd;
                                }
                                cityOk = Character->CityCanStart(StartCity, RaceIndex, Deity, ClassIndex);
                            } while ((!cityOk) && (value < 0xf));
                            goto LAB_00443a72;
                        }
                        value = 0;
                        do {
                            value = value + 1;
                            StartCity = StartCity + 1;
                            if (0xe <= StartCity) {
                                StartCity = 0;
                            }
                            cityOk = Character->CityCanStart(StartCity, RaceIndex, Deity, ClassIndex);
                        } while ((!cityOk) && (value < 0xf));
                        goto LAB_00443a72;
                    }
                    StartCity = 0xc;
                    goto LAB_00443a72;
                }
                Deactivate();
                Page = 1;
                NeedsFullRedraw = 1;
                CreationState = 0;
                ApprovalRequested = 0;
                goto LAB_00443a6b;
            }
            cityOk = Character->CityCanStart(StartCity, RaceIndex, Deity, ClassIndex);
            if (cityOk) {
                CreationState = 0;
                Deactivate();
                Page = 3;
                charCreateText = ((unsigned int* (__cdecl*)(unsigned int*, int, int, int, int))GetCharCreateText)(textBuffer, (unsigned short)RaceIndex, ClassIndex, (int)Deity, (int)StartCity);   // 0x004498f2 (called in this file's own unsigned int* form)
                strcpy((char*)textBuffer, (char*)charCreateText);  // 0x005c63c0
                transformText((char*)(textBuffer)); // 0x00443cc5
            }
            else {
                CreationState = 3;
                Deactivate();
                Page = 2;
            }
LAB_00443a6b:
            Activate();
LAB_00443a72:
            if ((unsigned short)RaceIndex + 1 != 0x82) {
                return;
            }
            StartCity = 0xd;
            return;
        }
        if (page != 3) {
            return;
        }
        if (MouseDown != 0) {
            if ((buttonGroup == 0) || (buttonGroup == 2)) {
                PressedButton = buttonId;
            }
            return;
        }
        index = (int)buttonId;
        switch (index) {
        case 0x57:
            if (5 <= CreationState) {
                return;
            }
            g_pDisplay->SetViewAngle(0x5a);
            ApprovalRequested = 1;
            NeedsFullRedraw = 1;
            return;
        case 0x56:
            if (5 <= CreationState) {
                return;
            }
            Deactivate();
            Page = 2;
            break;
        default:
            return;
        }
    }
    NeedsFullRedraw = 1;
LAB_00443b19:
    Activate();
    return;
}

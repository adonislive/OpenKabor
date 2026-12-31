#include <stdlib.h>  // _itoa (the real C runtime header)
#include <time.h>  // ctime (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)
extern int g_0x0063d3ac; // FontArial12 (pointer value)
extern int g_0x0063d3b0; // FontArial14 (pointer value)
// 0x0044dd0b EQ_Guide_draw
// member function, ECX=this (ESI), EBX=0, EDI=10, EBP frame 0x5b0

extern "C" char g_0x00806154;   // itoa scratch buffer


#include "StringTable.h"
#include "EQ_TextO.h"
#include "EQWorldData.h"

#include "CEverQuest.h"

#include "EQMisc.h"   // EqGetTime 0x004f35e0


struct Frame {
    char priorityText[512];
    char line3[128];
    char line2[64];
    char line3Source[64];
    char line1[64];
    char line2Source[64];
    char zoneName[32];
    char textBuf[64];
    char line1Source[448];
};

#include "EQ_Guide.h"
void EQ_Guide::draw()   // 0x0044dd0b
{

    Frame F;
    int* ptr;
    int  textColor;
    CEverQuest* eq;
    

    if (Active == 0)
        return;

    if (Page == 0) {
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_PETITION, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[0][0] + 10, ButtonRects[0][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        drawBorders(); // 0x0044f664
    }

    if (Page == 1) {
        long petitionIndex;
        eq = g_pEverQuest;
        petitionIndex = 0;
        if (petitionIndex < eq->PetitionCount)
        {
        ptr = ButtonRects[0];
        for (; petitionIndex < eq->PetitionCount; petitionIndex += 1, ptr += 4) {
            
            if (-1 < eq->Petitions[petitionIndex].Id) {
                textColor = 0xe;
                if (eq->Petitions[petitionIndex].Priority == 1) textColor = 0xf;
                if (eq->Petitions[petitionIndex].Priority >= 2) textColor = 0xd;
                g_pTextO->WriteTextHD(eq->Petitions[petitionIndex].UserName, // 0x0049bf8c
                    ptr[0] + 10, ptr[1] + 5, textColor, g_FontArial14, 1);   // 0x0063d3b0
                g_pTextO->WriteTextHD(g_pEverQuest->Petitions[petitionIndex].Subject, // 0x0049bf8c
                    ptr[0] + 10, ptr[1] + 0xf, textColor, g_FontArial14, 1);   // 0x0063d3b0
                eq = g_pEverQuest;
            }
        }
        }
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_BACK, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[99][0] + 10, ButtonRects[99][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_TOTAL_ACTIVE_IN_QUE), (char*)(_itoa(g_pEverQuest->num_active, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pTextO->WriteTextHD(F.textBuf, 0x8b, 0x14, 0x12, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        drawBorders(); // 0x0044f664
    }

    if (Page == 2) {
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_USER_TEXT, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[0][0] + 10, ButtonRects[0][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_GM_TEXT, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[1][0] + 10, ButtonRects[1][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_APPEND_TEXT, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[2][0] + 10, ButtonRects[2][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_DOWNGRADE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[3][0] + 10, ButtonRects[3][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_ESCALATE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[4][0] + 10, ButtonRects[4][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        if (UnavailableChecked != 0)
            g_pTextO->WriteTextHD(g_pStringTable->getString(STR_UNAVAILABLE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
                ButtonRects[5][0] + 10, ButtonRects[5][1] + 10, 0xf, g_FontArial14, 1);   // 0x0063d3b0
        else
            g_pTextO->WriteTextHD(g_pStringTable->getString(STR_UNAVAILABLE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
                ButtonRects[5][0] + 10, ButtonRects[5][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        if (LogBugChecked != 0)
            g_pTextO->WriteTextHD(g_pStringTable->getString(STR_LOG_BUG, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
                ButtonRects[6][0] + 10, ButtonRects[6][1] + 10, 0xf, g_FontArial14, 1);   // 0x0063d3b0
        else
            g_pTextO->WriteTextHD(g_pStringTable->getString(STR_LOG_BUG, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
                ButtonRects[6][0] + 10, ButtonRects[6][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        if (LogFeedbackChecked != 0)
            g_pTextO->WriteTextHD(g_pStringTable->getString(STR_LOG_FEEDBACK, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
                ButtonRects[7][0] + 10, ButtonRects[7][1] + 10, 0xf, g_FontArial14, 1);   // 0x0063d3b0
        else
            g_pTextO->WriteTextHD(g_pStringTable->getString(STR_LOG_FEEDBACK, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
                ButtonRects[7][0] + 10, ButtonRects[7][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        if (LogGuideLogChecked != 0)
            g_pTextO->WriteTextHD(g_pStringTable->getString(STR_LOG_GUIDELOG, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
                ButtonRects[8][0] + 10, ButtonRects[8][1] + 10, 0xf, g_FontArial14, 1);   // 0x0063d3b0
        else
            g_pTextO->WriteTextHD(g_pStringTable->getString(STR_LOG_GUIDELOG, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
                ButtonRects[8][0] + 10, ButtonRects[8][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_CHECK_IN, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[9][0] + 10, ButtonRects[9][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_UNDO_CHECKOUT, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[10][0] + 10, ButtonRects[10][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_DELETE_PETITION, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[11][0] + 10, ButtonRects[11][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        drawBorders(); // 0x0044f664

        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_ID_NUMBER), (char*)(_itoa(Petition.id_num, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 10, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        strcpy(F.priorityText, g_pStringTable->getString(STR_NORMAL_PRIORITY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        textColor = 0xe;
        if (Petition.urgency == 1) {
            strcpy(F.priorityText, g_pStringTable->getString(STR_URGENT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            textColor = 0xf;
        }
        if (Petition.urgency == 2) {
            strcpy(F.priorityText, g_pStringTable->getString(STR_EMERGENCY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            textColor = 0xd;
        }
        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_URGENCY), (char*)(F.priorityText), 0, 0, 0, 0, 0, 0, 0, 0);
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0x23, textColor, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_USER_HANDLE), Petition.user_handle, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0x3c, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_LAST_GUIDE), Petition.guide_handle, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0x55, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        g_pEQWorldData->GetZoneNameFromIndex(Petition.zoneid, F.zoneName); // 0x00523f73
        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_ZONE), (char*)(F.zoneName), 0, 0, 0, 0, 0, 0, 0, 0);
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0x6e, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_CHARACTER_GUIDE), Petition.char_name, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0x87, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_LEVEL_CAPS), (char*)(_itoa(Petition.level, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0xa0, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_CLASS_GUIDE), (char*)(g_pEverQuest->GetClassDesc((short)Petition.cclass)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x0052d5f1
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0xb9, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_RACE_GUIDE), (char*)(g_pEverQuest->GetRaceDesc((short)Petition.race)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x0052db3a
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0xd2, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_CHECKOUTS), (char*)(_itoa(Petition.num_checkouts, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0xeb, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_UNAVAILABLE_GUIDE), (char*)(_itoa(Petition.unavailable, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0x104, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

        long tv2 = Petition.time_in;
        ptr  = (int*)ctime(&tv2);  // 0x005c788d
        ((char*)ptr)[((int)strlen((char*)ptr)) - 1] = 0;  // 0x005c69d0
        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_TIME), (char*)ptr, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pTextO->WriteTextHD(F.textBuf, 0xfa, 0x11d, 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
    }

    if (Page == 3) {
        if ((unsigned int)(EqGetTime() - ApprovalTime) > 0x61a8) {
            ApprovalTime = 0;
            Unknown116 = 1;
            Deactivate();
            if (PreviousPage == -1)
                return;
            Page = PreviousPage;
            Activate();
            PreviousPage = -1;
            return;
        }
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_NAME_APPROVAL_CHECK, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            0x10f, 10, 0xf, g_FontArial14, 1);   // 0x0063d3b0
        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_PLAYER_HANDLE_HAS_REQUESTED_NAME_APPROVAL), ApprovalHandle, ApprovalName, 0, 0, 0, 0, 0, 0, 0);
        g_pTextO->WriteTextHD(F.textBuf, 0x90, 0x19, 0xf, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        build_token_string_PARAM((char*)(F.textBuf), (int)(STR_THE_PLAYER_IS_A), (char*)(g_pEverQuest->GetRaceDesc((short)ApprovalRace)), (char*)(g_pEverQuest->GetClassDesc((short)ApprovalClass)), 0, 0, 0, 0, 0, 0, 0) /* 0x0052db3a */; // 0x0052db3a; 0x0052d5f1
        g_pTextO->WriteTextHD(F.textBuf, 0x90, 0x41, 0xf, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_APPROVE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            0x90, 0x69, 10, g_FontArial14, 1);   // 0x0063d3b0
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_DENY, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            0x144, 0x69, 10, g_FontArial14, 1);   // 0x0063d3b0
        drawBorders(); // 0x0044f664
    }

    if (Page == 4) {

    g_pTextO->WriteTextHD(g_pStringTable->getString(STR_NAME, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
        ButtonRects[0][0] + 10, ButtonRects[0][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    g_pTextO->WriteTextHD(Entries[EntryIndex].Name, // 0x0049bf8c
        ButtonRects[10][0] + 10, ButtonRects[10][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    g_pTextO->WriteTextHD(g_pStringTable->getString(STR_ID, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
        ButtonRects[1][0] + 10, ButtonRects[1][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    g_pTextO->WriteTextHD(Entries[EntryIndex].stationNum, // 0x0049bf8c
        ButtonRects[11][0] + 10, ButtonRects[11][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    g_pTextO->WriteTextHD(g_pStringTable->getString(STR_GM_NAME, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
        ButtonRects[2][0] + 10, ButtonRects[2][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    g_pTextO->WriteTextHD(Entries[EntryIndex].gmName, // 0x0049bf8c
        ButtonRects[12][0] + 10, ButtonRects[12][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    g_pTextO->WriteTextHD(g_pStringTable->getString(STR_GM_ID, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
        ButtonRects[3][0] + 10, ButtonRects[3][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    g_pTextO->WriteTextHD(Entries[EntryIndex].gmstationNum, // 0x0049bf8c
        ButtonRects[13][0] + 10, ButtonRects[13][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    g_pTextO->WriteTextHD(g_pStringTable->getString(STR_DATE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
        ButtonRects[4][0] + 10, ButtonRects[4][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0

    long tv4 = Entries[EntryIndex].timeStamp;
    ptr  = (int*)ctime(&tv4);  // 0x005c788d
    ((char*)ptr)[((int)strlen((char*)ptr)) - 1] = 0;  // 0x005c69d0
    g_pTextO->WriteTextHD((char*)ptr, // 0x0049bf8c
        ButtonRects[14][0] + 10, ButtonRects[14][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0

    g_pTextO->WriteTextHD(g_pStringTable->getString(STR_TYPE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
        ButtonRects[5][0] + 10, ButtonRects[5][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0

    switch (Entries[EntryIndex].category) {
    case 0:
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_NULL, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[15][0] + 10, ButtonRects[15][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        break;
    case 1:
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_PRAISE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[15][0] + 10, ButtonRects[15][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        break;
    case 2:
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_WARNING, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[15][0] + 10, ButtonRects[15][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        break;
    case 3:
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_NOTE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[15][0] + 10, ButtonRects[15][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
        break;
    }

    g_pTextO->WriteTextHD(g_pStringTable->getString(STR_TEXT, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
        ButtonRects[6][0] + 10, ButtonRects[6][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0

    if (((int)strlen(Entries[EntryIndex].text)) < 0x40) {  // 0x005c69d0
        g_pTextO->WriteTextHD(Entries[EntryIndex].text, // 0x0049bf8c
            ButtonRects[16][0] + 10, ButtonRects[16][1] + 10, 10, g_FontArial12, 1);   // 0x0063d3ac
    } else {
        strcpy(F.textBuf, Entries[EntryIndex].text);  // 0x005c63c0
        strcpy(F.line1, F.line1Source);  // 0x005c63c0
        F.line1Source[0] = 0;
        if (((int)strlen(F.line1)) < 0x40) {  // 0x005c69d0
            g_pTextO->WriteTextHD(F.textBuf, // 0x0049bf8c
                ButtonRects[16][0] + 10, ButtonRects[16][1] + 10, 10, g_FontArial12, 1);   // 0x0063d3ac
            g_pTextO->WriteTextHD(F.line1, // 0x0049bf8c
                ButtonRects[17][0] + 10, ButtonRects[17][1] + 10, 10, g_FontArial12, 1);   // 0x0063d3ac
        } else {
            strcpy(F.line2, F.line2Source);  // 0x005c63c0
            F.line2Source[0] = 0;
            if (((int)strlen(F.line2)) >= 0x40) {  // 0x005c69d0
                strcpy(F.line3, F.line3Source);  // 0x005c63c0
                F.line3Source[0] = 0;
            }
            g_pTextO->WriteTextHD(F.textBuf, // 0x0049bf8c
                ButtonRects[16][0] + 10, ButtonRects[16][1] + 10, 10, g_FontArial12, 1);   // 0x0063d3ac
            g_pTextO->WriteTextHD(F.line1, // 0x0049bf8c
                ButtonRects[17][0] + 10, ButtonRects[17][1] + 10, 10, g_FontArial12, 1);   // 0x0063d3ac
            g_pTextO->WriteTextHD(F.line2, // 0x0049bf8c
                ButtonRects[18][0] + 10, ButtonRects[18][1] + 10, 10, g_FontArial12, 1);   // 0x0063d3ac
            g_pTextO->WriteTextHD(F.line3, // 0x0049bf8c
                ButtonRects[19][0] + 10, ButtonRects[19][1] + 10, 10, g_FontArial12, 1);   // 0x0063d3ac
        }
    }

    if (-1 < PrevEntry) {
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_PREV, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[7][0] + 10, ButtonRects[7][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    }
    g_pTextO->WriteTextHD(g_pStringTable->getString(STR_DONE, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
        ButtonRects[8][0] + 10, ButtonRects[8][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    if (-1 < NextEntry) {
        g_pTextO->WriteTextHD(g_pStringTable->getString(STR_NEXT, 0), // 0x007f9490; 0x00550efe ; 0x0049bf8c
            ButtonRects[9][0] + 10, ButtonRects[9][1] + 10, 10, g_FontArial14, 1);   // 0x0063d3b0
    }
    drawBorders(); // 0x0044f664
    }
}

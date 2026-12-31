#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include <string.h>  // strcpy, strncpy, strcat, strchr (the real C runtime header)
// ===== REFERENCE IMAGE OVERRIDE =====
// This function was verified byte-exact against
//   
//   md5 407c65c30fa4e1791d8fbebb8422d5f3
// NOT against TAKPv22\eqgame.exe. Every byte was compared and
// nothing was masked; 1 byte(s) in this range are post-link hand
// edits in v22 and are not compiler output:
//   0x005383c1  v22=eb  reference=74
// Evidence: 
// Table: tools/ref_image.py (audit: py -3 tools/ref_image.py)
// ====================================
// 0x00538110 CEverQuest::DoPercentConvert  member function, ECX=this, RET 8 (2 stack args)
// Mac __ZN10CEverQuest16DoPercentConvertEPc, PPC DoPercentConvert__10CEverQuestFPc, Zeal the same; the old label was
// CEverQuest_v::DoPercentConvert (no class CEverQuest_v in our code), and the file name DoPercentConvert.
// percent-code converter: %t target name, %m self, %s/%o/%p gender pronoun, %r race/npc/corpse

#include "CEverQuest.h"




void CEverQuest::DoPercentConvert(char* textBufferParam, char param2)   // 0x00538110
{
    char neighbor;
    char* remainingText;
    int prefixLength;
    struct { char buf[2048]; EQPlayer* cur; } s;
    EQPlayer* entity;
    int replacementCount;
    char* textBuffer = textBufferParam;

    replacementCount = 0;
    textBufferParam = strchr(textBuffer, 0x25);  // 0x005c7cf0
    if (textBufferParam == 0) return;
    do {
        prefixLength = (int)textBufferParam - (int)textBuffer;
        ++textBufferParam;
        if (prefixLength <= 1 || (neighbor = textBuffer[prefixLength - 1]) == ' ' || neighbor == '\'') {
            if (replacementCount > 0xa) {
                textBuffer[prefixLength] = '@';
                goto LAB_0053840a;
            }
            else {
                neighbor = textBuffer[prefixLength + 1];
                if (neighbor == 't' || neighbor == 'T') {
                    strncpy(s.buf, textBuffer, prefixLength);  // 0x005c6f90
                    s.buf[prefixLength] = 0;
                    entity = g_pTarget;
                    if (entity != 0) goto LAB_00538373;
LAB_00538383:
                    strcat(s.buf, "Target");  // 0x005c63d0; 0x0060cfc4
                    if (replacementCount <= 0xa) goto LAB_T_COPY;
                    goto L_P2;
LAB_00538373:
                    strcat(s.buf, g_pEverQuest->stripName(entity->Name));  // 0x005c63d0; 0x00537e4b
                    goto LAB_00538396;
                }
                else {
                    if (neighbor == 'm' || neighbor == 'M') {
                        s.cur = g_pEntityList;
                        strncpy(s.buf, textBuffer, prefixLength);  // 0x005c6f90
                        entity = s.cur;
                        s.buf[prefixLength] = 0;
                        if (entity != 0) {
                            unsigned short selfId = g_pSelf->SpawnId;
                            for (; entity != 0; ) {
                                if (entity->PetOwnerSpawnId == selfId) break;
                                entity = entity->Next;
                                s.cur = entity;
                            }
                        }
                        if (entity != 0) goto LAB_00538373;
                        strcat(s.buf, "Pet");  // 0x005c63d0; 0x00612a7c
                        goto LAB_T_COPY;
                    }
                    else if (neighbor =='s' || neighbor == 'S') {
                        strncpy(s.buf, textBuffer, prefixLength);  // 0x005c6f90
                        s.buf[prefixLength] = 0;
                        if (g_pTarget != 0) {
                        switch (g_pTarget->Gender) {
                        case GENDER_MALE: strcat(s.buf, "he"); goto LAB_00538396;  // 0x005c63d0; 0x00612a80
                        case GENDER_FEMALE: strcat(s.buf, "she"); goto LAB_00538396;  // 0x005c63d0; 0x00612a84
                        }
                        }
LAB_005382f4:
                        strcat(s.buf, "it");  // 0x005c63d0; 0x0060fcbc
                        goto LAB_00538396;
                    }
                    else if (neighbor =='o' || neighbor == 'O') {
                        strncpy(s.buf, textBuffer, prefixLength);  // 0x005c6f90
                        s.buf[prefixLength] = 0;
                        if (g_pTarget != 0) {
                        switch (g_pTarget->Gender) {
                        case GENDER_MALE: strcat(s.buf, "him"); goto LAB_00538396;  // 0x005c63d0; 0x0060fc74
                        case GENDER_FEMALE:
LAB_0053829b:
                            strcat(s.buf, "her");  // 0x005c63d0; 0x00612a88
                            goto LAB_00538396;
                        }
                        }
                        goto LAB_005382f4;
                    }
                    else if (neighbor =='p' || neighbor == 'P') {
                        strncpy(s.buf, textBuffer, prefixLength);  // 0x005c6f90
                        s.buf[prefixLength] = 0;
                        if (g_pTarget != 0) {
                        switch (g_pTarget->Gender) {
                        case GENDER_MALE: strcat(s.buf, "his"); goto LAB_00538396;  // 0x005c63d0; 0x0060fc78
                        case GENDER_FEMALE: strcat(s.buf, "her"); goto LAB_00538396;  // 0x005c63d0; 0x00612a88
                        }
                        }
LAB_005382bd:
                        strcat(s.buf, "its");  // 0x005c63d0; 0x0060fcc0
                        goto LAB_00538396;
                    }
                    else if (neighbor == 'r') goto L_R_BODY;
                    else if (neighbor == 'R') goto L_R_BODY;
                }
            }
        }
        goto L_P2;
LAB_T_COPY:
        remainingText = textBuffer + prefixLength + 2;
        strcat(s.buf, remainingText);  // 0x005c63d0
        strcpy(textBuffer, s.buf);  // 0x005c63c0
        textBuffer = remainingText;
        replacementCount = replacementCount + 1;
        goto LAB_0053840a;
L_R_BODY:
        strncpy(s.buf, textBuffer, prefixLength);  // 0x005c6f90
        s.buf[prefixLength] = 0;
        if (g_pTarget != 0) {
            if (g_pTarget->Type == 0)
                strcat(s.buf, g_pEverQuest->GetRaceDesc(g_pTarget->Race));  // 0x005c63d0; 0x0052db3a
            else if (g_pTarget->Type == 2)
                strcat(s.buf, "Corpse");  // 0x005c63d0; 0x00612a90
            else
                strcat(s.buf, "NPC");  // 0x005c63d0; 0x00612a8c
            goto LAB_00538396;
        }
        remainingText = textBuffer + prefixLength + 2;
        strcat(s.buf, remainingText);  // 0x005c63d0
        strcpy(textBuffer, s.buf);  // 0x005c63c0
        textBuffer = remainingText;
        replacementCount = replacementCount + 1;
        goto LAB_0053840a;
LAB_00538396:
        if (replacementCount <= 0xa) {
            remainingText = textBuffer + prefixLength + 2;
            strcat(s.buf, remainingText);  // 0x005c63d0
            strcpy(textBuffer, s.buf);  // 0x005c63c0
            textBuffer = remainingText;
            replacementCount = replacementCount + 1;
            goto LAB_0053840a;
        }
L_P2:
        if (param2) {
            strncpy(s.buf, textBuffer, prefixLength);  // 0x005c6f90
            s.buf[prefixLength] = 0;
            strcat(s.buf, "&PCT;");  // 0x005c63d0; 0x00612a74
            remainingText = textBuffer + prefixLength + 1;
            strcat(s.buf, remainingText);  // 0x005c63d0
            strcpy(textBuffer, s.buf);  // 0x005c63c0
            textBuffer = remainingText;
        }
LAB_0053840a:
        textBufferParam = strchr(textBufferParam, 0x25);  // 0x005c7cf0
    } while (textBufferParam != 0);
}

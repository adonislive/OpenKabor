#include <stdio.h>  // fclose, fopen, fread, fseek (the real C runtime header)
#include <string.h>  // strcpy, strlen, strncpy (the real C runtime header)
extern int g_0x0063beb0; // oldScreenMode
// 0x0049313f EQ_Main_loadManual
// __thiscall, this=ESI, void return, EBP frame
// Twin: EQ_Main_ReleaseMerchant 0x0047f11d (vtable v1/v2, byte copy, screen-mode globals, ChangeVideoMode)




#include "StringTable.h"
#include "EQ_Main.h"


#include "CEverQuest.h"


#pragma optimize("y", off)
#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_Main::loadManual()   // 0x0049313f
{
    char filePath[128];
    int textLength;

    strcpy(filePath, "everquest_manual.txt");  // 0x005c63c0; 0x00601fe4
    int* manualFile = ((int*)fopen(filePath, "rt"));  // 0x005c7486; 0x00601fe0
    if (manualFile == 0) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_COULD_NOT_FIND_THE_EVERQUEST_MANUAL, 0), // 0x007f9490; 0x00550efe
            0xf, 1);
        Deactivate();
        CurrentScreen = PreviousScreen;
        Activate();
        if (g_0x0063beb0 == 2) {
            g_ScreenMode = 2;
            if (g_pEQMain != 0) {
                g_pEQMain->NeedsRedraw = 1;
            }
            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        }
    } else {
        fseek((FILE *)(manualFile), (long)(0), 0);  // 0x005c7b34
        ManualLineCount = 0;
        ((int)fread(ManualFileText, (size_t)(0x2edff), (size_t)(1), (FILE *)(manualFile)));  // 0x005c733e
        fclose((FILE *)(manualFile));  // 0x005c72c1
        ManualFileText[0x2edff] = 0;
        textLength = strlen(ManualFileText);  // 0x005c69d0
        while (textLength != 0) {
            int i;
            for (i = 0; i < textLength; i++) {
                if (ManualFileText[i] < 0x20 && ManualFileText[i] != (char)0x92) {
                    strncpy(ManualLines[ManualLineCount], ManualFileText, i);  // 0x005c6f90
                    ManualLines[ManualLineCount][i] = 0;
                    ManualLineCount++;
                    int j = i + 1;
                    while (j < textLength && ManualFileText[j] < 0x20 && ManualFileText[j] != (char)0x92)
                        j++;
                    strcpy(ManualFileText, ManualFileText + j);  // 0x005c63c0
                    textLength = strlen(ManualFileText);  // 0x005c69d0
                    break;
                }
            }
        }
        ManualTopLine = 0;
    }
}
#pragma optimize("y", on)

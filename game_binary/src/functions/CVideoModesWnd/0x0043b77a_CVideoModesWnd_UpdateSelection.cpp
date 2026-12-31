#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x0063ae88; // mode count limit
#include "CVideoModesWnd.h"
#include "CComboWnd.h"
// 0x0043b77a CVideoModesWnd_UpdateSelection
// Mac (__ZN14CVideoModesWnd15UpdateSelectionEj), PPC (UpdateSelection__14CVideoModesWndFUi) and MMOBUGS's list
// (EQClasses.cpp:2963) name it as our code does; the label had the stand-in class CVideoModesWnd_v.

extern "C" char g_0x00806154[];  // itoa scratch buffer


#include "CXStr.h"


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
  // getString

struct VModeEntry {           // 0xa0 stride
    int resolutions[32];      // +0x00
    int resolutionCount;      // +0x80
    int refreshRates[4];      // +0x84
    int refreshCount;         // +0x94
    int pad[2];               // +0x98
};
extern "C" VModeEntry g_0x00630e90[];


void CVideoModesWnd::UpdateSelection(unsigned int index)   // 0x0043b77a
{
    char buffer[128];
    int choice13c;
    int choice140;

    unsigned int modeIndex = index;
    if (index < (unsigned int)g_0x0063ae88) {
        choice13c = 0;
        choice140 = 0;
        if ((void*)RefreshRateCombobox != 0) {
            choice13c = RefreshRateCombobox->GetCurChoice(); // 0x005a18a0
            RefreshRateCombobox->DeleteAll(); // 0x005a18e0
        }
        if ((void*)BitDepthCombobox != 0) {
            choice140 = BitDepthCombobox->GetCurChoice(); // 0x005a18a0
            BitDepthCombobox->DeleteAll(); // 0x005a18e0
        }
        for (index = 0; index < (unsigned int)g_0x00630e90[modeIndex].resolutionCount; index++) {
            unsigned int res = g_0x00630e90[modeIndex].resolutions[index];
            if (res > 0) {
                build_token_string_PARAM((char*)(buffer), (int)(STR_HZ), (char*)(_itoa(res, g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            } else {
                strcpy(buffer, g_pStringTable->getString(STR_DEFAULT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            }
            if ((void*)RefreshRateCombobox != 0) {
                RefreshRateCombobox->InsertChoice(buffer); // 0x005a1750
            }
        }
        for (index = 0; index < (unsigned int)g_0x00630e90[modeIndex].refreshCount; index++) {
            int code = g_0x00630e90[modeIndex].refreshRates[index];
            if (code == 0x16 || code == 0x15) {
                strcpy(buffer, g_pStringTable->getString(STR_32BIT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            } else if (code == 0x18) {
                strcpy(buffer, g_pStringTable->getString(STR_16BIT_555, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            } else if (code == 0x17) {
                strcpy(buffer, g_pStringTable->getString(STR_16BIT_565, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            }
            if ((void*)BitDepthCombobox != 0) {
                BitDepthCombobox->InsertChoice(buffer); // 0x005a1750
            }
        }
        RefreshRateCombobox->SetChoice(choice13c); // 0x005a1860
        if ((void*)BitDepthCombobox != 0) {
            BitDepthCombobox->SetChoice(choice140); // 0x005a1860
        }
    }
}

#include <stdlib.h>  // _itoa (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include "CVideoModesWnd.h"
#include "CComboWnd.h"
// 0x0043b408 CVideoModesWnd_Init  member function, ECX=this (ESI)

#include "EQGfx_Dx8.h"   // t3dGetModeCount, t3dGetModeInfo   (before the placement definitions below: a declaration after them would move them out of their .datz$ sections)
extern "C" {
#pragma bss_seg(".datz$007f9be0")
    int   (*g_0x007f9be0)();                          // GetVideoModeCount
#pragma bss_seg()
#pragma bss_seg(".datz$007f9be4")
    void  (__cdecl *g_0x007f9be4)(int, void*);        // GetVideoModeInfo
#pragma bss_seg()

}
void __cdecl CVideoModesWnd_AddVideoModeToAvailableResolutions(int *videoModeInfo);   // definer's C++ declaration; 0x0043b2eb

extern int g_0x0063ae88;   // videoModeCount
extern "C" int g_0x007f97d0;  // t3dgGlobals ptr
extern "C" int g_0x00806154;  // itoa numbuffer

#include "CListWnd.h"
struct VideoModeSlot {
    int width;             // +0x00
    int height;            // +0x04
    int refreshRates[32];  // +0x08
    int refreshCount;      // +0x88
    int bitDepths[4];      // +0x8c
    int bitDepthCount;     // +0x9c
};
extern "C" VideoModeSlot g_0x00630e88[256];  // 0x630e88

struct VMSlotH {           // view anchored at .height (0x630e8c)
    int height;            // +0x00
    int refreshRates[32];  // +0x04
    int refreshCount;      // +0x84
    int bitDepths[4];      // +0x88
    int bitDepthCount;     // +0x98
    int nextWidth;         // +0x9c  (next slot's width)
};

struct VMInfo { unsigned int width; unsigned int height; int refresh; int depth; };

#include "CXStr.h"


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8





void CVideoModesWnd::Init()   // 0x0043b408
{
    char buf[128];

    unsigned int count = (*t3dGetModeCount)();   // 0x007f9be0
    unsigned int i;
    int* ip;
    if (count > 0 && VideoResolutionsList != 0) {
        i = 0;
        if (i < count) {
            do {
                VMInfo mi;
                (*t3dGetModeInfo)(i, &mi);   // 0x007f9be4
                if (mi.width >= 0x280 && mi.height >= 0x1e0 &&
                    (mi.depth == 0x15 || mi.depth == 0x16 || mi.depth == 0x18 || mi.depth == 0x17)) {
                    CVideoModesWnd_AddVideoModeToAvailableResolutions((int*)&mi);   // 0x0043b2eb
                }
                i++;
            } while (i < count);
        }
        VideoResolutionsList->DeleteAll();
        if (RefreshRateCombobox != 0) (RefreshRateCombobox)->DeleteAll(); // 0x005a18e0
        if (BitDepthCombobox != 0) (BitDepthCombobox)->DeleteAll(); // 0x005a18e0

        int addedItem = 0;
        unsigned int outerIdx = 0;
        if ((unsigned)g_0x0063ae88 > 0) {
            int* r = &g_0x00630e88[0].width;
            do {
                VMSlotH* p = (VMSlotH*)(r + 1);
                ip = p->refreshRates;
                sprintf(buf, "%dx%d", r[0], p->height);  // 0x005c5f6c; 0x005fea20
                int width = r[0];
                if (width == *(int*)(g_0x007f97d0 + 0x7a28) &&
                    p->height == *(int*)(g_0x007f97d0 + 0x7a2c)) {
                    addedItem = VideoResolutionsList->AddString(buf, -1, 0, 0); // 0x005797a0
                    VideoResolutionsList->SetItemData(addedItem, outerIdx); // 0x00579d70

                    int selChoice = 0;
                    unsigned int j = 0;
                    if ((unsigned)p->refreshCount > 0) {
                        do {
                            if ((unsigned)ip[j] > 0) {
                                build_token_string_PARAM((char*)(buf), (int)(STR_HZ), (char*)(_itoa(ip[j], (char*)&g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                            } else {
                                strcpy(buf, g_pStringTable->getString(STR_DEFAULT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                            }
                            if (*(int*)(g_0x007f97d0 + 0x7a30) == ip[j])
                                selChoice = j;
                            if (RefreshRateCombobox != 0)
                                (RefreshRateCombobox)->InsertChoice(buf); // 0x005a1750
                            j++;
                        } while (j < (unsigned)p->refreshCount);
                    }
                    if (RefreshRateCombobox != 0) (RefreshRateCombobox)->SetChoice(selChoice); // 0x005a1860

                    selChoice = 0;
                    if ((unsigned)p->bitDepthCount > 0) {
                        ip = p->bitDepths;
                        j = 0;
                        do {
                            int v = *ip;
                            if (v == 0x16 || v == 0x15) {
                                strcpy(buf, g_pStringTable->getString(STR_32BIT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                                if (*(int*)(g_0x007f97d0 + 0x7a20) == 0x20)
                                    selChoice = j;
                            } else if (v == 0x18) {
                                strcpy(buf, g_pStringTable->getString(STR_16BIT_555, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                                if (*(int*)(g_0x007f97d0 + 0x7a20) == 0x10 &&
                                    *(int*)(g_0x007f97d0 + 0x7a24) == 0)
                                    selChoice = j;
                            } else if (v == 0x17) {
                                strcpy(buf, g_pStringTable->getString(STR_16BIT_565, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                                if (*(int*)(g_0x007f97d0 + 0x7a20) == 0x10 &&
                                    *(int*)(g_0x007f97d0 + 0x7a24) == 1)
                                    selChoice = j;
                            }
                            if (BitDepthCombobox != 0)
                                (BitDepthCombobox)->InsertChoice(buf); // 0x005a1750
                            ip++;
                            j++;
                        } while (j < (unsigned)p->bitDepthCount);
                    }
                    if (BitDepthCombobox != 0) (BitDepthCombobox)->SetChoice(selChoice); // 0x005a1860
                } else {
                    int it = VideoResolutionsList->AddString(buf, -1, 0, 0); // 0x005797a0
                    VideoResolutionsList->SetItemData(it, outerIdx); // 0x00579d70
                }
                outerIdx++;
                r += 0x28;
            } while (outerIdx < (unsigned)g_0x0063ae88);
        }
        VideoResolutionsList->SetCurSel(addedItem); // 0x00579af0
    }
}

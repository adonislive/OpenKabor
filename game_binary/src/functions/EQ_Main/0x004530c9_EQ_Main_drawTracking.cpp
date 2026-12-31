#include "EQ_Main10.h"
#include "EQPlayer.h"
#include <string.h>  // strcpy, strcat (the real C runtime header)
extern int g_0x0063d3b0; // FontArial14
extern int g_0x00795600; // image obj ptr (state 0x50)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
#include "EQ_Main.h"
// 0x004530c9 EQ_Main::drawTracking -- A3: no aggregate. Six plain scalars, first-IL-reference
// order = index, y, v0c, rowOffset, rowPtr, entity  ->  slots -4, -8, -0xc, -0x10, -0x14, -0x18.

extern "C" __declspec(dllimport) int __stdcall SetRect(void* rect, int l, int t, int r, int b);
extern "C" int g_0x00795a44;   // image obj ptr (state 0x51)
extern "C" int g_0x007957a8;   // image obj ptr (final)


#include "EQ_TextO.h"
#include "EQ_Overlay.h"
struct RECT_ { int left, top, right, bottom; };

struct ImgStub { };                                 // EQ_Image_draw
#include "CEverQuest.h"
#include "EQMisc.h"   // g_ScreenMode
extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h)


void EQ_Main::drawTracking()   // 0x004530c9 (Mac EQ_Main::drawTracking)
{
    int colorCode;
    int yy;
    char text[128];
    RECT_ destRect;
    RECT_ srcRect;
    int rowOffset;
    int* rowPtr;
    char* entity;
    int y;
    int index;


    if (g_ScreenMode != 2) {
        SetRect(&srcRect, 0x143, 0, 0x1ba, 0x1e0);
        SetRect(&destRect, 0, 0, 0x280, 0x1e0);
        drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
    }

    if (PressedAction == 0x50) {
        ((EQ_Image*)(((ImgStub*)g_0x00795600)))->draw(
            (tagRECT*)(ScreenRects[CurrentScreen][0x50]), 1);
    } else if (g_ScreenMode == 2) {
        SetRect(&srcRect, 0x169, 0x175, 400, 0x19c);
        drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(// 0x0046a173
            (RECT_*)ScreenRects[CurrentScreen][0x50]), 1);
    }

    if (PressedAction == 0x51) {
        ((EQ_Image*)(((ImgStub*)g_0x00795a44)))->draw(
            (tagRECT*)(ScreenRects[CurrentScreen][0x51]), 1);
    } else if (g_ScreenMode == 2) {
        SetRect(&srcRect, 0x160, 0x1b2, 0x19b, 0x1cd);
        drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(// 0x0046a173
            (RECT_*)ScreenRects[CurrentScreen][0x51]), 1);
    }

    index = TrackTopIndex;
    yy = 0;
    rowOffset = 0;
    y = 0x23;
    rowPtr = TrackRows;

    do {
        entity = (char*)TrackList[index].Entity;
        if (entity != 0) {
            if ((TrackList[index].Flags & 1) == 0) {
                if (index == TrackSelectedIndex) {
                    colorCode = 5;
                } else if ((TrackList[index].Flags & 2) == 0) {
                    if ((TrackList[index].Flags & 0x100) != 0) {
                        colorCode = 0xe;
                    } else if ((TrackList[index].Flags & 0x80) != 0) {
                        colorCode = 0x10;
                    } else if ((TrackList[index].Flags & 0x200) != 0) {
                        colorCode = 0x12;
                    } else if ((TrackList[index].Flags & 0x40) != 0) {
                        colorCode = 10;
                    } else if (((int)TrackList[index].Flags & 0x20) != 0) {   // (int): as unsigned the compiler drops the and in the 15 / 13 select (measured)
                        colorCode = 15;
                    } else {
                        colorCode = 13;
                    }
                } else {
                    colorCode = 0;
                    if (g_GroupLeader[0] != 0) {
                        for (int member = 0; member < 5; member++) {
                            if (g_GroupNames[member][0] != 0 && g_GroupMembers[member] != 0) {
                                if (g_GroupMembers[member] == TrackList[index].Entity) {
                                    colorCode = 1;
                                }
                            }
                        }
                    }
                    if (colorCode) {
                        colorCode = 0xc;
                    } else {
                        colorCode = 7;
                    }
                }
                if ((TrackList[index].Flags & 4) != 0) {
                    strcpy(text, ":");  // 0x005c63c0; 0x005fe858
                    char* p = g_pEverQuest->trimName(TrackList[index].Entity->Name); // 0x00537d39
                    strcat(text, p);  // 0x005c63d0
                } else {
                    char* p = g_pEverQuest->trimName(TrackList[index].Entity->Name); // 0x00537d39
                    strcpy(text, p);  // 0x005c63c0
                }

                if (g_ScreenMode == 2) {
                    char* t = truncateTextToWidth(text, 100, 0);
                    strcpy(text, t);  // 0x005c63c0
                    int lo = rowOffset;
                    InitializeOverlayProperties_t* p = &TrackWin;
                    TrackWin.Changed = 0;
                    int* pp = &p->Y;
                    yy = *pp;
                    int y14 = lo;
                    p->Changed = 0;
                    g_pTextO->WriteTextHD(text, // 0x0049bf8c
                        p->X + 10,
                        y14 + yy + 4,
                        colorCode, g_FontArial14, 1);   // 0x0063d3b0
                } else {
                    char* t = truncateTextToWidth(text, 0x5a, 0);
                    strcpy(text, t);  // 0x005c63c0
                    g_pTextO->WriteTextHD(text, 0xf, y, // 0x0049bf8c
                        colorCode, g_FontArial14, 1);   // 0x0063d3b0
                }
                *rowPtr = index;
                rowPtr = rowPtr + 1;
                rowOffset += 0xc;
                y += 0xf;
            }
        }
        index = index + 1;
    } while (index < 1000 && y < 0x14f);

    ((EQ_Image*)(((ImgStub*)g_0x007957a8)))->draw(
        (tagRECT*)(ScreenRects[CurrentScreen][0x6c]), 1);
}

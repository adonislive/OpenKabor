extern "C" unsigned char g_0x00798598[];   // container of the data around 0x00798598
extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c
#include <stdlib.h>  // atoi (the real C runtime header)
extern int   g_0x007986b0;          // g_maxHotbarButtons
extern int   g_0x0079975c;          // g_zoneWeatherType
extern int   g_0x007b9640;          // g_chatHistoryIndex
// 0x0049992a EQ_TextIO_Activate
// Mac (__ZN9EQ_TextIO8ActivateEv) and PPC (Activate__9EQ_TextIOFv) name it as our code does (vtable slot 1); the file and
// label had our old name, InitializeTextOverlay. (430 instructions, 1414 bytes)

#include "EQ_TextIO.h"
#include "EQ_Button.h"
typedef long LONG;
#include "EQ_Overlay.h"
#include "EQ_PC.h"
struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; };
typedef struct tagRECT RECT;
typedef struct tagRECT* LPRECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(LPRECT, int, int, int, int); // 0x005e32b0 SetRect
extern "C" __declspec(dllimport) int __stdcall CopyRect(LPRECT, RECT*); // 0x005e32ac CopyRect

extern "C" unsigned char g_0x008092d8;  // is_new_ui
#include "EQ_Main.h"
#include "EQMisc.h"   // g_ScreenMode

const char* __cdecl RaceDefaultLang(short raceID);  // the definer's C++ declaration; 0x004ef62b
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)


void EQ_TextIO::Activate()   // 0x0049992a
{
    int xLeft, tempY, rightX, evVal, bottomY, widthVal;
    short yOffset, scrollHeight, maxItems, thumbHeight;
    int value, subIndex, index;
    char* raceStr;
    int zero = 0;

    if (g_bNewUI != 1) {
        DelButtons(); // 0x0046a4a6
        Active = 1;
        Buttons = (EQ_Button*)zero;
        g_0x007986b0 = (((g_ScreenMode != 2) - 1) & 0xe) + 0xb;
        LanguageIndex = (short)zero;
        if (g_pCharInfo != (EQ_PC*)zero) {
            short* statArray = Languages;
            {
                int* p = (int*)statArray;
                for (index = 0x10; index != 0; index--) {
                    *p = -1;
                    p++;
                }
            }
            value = 0;
            do {
                if (g_pCharInfo->Languages[value] > (unsigned char)zero) {
                    Languages[LanguageIndex] = (short)value;
                    LanguageIndex = LanguageIndex + 1;
                }
                value++;
            } while (value < 0x20);
            if (Languages[g_DefaultLanguage] == -1) {   // 0x0079859a
                if (g_0x0079975c != zero) {
                    raceStr = ((char* (__cdecl*)(short))RaceDefaultLang)(g_pCharInfo->Race);   // 0x004ef62b (called in this file's own char* (short) form)
                    value = atoi(raceStr);  // 0x005c67f6
                    subIndex = 0;
                    do {
                        if (*statArray == value) {
                            g_DefaultLanguage = (short)subIndex;   // 0x0079859a
                        }
                        subIndex++;
                        statArray++;
                    } while (subIndex < 0x20);
                } else {
                    g_DefaultLanguage = (short)zero;   // 0x0079859a
                }
            }
        }
        if (InputActive != zero) {
            SetRect((LPRECT)ScrollUpRect, 0xef, 0x164, 0x18b, 0x176); // 0x005e32b0
            AddButton(zero, ScrollUpRect, -1, -1, zero, zero); // 0x0046a401
            SetRect((LPRECT)ScrollDownRect, 0xb7, 0x192, 0xe6, 0x19c); // 0x005e32b0
            AddButton(1, ScrollDownRect, -1, -1, zero, zero); // 0x0046a401
            SetRect((LPRECT)ThumbDestRect, 0xb7, 0x1a0, 0xe6, 0x1aa); // 0x005e32b0
            AddButton(2, ThumbDestRect, -1, -1, zero, zero); // 0x0046a401
            SetRect((LPRECT)MoveHandleRect, 0xb7, 0x1ae, 0xe6, 0x1b8); // 0x005e32b0
            AddButton(3, MoveHandleRect, -1, -1, zero, zero); // 0x0046a401
            SetRect((LPRECT)ResizeHandleRect, 0x14f, 0x192, 0x1c7, 0x19c); // 0x005e32b0
            AddButton(4, ResizeHandleRect, -1, -1, zero, zero); // 0x0046a401
            SetRect((LPRECT)Unknown0FC, 0x14f, 0x1a0, 0x1c7, 0x1aa); // 0x005e32b0
            AddButton(5, Unknown0FC, -1, -1, zero, zero); // 0x0046a401
            SetRect((LPRECT)Unknown10C, 0x14f, 0x1ae, 0x1c7, 0x1b8); // 0x005e32b0
            AddButton(6, Unknown10C, -1, -1, zero, zero); // 0x0046a401
            SetRect((LPRECT)ChannelRect, 0xea, 0x1ac, 0x149, 0x1b8); // 0x005e32b0
            LanguageIndex = 0;
            {
                int* statBuffer = (int*)Languages;
                for (value = 0x10; value != 0; value--) {
                    *statBuffer = -1;
                    statBuffer++;
                }
            }
            value = 0;
            do {
                if (g_pCharInfo->Languages[value] > (unsigned char)zero) {
                    Languages[LanguageIndex] = (short)value;
                    LanguageIndex = LanguageIndex + 1;
                }
                value++;
            } while (value < 0x20);
        } else {
            if (g_ScreenMode == 2) {
                InitializeOverlayProperties_t* pA = &g_pEQMain->ChatWin;
                pA->Changed = zero;
                InitializeOverlayProperties_t* pB = &g_pEQMain->ChatWin;
                xLeft = pA->X;
                pB->Changed = zero;
                InitializeOverlayProperties_t* pC = &g_pEQMain->ChatWin;
                tempY = pB->Y;
                int* pf = &pC->Changed;
                *pf = zero;
                widthVal = pC->Width;
                InitializeOverlayProperties_t* pD = &g_pEQMain->ChatWin;
                pD->Changed = zero;
                evVal = pD->Height;
                rightX = widthVal + xLeft;
                SetRect((LPRECT)ScrollUpRect, rightX - 0xd, tempY, rightX, tempY + 0x13); // 0x005e32b0
                bottomY = evVal + tempY;
                SetRect((LPRECT)ScrollDownRect, rightX - 0xd, bottomY - 0x1b, rightX, bottomY - 8); // 0x005e32b0
                SetRect((LPRECT)ThumbDestRect, rightX - 0xc, bottomY - 0x27, rightX - 2, bottomY - 0x1c); // 0x005e32b0
                SetRect((LPRECT)MoveHandleRect, xLeft, tempY, xLeft + 8, tempY + 8); // 0x005e32b0
                AddButton(3, MoveHandleRect, -1, -1, zero, zero); // 0x0046a401
                SetRect((LPRECT)ResizeHandleRect, rightX - 8, bottomY - 8, rightX, bottomY); // 0x005e32b0
                AddButton(4, ResizeHandleRect, -1, -1, zero, zero); // 0x0046a401
            } else {
                SetRect((LPRECT)ScrollUpRect, 0x1fd, 0x14d, 0x207, 0x15d); // 0x005e32b0
                SetRect((LPRECT)ScrollDownRect, 0x1fd, 0x1c6, 0x207, 0x1d7); // 0x005e32b0
                SetRect((LPRECT)ThumbDestRect, 0x1fd, 0x1ba, 0x207, 0x1c5); // 0x005e32b0
            }
            ThumbHeight = (short)ThumbDestRect[3] - (short)ThumbDestRect[1];
            AddButton(zero, ScrollUpRect, -1, -1, zero, zero); // 0x0046a401
            AddButton(1, ScrollDownRect, -1, -1, zero, zero); // 0x0046a401
            AddButton(2, ThumbDestRect, -1, -1, zero, zero); // 0x0046a401
            yOffset = (short)ScrollUpRect[3] + 1;
            ThumbMinY = yOffset;
            ThumbRect = (int*)zero;
            thumbHeight = 1;
            ThumbMaxY = ((short)ScrollDownRect[1] - ThumbHeight) - 1;  // ROUTE E: def through the store
            scrollHeight = ThumbMaxY;
            ThumbTravel = scrollHeight - yOffset;
            EQ_Button* btn = Buttons;
            for (; btn != (EQ_Button*)zero; btn = btn->Next) {
                if (btn->Id == 2) {
                    ThumbRect = btn->Rect;
                }
            }
            if (Unknown1F0 != zero) {
                Unknown1F0 = (char)zero;
            }
            maxItems = (short)((*(int*)&g_ChatBufferLineCount) - 1);   // 0x007cd64e, read as an int on purpose: this function reads 4 bytes here (as a short it grows a byte, measured)
            if (maxItems > (short)zero) {
                thumbHeight = (short)(((short)(scrollHeight - yOffset) * g_0x007b9640) / (int)maxItems);
            } else {
                thumbHeight = 0;
            }
            ThumbRect[1] = (int)scrollHeight - (int)thumbHeight;
            ThumbRect[3] =
                ThumbRect[1] + (int)ThumbHeight;
            CopyRect((LPRECT)ThumbDestRect, (RECT*)ThumbRect); // 0x005e32ac
        }
        SetRect((LPRECT)Unknown14C, 0x6e, 0x140, 0x20a, 0x1e0); // 0x005e32b0
        if (g_ScreenMode == 1) {
            AddButton(0xa, Unknown14C, -1, -1, zero, zero); // 0x0046a401
        }
        NeedsRedraw = 1;
    }
}

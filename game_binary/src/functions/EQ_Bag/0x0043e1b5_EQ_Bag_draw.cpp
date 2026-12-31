#include "EQ_Main9.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x0043e1b5 EQ_Bag_draw
// member function, ECX=this (ESI), zero=EBX

#include "EQ_Overlay.h"
#include "EQ_TextO.h"
struct RECT_t { int left; int top; int right; int bottom; };

extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);  // 0x005e32b0 SetRect
extern int g_0x0063d3a8;   // FontArial10
extern int g_0x0063d3ac;   // FontArial12
extern int g_0x00795f68;   // image ptr (default)
extern int g_0x008092e8;   // MouseX
extern int g_0x008092ec;   // MouseY

extern "C" int  g_0x00795928;   // image ptr
extern "C" int  g_0x00795f98;   // image ptr (default loop)
extern "C" int  g_0x00795964;   // ui_rect_container image
#include "EQ_Main.h"
class EQ_Image; extern "C" EQ_Image* g_0x0079541c[]; // the image table
extern "C" int  g_0x00809448;   // glyph width table ptr (value)

#include "EQMisc.h"



#include "EQ_Bag.h"
void EQ_Bag::draw()   // 0x0043e1b5
{
    short i;
    RECT_t srcRect;
    RECT_t destRect;
    char text[64];

    if (!IsActive()) // 0x0049cdab
        return;

    if (IsMoving != 0)
        move(mouse_client_x_dinput_accum, mouse_client_y_dinput_accum); // 0x008092ec; 0x008092e8; 0x0043e04d

    SetRect(&srcRect, 0x167, 0xe8, 0x1de, 0x140); // 0x005e32b0
    drawPartial(g_pMain9->OverlayHandle, (int)(&srcRect), (int)((char*)DestRect), 0); // 0x0046a173

    SetRect(&srcRect, 0x167, 0x141, 0x1de, 0x172); // 0x005e32b0
    for (i = 0; i < (short)(unsigned short)(Container->Capacity >> 1); i++) {
        SetRect(&destRect, DestRect[0], i * 0x30 + DestRect[1] + 0x58, DestRect[2], i * 0x30 + DestRect[1] + 0x88); // 0x005e32b0
        drawPartial(g_pMain9->OverlayHandle, (int)(&srcRect), (int)(&destRect), 0); // 0x0046a173
    }

    i = (unsigned char)(Container->Capacity >> 1);
    unsigned char combineType = Container->Combine;

    if (combineType < 9 || combineType == 0x33) {
        SetRect(&srcRect, 0x167, 0x173, 0x1de, 0x192); // 0x005e32b0
        SetRect(&destRect, DestRect[0], i * 0x30 + DestRect[1] + 0x58, DestRect[2], i * 0x30 + DestRect[1] + 0x76); // 0x005e32b0
        drawPartial(g_pMain9->OverlayHandle, (int)(&srcRect), (int)(&destRect), 0); // 0x0046a173
    }
    else {
        SetRect(&srcRect, 0x167, 0x193, 0x1de, 0x1b1); // 0x005e32b0
        SetRect(&destRect, DestRect[0], i * 0x30 + DestRect[1] + 0x58, DestRect[2], i * 0x30 + DestRect[1] + 0x75); // 0x005e32b0
        drawPartial(g_pMain9->OverlayHandle, (int)(&srcRect), (int)(&destRect), 0); // 0x0046a173
        SetRect(&srcRect, 0x167, 0x173, 0x1de, 0x192); // 0x005e32b0
        SetRect(&destRect, DestRect[0], DestRect[1] + i * 0x30 + 0x76, DestRect[2], DestRect[1] + i * 0x30 + 0x94); // 0x005e32b0
        drawPartial(g_pMain9->OverlayHandle, (int)(&srcRect), (int)(&destRect), 0); // 0x0046a173
    }

    if (PressedButton == 10)
        ((EQ_Image*)g_0x00795928)->draw((tagRECT*)(DoneRect), 0);

    if (PressedButton == 0xb) {
        SetRect(&srcRect, 0x168, 0x1b1, 0x1b6, 0x1c3); // 0x005e32b0
        drawPartial(g_pMain9->OverlayHandle, (int)(&srcRect), (int)((char*)CombineRect), 0); // 0x0046a173
    }

    EQ_Image* img;
    int cuiItem = (int)g_pEQMain->WorldContainer;
    if (cuiItem == 0 || cuiItem != (int)Container) {
        SetRect(&srcRect, DestRect[0] + 0x27, DestRect[1] + 0x16, 0x280, 0x1e0); // 0x005e32b0
        img = g_0x0079541c[Container->IconID];
        img->draw((tagRECT*)((int*)(&srcRect)), 0);
    }
    else {
        SetRect(&srcRect, DestRect[0] + 0x27, DestRect[1] + 0x16, 0x280, 0x1e0); // 0x005e32b0
        img = g_0x0079541c[g_pEQMain->WorldContainer->IconID];
        if (img == 0)
            ((EQ_Image*)g_0x00795f68)->draw((tagRECT*)((int*)(&srcRect)), 0);
        else
            img->draw((tagRECT*)((int*)(&srcRect)), 0);
    }

    for (i = 0; i < (short)(unsigned short)Container->Capacity; i++) {
        int idx = i;
        if ((int)Container->items[idx] != 0) {
            SetRect(&srcRect, // 0x005e32b0
                SlotRects[idx][0] + 3,
                SlotRects[idx][1] + 3,
                0x280, 0x1e0);
            short iconId = Container->items[idx]->IconID;
            if (iconId >= 500 && iconId <= 0xbba)
                g_0x0079541c[iconId]->draw((tagRECT*)((int*)(&srcRect)), 0);
            else
                ((EQ_Image*)g_0x00795f98)->draw((tagRECT*)((int*)(&srcRect)), 0);

            if (IsStackable((EQ_Item*)((int)Container->items[idx])) != 0) {   // 0x004f0bd4
                int slotBottom = SlotRects[idx][3];
                int slotRight = SlotRects[idx][2];
                SetRect(&srcRect, slotRight - 0x12, slotBottom - 0xe, slotRight, slotBottom); // 0x005e32b0
                ((EQ_Image*)g_0x00795964)->draw((tagRECT*)((int*)(&srcRect)), 0);

                EQ_Equipment* itemp = (EQ_Equipment*)((int)Container->items[idx]);
                int val = ((int)itemp->StackCount - 1) / (int)itemp->MaxCharges + 1;
                sprintf(text, "%d", val);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(text, // 0x0049bf8c
                    SlotRects[idx][2] - 0xd,
                    SlotRects[idx][3] - 9,
                    0xa, g_FontArial10, 1);   // 0x0063d3a8
            }
        }
    }

    if (g_pEQMain->MerchantOpen != 0 && g_pEQMain->SelectedItem != 0) {
        for (i = 0; i < (short)(unsigned short)Container->Capacity; i++) {
            int cursor = (int)*g_pEQMain->SelectedItem;
            if (cursor != 0 && cursor == (int)Container->items[i]) {
                if (FrameFlip == 0)
                    BlinkToggle ^= 1;
                if (BlinkToggle != 0)
                    SetRect(&srcRect, 0x167, 0x8a, 0x196, 0xb9); // 0x005e32b0
                else
                    SetRect(&srcRect, 0x167, 0xb9, 0x196, 0xe8); // 0x005e32b0
                SetRect(&destRect, // 0x005e32b0
                    SlotRects[i][0],
                    SlotRects[i][1],
                    0x280, 0x1e0);
                drawPartial(g_pMain9->OverlayHandle, (int)(&srcRect), (int)(&destRect), 0); // 0x0046a173
            }
        }
    }

    short textWidth = 0;
    short len = strlen(Container->Name);  // 0x005c69d0
    if (len > 0) {
        char* p = Container->Name;
        int n = len;
        do {
            if (*p > 0)
                textWidth += *(short*)(g_0x00809448 + *p * 4);
            p++;
            n--;
        } while (n != 0);
    }
    g_pTextO->WriteTextHD(Container->Name, // 0x0049bf8c
        DestRect[0] - (short)(textWidth / 2) + 0x3b,
        DestRect[1] + 7, 0xa, g_FontArial12, 1);   // 0x0063d3ac
}

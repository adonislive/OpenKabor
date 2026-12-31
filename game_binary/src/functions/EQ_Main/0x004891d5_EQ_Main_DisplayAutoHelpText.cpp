#include "EQ_Main2.h"
#include <string.h>  // strlen (the real C runtime header)
extern int g_0x0063d3b4; // FontArial15
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x004891d5 EQ_Main_DisplayAutoHelpText
// __stdcall, RET 0x10, 4 params

#include "EQ_TextO.h"
#include "EQ_Main.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
struct RECT_t { int left; int top; int right; int bottom; };

struct EQ_Image_t {
    int texture;        // +0x00
    RECT_t srcRect;     // +0x04
};


struct GlyphSize { short width; short pad; };

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_t* lprc, int xLeft, int yTop, int xRight, int yBottom);

extern "C" EQ_Image_t* g_0x00795584;
extern "C" GlyphSize* g_0x00809450;


void EQ_Main::DisplayAutoHelpText(short xPosition, short yPosition, char* tooltipText, int textColor)   // 0x004891d5
{
    int xRight = g_mouse_screen_res_x;
    int yBottom = g_mouse_screen_res_y;
    short textWidth = 0;
    short textLength = (short)strlen(tooltipText);  // 0x005c69d0
    if (textLength > 0) {
        int remaining = textLength;
        char* p = tooltipText;
        do {
            if (*p > 0)
                textWidth += g_0x00809450[*p].width;
            p++;
            remaining--;
        } while (remaining != 0);
    }
    int textWidthInTiles = textWidth / 8;
    if ((short)textWidthInTiles < 0)
        textWidthInTiles = 0;
    if (xPosition + 0x10 + (short)textWidthInTiles * 8 > xRight - 10)
        xPosition = (short)(xRight - textWidthInTiles * 8 - 0x1a);
    if (xPosition < 0)
        xPosition = 0;
    if (yPosition + 0x10 > yBottom - 10)
        yPosition = (short)(yBottom - 0x1a);

    RECT_t drawRect;
    g_0x00795584->texture = g_pMain2->OverlayHandle;
    SetRect(&g_0x00795584->srcRect, 0xc6, 0, 0xce, 0x10);

    int yTop = yPosition;
    int xLeft = xPosition;
    SetRect(&drawRect, xLeft, yTop, xRight, yBottom);
    ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)(&drawRect)), 1);
    SetRect(&g_0x00795584->srcRect, 0xc6, 0x10, 0xce, 0x20);
    if ((short)textWidthInTiles > 0) {
        int tooltipX = xLeft + 8;
        int tileCounter = (short)textWidthInTiles;
        do {
            SetRect(&drawRect, tooltipX, yTop, xRight, yBottom);
            ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)(&drawRect)), 1);
            tooltipX += 8;
        } while (--tileCounter != 0);
    }
    SetRect(&g_0x00795584->srcRect, 0xc6, 0x20, 0xce, 0x30);
    SetRect(&drawRect, (short)(xPosition + textWidthInTiles * 8 + 8), yTop, xRight, yBottom);
    ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)(&drawRect)), 1);
    g_pTextO->WriteTextHD(tooltipText, xLeft + 5, yTop - 1, textColor, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
}

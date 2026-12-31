#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
extern int g_0x0063af30;   // best guess: null_00000000h_0063af30
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int); // 0x005e32b0 SetRect
extern "C" __declspec(dllimport) unsigned int __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned int, const char*); // 0x005e3218 GetPrivateProfileStringA
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" unsigned char g_0x008092d8;

#include "EQ_Overlay.h"

#pragma optimize("a", on)

#include "EQ_Bag.h"
#include "EQMisc.h"   // g_bNewUI
extern int g_0x0063aeb4;   // 0x0063aeb4

// 0x0043d433 EQ_Bag_EQ_Bag
EQ_Bag::EQ_Bag(int)
{
    PressedButton = -1;
    BagIndex = -1;
    Active = 0;
    MouseDown = 0;
    TradeMyBag = 0;
    TradeTargetBag = 0;
    BankBag = 0;
    Width = 0;
    Height = 0;
    IsMoving = 0;
    Unknown0AC = 0;
    NeedsRedraw = 0;
    Container = 0;
    Buttons = 0;
    SetRect(DestRect, 0, 0, 0xc2, 0x8f); // 0x005e32b0
    SetRect(SourceRect, 0, 0, 0xc2, 0x8f); // 0x005e32b0
    strcpy(ResourceFile, "Overlays.t3d");   // 0x005fea70
    strcpy(BitmapFile, "Bag.bmp");   // 0x005feaa8
    if (!g_bNewUI)
        load(1, 0);
    if (g_0x0063af30 == 0) {
        g_0x0063af30 = 1;
        char buf[32];
        char retbuf[32];
        int i = 0;
        int* arr = &g_0x0063aeb4;   // 0x0063aeb4
        do {
            sprintf(buf, "Bag_%d_X", i);  // 0x005c5f6c; 0x005fea8c
            GetPrivateProfileStringA("BagPositions", buf, "*NULL*", retbuf, 0x20, ".\\eqclient.ini"); // 0x005e3218; 0x005fb6d8, 0x005fbec0; 0x005fea98
            int posX;
            if (retbuf[0] == '*')
                posX = 0x118;
            else
                posX = atoi(retbuf);  // 0x005c67f6
            sprintf(buf, "Bag_%d_Y", i);  // 0x005c5f6c; 0x005fea80
            GetPrivateProfileStringA("BagPositions", buf, "*NULL*", retbuf, 0x20, ".\\eqclient.ini"); // 0x005e3218; 0x005fb6d8, 0x005fbec0; 0x005fea98
            int posY;
            if (retbuf[0] == '*')
                posY = 10;
            else
                posY = atoi(retbuf);  // 0x005c67f6
            i++;
            arr[-1] = posX;
            arr[0] = posY;
            arr += 2;
        } while ((int)arr < (int)(&g_0x0063aeb4 + 32));   // 0x0063af34
    }
}

#pragma optimize("", on)

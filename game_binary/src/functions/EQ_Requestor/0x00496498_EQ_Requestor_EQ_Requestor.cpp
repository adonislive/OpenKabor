#include "EQ_Main10.h"
#include <string.h>  // strcpy (the real C runtime header)
extern "C" char g_0x0062ffe0[]; // EmptyStringValue
extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int); // 0x005e32b0 &SetRect import
extern "C" unsigned char g_0x008092d8; // is_new_ui

// 0x00496498 EQ_Requestor_EQ_Requestor
#include "EQ_Overlay.h"

#include "EQ_Requestor.h"
#include "EQMisc.h"   // g_bNewUI

// 0x00496498
EQ_Requestor::EQ_Requestor()
{
    GmTargetLevel = 1.0f;
    Active = 0;
    GuildWarData = 0;
    Buttons = 0;
    NeedsFullRedraw = 0;
    GmTargetId = 0;
    GmBuffLevel = 1;
    TargetName[0] = 0;
    KillerName[0] = 0;
    Surname[0] = 0;
    GuildRank = 0;
    GuildId = 0;
    strcpy(Message, g_0x0062ffe0);  // 0x005c63c0
    strcpy(RequesterName, g_0x0062ffe0);  // 0x005c63c0

    typedef int (__stdcall *SetRectFn)(int*, int, int, int, int);
    SetRectFn pSetRect = SetRect; // 0x005e32b0

    RequestType = 0;
    ExpireTime = 0;
    pSetRect(DestRect, 0, 0, 0x400, 0x300);
    pSetRect(SourceRect, 0, 0, 0x400, 0x300);
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, "optionscr1.bmp");  // 0x005c63c0; 0x00600eec
    if (!g_bNewUI) {
        load(1, g_pMain10->OverlayHandle);
    }
    GuildRank = (char)0xff;
    PressedButton = (short)0xffff;
    IgnoreBounds = 0;
    MouseDown = 0;
}

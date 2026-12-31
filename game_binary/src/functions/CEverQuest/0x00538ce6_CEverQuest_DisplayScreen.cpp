#include <string.h>  // strcpy, strlen, strcmp (the real C runtime header)
extern int g_0x0063d3bc; // FontArial20
extern int g_0x0079861c; // g_isZoneLoading
extern "C" int g_0x00799770;  // languageId
// 0x00538ce6 CEverQuest::DisplayScreen
// __thiscall member that doesn't use this, RET 4 cleans char* msg
// Uses __EH_prolog due to CXStr temporary destructor

#include "Interlocked.h"

#include "EQ_Main.h"
extern "C" int g_0x00809458;       // font glyph sizes ptr
extern "C" unsigned char g_0x008092d8;      // is_new_ui byte
#include "EQGfx_Dx8.h"   // t3dClearRenderToBlack

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "CXStr.h"

#include "EQ_TextO.h"


#include "StringTable.h"


struct CXRect_dsp {
    int left, top, right, bottom;
};




#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CDisplay.h"
#include "CXWndManager.h"
#include "CTextureFont.h"
#include "EQMisc.h"   // g_ScreenMode
void CEverQuest::DisplayScreen(char* msg)   // 0x00538ce6
{
    CXRect_dsp rect;
    char buf[256];

    if (!g_pDisplay->is_3dON()) { // 0x004a3ca8
        return;
    }

    if (g_pEQMain != 0) {
        g_pEQMain->ShowCharacterDoll = 0;
    }

    g_ScreenMode = 2;
    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f

    char* errMsg;
    if (strcmp(msg, (const char*)"Discon.bmp") == 0) {  // 0x005c6940; 0x00612ab0
        errMsg = g_pStringTable->getString(STR_YOU_HAVE_BEEN_DISCONNECTED, 0); // 0x007f9490; 0x00550efe
    } else {
        errMsg = g_pStringTable->getString(STR_THE_SERVER_IS_NOT_RESPONDING, 0); // 0x007f9490; 0x00550efe
    }
    strcpy(buf, errMsg);  // 0x005c63c0

    g_0x0079861c = 0;

    if (g_LocaleIndex == 0) {
        fdebug(buf);   // 0x00564b10
    }

    int yCenter = g_mouse_screen_res_y / 2 - 4;
    int len = strlen(buf);  // 0x005c69d0
    int i = 0;
    int textWidth = 0;

    if (len > 0) {
        do {
            char c = buf[i];
            if (c > 0) {
                if (g_0x00809458 != 0) {
                    textWidth += ((int*)g_0x00809458)[(int)c];
                } else {
                    textWidth += 8;
                }
            }
            i++;
        } while (i < len);
    }

    int xCenter = g_mouse_screen_res_x / 2 - textWidth / 2;

    t3dClearRenderToBlack(0);   // 0x007f98ac

    if (g_bNewUI != (char)0) {
        rect.bottom = 0;
        rect.right = 0;
        rect.left = 0;
        rect.top = 0;
        rect.right = g_pCXWndManager->ScreenWidth;   // 0x00809db4
        rect.bottom = g_pCXWndManager->ScreenHeight;   // 0x00809db4
        ((CTextureFont*)(g_pCXWndManager->GetFont(6)))->DrawWrappedText(   // 0x00809db4
            CXStr(buf), 0, 0, ((CXRect*)&rect)->Width(), *(CXRect*)&rect, -1, 0x30, 0);   // 0x004187e6
    } else {
        g_pTextO->WriteTextHD( // 0x0049bf8c
            buf, xCenter, yCenter, 0xa, g_FontArial20, 1);   // 0x0063d3bc
    }

    g_pDisplay->DDrawUpdateDisplay(); // 0x004ac9ed
    fdebug("\nend of DisplayScreen\n");   // 0x00564b10; 0x00612a98
}

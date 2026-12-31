#include <time.h>  // time (the real C runtime header)
#include <stdlib.h>  // srand (the real C runtime header)
extern unsigned char g_0x005ff784; // null_flag (byte)
extern int g_0x0063d3b0; // FontArial14
extern int g_0x007986ac; // g_screenResolutionMode
#include "EQ_LoadingS.h"
// 0x00452a3b EQ_LoadingS_draw
// thiscall member (this in ECX), no stack params. Loading screen draw.
// Frame model: aggregate pool bottom-up (verts, col, sz, off) = 88B at -0x70..-0x19,
// scalar pool from -4 down (this, tc, t10, count, t18, t1c) = 24B. Total 0x70.

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
extern "C" int g_0x00799770;             // languageId


#include "EQ_Overlay.h"
#include "CDisplay.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
struct V3 { float x, y, z; };

#include "EQGfx_Dx8.h"   // t3dDeferQuad, t3dDeferLine






void EQ_LoadingS::draw()   // 0x00452a3b
{
    V3 v[4];
    ARGB col[4];
    V3 sz;
    V3 off;
    float t1c, t18;
    int count;
    float t10, tc;

    EQ_LoadingS* self = this;

    if (self->IsActive() == 0) // 0x0049cdab
        return;

    count = 2;
    do {
        off.x = 0.0f;
        off.y = 0.0f;
        sz.x = 0.0f;
        sz.y = 0.0f;
        if (g_bNewUI == 0) {
            if (g_0x007986ac == 1) {
                off.x = 80.0f;
                off.y = 60.0f;
                sz.x = 800.0f;
                sz.y = 600.0f;
            }
            if (g_0x007986ac == 2) {
                off.x = off.x + 192.0f;
                sz.x = 1024.0f;
                sz.y = 768.0f;
                off.y = off.y + 144.0f;
            }
            if (g_0x007986ac == 3) {
                off.x = off.x + 320.0f;
                sz.x = 1280.0f;
                sz.y = 1024.0f;
                off.y = off.y + 272.0f;
            }
            if (g_0x007986ac == 4) {
                off.x = off.x + 480.0f;
                sz.x = 1600.0f;
                sz.y = 1200.0f;
                off.y = off.y + 360.0f;
            }
        } else if (g_viewport_right > 0x280) {
            off.x = (float)((g_mouse_screen_res_x - 0x280) / 2);
            off.y = (float)((g_mouse_screen_res_y - 0x1e0) / 2);
            sz.x = (float)g_mouse_screen_res_x;
            sz.y = (float)g_mouse_screen_res_y;
        }
        if (g_0x005ff784 != 0) {
            srand(time(0));  // 0x005c664d; 0x005c71b3
            col[0].a = 0xff;
            col[0].b = 0;
            col[0].g = 0;
            col[0].r = 0;
            v[3].x = 0.0f;
            v[1].y = 0.0f;
            v[0].y = 0.0f;
            v[0].x = 0.0f;
            v[2].x = sz.x;
            v[1].x = sz.x;
            v[3].y = sz.y;
            v[2].y = sz.y;
            v[3].z = 1.0f;
            v[2].z = 1.0f;
            v[1].z = 1.0f;
            v[0].z = 1.0f;
            t3dDeferQuad(&v[0].x, col[0]);   // 0x007f98f4
        }
        self->EQ_Overlay::draw(1); // 0x0046a0cc
        if (self->Progress > 0 && self->Progress <= 0x64) {
            v[0].z = 0.0f;
            v[1].z = 0.0f;
            v[2].z = 0.0f;
            v[3].z = 0.0f;
            col[3].a = 0xff;
            col[0].a = 0xff;
            col[1].a = 0xff;
            col[2].a = 0xff;
            col[3].r = 0xc8;
            col[3].g = 0xc8;
            col[3].b = 0;
            tc = off.x + 179.0f;
            v[0].x = tc;
            col[0].r = 0x32;
            col[0].g = 0x32;
            col[0].b = 0xc8;
            t1c = off.y + 465.0f;
            v[0].y = t1c;
            col[1].r = 0;
            col[1].g = 0;
            col[1].b = 0;
            col[2].r = 0x64;
            col[2].g = 0x64;
            col[2].b = 0;
            t10 = off.x + 471.0f;
            v[1].x = t10;
            v[1].y = t1c;
            t3dDeferLine(&v[0].x, col[3]);   // 0x007f98ec

            v[1].x = tc;
            t18 = off.y + 479.0f;
            v[1].y = t18;
            t3dDeferLine(&v[0].x, col[3]);   // 0x007f98ec

            v[2].x = t10;
            v[2].y = t18;
            v[3].y = t18;
            v[3].x = tc;
            t3dDeferLine(&v[2].x, col[2]);   // 0x007f98ec

            v[3].x = t10;
            v[3].y = t1c;
            t3dDeferLine(&v[2].x, col[2]);   // 0x007f98ec

            v[0].x = off.x + 180.0f;
            v[0].y = off.y + 466.0f;
            v[1].x = (float)(self->Progress * 0x122) * 0.01f + off.x + 180.0f;
            v[1].y = off.y + 466.0f;
            v[2].x = (float)(self->Progress * 0x122) * 0.01f + off.x + 180.0f;
            v[2].y = off.y + 478.0f;
            v[3].x = off.x + 180.0f;
            v[3].y = off.y + 478.0f;
            t3dDeferQuad(&v[0].x, col[0]);   // 0x007f98f4

            col[0].b = 100;
            t3dDeferLine(&v[1].x, col[0]);   // 0x007f98ec

            v[0].x = v[1].x;
            v[3].x = v[1].x;
            v[1].x = off.x + 470.0f;
            v[2].x = v[1].x;
            t3dDeferQuad(&v[0].x, col[1]);   // 0x007f98f4
        }
        if (g_LocaleIndex == 0) {
            self->WriteTextHD(self->ProgressText, 0xd2, 0x1d1, 0xf, g_FontArial14); // 0x0063d3b0; 0x00452de9
        }
        if (g_pDisplay != 0) {
            g_pDisplay->DDrawUpdateDisplay(); // 0x004ac9ed
        }
        count = count - 1;
    } while (count != 0);
    g_0x005ff784 = 0;
    self->Unknown080 = 1;
}

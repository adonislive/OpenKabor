#include "CXWnd.h"
#include "CGaugeWnd.h"
#include "CTextureAnimation.h"
// 0x005c2080 CGaugeWnd::Draw (Mac, MMOBUGS EQClasses.h:1960 and eqgame.h:518 CGaugeWnd__Draw 0x5C2080): reads the gauge's value and
// text (GetGaugeValueFromEQ 0x0043600d), moves the shown value toward it over time (GetTickCount, import 0x005e3118), draws the end caps,
// background, fill (CalcFillRect 0x005c1f70), lines and lines fill (CalcLinesFillRect 0x005c1ff0) in the client rect, then the text
// (CTextureFont::DrawWrappedText 0x005a4a30); returns 0, or -1 when a texture fails to draw (TRACE_MESSAGE 0x005a8e00, GaugeWnd.cpp)
// Source shape: the -2 / <-9 fill intersections clamp the top in goto form; each end cap has its own block-scoped scratch rect;
// returnValue = 0 is written in both arms of the text's if / else

extern "C" char g_0x0062ffe0[];   // EmptyStringValue / TRACE filename


void __cdecl TRACE_MESSAGE(const char*, ...);  // 0x005a8e00; TRACE_MESSAGE
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);                  // 0x005e3118 GetTickCount (import ptr)
extern "C" int  __cdecl GetGaugeValueFromEQ(int eqType, void* outStr);  // 0x0043600d (Zeal: fn_GetGaugeLabelFromGame)

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

// Source shape: abs as a plain expression; each width / height of a texture is read through its own CXSize copy (SizeOf); bar
// scoped to the -2 block only

// Left on purpose (measured): the stand-in for CXRect's out-of-line CXRect(int, int, int, int) 0x0057a810 (defined in
// CXRect/0x0057a810_CXRect_CXRect.cpp; CListWnd's and CTabWnd's draw functions use it too); CXRect.h's inline one here builds 0 of 4
struct CRect_0x0057a810 {
    int left, top, right, bottom;
    CRect_0x0057a810(int l, int t, int r, int b);              // 0x0057a810 -- out-of-line ctor
};

#include "CXStr.h"

#include "CXSize.h"

__forceinline CXSize SizeOf(CTextureAnimation* a) { return a->Size; }   // left on purpose: each read is its own copy, as eqgame reads it (so does CTabWnd::DrawTab 0x00593f80)



// Left on purpose (measured): a rect with no constructor, filled field by field; CXRect itself for these rects (its
// default constructor zeroes the four fields) builds 0 of 4
struct CXRect_gw {
    int left, top, right, bottom;
    operator CXRect&() { return *(CXRect*)this; }
};
#pragma optimize("t", on)
#include "CTextureFont.h"
int CGaugeWnd::Draw()   // 0x005c2080
{
    int returnValue = -1;


    CXRect client = GetClientRect();   // slot 54
    CXRect clip = GetClientClipRect(); // 0x00574c10

    CXRect_gw rcDraw;

    int nt = GaugeOffsetY + client.top;
    int nl = GaugeOffsetX + client.left;
    rcDraw.left   = nl;
    rcDraw.top    = nt;
    rcDraw.right  = client.right;
    rcDraw.bottom = client.bottom;

    CXStr gaugeText(g_0x0062ffe0);
    int currentGaugeValue = GetGaugeValueFromEQ(EQType, &gaugeText);   // 0x0043600d
    float targetGaugeValue = (float)currentGaugeValue;
    float interpolatedValue = targetGaugeValue;

    float elapsed = (float)(int)((unsigned int)GetTickCount() - LastUpdateTime); // 0x005e3118
    CTextureAnimation* a;
    {
    if ((float)abs(currentGaugeValue - (int)LastValue) > elapsed && gaugeText.Compare(GaugeText, 0) == 0) {   // CXStr::Compare 0x00576380
        if (targetGaugeValue <= LastValue) elapsed = -elapsed;
        interpolatedValue = elapsed + LastValue;
    }

    if (EQType == 7 || EQType == 8 || EQType == 9 || EQType == 10)
        interpolatedValue = targetGaugeValue;

    if (currentGaugeValue == -1) goto done;

        a = GaugeTemplate.EndCapLeft;     // 0x148
        if (a) {

            CXRect_gw scratch = rcDraw;
            int nr = rcDraw.left + SizeOf(a).cx;
            scratch.right  = nr;
            scratch.bottom = SizeOf(a).cy + scratch.top;
            rcDraw.left = nr;
            int dr = a->Draw(scratch, clip, 0xffffffff, 0xff000000);
            if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0x9e); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
        }

        a = GaugeTemplate.Background;             // 0x138
        if (a) {
            rcDraw.right = SizeOf(a).cx + rcDraw.left;
            rcDraw.bottom = SizeOf(a).cy + rcDraw.top;
            int dr = a->Draw(rcDraw, clip, 0xffffffff, 0xff000000);
            if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0xa8); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
        }

        a = GaugeTemplate.EndCapRight;    // 0x14c
        if (a) {

            CXRect_gw scratch = rcDraw;
            scratch.left   = rcDraw.right;
            scratch.right  = rcDraw.right + SizeOf(a).cx;
            scratch.bottom = SizeOf(a).cy + scratch.top;
            int dr = a->Draw(scratch, clip, 0xffffffff, 0xff000000);
            if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0xb6); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
        }

        if (currentGaugeValue == -2) {
            a = GaugeTemplate.Fill;       // 0x13c
            if (a) {
                CXRect_gw bar;
                CXRect_gw rc;
                CalcFillRect((int*)&bar, (int*)&rcDraw, 1000); // 0x005c1f70
                rc.left = -1; rc.top = -1; rc.right = -1; rc.bottom = -1;
                if (bar.right >= clip.left && bar.left <= clip.right &&
                    bar.top <= clip.bottom && bar.bottom >= clip.top) {
                    rc.left   = bar.left   > clip.left   ? bar.left   : clip.left;
                    rc.top = bar.top;
                    if (bar.top > clip.top) goto Lt2_m2;
                    rc.top = clip.top;
                    Lt2_m2:
                    rc.right  = bar.right  < clip.right  ? bar.right  : clip.right;
                    rc.bottom = bar.bottom < clip.bottom ? bar.bottom : clip.bottom;
                }
                int dr = a->Draw(rcDraw, rc, 0xff800000, 0xff000000);
                if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0xc3); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
            }
            a = GaugeTemplate.Lines;      // 0x140
            if (a) {
                int dr = a->Draw(rcDraw, clip, 0xffffffff, 0xff000000);
                if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0xcc); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
            }
            goto afterChain;
        }
        if (currentGaugeValue < -9) {
            int barWidth = (int)((11.0f - interpolatedValue * -0.1f) * 100.0f);   // 0x005e5364, 0x005e853c
            if (barWidth > 0) {
                a = GaugeTemplate.Fill;   // 0x13c
                if (a) {
                    CXRect_gw dst;                    CXRect_gw res;
                    CalcFillRect((int*)&dst, (int*)&rcDraw, barWidth); // 0x005c1f70
                    res.left = -1; res.top = -1; res.right = -1; res.bottom = -1;
                    if (dst.right >= clip.left && dst.left <= clip.right &&
                        dst.top <= clip.bottom && dst.bottom >= clip.top) {
                        res.left   = dst.left   > clip.left   ? dst.left   : clip.left;
                        res.top = dst.top;
                        if (dst.top > clip.top) goto Lt2_lt9;
                        res.top = clip.top;
                        Lt2_lt9:
                        res.right  = dst.right  < clip.right  ? dst.right  : clip.right;
                        res.bottom = dst.bottom < clip.bottom ? dst.bottom : clip.bottom;
                    }
                    int dr = a->Draw(rcDraw, res, 0xff800080, 0xff000000);
                    if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0xde); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
                }
                a = GaugeTemplate.Lines;  // 0x140
                if (a) {
                    int dr = a->Draw(rcDraw, clip, 0xffffffff, 0xff000000);
                    if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0xe7); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
                }
                if (DrawLinesFill == 1) {
                    a = GaugeTemplate.LinesFill;  // 0x144
                    if (a) {
                        CXRect_gw dst;                        CXRect_gw res;
                        CalcLinesFillRect((int*)&dst, (int*)&rcDraw, barWidth); // 0x005c1ff0
                        res.left = -1; res.top = -1; res.right = -1; res.bottom = -1;
                        if (dst.right >= clip.left && dst.left <= clip.right &&
                            dst.top <= clip.bottom && dst.bottom >= clip.top) {
                            res.left   = dst.left; if (res.left <= clip.left) res.left = clip.left;
                            res.top    = dst.top    > clip.top    ? dst.top    : clip.top;
                            res.right  = dst.right  < clip.right  ? dst.right  : clip.right;
                            res.bottom = dst.bottom < clip.bottom ? dst.bottom : clip.bottom;
                        }
                        int dr = a->Draw(rcDraw, res, 0xffc0c0c0, 0xff000000);
                        if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0xf4); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
                    }
                }
            }
            goto afterChain;
        }
        }
        if (currentGaugeValue > 0) {
            a = GaugeTemplate.Fill;       // 0x13c
            if (a) {
                CXRect_gw dst;                CXRect_gw res;
                CalcFillRect((int*)&dst, (int*)&rcDraw, (int)interpolatedValue); // 0x005c1f70
                res.left = -1; res.top = -1; res.right = -1; res.bottom = -1;
                if (dst.right >= clip.left && dst.left <= clip.right &&
                    dst.top <= clip.bottom && dst.bottom >= clip.top) {
                    res.left   = dst.left   > clip.left   ? dst.left   : clip.left;
                    res.top    = dst.top    > clip.top    ? dst.top    : clip.top;
                    res.right  = dst.right  < clip.right  ? dst.right  : clip.right;
                    res.bottom = dst.bottom < clip.bottom ? dst.bottom : clip.bottom;
                }
                int dr = a->Draw(rcDraw, res, (unsigned int)FillTint, 0xff000000);
                if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0x101); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
            }
            a = GaugeTemplate.Lines;      // 0x140
            if (a) {
                int dr = a->Draw(rcDraw, clip, 0xffffffff, 0xff000000);
                if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0x10a); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
            }
            if (DrawLinesFill == 1) {
                a = GaugeTemplate.LinesFill;  // 0x144
                if (a) {
                    CXRect_gw* pd;
                    goto Lcalc;
                Lres:
                    {
                    CXRect c = clip;
                    CRect_0x0057a810 res(-1, -1, -1, -1);
                    if (pd->right >= c.left && pd->left <= c.right &&
                        pd->top <= c.bottom && pd->bottom >= c.top) {
                        res.left   = pd->left   > c.left   ? pd->left   : c.left;
                        res.top    = pd->top    > c.top    ? pd->top    : c.top;
                        res.right  = pd->right  < c.right  ? pd->right  : c.right;
                        res.bottom = pd->bottom < c.bottom ? pd->bottom : c.bottom;
                    }
                    int dr = a->Draw(rcDraw, *(CXRect*)&res, (unsigned int)LinesFillTint, 0xff000000);
                    if (dr < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\GaugeWnd.cpp", 0x117); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062c144
                    }
                    goto Ldone;
                Lcalc:
                    {
                    CXRect_gw dst; pd = &dst;
                    CalcLinesFillRect((int*)&dst, (int*)&rcDraw, (int)interpolatedValue); // 0x005c1ff0
                    goto Lres;
                    }
                Ldone: ;
                }
            }
        }


afterChain:
        if (gaugeText.GetLength() == 0)
            gaugeText = Text;
        if (gaugeText.GetLength() != 0) {
            CXRect_gw rcText;
            rcText.top    = TextOffsetY + client.top;
            rcText.left   = TextOffsetX + client.left;
            rcText.right  = client.right;
            rcText.bottom = client.bottom;
            FontPointer->DrawWrappedText(CXStr(gaugeText), *(CXRect*)&rcText, clip, TextColor, 1, 0);   // 0x005a4a30
            returnValue = 0;
        } else {
done:
            returnValue = 0;
        }

end:
    LastValue = interpolatedValue;
    GaugeText = gaugeText;
    LastUpdateTime = GetTickCount(); // 0x005e3118
    GaugeValue = currentGaugeValue;
    return returnValue;
}
#pragma optimize("", on)

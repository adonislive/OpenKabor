/* 0x10069b70 t3dDoFPSOverlay: writes the pictures per second and other numbers about the drawing in the upper left corner; the numbers are
   worked out anew every half second. Makes its font the first time. Gives 0, or -49858 when 32 fonts were made before its own
   (t3dCreateFont 0x1006af50). */
// COMPILE_FLAGS: /O2
#include <stdio.h>
#include "T3ddev.h"

/* as t3dDeferTextA (0x1006b1b0), but for UTF-8 */
#define DRAW_TEXT(text) \
    { \
        wchar_t* wide = new wchar_t[strlen(text) + 2]; \
\
        MultiByteToWideChar(CP_UTF8, 0, text, strlen(text), wide, strlen(text) * 2); \
        wide[strlen(text)] = 0; \
        t3dDeferTextW(wide, pFPSOverlay, &point, 0xFFDCDCDC, 0); \
        delete[] wide; \
    }

extern "C" int t3dDoFPSOverlay(T3D_RENDERCONTEXT* context)
{
    unsigned int elapsed;
    T3D_XYZ point;

    unFrameCounter++;
    elapsed = context->time - timeStart;
    if (!pFPSOverlay) {
        pFPSOverlay = t3dCreateFont("Ariel", 14, 0, 0);     /* so in the DLL: no font has this name, Windows gives another one for it */
        if (!pFPSOverlay)
            return 0xFFFF3D3E;
    }
    if (elapsed >= 500) {
        sprintf(szFrameRate, "fps: %3.2f txmem: %d swaps: %d, New Particles: %d", (float)unFrameCounter / (float)elapsed * 1000.0f,
                _t3dgGlobals.device.textureMemoryUsed, _t3dgGlobals.device.swaps, g_nParticlesRendered);
        sprintf(szCounter, "SW Polys: %lu, HInt: %d", context->polygonCount, HInt);
        sprintf(szCounter2, "TnL on?: %d, TnL off because card failed to initialize it?: %d", g_bUseTnL, g_bSoftwareTnL);
        if (g_iMemoryUsedForGlobalTextures == g_iMemoryUsedForZoneTextures) {      /* all are a zone's: then they count as global ones */
            g_iMemoryUsedForZoneTextures = 0;
            g_iNumberOfTexturesZone = 0;
        }
        sprintf(szTex, "rgns: %lu, gmtx: %lu, zmtx: %lu, umtz %lu", context->regionCount,
                g_iMemoryUsedForGlobalTextures - g_iMemoryUsedForZoneTextures, g_iMemoryUsedForZoneTextures, g_iMemoryUsedForUITextures);
        sprintf(szTex1, "gtc: %lu, ztc: %lu, utc: %lu", g_iNumberOfTexturesGlobal - g_iNumberOfTexturesZone, g_iNumberOfTexturesZone, g_iNumberOfTexturesUI);
        sprintf(szTex2, "DPVS Reg:%d Act:%d Vis:%d", t3dGetNumDPVSRegions(), t3dGetNumDPVSActors(), t3dGetNumDPVSObjectsVisible());
        sprintf(szTex3, "pclouds:%d (%d/%d) DLL Version: %s", g_iNumPClouds, g_iNumPCloudsRendered, g_iNumPCloudSprites, t3dGetDLLVersionString());
        sprintf(szPolyTable0, "               SW Tris   HW Tris");
        sprintf(szPolyTable1, "Opaque:  %6d      %6d", _t3dgGlobals.device.opaqueTriangles, g_iNumTnLtrianglesOpaque);
        sprintf(szPolyTable2, "Chroma:  %6d      %6d", _t3dgGlobals.device.chromaTriangles, g_iNumTnLtrianglesChroma);
        sprintf(szPolyTable3, "Alpha:     %6d      %6d", _t3dgGlobals.device.alphaTriangles, g_iNumTnLtrianglesAlpha);
        sprintf(szPolyTable4, "Flora:          %6d     %6d", 0, g_iNumTnLtrianglesFlora);
        sprintf(szPolyTable5, "TOTAL:   %6d      %6d",
                _t3dgGlobals.device.opaqueTriangles + _t3dgGlobals.device.chromaTriangles + _t3dgGlobals.device.alphaTriangles,
                g_iNumTnLtrianglesOpaque + g_iNumTnLtrianglesChroma + g_iNumTnLtrianglesAlpha + g_iNumTnLtrianglesFlora);
        unFrameCounter = 0;
        timeStart = context->time;
    }
    point.x = 4.0f;
    point.y = 0.0f;
    DRAW_TEXT(szFrameRate)
    point.y += 20.0f;
    DRAW_TEXT(szCounter)
    point.y += 20.0f;
    DRAW_TEXT(szCounter2)
    point.y += 20.0f;
    DRAW_TEXT(szTex)
    point.y += 20.0f;
    DRAW_TEXT(szTex1)
    point.y += 20.0f;
    DRAW_TEXT(szTex2)
    point.y += 20.0f;
    DRAW_TEXT(szTex3)
    point.y += 20.0f;
    DRAW_TEXT(szPolyTable0)
    point.y += 12.0f;
    DRAW_TEXT(szPolyTable1)
    point.y += 12.0f;
    DRAW_TEXT(szPolyTable2)
    point.y += 12.0f;
    DRAW_TEXT(szPolyTable3)
    point.y += 12.0f;
    DRAW_TEXT(szPolyTable4)
    point.y += 12.0f;
    DRAW_TEXT(szPolyTable5)
    return 0;
}

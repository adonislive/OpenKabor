/* 0x10075480 CCachedFont::Init: makes the drawing context, the font, the bitmap a character is drawn in, and the first texture. Gives 0,
   or -1 when one of the first three cannot be had or Windows refuses one of the settings. The DLL's own mistake: the constructor sets none of
   the handles, so after a -1 the destructor 0x10075080 gives Windows some that were never set. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "FontManager.h"

int CCachedFont::Init(LOGFONTA font, HDC dc)
{
    char name[0x100];
    BITMAPINFO info;
    int result = -1;

    GdiFlush();
    characterDC = CreateCompatibleDC(dc);
    if (characterDC != NULL) {
        GdiFlush();
        fontHandle = CreateFontIndirectA(&font);
        if (fontHandle != NULL) {
            GdiFlush();
            if (SetMapMode(characterDC, MM_TEXT) && SetBkColor(characterDC, 0) != CLR_INVALID
                    && SetTextColor(characterDC, 0xffffff) != CLR_INVALID && SetTextAlign(characterDC, TA_LEFT) != GDI_ERROR) {
                GdiFlush();
                oldFont = SelectObject(characterDC, fontHandle);
                if (oldFont != NULL) {
                    GdiFlush();
                    if (GetTextFaceA(characterDC, sizeof(name), name) && GetTextMetricsA(characterDC, &metrics)) {
                        charHeight = metrics.tmHeight;
                        maxCharWidth = metrics.tmMaxCharWidth;
                        faceName = name;
                        memset(&info.bmiHeader, 0, sizeof(BITMAPINFOHEADER));
                        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                        info.bmiHeader.biWidth = maxCharWidth;
                        info.bmiHeader.biHeight = -charHeight;
                        info.bmiHeader.biPlanes = 1;
                        info.bmiHeader.biCompression = BI_RGB;
                        info.bmiHeader.biBitCount = 32;
                        GdiFlush();
                        bitmap = CreateDIBSection(characterDC, &info, DIB_RGB_COLORS, (void**)&bitmapBits, NULL, 0);
                        if (bitmap != NULL && bitmapBits != NULL) {
                            GdiFlush();
                            oldBitmap = SelectObject(characterDC, bitmap);
                            if (oldBitmap != NULL) {
                                CreateTexture(textureSize);
                                result = 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

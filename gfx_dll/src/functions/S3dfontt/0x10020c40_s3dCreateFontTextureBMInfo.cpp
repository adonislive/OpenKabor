/* 0x10020c40 s3dCreateFontTextureBMInfo (named as in the Mac and PPC clients, createFontTextureAtlas here before): draws the font's characters
   in the Windows font `name`, extra bold and `height` pixels high, into a bitmap and copies that into a texture 256 pixels wide, as the
   DirectX SDK's CD3DFont does. It fills the font's lists: the widths in pixels, the corners from 0 to 1 in the texture. Gives 0, or
   -49858 when Windows gives no drawing context, font or character widths (GetCharABCWidths has them only for a TrueType font) or doesn't
   draw a character, or when the texture can't be made or locked.
   The DLL's own mistakes (eqgame makes only one font texture, Arial, 20 pixels, 0 to 0x80, and draws its text with the font manager, so there
   one sees none of them):
   - the character lastChar is left out; one above 127 would come out wrong, because it is read as UTF-8;
   - a `name` of more than 31 characters runs over the end of lfFaceName, which is not tested;
   - the pixels are written with 4 bits for alpha and for each color, but the texture has 1 and 5 (D3DFMT_A1R5G5B5): soft edges lose red;
   - the rows are written one right behind the other, whatever the texture's pitch is;
   - a second font texture with the same `name` gets the first one's texture, whatever its height, and draws over it or behind its end;
   - the string made for each character is never deleted; when TextOutW fails, the bitmap stays, and when the lock fails, the drawing context too. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" {
T3D_tagBMINFO** __cdecl t3dDefineBMInfoWithTextureSurface(T3D_WORLD* world, const char* tag, unsigned int width, unsigned int height);   /* 0x1000f820 */
int __cdecl t3dLockBMInfoSurface(T3D_tagBMINFO* info, D3DLOCKED_RECT* locked);           /* 0x10010d20 */
int __cdecl t3dUnlockBMInfoSurface(T3D_tagBMINFO* info);                                 /* 0x10010d50 */
}

int s3dCreateFontTextureBMInfo(T3D_WORLD* world, S3D_FONTTEXTURE* font, const char* name, int height)   /* 0x10020c40 */
{
    unsigned int count = font->lastChar - font->firstChar + 1;
    HDC dc;
    HFONT windowsFont;
    LOGFONTA logFont;
    ABC* widths;
    ABC* width;
    T3D_UV* upper;
    T3D_UV* lower;
    int* out;
    unsigned int x, y, c, size, bottom;
    T3D_tagBMINFO* info;
    char tag[256];
    float u, v;
    unsigned int row, column;
    char text[2];
    RECT rect;

    dc = CreateCompatibleDC(NULL);
    if (!dc)
        goto failed;
    memset(&logFont, 0, sizeof(logFont));
    logFont.lfHeight = height;
    logFont.lfWeight = FW_EXTRABOLD;
    logFont.lfQuality = PROOF_QUALITY;
    strcpy(logFont.lfFaceName, name);
    windowsFont = CreateFontIndirectA(&logFont);
    if (!windowsFont) {
        DeleteDC(dc);
        goto failed;
    }
    if (!SelectObject(dc, windowsFont)) {
        DeleteDC(dc);
        DeleteObject(windowsFont);
        return -49858;
    }
    width = (ABC*)t3dAllocateMemory(count * sizeof(ABC));
    widths = width;
    if (!width) {
        DeleteObject(windowsFont);
        DeleteDC(dc);
        return -49858;
    }
    if (!GetCharABCWidthsA(dc, font->firstChar, font->lastChar, width)) {
        t3dFreeMemory(width);
        DeleteObject(windowsFont);
        DeleteDC(dc);
        return -49858;
    }
    x = 256;
    upper = font->upperLeft;
    y = 0;
    lower = font->lowerRight;
    out = font->charWidths;
    for (c = font->firstChar; c < font->lastChar; c++) {
        unsigned int w = width->abcA + width->abcB + width->abcC + 2;

        x += w;
        if (x > 256) {
            y += height + 2;
            x = w + 2;
        }
        upper->u = (float)(x - w);
        bottom = y - 2;
        upper->v = (float)(bottom - height);
        lower->u = (float)(x - 2);
        lower->v = (float)bottom;
        *out = w - 2;
        out++;
        upper++;
        lower++;
        width++;
    }
    size = 1;
    y++;
    while (y) {
        y >>= 1;
        size <<= 1;
    }
    strcpy(tag, name);
    strcat(tag, "_FT");
    font->bitmap = t3dDefineBMInfoWithTextureSurface(world, tag, 256, size);
    if (!font->bitmap) {
        t3dFreeMemory(widths);
        DeleteObject(windowsFont);
        DeleteDC(dc);
        goto failed;
    }
    info = *font->bitmap;
    DeleteDC(dc);
    {
        unsigned long* bits;
        BITMAPINFO bmi;
        HBITMAP bitmap;
        HBRUSH brush;
        D3DLOCKED_RECT locked;
        unsigned short* to;

        memset(&bmi.bmiHeader, 0, sizeof(BITMAPINFOHEADER));
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = 256;
        bmi.bmiHeader.biHeight = -(int)size;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biCompression = BI_RGB;
        bmi.bmiHeader.biBitCount = 32;
        dc = CreateCompatibleDC(NULL);
        bitmap = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, (void**)&bits, NULL, 0);
        SetMapMode(dc, MM_TEXT);
        SelectObject(dc, bitmap);
        SelectObject(dc, windowsFont);
        text[1] = 0;
        upper = font->upperLeft;
        SetTextColor(dc, RGB(255, 255, 255));
        SetBkMode(dc, OPAQUE);
        SetBkColor(dc, 0);
        brush = CreateSolidBrush(0);
        SelectObject(dc, brush);
        rect.left = 0;
        rect.top = 0;
        rect.right = info->width;
        rect.bottom = info->height;
        FillRect(dc, &rect, brush);
        DeleteObject(brush);
        for (c = font->firstChar; c < font->lastChar; c++) {
            wchar_t* unicode;

            text[0] = (char)c;
            unicode = new wchar_t[strlen(text) + 2];
            MultiByteToWideChar(CP_UTF8, 0, text, strlen(text), unicode, 4);
            if (!TextOutW(dc, (int)upper->u, (int)upper->v, unicode, 1)) {
                DeleteObject(dc);
                t3dFreeMemory(widths);
                DeleteObject(windowsFont);
                return -49858;
            }
            upper++;
        }
        if (t3dLockBMInfoSurface(info, &locked)) {
            t3dFreeMemory(widths);
            DeleteObject(windowsFont);
            return -49858;
        }
        to = (unsigned short*)locked.pBits;
        for (row = 0; row < size; row++) {
            for (column = 0; column < 256; column++) {
                unsigned char alpha = (unsigned char)((bits[256 * row + column] & 0xff) >> 4);

                if (alpha > 0)
                    *to++ = 0x0fff | (alpha << 12);
                else
                    *to++ = 0;
            }
        }
        t3dUnlockBMInfoSurface(info);
        DeleteObject(bitmap);
        DeleteDC(dc);
    }
    DeleteObject(windowsFont);
    upper = font->upperLeft;
    lower = font->lowerRight;
    v = 1.0f / (float)info->height;
    u = 1.0f / (float)info->width;
    for (c = font->firstChar; c < font->lastChar; c++) {
        upper->u *= u;
        upper->v *= v;
        lower->u *= u;
        lower->v *= v;
        upper++;
        lower++;
    }
    t3dFreeMemory(widths);
    return 0;

failed:
    return -49858;
}

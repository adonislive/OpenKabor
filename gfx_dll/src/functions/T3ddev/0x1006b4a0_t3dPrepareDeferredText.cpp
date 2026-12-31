/* 0x1006b4a0 _t3dPrepareDeferredText: writes the texts that wait onto their overlays, in white. An overlay's texts are drawn on a bitmap first,
   which is then copied over the whole overlay: what was on it is gone, and what is black becomes transparent. The bitmap is made the first
   time, as large as the screen is then, by t3dStartupDeferredPipeline, which has no copy of its own. The DLL's own mistake: nothing tests
   whether an overlay is larger than the bitmap; for such a one it reads and writes behind the bitmap's end. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

static __inline void t3dStartupDeferredPipeline(void)
{
    scratchDC = CreateCompatibleDC(NULL);
    memset(&bmi, 0, sizeof(bmi));
    bmi.biSize = sizeof(bmi);
    bmi.biWidth = _t3dgGlobals.device.width;
    bmi.biHeight = -(int)_t3dgGlobals.device.height;
    bmi.biPlanes = 1;
    bmi.biCompression = BI_RGB;
    bmi.biBitCount = 32;
    scratchBitmap = CreateDIBSection(scratchDC, (BITMAPINFO*)&bmi, DIB_RGB_COLORS, (void**)&pBitmapBits, NULL, 0);
    SelectObject(scratchDC, scratchBitmap);
    SetMapMode(scratchDC, MM_TEXT);
    SetTextColor(scratchDC, 0xFFFFFF);
    SetBkColor(scratchDC, 0);
    SetBkMode(scratchDC, TRANSPARENT);
    SetTextAlign(scratchDC, 0);
}

extern "C" void _t3dPrepareDeferredText(void)
{
    T3DDeferredText* current = s_firstDeferredOverlay;

    if (!scratchBitmap)
        t3dStartupDeferredPipeline();
    while (current) {
        T3DDeferredText* done;

        SelectObject(scratchDC, current->font->hFont);
        SetTextAlign(scratchDC, current->flags);
        TextOutW(scratchDC, (int)current->point.x, (int)current->point.y, current->text, current->length);
        if (!current->next || current->overlay != current->next->overlay) {
            D3DSURFACE_DESC description;
            D3DLOCKED_RECT locked;
            unsigned int* from;
            unsigned char* to;
            int x, y;

            current->overlay->texture->GetLevelDesc(0, &description);
            from = pBitmapBits;
            current->overlay->texture->LockRect(0, &locked, NULL, 0);
            to = (unsigned char*)locked.pBits;
            for (y = 0; y != current->overlay->height; y++) {
                for (x = 0; x != current->overlay->width; x++) {
                    unsigned short color = (unsigned short)((((*from >> 19) & 0x1F) << 10) | (((*from >> 11) & 0x1F) << 5) | ((*from >> 3) & 0x1F));

                    if (color == 0)
                        ((unsigned short*)(to + y * locked.Pitch))[x] = 0;
                    else
                        ((unsigned short*)(to + y * locked.Pitch))[x] = color | 0x8000;
                    *from = 0xFF000000;
                    from++;
                }
                from += bmi.biWidth - x;
            }
            current->overlay->texture->UnlockRect(0);
        }
        done = current;
        current = current->next;
        done->next = NULL;
    }
    s_firstDeferredOverlay = NULL;
    s_iNumDeferredOverlays = 0;
}

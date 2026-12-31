/* 0x1006ad00 t3dOverlayClear: fills an overlay's texture with one color (a COLORREF: red is its lowest byte). In a texture that can be transparent,
   full red and blue without green makes it so; every other color covers what is behind it. The DLL's own mistake: for a format other than
   the five here the color is chance (value is never set). t3dOverlayCreate 0x1006a520 makes none of those. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dOverlayClear(T3D_OVERLAY* overlay, COLORREF color)
{
    D3DSURFACE_DESC description;
    void* bits;
    int pitch;

    if (overlay->texture) {
        if (overlay->texture->GetLevelDesc(0, &description) == D3D_OK) {
            overlay_lock(overlay, &bits, &pitch);
            if (color == 0 && (description.Format == D3DFMT_R5G6B5 || description.Format == D3DFMT_X1R5G5B5 || description.Format == D3DFMT_X8R8G8B8)) {
                memset(bits, 0, overlay->height * pitch);
            } else {
                int pointsPerDword = 1;
                int dwords = pitch / sizeof(DWORD);
                DWORD* line = (DWORD*)bits;
                DWORD value;
                int width, x;
                UINT y;

                switch (description.Format) {
                case D3DFMT_R5G6B5:
                    value = T3D_565(GetRValue(color), GetGValue(color), GetBValue(color));
                    value |= value << 16;
                    pointsPerDword = 2;
                    break;
                case D3DFMT_X1R5G5B5:
                    value = T3D_1555(GetRValue(color), GetGValue(color), GetBValue(color));
                    value |= value << 16;
                    pointsPerDword = 2;
                    break;
                case D3DFMT_A1R5G5B5:
                    value = 0x8000 | T3D_1555(GetRValue(color), GetGValue(color), GetBValue(color));
                    if (value == 0xFC1F)
                        value = 0x7C1F;
                    value |= value << 16;
                    pointsPerDword = 2;
                    break;
                case D3DFMT_X8R8G8B8:
                    value = (GetRValue(color) << 16) | (GetGValue(color) << 8) | GetBValue(color);
                    break;
                case D3DFMT_A8R8G8B8:
                    value = T3D_RGBA_MAKE(GetRValue(color), GetGValue(color), GetBValue(color), 0xFF);
                    if (value == 0xFFFF00FF)
                        value = 0x00FF00FF;
                    break;
                }
                width = description.Width / pointsPerDword;
                for (y = 0; y < description.Height; y++) {
                    for (x = 0; x < width; x++)
                        line[x] = value;
                    line += dwords;
                }
            }
            overlay_unlock(overlay);
        }
    }
}

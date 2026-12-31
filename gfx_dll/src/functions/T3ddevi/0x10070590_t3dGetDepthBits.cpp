/* 0x10070590 _t3dGetDepthBits: the depth buffer format for a color depth. At 32-bit color desiredDepthBits 16 and 24 get that many bits
   when the card has them, any other value the most the card has; at 16-bit color 24 and 32 get that many, any other value 16. When the
   card doesn't have them, it is another format it has, and when it has none, D16 at 16-bit color and D24X8 at 32. Named as in the PPC
   client, determineRenderingMode here before.
   The DLL's own mistake: at 16-bit color a depth format counts that the card has with only the other one of the two color formats (565 and
   1555). So when the card refused 24 bits in t3dInitializeDevice 0x1006dd80, which then takes 16, this can still give 24 the next time, and
   t3dSwitchD3DVideoMode 0x1006ebe0 fails. That takes DepthBufferBits 24 or 32 in eqclient.ini. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

D3DFORMAT _t3dGetDepthBits(int depth, T3DDeviceInfo* info, int desiredDepthBits)
{
    D3DFORMAT format = D3DFMT_UNKNOWN;

    if (depth == 32) {
        if (desiredDepthBits == 16) {
            if (info->b32BitD16)
                format = D3DFMT_D16;
            else if (info->b32BitD24)
                format = D3DFMT_D24X8;
            else if (info->b32BitD32)
                format = D3DFMT_D32;
        } else if (desiredDepthBits == 24) {
            if (info->b32BitD24)
                format = D3DFMT_D24X8;
            else if (info->b32BitD16)
                format = D3DFMT_D16;
            else if (info->b32BitD32)
                format = D3DFMT_D32;
        } else {
            if (info->b32BitD32)
                format = D3DFMT_D32;
            else if (info->b32BitD24)
                format = D3DFMT_D24X8;
            else if (info->b32BitD16)
                format = D3DFMT_D16;
        }
    } else {
        if (desiredDepthBits == 32) {
            if (info->b565D32 || info->b1555D32)
                format = D3DFMT_D32;
            else if (info->b565D24 || info->b1555D24)
                format = D3DFMT_D24X8;
            else
                format = D3DFMT_D16;
        } else if (desiredDepthBits == 24) {
            if (info->b565D24 || info->b1555D24)
                format = D3DFMT_D24X8;
            else if (info->b565D16 || info->b1555D16)
                format = D3DFMT_D16;
            else if (info->b565D32 || info->b1555D32)
                format = D3DFMT_D32;
        } else {
            if (info->b565D16 || info->b1555D16)
                format = D3DFMT_D16;
            else if (info->b565D24 || info->b1555D24)
                format = D3DFMT_D24X8;
            else if (info->b565D32 || info->b1555D32)
                format = D3DFMT_D32;
        }
    }
    if (format == D3DFMT_UNKNOWN) {
        if (depth == 16)
            format = D3DFMT_D16;
        else
            format = D3DFMT_D24X8;
    }
    return format;
}

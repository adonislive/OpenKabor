// 0x0054d1a8 DrawPacketLossBar
// Source shape: the alias barrier without minting a new TN. colorpick (p3 vs baseline) shows the
// escape adds one TN ahead of the cHi terms: baseline commits slot 9 -> ebx (cost 28), the
// escape commits slot 9 -> eax and defers the identical `ebx cost=7700` pick to slot 11, so
// the g-term takes EBX instead of the r-term. Reassigning r (an EXISTING variable) makes the
// aliased def the mask AND while keeping the TN count -- and so the coloring order.
typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned char byte;
typedef unsigned __int64 uint64;

#include "EQGfx_Dx8.h"   // t3dOverlayLock, t3dOverlayUnlock

// Mac's unsigned short col (__Z17DrawPacketLossBarP14T3D_tagOVERLAYtttyij) was tried: the function came out
// 6 bytes longer, 0 of 4; col stays unsigned int. The first argument stays int: Mac's T3D_tagOVERLAY* is a record our code doesn't have.
void __cdecl DrawPacketLossBar(int handle, ushort x, ushort y, uint col, uint64 mask, int dir, uint color)   // 0x0054d1a8
{
    if (handle == 0) return;

    byte buf[68];
    buf[0x40] = 0;
    uint i;
    if (dir > 0) {
        i = 0;
        do {
            buf[i] = (mask & 0x8000000000000000i64) != 0;
            mask = mask << 1;
            ++i;
        } while (i < 0x40);
    } else {
        i = 0;
        do {
            buf[i] = (byte)mask & 1;
            mask = mask >> 1;
            ++i;
        } while (i < 0x40);
    }
    if (dir > 0) {
        col = 7 - col;
    }

    int g = 0, r = 0;
    switch (color) {
    case 0xd:
        r = 0xff;
        break;
    case 0xe:
        g = 0xc8;
        break;
    case 0xf:
        r = 0xff;
        g = r;
        break;
    }

    ushort cFull = (ushort)((((r & 0xfff8) | 0xff00) << 5) | (g & 0xf8)) << 2;
    ushort cHi = (ushort)((((r * 3) << 5) & 0xfc00) | ((g * 3) & 0x3e0) | 0x8000);
    int* pr = &r;
    r = r & 0xfff0;
    color = (int)(((r | 0xfe00) << 5) | (g & 0x1f0)) << 1;
    #define cLo ((ushort)color)

    uint pitchBytes;
    int surface;
    t3dOverlayLock(handle, &surface, &pitchBytes);   // 0x007f9a90
    uint pitch = pitchBytes >> 1;
    ushort* pv = (ushort*)(surface + (y * pitch + (uint)x) * 2);

    uint col2 = (ushort)col;
    if (col2 < 0x40) {
        ushort* p = pv + col2;
        uint cnt = (0x47 - col2) >> 3;
        do {
            *p = cFull;
            p += 8;
            --cnt;
        } while (cnt != 0);
    }

    byte f = 0;
    pv += pitch;
    col = 0;

    byte prev = buf[0];
    do {
        byte cur = prev;
        byte nxt = buf[col + 1];
        if (cur != 0) {
            if (f != 0) {
                if (nxt != 0) {
                    pv[pitch] = cFull;
                    *pv = cHi;
                    pv[pitch * 2] = cHi;
                } else {
                    pv[pitch] = cHi;
                    *pv = cLo;
                    pv[pitch * 2] = cLo;
                }
            } else if (nxt == 0) {
                pv[pitch] = cLo;
                *pv = cLo;
                pv[pitch * 2] = cLo;
            } else {
                pv[pitch] = cHi;
                *pv = cLo;
                pv[pitch * 2] = cLo;
            }
        }
skip:
        ++pv;
        f = cur;
        prev = nxt;
        mask = mask << 1;
        ++col;
    } while (col < 0x40);

    t3dOverlayUnlock(handle);   // 0x007f9a98
}

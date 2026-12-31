// COMPILE_FLAGS: /O1 /GX
// 0x00499341 EQ_TextIO_DefineImages
// member fn, ECX=this (this=ESI), RET 0, callee-saved EBX/ESI/EDI, plain EBP frame (no SEH)
// 40x [ SetRect(&local, L,T,R,B); this->AddImage(id, OverlayHandle, &local) ]   (SetRect 0x005e32b0, AddImage 0x0046a2e4)
// Modeled on solved same-class twin 0x00498fef EQ_TextIO ctor (calls this fn).

#include "EQ_TextIO.h"
#include "EQ_Overlay.h"
typedef long LONG;
struct RECT_t { LONG left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_t*, int, int, int, int);



// 0x00499341 EQ_TextIO_DefineImages
void EQ_TextIO::DefineImages()   // 0x00499341
{
    RECT_t r;

    SetRect(&r, 0x1d, 0x28, 0x45, 0x50);
    AddImage(0x68, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x45, 0x28, 0x6d, 0x50);
    AddImage(0x69, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x1d, 0, 0x45, 0x28);
    AddImage(0x7a, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x45, 0, 0x6d, 0x28);
    AddImage(0x7b, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x6d, 0, 0x95, 0x28);
    AddImage(0x9a, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x95, 0, 0xbd, 0x28);
    AddImage(0x9b, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x1d, 0x78, 0x45, 0xa0);
    AddImage(0x9c, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x45, 0x78, 0x6d, 0xa0);
    AddImage(0x9d, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x6d, 0x78, 0x95, 0xa0);
    AddImage(0x9e, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x95, 0x78, 0xbd, 0xa0);
    AddImage(0x9f, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x8d, 0xe5, 0xb5, 0x10d);
    AddImage(0xa0, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xb5, 0xe5, 0xdd, 0x10d);
    AddImage(0xa1, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0, 0x10d, 0x18c, 0x135);
    AddImage(0xce, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0, 0x136, 0x18c, 0x15e);
    AddImage(0xcf, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0, 0x15f, 0x18c, 0x187);
    AddImage(0xd0, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x10d, 0, 0x20a, 0x41);
    AddImage(0x13f, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x10d, 0x42, 0x23b, 0x83);
    AddImage(0x140, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x10d, 0x84, 0x23b, 0xc5);
    AddImage(0x141, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x10d, 0xc6, 0x1d9, 0x107);
    AddImage(0x142, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0xab, 0x10d, 0xbd);
    AddImage(0x143, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x1e4, 0xc7, 0x24b, 0xd5);
    AddImage(0x144, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0, 0, 0xdd, 0xa1);
    AddImage(0x16e, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x4e, 0x1b, 0x91, 0x2e);
    AddImage(0x16f, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x4e, 0x2f, 0x91, 0x42);
    AddImage(0x170, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x4e, 0x43, 0x91, 0x56);
    AddImage(0x171, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x4e, 0x57, 0x91, 0x6a);
    AddImage(0x172, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x93, 0x1b, 0xd6, 0x2e);
    AddImage(0x173, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x93, 0x2f, 0xd6, 0x42);
    AddImage(0x174, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0, 0x10d, 0x12);
    AddImage(0x175, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0x39, 0x10d, 0x4b);
    AddImage(0x176, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0x4c, 0x10d, 0x5e);
    AddImage(0x177, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0x5f, 0x10d, 0x71);
    AddImage(0x178, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0x72, 0x10d, 0x84);
    AddImage(0x179, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0x85, 0x10d, 0x97);
    AddImage(0x17a, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0x98, 0x10d, 0xaa);
    AddImage(0x17b, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0xde, 0xbe, 0x10d, 0xd0);
    AddImage(0x17c, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0, 0xaf, 0x3a, 0xd5);
    AddImage(0x1c2, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x3b, 0xa2, 0x75, 0xd5);
    AddImage(0x1c3, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0x76, 0xa2, 0xb0, 0xd5);
    AddImage(0x1c4, OverlayHandle, (int*)(&r)); // 0x0046a2e4
    SetRect(&r, 0, 0xd5, 0x3a, 0xf8);
    AddImage(0x1c5, OverlayHandle, (int*)(&r)); // 0x0046a2e4
}


// 0x0044fc5e EQ_Image_draw
extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int); // 0x005e32b0 SetRect
#include "CDisplay.h"
#include "EQ_Image.h"
struct stub_img { int f00; int f04; int f08; int f0c; int f10; };   // the image's fields as this function reads them
#pragma optimize("y", off)
void EQ_Image::draw(tagRECT* a, short b, short c, int d) {   // 0x0044fc5e
    stub_img* img = (stub_img*)this;
    int rect[4];
    SetRect(rect, img->f04, img->f08, img->f0c - 1, img->f10); // 0x005e32b0
    // DrawOverlay's 3rd parameter is tagPOINT* in CDisplay.h; eqgame passes this RECT (CDisplay's class work)
    g_pDisplay->DrawOverlay(img->f00, (tagRECT*)(rect), (tagPOINT*)(a), d); // 0x004a9b9b
}
#pragma optimize("", on)

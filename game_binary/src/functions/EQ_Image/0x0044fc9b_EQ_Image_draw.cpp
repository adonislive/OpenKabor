
// 0x0044fc9b EQ_Image_draw
#include "CDisplay.h"

#include "EQ_Image.h"

struct stub_0x0044fc9b {   // the image's fields as this function reads them (EQ_Image.h has Unknown000 only)
    int field_0;
    int field_4;
};
void EQ_Image::draw(tagRECT* destPosition, int unused)   // 0x0044fc9b
{
    stub_0x0044fc9b* img = (stub_0x0044fc9b*)this;
    // DrawOverlay's 3rd parameter is tagPOINT* in CDisplay.h; eqgame passes this RECT (CDisplay's class work)
    g_pDisplay->DrawOverlay(img->field_0, (tagRECT*)(&img->field_4), (tagPOINT*)(destPosition), unused); // 0x004a9b9b
}

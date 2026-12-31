// 0x00443be5 EQ_CharCreateS_MouseMove

#include "EQ_Character.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);



#include "EQ_CharCreateS.h"
void EQ_CharCreateS::MouseMove(short x, short y)   // 0x00443be5
{
    if (AlignmentDragging != 0 && Page == 2 && Deity >= 0) {
        x -= 7;
        if (x > 0x1ea) x = 0x1ea;
        if (x < 0x174) x = 0x174;
        short alignLimit = Character->MaxAlign((unsigned char)Deity); // 0x004bcde2
        if (x > alignLimit) x = Character->MaxAlign((unsigned char)Deity); // 0x004bcde2
        alignLimit = Character->MinAlign((unsigned char)Deity); // 0x004bcdd3
        if (x < alignLimit) x = Character->MinAlign((unsigned char)Deity); // 0x004bcdd3
        int xLeft = x;
        SetRect((RECT*)ButtonRects[0x43], xLeft, 0x185, xLeft + 10, 0x18f);
        SetRect((RECT*)AlignmentThumbRect, xLeft, 0x185, xLeft + 10, 0x18f);
    }
}

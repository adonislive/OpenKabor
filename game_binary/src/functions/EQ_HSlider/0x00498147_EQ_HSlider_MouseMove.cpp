
// 0x00498147 EQ_HSlider_MouseMove: while dragging, the thumb follows x along the track and sets Amount

extern "C" __declspec(dllimport) int __stdcall CopyRect(int* dst, int* src);  // 0x005e32ac CopyRect

#include "EQ_HSlider.h"
void EQ_HSlider::MouseMove(short x, short y)   // 0x00498147
{
    if (Dragging != 0) {
        if ((int)x > ButtonRects[3][0] - 10) {
            x = (short)ButtonRects[3][0] - 10;
        }
        if ((int)x < ButtonRects[2][2]) {
            x = (short)ButtonRects[2][2];
        }
        ThumbRect[0] = (int)x;
        ThumbRect[2] = (int)x + 10;
        CopyRect(ButtonRects[4], ThumbRect); // 0x005e32ac
        Amount = (ThumbRect[0] - ButtonRects[2][2]) * *CoinSource / 0x38;
    }
}

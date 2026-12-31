// 0x00498f1c EQ_HSlider2_MouseMove: while dragging, the thumb follows x along the track and sets Position and the split

extern "C" __declspec(dllimport) int __stdcall CopyRect(int* dst, int* src);  // 0x005e32ac CopyRect

#include "EQ_HSlider2.h"
void EQ_HSlider2::MouseMove(short x, short y)   // 0x00498f1c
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

        unsigned char ticks = MaxQuantity;
        Position = (short)((ThumbRect[0] - ButtonRects[2][2]) * (int)ticks / 0x38);
        if (Position < 0) Position = 0;
        if (Position > (short)ticks) Position = (short)ticks;
        TakeQuantity = Position;
        LeaveQuantity = (short)ticks - Position;
    }
}

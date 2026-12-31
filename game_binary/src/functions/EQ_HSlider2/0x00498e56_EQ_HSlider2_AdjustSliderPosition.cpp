// 0x00498e56 EQ_HSlider2_AdjustSliderPosition: moves Position by the step, within 0..MaxQuantity, the thumb with it
// and splits the stack into TakeQuantity and LeaveQuantity

extern "C" __declspec(dllimport) int __stdcall CopyRect(int*, const int*); // 0x005e32ac CopyRect

#include "EQ_HSlider2.h"
void EQ_HSlider2::AdjustSliderPosition(short positionDelta)   // 0x00498e56
{
    Position = (short)(Position + positionDelta);
    if (Position < 0) Position = 0;
    if (Position > (short)MaxQuantity) Position = (short)MaxQuantity;

    int offset = ((int)Position * 0x38) / MaxQuantity;
    ThumbRect[0] = offset + ButtonRects[2][2];

    if (ThumbRect[0] > ButtonRects[3][0] - 10) ThumbRect[0] = ButtonRects[3][0] - 10;
    if (ThumbRect[0] < ButtonRects[2][2]) ThumbRect[0] = ButtonRects[2][2];
    ThumbRect[2] = ThumbRect[0] + 10;

    CopyRect(ButtonRects[4], ThumbRect); // 0x005e32ac

    TakeQuantity = Position;
    LeaveQuantity = (short)((int)MaxQuantity - (int)Position);
}

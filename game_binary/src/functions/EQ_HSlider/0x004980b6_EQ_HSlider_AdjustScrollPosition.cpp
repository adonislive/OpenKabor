
// 0x004980b6 EQ_HSlider_AdjustScrollPosition
// Our code's name (Mac and PPC have none); the file was named ScrollControl_AdjustScrollPosition, a class our code doesn't
// have. The counterpart of EQ_HSlider2::AdjustSliderPosition 0x00498e56. What it does:
// moves Amount by the step, within 0..*CoinSource, and the thumb with it along the track (button 2's right to button 3's left)

extern "C" __declspec(dllimport) int __stdcall CopyRect(int* dest, const int* src);

#include "EQ_HSlider.h"

void EQ_HSlider::AdjustScrollPosition(short step)   // 0x004980b6
{
    Amount += step;
    if (Amount < 0)
        Amount = 0;

    int maxVal = *CoinSource;
    if (Amount > maxVal)
        Amount = maxVal;

    ThumbRect[0] = Amount * 0x38 / *CoinSource + ButtonRects[2][2];

    if (ThumbRect[0] > ButtonRects[3][0] - 10)
        ThumbRect[0] = ButtonRects[3][0] - 10;

    if (ThumbRect[0] < ButtonRects[2][2])
        ThumbRect[0] = ButtonRects[2][2];

    ThumbRect[2] = ThumbRect[0] + 10;

    CopyRect(ButtonRects[4], ThumbRect);
}

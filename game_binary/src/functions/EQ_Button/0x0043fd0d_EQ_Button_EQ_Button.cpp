
// 0x0043fd0d EQ_Button_EQ_Button
// The class's constructor (Mac __ZN9EQ_ButtonC1Ev, PPC __ct__9EQ_ButtonFv); the label and file name were ours,
// InitializeOverlayElement.
#include "EQ_Button.h"
EQ_Button::EQ_Button()   // 0x0043fd0d
{
    Next = 0;
    DownImage |= (short)0xffff;
    UpImage |= (short)0xffff;
}

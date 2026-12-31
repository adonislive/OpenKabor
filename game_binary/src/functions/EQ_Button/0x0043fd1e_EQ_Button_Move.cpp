
// 0x0043fd1e EQ_Button_Move
// Mac (__ZN9EQ_Button4MoveEll) and PPC (Move__9EQ_ButtonFll) name it as our code does; the label was ours,
// UIElement_updateElementPosition (it offsets Rect by the deltas).
extern "C" __declspec(dllimport) int __stdcall OffsetRect(void*, int, int); // 0x005e32a4 OffsetRect
#include "EQ_Button.h"
void EQ_Button::Move(int deltaX, int deltaY)   // 0x0043fd1e
{ OffsetRect(Rect, deltaX, deltaY); } // 0x005e32a4

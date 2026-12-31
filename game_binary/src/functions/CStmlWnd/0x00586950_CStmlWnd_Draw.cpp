// 0x00586950 CStmlWnd::Draw (MMOBUGS, Mac Draw() const; slot 3): unless the text still waits to be parsed (NeedsParse), draws the
// lines in the client rect (DrawInRect 0x005862d0); 0, or DrawInRect's result when it fails
// on the header class, calling DrawInRect by its real signature (was: a local declaration of CStmlWnd, the view
// CStmlWnd_v with the local non-template struct ArrayClass2, and DrawInRect's fold name ?g_0x005862d0@CStmlWnd_v@@...).
// pa1's element type is still the stand-in stub_destroyStyledTextElementsArray, hence the cast to ArrayClass2<STextLine>*.
#include "CStmlWnd.h"

#pragma optimize("t", on)
int CStmlWnd::Draw()   // 0x00586950
{
    if (NeedsParse == 0) {
        int res = DrawInRect((ArrayClass2<STextLine>*)&StyledElements, GetClientRect());   // 0x005862d0; GetClientRect: slot 54 (CXWnd's 0x00572390) (the copy reads through its returned pointer, as the original)
        if (res < 0) return res;
    }
    return 0;
}

#include "CIMEManager.h"
// 0x005c3ac0 CIMEStatusBar::repositionStatusWindow (MMOBUGS EQClasses.h:2394): when it has its composition and its label, places
// the label 0x19 wide, 5 left of the composition's screen rect (CIMEComposition::getCompositionArea 0x005c4480), or 5 right of it when that would leave the screen, as
// tall as the rect (CXWnd::MoveAndInvalidate 0x00573600); returns 1 without them, else 0

#include "CIMEComposition.h"
#pragma optimize("t", on)

#include "CIMEStatusBar.h"
#include "CXWnd.h"
#include "CLabel.h"
int CIMEStatusBar::repositionStatusWindow()   // 0x005c3ac0
{
    if (Composition && StatusLabel) {
        CXRect screen = Composition->getCompositionArea();   // 0x005c4480
        int w;
        int h = screen.bottom - screen.top;
        int state = Manager->getInputLanguage(); // 0x005a8d30
        switch (state) {
        case 3: w = 0x19; break;
        case 4: w = 0x19; break;
        case 5: w = 0x19; break;
        case 6: w = 0x19; break;
        }
        int t1 = screen.left - w;
        h += screen.top;
        int x = t1 - 5;
        if (x < 0) x = screen.right + 5;
        StatusLabel->MoveAndInvalidate(CXRect(x, screen.top, x + w, h)); // 0x00573600
        return 0;
    }
    return 1;
}

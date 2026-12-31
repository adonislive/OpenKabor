#include "CFeedbackWnd.h"
#include "CXWnd.h"
// 0x0041adc2 CFeedbackWnd_Activate
void CFeedbackWnd::Activate() {
    Show(1, 1); // 0x00572310
    Activated = 1;
}

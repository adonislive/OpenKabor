#include "CXWnd.h"
#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)

// 0x0040401c CEditBaseWnd_SetMaxChars - no pragma (default /O1), empty dtor
#include "Interlocked.h"



#include "CEditBaseWnd.h"
void CEditBaseWnd::SetMaxChars(int maxChars)   // 0x0040401c
{
    MaxChars = maxChars;
    if (maxChars > 0) {
        int length = InputText.rep ? ((int*)InputText.rep)[2] : 0;
        if (length > maxChars) {
            SetWindowTextA(InputText);
        }
    }
}

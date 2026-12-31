/* 0x10070e40 _t3dClearDeferredCachedText: forgets the texts noted down. The strings themselves stay in memory until a new text takes their
   place in the list. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void _t3dClearDeferredCachedText(void)
{
    s_iNumDeferredCachedText = 0;   /* 0x10646548 */
}

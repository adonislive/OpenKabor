/* 0x10070e50 _t3dClearDeferredCachedNameTagText: forgets the name tags noted down. The strings themselves stay in memory until a new name
   tag takes their place in the list. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void _t3dClearDeferredCachedNameTagText(void)
{
    s_iNumDeferredCachedNameTagText = 0;   /* 0x1064654c */
}

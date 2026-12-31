// COMPILE_FLAGS: /O2 /Ob2
/* The lists of texts and name tags that wait to be drawn. The compiler makes the functions at 0x100706b0..0x100707aa from these two
   definitions: for each list one that sets it up at the start, one that frees it at the end, and the records' constructors and
   destructor; and the two slots at 0x100da004 in the table of functions the start-up code calls. */
#include "FontManager.h"

#pragma bss_seg(".datz$10638128")
_deferredCachedText s_aDeferredCachedText[1000];   /* 0x10638128 */
#pragma bss_seg(".datz$10644c48")
_deferredCachedNameTagText s_aDeferredCachedNameTagText[200];   /* 0x10644c48 */
#pragma bss_seg()

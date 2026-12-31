
// 0x0044fdfb AppendItemTag (a strcpy variant)

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" char strings_ItemLoreBmp[];   // 0x005fecec (the block; uses below at offsets into it)
void __cdecl AppendItemTag(char* dst, const char* src)   // 0x0044fdfb
{
    if (*dst == 0) {
        strcpy(dst, src);  // 0x005c63c0
    } else {
        sprintf(dst, strings_ItemLoreBmp + 16, dst, src);  // 0x005c5f6c; 0x005fecfc
    }
}

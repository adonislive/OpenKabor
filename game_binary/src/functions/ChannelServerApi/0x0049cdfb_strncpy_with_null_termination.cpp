
// 0x0049cdfb strncpy_with_null_termination

#include <string.h>  // strncpy (the real C runtime header)
char* __cdecl strncpy_with_null_termination(char* dst, char* src, int maxLen) {   // 0x0049cdfb
    strncpy(dst, src, maxLen); dst[maxLen - 1] = 0; return dst;  // 0x005c6f90
}


// 0x004ef43b strncpy_terminated (our name: it copies at most len characters and always ends the string at dst[len]. Mac and PPC call it steve_strncpy, a person's name, and so did ours)

#include <string.h>  // strncpy (the real C runtime header)
// 0x004ef43b
void strncpy_terminated(char* dst, char* src, int len) { strncpy(dst, src, len); dst[len] = 0; }  // 0x005c6f90

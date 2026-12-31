/* 0x10080db0 t3dGetBuildDate: copies the day the DLL was built (__DATE__ in the original) to `to`, which needs room for 12 characters. Always
   gives 1. */
#include <string.h>

int t3dGetBuildDate(char* to)
{
    strcpy(to, "Oct  8 2002");
    return 1;
}

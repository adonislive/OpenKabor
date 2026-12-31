/* 0x10080d50 t3dGetVersionTag: copies the version of the library, "2.00", to `to`, which needs room for t3dGetVersionTagLength 0x10080d70
   characters. Always gives 1. */
#include <string.h>

int t3dGetVersionTag(char* to)
{
    strcpy(to, "2.00");
    return 1;
}

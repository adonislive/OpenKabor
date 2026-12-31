/* 0x10080d80 t3dGetVersionDate: copies the date of the library's version to `to`, which needs room for 13 characters. Always gives 1. */
#include <string.h>

int t3dGetVersionDate(char* to)
{
    strcpy(to, "Sept 22 2001");
    return 1;
}

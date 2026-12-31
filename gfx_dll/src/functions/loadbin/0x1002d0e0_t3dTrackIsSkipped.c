/* 0x1002d0e0 _t3dTrackIsSkipped: is a track of this name one that t3dWorldLoadOptimization leaves out? A name starts with a
   letter and a two-digit number; after them the race's two letters, or (flag 1) one more letter and then the race. Flag 1 leaves out
   T01 to T03, T07 to T09 and C11 of the races named below, and C02 to C05 and C09 when the one more letter is A; flag 2 S01 to S98.
   L11 and L12 are left out whatever the flags are. Gives 1 or 0. */
#include <string.h>
#include "WorldFile.h"

extern unsigned int g_unWorldLoadOptimizationFlags;       /* what to leave out: t3dWorldLoadOptimization's flags */   /* 0x102089c0 */

int __cdecl _t3dTrackIsSkipped(T3D_BINARYLOADCONTEXT* file, int tag)   /* 0x1002d0e0 */
{
    const char* name;
    char letter;
    char variant;
    char race[3];
    int number;

    if (!tag)
        return 0;
    name = getFragmentTag(file, tag);
    variant = 0;
    if (strlen(name) < 4)
        return 0;
    if (name[1] < '0' || name[1] > '9' || name[2] < '0' || name[2] > '9')
        return 0;
    number = (name[1] - '0') * 10 + (name[2] - '0');
    letter = name[0];
    if (g_unWorldLoadOptimizationFlags & 1) {
        if (number > 0) {
            variant = name[3];
            race[0] = name[4];
            race[1] = name[5];
            race[2] = 0;
        } else {
            race[0] = 0;
            letter = 0;
        }
    } else {
        variant = 0;
        if (number > 0) {
            race[0] = name[3];
            race[1] = name[4];
            race[2] = 0;
        } else {
            race[0] = 0;
            letter = 0;
        }
    }
    switch (letter) {
    case 'L':
        if (number == 11 || number == 12)
            return 1;
        break;
    case 'S':
        if ((g_unWorldLoadOptimizationFlags & 2) && number > 0 && number < 99)
            return 1;
        break;
    case 'T':
        if (g_unWorldLoadOptimizationFlags & 1) {
            switch (number) {
            case 1:
            case 2:
            case 3:
                if (!strcmp(race, "GN") || !strcmp(race, "HO") || !strcmp(race, "DW") || !strcmp(race, "BA") || !strcmp(race, "IK"))
                    return 1;
                break;
            case 7:
            case 8:
            case 9:
                if (!strcmp(race, "GN") || !strcmp(race, "HO") || !strcmp(race, "DW") || !strcmp(race, "BA") || !strcmp(race, "KE") ||
                    !strcmp(race, "EL") || !strcmp(race, "HI") || !strcmp(race, "DA") || !strcmp(race, "HL"))
                    return 1;
                break;
            }
        }
        break;
    case 'C':
        if (g_unWorldLoadOptimizationFlags & 1) {
            switch (number) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 9:
                if (variant == 'A')
                    return 1;
                break;
            case 11:
                if (!strcmp(race, "GN") || !strcmp(race, "HO") || !strcmp(race, "DW") || !strcmp(race, "BA") || !strcmp(race, "KE") ||
                    !strcmp(race, "EL") || !strcmp(race, "HI") || !strcmp(race, "DA") || !strcmp(race, "HL"))
                    return 1;
                break;
            }
        }
        break;
    }
    return 0;
}

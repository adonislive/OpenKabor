#include <string.h>
#include "IntroVideo.h"

// 0x10025cc0 -- looks for the first CD drive and puts the path of eqintro.smk on it into introPath, which is empty when there is none.
// The letters A and B are left out
void __cdecl findCdDriveAndSetIntroPath()
{
    char drives[0x401];
    DWORD length = GetLogicalDriveStringsA(0x400, drives);

    strcpy(introPath, emptyText);   // 0x101c0b18, 0x1005e130
    if (length == 0)
        return;
    char *drive = drives;
    while (*drive) {
        if (*drive != 'a' && *drive != 'A' && *drive != 'b' && *drive != 'B' && GetDriveTypeA(drive) == DRIVE_CDROM) {
            strcpy(introPath, drive);   // 0x101c0b18
            strcat(introPath, "eqintro.smk");   // 0x101c0b18
            return;
        }
        while (*drive)
            drive++;
        drive++;
    }
}

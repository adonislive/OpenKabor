#include <io.h>
#include <stdio.h>
#include <string.h>
#include "News.h"

// 0x100267a0 -- shows license.txt. When there is no eqlicense.txt, amend_license.txt is shown first and eqlicense.txt is made, so the amendment comes
// only once. Returns true when all was accepted. Mistake of the DLL: when eqlicense.txt can't be made, fclose gets a null pointer
bool __cdecl displayLicenseAgreements()
{
    char amendmentName[0x20];
    char licenseName[0x20];

    FILE *file = fopen("eqlicense.txt", "r");
    if (file == 0) {
        strcpy(amendmentName, getLocalizedFileName("amend_license.txt"));
        if (_access(amendmentName, 0) == 0) {
            if (!displayLicenseFile(amendmentName, eqText.strings[ERROR_CANT_OPEN_FILE_NDA], getLocalizedImageName(L"txeula.bmp")))   // 0x1007ff60
                return false;
        }
        fclose(fopen("eqlicense.txt", "w"));
    } else {
        fclose(file);
    }
    strcpy(licenseName, getLocalizedFileName("license.txt"));
    if (!displayLicenseFile(licenseName, eqText.strings[ERROR_CANT_OPEN_FILE_NDA], getLocalizedImageName(L"txeula.bmp")))   // 0x1007ff60
        return false;
    return true;
}

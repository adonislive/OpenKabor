#include <io.h>
#include "Options.h"

// 0x100209b0 -- shows the two screens with options, models and graphics, in turn until the player is done, and writes the options, after Escape too.
// With fromLuclinScreen false the models' screen comes only when their file globalhum_chr.s3d is there. Always returns 0
short __cdecl displayOptionsScreens(bool fromLuclinScreen)
{
    int limit;
    int modelsExist;

    limit = loadOptions(getSystemMemoryInMegabytes());
    if (!fromLuclinScreen) {
        do {
            modelsExist = _access("globalhum_chr.s3d", 0) == 0;
            if (modelsExist && displayModelOptionsScreen(limit) != 1)
                break;
            if (displayGraphicsOptionsScreen() == 1)
                break;
        } while (modelsExist);
    } else {
        do {   // both screens are shown by the condition; a while loop gives other bytes
        } while (displayModelOptionsScreen(limit) != 0 && displayGraphicsOptionsScreen() == 0);
    }
    saveOptions();
    SetEQClientIniValue("Defaults", "VisitedLuclinOptions", "TRUE");
    return 0;
}

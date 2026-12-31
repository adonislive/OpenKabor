#include "CGemsGameWnd.h"

// 0x0041d983 CGemsGameWnd_GetRndBlockImage
// __thiscall returns int

#include "EQMisc.h"


// 0x0041d983 CGemsGameWnd_GetRndBlockImage
int CGemsGameWnd::GetRndBlockImage()   // 0x0041d983
{
    int val = ActiveSpecial;
    if (val == 0x26 || val == 0x33) {
        CurrentGem = val;
        return val;
    }
    int pct = number_percent();
    int idx;
    int r;
    int result;
    if (pct < 0x24) {
        r = RandNbr();
        idx = r % 6;
        goto load;
    }
    r = RandNbr();
    idx = r % 6 + 6;
    result = GemTypes[idx];
    if (result != 0x33) goto ret_result;
    {
        int pct2 = number_percent();
        if (pct2 > 0x28) goto ret_result;
    }
    r = RandNbr();
    idx = r % 6 + 6;
load:
    result = GemTypes[idx];
ret_result:
    return result;
}

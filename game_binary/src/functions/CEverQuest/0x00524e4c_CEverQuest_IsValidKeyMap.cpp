// Returns 1 unless keyCode is 1, 0x1c, 0x35, or 0xdb-0xdc
// ============================================================================
// 0x00524e4c CEverQuest::IsValidKeyMap
#include "CEverQuest.h"
int CEverQuest::IsValidKeyMap(int keyCode)   // 0x00524e4c
{
    int valid = 1;
    if (keyCode == valid) valid = 0;
    else if (keyCode == 0x1c) valid = 0;
    else if (keyCode == 0x35) valid = 0;
    else if (keyCode > 0xda && keyCode <= 0xdc) valid = 0;
    return valid;
}


// 0x00570250 CSidlScreenWnd_EnableIniStorage
#pragma optimize("t", on)



#include "CSidlScreenWnd.h"

void CSidlScreenWnd::EnableIniStorage(int param1, char* param2)   // 0x00570250
{
    EnableINIStorage = param1;
    if (param2) {
        INIStorageName = param2;
    } else {
        INIStorageName = SidlScreen;
    }
    LoadIniInfo();
    StoreIniInfo();
}
#pragma optimize("", on)

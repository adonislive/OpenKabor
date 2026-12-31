
// 0x0049cdaf ChannelServerApi_GetChannelNumber
// Mac (__ZN16ChannelServerApi16GetChannelNumberEPc), PPC (GetChannelNumber__16ChannelServerApiFPc) and MMOBUGS's list
// (EQClasses.cpp:3065) name it as our code does, and Zeal calls it at this address with a name (game_functions.cpp:1970);
// ours was FindChannelIndexByName (the file said ChannelManager_FindChannelIndexByName, on a class we don't have).
// member function, 1 stack param: the channel's index in mChannelList, or -1

#include <string.h>  // _stricmp (the real C runtime header)
#include "ChannelServerApi.h"

// 0x0049cdaf
int ChannelServerApi::GetChannelNumber(const char* name)
{
    for (int i = 0; i < mChannelCount; i++) {
        if (_stricmp(mChannelList[i], name) == 0) {  // 0x005ca3d0
            return i;
        }
    }
    return -1;
}


// 0x0049cde1 ChannelServerApi_GetChannelName
// Mac (__ZN16ChannelServerApi14GetChannelNameEi), PPC (GetChannelName__16ChannelServerApiFi) and MMOBUGS's list
// (EQClasses.cpp:3068) name it as our code does; ours was ChatManager_ProcessMessage? (the file said
// ChatManager_ProcessMessage_). It returns the channel name at an index, or 0.
#include "ChannelServerApi.h"

// 0x0049cde1
char* ChannelServerApi::GetChannelName(int index)
{
    if (index < mChannelCount && index >= 0) {
        return mChannelList[index];
    }
    return 0;
}

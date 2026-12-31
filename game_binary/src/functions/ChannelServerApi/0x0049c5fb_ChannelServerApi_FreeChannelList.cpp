
// 0x0049c5fb ChannelServerApi_FreeChannelList
// MMOBUGS's list (EQClasses.cpp:3041) names it as our code does; the file name and the label were ours,
// ClearChannelList. It frees the channel names.
#include "ChannelServerApi.h"


// 0x0049c5fb
void ChannelServerApi::FreeChannelList()
{
    int i = 0;
    if (i < mChannelCount) {
        do {
            ::operator delete(mChannelList[i]);  // 0x005c63b3
            i++;
        } while (i < mChannelCount);
    }
    SmartResize(mChannelList, 0, 1);   // 0x0049ce41
    mChannelCount = 0;
    mChannelList = 0;
}

// 0x0049cb4e ChannelServerApi_SetBuddyStatus
// Mac (__ZN16ChannelServerApi14SetBuddyStatusEPcNS_11BuddyStatusE), PPC
// (SetBuddyStatus__16ChannelServerApiFPcQ216ChannelServerApi11BuddyStatus) and MMOBUGS's list (EQClasses.cpp:3056,
// commented out) name it as our code does; ours was UpdateChannelItem (the file said ChannelManager_UpdateChannelItem,
// on a class we don't have). It sets a buddy's status, removing the buddy at status 0 and adding a new one otherwise.
#include "ChannelServerApi.h"

#include <string.h>  // _strnicmp, strcpy, _stricmp (the real C runtime header)

// 0x0049cb4e
void ChannelServerApi::SetBuddyStatus(const char* name, int status)
{
    for (int i = 0; i < mBuddyCount; i++) {
        if (_stricmp(mBuddyList[i]->mName, name) == 0) {  // 0x005ca3d0
            mBuddyList[i]->mStatus = status;
            strcpy(mBuddyList[i]->mName, name);  // 0x005c63c0
            if (status == 0) {
                ::operator delete(mBuddyList[i]);  // 0x005c63b3
                mBuddyCount--;
                memmove(&mBuddyList[i], &mBuddyList[i + 1], (mBuddyCount - i) * 4);  // 0x005c7db0
            }
            return;
        }
    }

    if (status == 0) return;

    mBuddyList = (BuddyItem**)SmartResize(mBuddyList, mBuddyCount * 4 + 4, 0x40);   // 0x0049ce41
    mBuddyList[mBuddyCount] = (BuddyItem*)::operator new(sizeof(BuddyItem));  // 0x005c675d
    strcpy(mBuddyList[mBuddyCount]->mName, name);  // 0x005c63c0
    mBuddyList[mBuddyCount]->mStatus = status;
    mBuddyList[mBuddyCount]->mSameServer = (char)(_strnicmp(name, mServerPrefix, mServerPrefixLen) == 0);  // 0x005d6660
    mBuddyCount++;
}

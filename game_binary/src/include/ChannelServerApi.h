// ChannelServerApi.h -- shared class header.
// Base UdpLibrary::UdpConnectionHandler (note below; the ctor stores its own vtable first with no base ctor call before it -- the base's inline ctor store is eliminated; UdpManager's ctor is called later -- not a base); `new 0xc0`; vtable 0x005e79e4.
// Members: the folder's definers (names from the labels, or MMOBUGS's where it names the function; types from the
// definers), the ctor and the dtor.
// data close-out: base UdpLibrary::UdpConnectionHandler (Mac typeinfo; the ctor hands `this` to the
// connection as its handler, +0x194), so the vtable is the handler's 8 slots with slot 0 = OnRoutePacket 0x0049c6c7
// (Mac ChannelServerApi::OnRoutePacket; 0x0049c6c7). The dtor is not virtual: no
// vtable slot holds it and the Mac has no deleting dtor. Ctor parameter types: Mac's first seven (eqgame's ctor has 7);
// the handler as void*. Fields named in the UDP cosmetic pass.
#ifndef CHANNELSERVERAPI_H
#define CHANNELSERVERAPI_H

#include "CXStr.h"
#include "CXRect.h"
#include "UdpConnectionHandler.h"

namespace UdpLibrary { class UdpManager; class UdpConnection; }

// One entry of ChannelServerApi's buddy list: SetBuddyStatus news it (0x38 bytes). The class name is MMOBUGS's
// (SetBuddyStatus / SortBuddyList); our label says ChannelItem.
class BuddyItem {
public:
    char mName[0x30];                       // +0x00  SetBuddyStatus copies the name
    int  mStatus;                           // +0x30  SetBuddyStatus stores it; CompareItemsForSort sorts by it; 0 removes the buddy
    char mSameServer;                       // +0x34  SetBuddyStatus: the name starts with mServerPrefix
};                                          // 0x38 bytes


class ChannelServerApi : public UdpLibrary::UdpConnectionHandler {   // vtable 0x005e79e4
public:
    ChannelServerApi(char* serverName, int port, char* userName, char* channelName, void* handler, bool p6, bool p7);   // 0x0049c3cf
    ~ChannelServerApi();                                                                                            // 0x0049c593
    virtual void OnRoutePacket(UdpLibrary::UdpConnection* con, const unsigned char* data, int dataLen);                  // 0x0049c6c7 (slot 0)
    int GetStatus();                                                          // 0x0049c632
    void SendMessageA(const char*);                                           // 0x0049c658
    void GiveTime();                                                          // 0x0049ccb0
    void FreeChannelList();                                                   // 0x0049c5fb (MMOBUGS name; our label was ClearChannelList)
    void SortBuddyList();                                                     // 0x0049cb32 (MMOBUGS name; our label was SortChannelItems)
    void SetBuddyStatus(const char* name, int status);                        // 0x0049cb4e (MMOBUGS name; our label was UpdateChannelItem)
    int GetChannelNumber(const char* name);                                   // 0x0049cdaf (MMOBUGS name; our label was FindChannelIndexByName)
    // 0x0049cdab (MMOBUGS name): returns mChannelCount. eqgame keeps one copy of this 4-byte body for it and
    // EQ_Overlay::IsActive (the int at +0x10); a second copy of the body moved the build to 0 of 4 (measured),
    // so it is declared with no body and dedefine.txt renames its calls to EQ_Overlay::IsActive's copy (as ~CRaid).
    int GetChannelCount();
    char* GetChannelName(int index);                                          // 0x0049cde1 (MMOBUGS name; our label was ChatManager_ProcessMessage?)
    static void* __cdecl SmartResize(void* buf, int requestedSize, int alignmentSize);   // 0x0049ce41 (PPC and MMOBUGS name, a static member; ours: the C function reallocateAlignedMemory)
    static int __cdecl GetNextField(char* dest, int max_len, char** src_ptr, char delim);   // 0x0049ce9f (Mac, PPC and MMOBUGS name, a static member; ours: the free ChannelServerApi_GetNextField)

    // Fields (UDP cosmetic pass): our code gives each one's job.
    void* mHandler;                         // +0x04  the ctor's handler (CEverQuest); OnRoutePacket calls its slots
    UdpLibrary::UdpManager* mManager;       // +0x08  the ctor's new UdpManager; GiveTime calls its GiveTime
    char** mChannelList;                    // +0x0C  OnRoutePacket grows it (command 2); FreeChannelList frees it
    int   mChannelCount;                    // +0x10  the same two functions
    char  mLoggedIn;                        // +0x14  ctor 0; command 1 stores the reply's byte; GetStatus and SendMessageA test it
    char  mLoginSent;                       // +0x15  ctor 0; GiveTime sends the login once and sets it
    char  mLoginFlag;                       // +0x16  the ctor's last argument; GiveTime sends it as byte 1 of the login (always 0; the server skips it)
                                            // +0x17  alignment gap before the pointer
    UdpLibrary::UdpConnection* mConnection; // +0x18  EstablishConnection's result
    char  mUserName[0x30];                  // +0x1C  the ctor's third argument (shortname.charname); GiveTime sends it
    char  mMailKey[0x30];                   // +0x4C  the ctor's fourth argument (world message 0x8009's key); sent only at login
    char  mServerPrefix[0x30];              // +0x7C  mUserName up to its dot (the world's short name)
    int   mServerPrefixLen;                 // +0xAC  its length; names are compared with _strnicmp over it
    __int64 mLastStatusCheckTime;           // +0xB0  GiveTime checks the channel every 5 s and disconnects past 30 s unacked
    BuddyItem** mBuddyList;                 // +0xB8  SetBuddyStatus adds; SortBuddyList qsorts it by status
    int   mBuddyCount;                      // +0xBC  the same
};                                                                // 0xC0 bytes

#endif // CHANNELSERVERAPI_H

// 0x0049c6c7 ChannelServerApi_OnRoutePacket
// Mac (__ZN16ChannelServerApi13OnRoutePacketEPN10UdpLibrary13UdpConnectionEPKhi) and PPC
// (OnRoutePacket__16ChannelServerApiFPQ210UdpLibrary13UdpConnectionPCUci) name it as our code does, slot 0 of the
// vtable 0x005e79e4; the file name and the label were ours, ChannelManager_ProcessChannelCommand, on a class we don't have.
#include <string.h>  // _strnicmp, strlen, _stricmp (the real C runtime header)
typedef unsigned char byte;
typedef unsigned int uint;
#include "ChannelServerApi.h"   // data close-out: slot 0 of the vtable 0x005e79e4 = ChannelServerApi::OnRoutePacket (Mac name; 0x0049c6c7)

extern "C" char g_0x0062ffe0[];   // EmptyStringValue

extern "C" int  __cdecl Util_AllocateString(char* s);                                // 0x0049ce1d; Util_AllocateString

// label: the handler's interface -- the object CEverQuest hands the ctor (mHandler). Mac names only some of its
// slots (slot 0 CshOnLoginConfirm), so the slots keep their offsets as names; the struct holds no data.
struct ChanEvents {
    virtual void f0(char enabled) = 0;                                             // +0x00
    virtual void f4(const byte* message, char* target, int code, const byte* sender, int flag) = 0;         // +0x04
    virtual void f8(const byte* message, int messageLen, char* target, int code, const byte* sender, int flag) = 0;// +0x08
    virtual void fC(const byte* name, int idx, const byte* channel) = 0;                  // +0x0c
    virtual void f10(const byte* name, int idx, const byte* channel) = 0;                 // +0x10
    virtual void f14() = 0;                                                        // +0x14
    virtual void f18(const uint* p, uint v) = 0;                                   // +0x18
};


// 0x0049c6c7
void ChannelServerApi::OnRoutePacket(UdpLibrary::UdpConnection* con, const byte* data, int dataLen)
{
    char buffer[0x108];
    const byte** const msgPtr = (const byte**)(buffer + 0x104);
    int*   const msgLen = (int*)(buffer + 0x100);
    int value;
    int cmdType = *data;
    const byte** pp2 = &data;
    const byte* cursor = *pp2;

    switch (cmdType) {
    case 7: {
        char* target = (char*)cursor + 1;
        value = strlen(target);  // 0x005c69d0
        data = (byte*)target + value + 1;
        value = strlen((char*)data);  // 0x005c69d0
        *msgPtr = data + value + 1;
        *msgLen = (cursor - *msgPtr) + dataLen;
        dataLen = (int)((uint)dataLen & 0xffffff00);
        if (_stricmp((char*)data, mUserName) == 0)  // 0x005ca3d0
            *(char*)&dataLen = 1;
        if (_strnicmp((char*)data, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
            data = data + mServerPrefixLen;
        if (*target == 0) {
            ChanEvents* pE1 = ((ChanEvents*)mHandler);
            pE1->f8(*msgPtr, *msgLen, g_0x0062ffe0, -1, data, dataLen);
            if (pE1 != 0)
                break;
        } else if (*target == 0x24) {
            target = target + 1;
            if (_stricmp(target, mUserName) == 0) {  // 0x005ca3d0
                target = target + mServerPrefixLen;
                ((ChanEvents*)mHandler)->f8(*msgPtr, *msgLen, target, -4, data, dataLen);
                if (target != 0)
                    break;
            } else {
                if (_strnicmp(target, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
                    target = target + mServerPrefixLen;
                ChanEvents* pE3 = ((ChanEvents*)mHandler);
                pE3->f8(*msgPtr, *msgLen, target, -3, data, dataLen);
                if (pE3 != 0)
                    break;
            }
        } else {
            if (_strnicmp(target, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
                target = target + mServerPrefixLen;
            int idx = GetChannelNumber(target);   // 0x0049cdaf
            ChanEvents* pEv = ((ChanEvents*)mHandler);
            if (idx >= 0) {
                pEv->f8(*msgPtr, *msgLen, target, idx, data, dataLen);
                return;
            }
            pEv->f8(*msgPtr, *msgLen, target, -2, data, dataLen);
            if (pEv != 0)
                break;
        }
        break;
    }
    case 6: {
        uint status = cursor[1];
        const uint* pu6 = (const uint*)(cursor + 2);
        SetBuddyStatus((const char*)pu6, status);   // 0x0049cb4e
        SortBuddyList();   // 0x0049cb32
        ((ChanEvents*)mHandler)->f18(pu6, status);
        break;
    }
    case 5: {
        cursor = cursor + 1;
        value = strlen((char*)cursor);  // 0x005c69d0
        const byte* secondName = cursor + value + 1;
        if (_strnicmp((char*)secondName, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
            secondName = secondName + mServerPrefixLen;
        if (_strnicmp((char*)cursor, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
            cursor = cursor + mServerPrefixLen;
        value = GetChannelNumber((char*)cursor);   // 0x0049cdaf
        if (value >= 0)
            ((ChanEvents*)mHandler)->f10(secondName, value, cursor);
        break;
    }
    case 4: {
        cursor = cursor + 1;
        value = strlen((char*)cursor);  // 0x005c69d0
        const byte* secondName = cursor + value + 1;
        if (_strnicmp((char*)secondName, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
            secondName = secondName + mServerPrefixLen;
        if (_strnicmp((char*)cursor, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
            cursor = cursor + mServerPrefixLen;
        value = GetChannelNumber((char*)cursor);   // 0x0049cdaf
        if (value >= 0)
            ((ChanEvents*)mHandler)->fC(secondName, value, cursor);
        break;
    }
    case 3: {
        cursor = cursor + 1;
        value = strlen((char*)cursor);  // 0x005c69d0
        const byte* sender = cursor + value + 1;
        int len2 = strlen((char*)sender);  // 0x005c69d0
        data = (byte*)((uint)data & 0xffffff00);
        dataLen = (int)(sender + len2 + 1);
        if (_stricmp((char*)sender, mUserName) == 0)  // 0x005ca3d0
            *(char*)&data = 1;
        if (_strnicmp((char*)sender, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
            sender = sender + mServerPrefixLen;
        if (*cursor == 0) {
            ((ChanEvents*)mHandler)->f4((byte*)dataLen,g_0x0062ffe0, -1, sender, (int)data);
        } else if (*cursor == 0x24) {
            cursor++;
            if (_stricmp((char*)cursor, mUserName) == 0) {  // 0x005ca3d0
                cursor = cursor + mServerPrefixLen;
                ((ChanEvents*)mHandler)->f4((byte*)dataLen,(char*)cursor, -4, sender, (int)data);
                if (cursor != 0)
                    break;
            } else {
                if (_strnicmp((char*)cursor, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
                    cursor = cursor + mServerPrefixLen;
                ((ChanEvents*)mHandler)->f4((byte*)dataLen,(char*)cursor, -3, sender, (int)data);
            }
        } else {
            ((const byte**)(buffer + 0x100))[1] = cursor;
            if (_strnicmp((char*)cursor, mServerPrefix, mServerPrefixLen) == 0)  // 0x005d6660
                cursor = cursor + mServerPrefixLen;
            else
                cursor = ((const byte**)(buffer + 0x100))[1];
            int idx = GetChannelNumber((char*)cursor);   // 0x0049cdaf
            ChanEvents* pEc = ((ChanEvents*)mHandler);
            if (idx >= 0) {
                pEc->f4((byte*)dataLen,(char*)cursor, idx, sender, (int)data);
                return;
            }
            pEc->f4((byte*)dataLen,(char*)cursor, -2, sender, (int)data);
            if (pEc != 0)
                break;
        }
        break;
    }
    case 2: {
        FreeChannelList();   // 0x0049c5fb
        cursor = cursor + 1;
        data = cursor;
        while (*data != 0) {
            GetNextField(buffer, 0x100, (char** )(&data), ',');   // 0x0049ce9f
            mChannelList = (char**)SmartResize(mChannelList, mChannelCount * 4 + 4, 0x40);   // 0x0049ce41
            int s = Util_AllocateString(buffer);   // 0x0049ce1d
            mChannelList[mChannelCount] = (char*)s;
            mChannelCount = mChannelCount + 1;
        }
        ((ChanEvents*)mHandler)->f14();
        break;
    }
    case 1: {
        mLoggedIn = (cursor[1] != 0);
        ((ChanEvents*)mHandler)->f0(mLoggedIn);
        break;
    }
    }
}

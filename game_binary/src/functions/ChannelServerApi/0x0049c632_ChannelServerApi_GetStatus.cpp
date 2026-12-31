
// 0x0049c632 ChannelServerApi::GetStatus: 0 no connection, 2 negotiating, 1 logged in, 3 connected but not logged in
// thiscall, RET 0 (no stack args), ECX=this, returns int
// Original layout: null check -> switch with SUB 0/JZ/DEC/JNZ
// case1 body before case0, default=return 0
#include "UdpConnection.h"
#include "ChannelServerApi.h"
int ChannelServerApi::GetStatus()   // 0x0049c632
{
    int result = 0;
    UdpLibrary::UdpConnection* p = mConnection;
    if (p) {
        switch (p->mStatus) {
        case 0:
            return 2;
        case 1:
            if (mLoggedIn)
                return 1;
            return 3;
        }
    }
    return result;
}

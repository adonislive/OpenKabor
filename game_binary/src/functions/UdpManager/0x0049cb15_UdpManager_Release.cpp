#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
// 0x0049cb15 UdpManager_Release
// MMOBUGS's list (EQClasses.cpp:3053) names it as our code does; the label was ours, decrementReferenceCountAndDelete.

// 0x0049cb15
void UdpLibrary::UdpManager::Release()
{
    mRefCount--;
    if (mRefCount == 0 && this != 0) {
        this->~UdpManager();
        ::operator delete(this);  // 0x005c63b3
    }
}

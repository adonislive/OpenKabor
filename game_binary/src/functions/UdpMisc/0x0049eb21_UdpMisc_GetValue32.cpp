#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x0049eb21 UdpMisc_GetValue32
// MMOBUGS's list names it as our code does (UdpMisc::GetValue32, EQClasses.cpp:3251); the label was ours,
// extractUInt32FromBytes.
unsigned int UdpLibrary::UdpMisc::GetValue32(unsigned char* ptr) {
    return ((unsigned int)ptr[0] << 24) | ((unsigned int)ptr[1] << 16) |
           ((unsigned int)ptr[2] << 8) | (unsigned int)ptr[3];
}

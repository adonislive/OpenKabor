#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "EQ_PC.h"
// 0x0052864f CEverQuest::ProcessMBox
// The parameter widths of its CEverQuest::HandleWorldMessage 0x004e829f call: the original masks both of the last two
// args to 32 bits before pushing:
//   0x0105 lea eax,[ebp-2] ; 0x0108 movzx edi,ax   (szm2 materialised zero-extended at its DEF)
//   0x012a movzx eax, word ptr [esi] ; 0x012d push eax
// Declared unsigned short, c2 pushes the raw value and defers the mask:
//   0x00fb lea edi,[ebp-2] (no movzx) ; 0x010d movzx eax,di (mask at the USE)
//   0x0125 mov ax, word ptr [esi]     (16-bit load, upper EAX left stale)
// A 16-bit param lets c2 skip the extension; a 32-bit param forces it. Widen msgType/size to int.

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" int  g_0x00805ca8;   // g_rdp (rdplib.h; its globals block says why the type stays)
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int  g_0x007914b8;

// rdp_receive 0x0055def0 (rdplib.h)
// msg_arrival_get_sender 0x005615a0 (rdplib.h)
// connection_app_ptr 0x0055ecb0 (rdplib.h)
// msg_arrival_get_size 0x00561570 (rdplib.h)
// connection_close 0x0055eac0 (rdplib.h)
// msg_arrival_has_fin 0x005615b0 (rdplib.h)
// connection_connected 0x0055eca0 (rdplib.h)
int __cdecl fdebug(const char* fmt, ...);   // fdebug -- the definer's C++ declaration; 0x00564b10
// msg_arrival_get_data 0x00561580 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*); // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*); // 0x005e313c LeaveCriticalSection

#include "CEverQuest.h"

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" char strings_ProcessMBoxFinishedReadBytesProcessedMes[];   // 0x00612290
int CEverQuest::ProcessMBox()   // 0x0052864f
{
    int zero = 0;
    int totalBytesProcessed = zero;
    int otherCounter = zero;
    int result = 1;

    if (passed_solo != 0) {
        return result;
    }
    {
        int messagePtr = (int)rdp_receive((rdp_t*)g_rdp, (unsigned int)zero);   // 0x0055def0
        while (messagePtr != zero) {
            int senderId = (int)msg_arrival_get_sender((msg_arrival_t*)messagePtr);   // 0x005615a0
            if (senderId != zero) {
                int* connectionPtr = ((int*)connection_app_ptr((connection_t*)(senderId)));   // 0x0055ecb0
                unsigned short messageSize = ((unsigned short)msg_arrival_get_size((msg_arrival_t*)messagePtr));   // 0x00561570
                if (*connectionPtr == 0) {
                    connection_close((connection_t*)senderId, 0, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
                }
                if (messageSize < 2) {
                    if (((int)msg_arrival_has_fin((msg_arrival_t*)messagePtr)) != 0 || connection_connected((connection_t*)(senderId)) == 0) {   // 0x005615b0 msg_arrival_has_fin; 0x0055eca0 connection_connected
                        fdebug(strings_ProcessMBoxFinishedReadBytesProcessedMes + 88, ((int)msg_arrival_has_fin((msg_arrival_t*)messagePtr)), connection_connected((connection_t*)(senderId)));   // 0x00564b10 fdebug; 0x006122e8; 0x005615b0 msg_arrival_has_fin; 0x0055eca0 connection_connected
                        if (g_pCharInfo != 0) {
                            fdebug(strings_ProcessMBoxFinishedReadBytesProcessedMes + 64, g_pCharInfo->Name);   // 0x00564b10 fdebug; 0x006122d0
                        }
                        if (g_world != 0) {
                            connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
                            g_world = 0;
                        }
                    }
                } else {
                    int dataPtr = (int)msg_arrival_get_data((msg_arrival_t*)messagePtr);   // 0x00561580
                    unsigned short szm2 = (unsigned short)(messageSize - 2);
                    totalBytesProcessed += messageSize + szm2;
                    EnterCriticalSection((void*)&g_0x007914b8); // 0x005e3138
                    result = this->HandleWorldMessage((connection_t*)(senderId), *(unsigned short*)dataPtr, (char*)(dataPtr + 2), szm2); // 0x004e829f
                    if (result != zero) {
                        otherCounter++;
                    }
                    LeaveCriticalSection((void*)&g_0x007914b8); // 0x005e313c
                }
            }
            fast_free((void*)(messagePtr));
            if (result == zero)
                break;
            messagePtr = (int)rdp_receive((rdp_t*)g_rdp, (unsigned int)zero);   // 0x0055def0
        }

        if (totalBytesProcessed > zero) {
            EQTRACE(2, (int)strings_ProcessMBoxFinishedReadBytesProcessedMes, totalBytesProcessed, otherCounter);   // 0x00402314; 0x00612290
        }
    }
    return result;
}

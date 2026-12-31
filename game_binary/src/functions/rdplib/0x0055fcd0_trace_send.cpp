// COMPILE_FLAGS: /Og /Ot /Oy
// 0x0055fcd0 trace_send

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" int __stdcall setsockopt(int, int, int, void*, unsigned int);   // 0x0056cf90 _setsockopt@20 (library_names.h:147; WSOCK32 linker stub; this file's types kept)
extern "C" int __stdcall WSAGetLastError();   // 0x0056cfc0 _WSAGetLastError@0 (library_names.h:155; WSOCK32 linker stub)
// net_strerror 0x00563cc0 (rdplib.h)
extern "C" int __stdcall sendto(int, char*, int, int, void*, int);   // 0x0056cfcc _sendto@24 (library_names.h:157; WSOCK32 linker stub; this file's types kept)

extern "C" void * __cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)


#pragma optimize("gty", on)
// 0x0055fcd0
unsigned int __cdecl trace_send(connection_t* connection)
{
    connection_t* conn = connection;
    
    int scaledIdx = *(volatile int*)&connection->trace_next_index * sizeof(trace_probe_t);
    int baseRec = (int)conn->trace_probes;
    int* record = (int*)(baseRec + scaledIdx);   // this probe's trace_probe_t

    ((trace_probe_t*)record)->time_sent = ((int)time_get_ms() /* 0x00562fe0 */);

    ((trace_probe_t*)record)->ttl = (unsigned char)conn->trace_next_ttl;

    unsigned char seqv = (unsigned char)conn->trace_next_index;
    unsigned char pkt;

    // Source shape: a nested scope around ttlValue, sockv, the pkt store and the call, with sockv declared after
    // ttlValue, puts the address in EDX (+0x34) and the socket in EAX (+0x3E).
    int r1;
    {
        int ttlValue = ((trace_probe_t*)record)->ttl;
        int sockv = conn->trace_socket;
        pkt = seqv;
        r1 = setsockopt(sockv, 0, 7, &ttlValue, 4u);   // 0x0056cf90
    }
    if (r1 != 0) {
        net_strerror(WSAGetLastError());   // 0x0056cfc0
        conn->trace_pass = 3;
        return r1;
    }

    // Source shape: `one` is declared below sockv2, so its value is created later
    int sockv2 = conn->trace_socket;
    int one = 1;
    char* addrp = (char*)&conn->trace_remote_addr;
    // Source shape: a separate variable for the sendto result (sendRes)
    int sendRes = sendto(sockv2, (char*)&pkt, one, 0, addrp, 0x10);   // 0x0056cfcc
    if (sendRes == one) {
        // label: vb points at trace_next_ttl and indexes the trace fields from there, as the original addresses them:
        // [0] trace_next_ttl, [1] trace_max_ttl, [2] trace_pass, [3] trace_next_index, [-4] trace_en_route
        unsigned int* vb = &conn->trace_next_ttl;
        unsigned int maxc = vb[1];
        vb[0] = vb[0] + 1;
        if (vb[0] > maxc) {
            vb[0] = one;
            vb[2] = vb[2] + 1;
        }
        vb[3] = conn->trace_next_index + 1;
        vb[-4] = one;
        conn->trace_time = ((int)time_get_ms() /* 0x00562fe0 */);
    } else {
        net_strerror(WSAGetLastError());   // 0x0056cfc0
        memset(record, 0, 0x10);
    }

    // Source shape: a nested scope around the last setsockopt call
    int result;
    {
        sockv2 = conn->trace_socket;
        result = setsockopt(sockv2, 0, 7, &conn->trace_udp_ttl, 4u);   // 0x0056cf90
    }
    if (result != 0) {
        net_strerror(WSAGetLastError());   // 0x0056cfc0
        conn->trace_pass = 3;
    }
    return result;
}

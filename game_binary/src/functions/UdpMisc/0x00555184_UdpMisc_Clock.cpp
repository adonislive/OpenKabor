extern int g_0x00806178;     // the high half Clock puts above GetTickCount: one more each time the tick count wraps
extern __int64 g_0x00806180; // the last stamp Clock returned
// 0x00555184 UdpMisc::Clock (Mac, PPC, 2003)
// Source shape: both arms of `if (last.hi != 1)` hold the whole rest of the function, written the same. The test reads
// the stamp's high half while it is live, and c2 cross-jumps the two arms into one copy.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount

static __inline int HiOf(const __int64& v) { return *((int*)&v + 1); }

#include "UdpMisc.h"
__int64 UdpLibrary::UdpMisc::Clock(void)   // 0x00555184
{
    int count = g_0x00806178;
    unsigned long tick = GetTickCount(); // 0x005e3118
    __int64 last;
    *(unsigned*)&last = *(unsigned*)&g_0x00806180;
    if (tick != 0) goto L1;
L1:
    __int64 now = ((__int64)count << 32) | tick;
    *((int*)&last + 1) = *((int*)&g_0x00806180 + 1);
    if (*((int*)&last + 1) != 1) {
        __int64 d = last - 1000000;
        unsigned dlo = (unsigned)d;
        int dhi = *((int*)&d + 1);
        int nhi = (int)((unsigned __int64)now >> 32);
        unsigned nlo = (unsigned)now;
        int hi;
        if (nhi <= dhi && (nhi < dhi || nlo < dlo)) {
            g_0x00806178 = count + 1;
            hi = HiOf(now);
        } else {
            hi = *((int*)&now + 1);
        }
        __int64 r;
        *(unsigned*)&r = nlo;
        *((int*)&r + 1) = hi;
        g_0x00806180 = r;
        return r;
    } else {
        __int64 d = last - 1000000;
        unsigned dlo = (unsigned)d;
        int dhi = *((int*)&d + 1);
        int nhi = (int)((unsigned __int64)now >> 32);
        unsigned nlo = (unsigned)now;
        int hi;
        if (nhi <= dhi && (nhi < dhi || nlo < dlo)) {
            g_0x00806178 = count + 1;
            hi = HiOf(now);
        } else {
            hi = *((int*)&now + 1);
        }
        __int64 r;
        *(unsigned*)&r = nlo;
        *((int*)&r + 1) = hi;
        g_0x00806180 = r;
        return r;
    }
}

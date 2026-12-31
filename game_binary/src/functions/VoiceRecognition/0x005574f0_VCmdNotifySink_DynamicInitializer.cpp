#include "VCmdNotifySink.h"   // data close-out: the static object 0x008063c0 is a VCmdNotifySink

// 0x005574f0 VCmdNotifySink_DynamicInitializer
struct Fwd_0x005574f0 {
};

extern "C" Fwd_0x005574f0 g_VCmdNotifySink;   // 0x008063c0

#include "Util.h"
void VCmdNotifySink_DynamicInitializer()   // 0x005574f0
{
    ((VCmdNotifySink*)(&g_VCmdNotifySink))->VCmdNotifySink::VCmdNotifySink(); // 0x008063c0; 0x0055868a
}

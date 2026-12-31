// data close-out: the static VCmdNotifySink 0x008063c0's atexit thunk calls the real dtor (VCmdNotifySink.h)
#include "VCmdNotifySink.h"
extern "C" char g_VCmdNotifySink[];   // 0x008063c0

void VCmdNotifySink_AtexitDestructor() { ((VCmdNotifySink*)((g_VCmdNotifySink)))->~VCmdNotifySink(); }   // 0x00557506; 0x00558697; 0x008063c0

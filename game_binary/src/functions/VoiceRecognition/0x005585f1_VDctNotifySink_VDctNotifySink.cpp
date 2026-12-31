
#include "VDctNotifySink.h"   // the class
// 0x005585f1 VDctNotifySink::VDctNotifySink (our earlier file name InitializeDirectSoundCallback)
VDctNotifySink::VDctNotifySink()   // 0x005585f1, refCount in the init list: eqgame stores it before the vptr
    : refCount(0)
{
}

// VDctNotifySink's slots that eqgame folds into shared return-0 stubs (SAPI 4 IVDctNotifySink names)

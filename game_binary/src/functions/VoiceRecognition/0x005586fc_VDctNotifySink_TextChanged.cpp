int __stdcall ProcessDictationText(int p1);   // definer's C++ declaration; 0x005583fe

#include "VDctNotifySink.h"
// 0x005586fc VDctNotifySink::TextChanged (slot 7; our earlier file name no_op_return_zero_next)
int __stdcall VDctNotifySink::TextChanged(unsigned long x)   // slot 7, 0x005586fc
{
    return ProcessDictationText((int)x);   // 0x005583fe
}

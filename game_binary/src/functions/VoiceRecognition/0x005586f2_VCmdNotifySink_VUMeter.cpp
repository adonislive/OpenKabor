
// 0x005586f2 VCmdNotifySink::VUMeter (slot 9): return 0, RET 8; AttribChanged (slot 10), Interference (slot 11) and
// ReturnZeroStdcall are folded on it (our earlier file name EQ_Character_NoMezMe_next)
//   xor eax, eax  (XOR is always-cheap zero load — both /Os and /Ot)
//   ret 8
// __stdcall, 2 args, returns 0

int __stdcall ReturnZeroStdcall(int a, int b)   // 0x005586f2
{
    return 0;
}

#include "VCmdNotifySink.h"
int __stdcall VCmdNotifySink::VUMeter(unsigned short wLevel)   // VCmdNotifySink vtable 0x005e8fb8 slot 9 = 0x005586f2: the same code (return 0, RET 8), folded (compiler_generated.txt fold line)
{
    return 0;
}

int __stdcall VCmdNotifySink::AttribChanged(unsigned int dwAttribute)   // VCmdNotifySink vtable 0x005e8fb8 slot 10 = 0x005586f2: the same code (return 0, RET 8), folded (compiler_generated.txt fold line)
{
    return 0;
}

int __stdcall VCmdNotifySink::Interference(unsigned int dwType)   // VCmdNotifySink vtable 0x005e8fb8 slot 11 = 0x005586f2: the same code (return 0, RET 8), folded (compiler_generated.txt fold line)
{
    return 0;
}

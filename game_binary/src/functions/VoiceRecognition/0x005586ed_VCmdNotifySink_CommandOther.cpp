
// 0x005586ed VCmdNotifySink::CommandOther (slot 4): return 0, RET 0xC; MenuActivate (slot 6), EQ_Character_NoMezMe and
// CCursorAttachment::WndNotification are folded on it
extern "C" int __stdcall EQ_Character_NoMezMe(int p0, int p1, int p2) { return 0; }   // 0x005586ed

#include "CCursorAttachment.h"
int CCursorAttachment::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // CCursorAttachment vtable 0x005e4c44 slot 33 = 0x005586ed: the same code (return 0, RET 0xC), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "VCmdNotifySink.h"
int __stdcall VCmdNotifySink::CommandOther(void* pName, char* pszCommand)   // VCmdNotifySink vtable 0x005e8fb8 slot 4 = 0x005586ed: the same code (return 0, RET 0xC), folded (compiler_generated.txt fold line)
{
    return 0;
}

int __stdcall VCmdNotifySink::MenuActivate(void* pName, int bActive)   // VCmdNotifySink vtable 0x005e8fb8 slot 6 = 0x005586ed: the same code (return 0, RET 0xC), folded (compiler_generated.txt fold line)
{
    return 0;
}

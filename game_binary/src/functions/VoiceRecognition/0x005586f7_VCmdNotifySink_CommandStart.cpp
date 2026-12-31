
// 0x005586f7 VCmdNotifySink::CommandStart (slot 5): return 0, RET 4; UtteranceBegin (slot 7), UtteranceEnd (slot 8),
// EQ_Character_ResistsStun and CChatWindow / CContextMenu::OnKillFocus are folded on it (our earlier name no_op_return_zero)
extern "C" int __stdcall EQ_Character_ResistsStun(int p0) { return 0; }   // 0x005586f7

#include "CChatWindow.h"
int CChatWindow::OnKillFocus(CXWnd* next)   // CChatWindow vtable 0x005e44dc slot 42 = 0x005586f7: the same code (return 0, RET 4), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CContextMenu.h"
int CContextMenu::OnKillFocus(CXWnd* next)   // CContextMenu vtable 0x005e4a24 slot 42 = 0x005586f7: the same code (return 0, RET 4), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "VCmdNotifySink.h"
int __stdcall VCmdNotifySink::CommandStart()   // VCmdNotifySink vtable 0x005e8fb8 slot 5 = 0x005586f7: the same code (return 0, RET 4), folded (compiler_generated.txt fold line)
{
    return 0;
}

int __stdcall VCmdNotifySink::UtteranceBegin()   // VCmdNotifySink vtable 0x005e8fb8 slot 7 = 0x005586f7: the same code (return 0, RET 4), folded (compiler_generated.txt fold line)
{
    return 0;
}

int __stdcall VCmdNotifySink::UtteranceEnd()   // VCmdNotifySink vtable 0x005e8fb8 slot 8 = 0x005586f7: the same code (return 0, RET 4), folded (compiler_generated.txt fold line)
{
    return 0;
}


// 0x004187e6 CXRect_Width (16B = 6B body + 10B trailing CALL/JMP funclet)
// MMOBUGS's list's name (EQClasses.h:5049, int CXRect::Width(void)const); Mac and PPC have no out-of-line CXRect::Width.
// Ours: GetRectWidth, on the stand-in stub_0x004187e6. It returns right - left. Callers: the CContextMenu constructor
// 0x00417785, CEditWnd::FillIndexArray 0x005a2570, CEditWnd::DrawCaret 0x005a2f40, CEverQuest::DisplayScreen 0x00538ce6,
// CListWnd::DrawItem 0x0057a2e0, CListWnd::GetItemHeight 0x0057b6d0, CTabWnd::DrawTab 0x00593f80,
// CTimeLeftWnd::Draw 0x00437dad.
//
// Disassembly:
//   004187e6  8b 41 08              MOV  EAX, [ECX+0x08]  ; rect.right
//   004187e9  2b 01                 SUB  EAX, [ECX]        ; rect.right - rect.left
//   004187eb  c3                    RET
//   004187ec  e8 05 00 00 00        CALL 0x004187f6
//   004187f1  e9 20 00 00 00        JMP  0x00418816  -- tail call

#include "CXRect.h"

int CXRect::Width() const { return right - left; }   // 0x004187e6

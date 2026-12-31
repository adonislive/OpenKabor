// 0x00416d99 CContainerWnd_OnProcessFrame -- tail-call (jmp) to CXWnd::OnProcessFrame (0x00573490)
// CContainerWnd::OnProcessFrame: Mac (__ZN13CContainerWnd14OnProcessFrameEv), PPC (OnProcessFrame__13CContainerWndFv) and
// MMOBUGS's list (EQClasses.h:1348). It sits in CContainerWnd's part of the binary, between PostDraw 0x00416cfc and
// WndNotification 0x00416d9e, so it is this file's primary. Until the primary was
// CConfirmationDialog::OnProcessFrame 0x00416d99 (below); that class's part ends with its static-init chain at
// 0x0041633b. The other bodies below are the same code (the CXWnd::OnProcessFrame 0x00573490 tail jump), folded onto it
// (compiler_generated.txt fold lines).
#include "CContainerWnd.h"

int CContainerWnd::OnProcessFrame()   // 0x00416d99 (CContainerWnd vtable 0x005e4920 slot 43)
{
    return CXWnd::OnProcessFrame();   // 0x00573490
}

#include "CConfirmationDialog.h"
int CConfirmationDialog::OnProcessFrame()   // 0x00416d99: the same code (the CXWnd::OnProcessFrame tail jump), folded (compiler_generated.txt fold line); this file's primary until (Mac / PPC CConfirmationDialog::OnProcessFrame(); once a free g_0x00416d99() jumping to the C name g_0x00573490)
{
    return CXWnd::OnProcessFrame();   // 0x00573490
}

#include "CGiveWnd.h"
int CGiveWnd::OnProcessFrame()   // CGiveWnd vtable 0x005e536c slot 43 = 0x00416d99: the same code (the CXWnd::OnProcessFrame tail jump), folded (compiler_generated.txt fold line)
{
    return CXWnd::OnProcessFrame();   // 0x00573490
}

#include "CItemDisplayWnd.h"
int CItemDisplayWnd::OnProcessFrame()   // CItemDisplayWnd vtable 0x005e5a98 slot 43 = 0x00416d99: the same code (the CXWnd::OnProcessFrame tail jump), folded (compiler_generated.txt fold line)
{
    return CXWnd::OnProcessFrame();   // 0x00573490
}

#include "CQuantityWnd.h"
int CQuantityWnd::OnProcessFrame()   // CQuantityWnd vtable 0x005e6620 slot 43 = 0x00416d99: the same code (the CXWnd::OnProcessFrame tail jump), folded (compiler_generated.txt fold line)
{
    return CXWnd::OnProcessFrame();   // 0x00573490
}

#include "CVideoModesWnd.h"
int CVideoModesWnd::OnProcessFrame()   // CVideoModesWnd vtable 0x005e7584 slot 43 = 0x00416d99: the same code (the CXWnd::OnProcessFrame tail jump), folded (compiler_generated.txt fold line)
{
    return CXWnd::OnProcessFrame();   // 0x00573490
}

#include "CSocialEditWnd.h"
int CSocialEditWnd::OnProcessFrame()   // CSocialEditWnd vtable 0x005e6c40 slot 43 = 0x00416d99: the same code (the CXWnd::OnProcessFrame tail jump), folded (compiler_generated.txt fold line)
{
    return CXWnd::OnProcessFrame();   // 0x00573490
}

// 0x00413b14 CChatWindow_Draw
// CChatWindow::Draw: Mac (__ZNK11CChatWindow4DrawEv), PPC (Draw__11CChatWindowCFv) and MMOBUGS's list (EQClasses.h:1161,
// int Draw(void) const). It sits in CChatWindow's part of the binary, between AddOutputText 0x004139a2 and Deactivate
// 0x00413b17, so it is this file's primary. Until the primary was ReturnZero 0x00413b14 (below), and the
// file was named after a Mac and PPC free function (DemoFlycamCollsnCallbackForSkitter, not in our code). The other
// bodies below are the same code (return 0), folded onto it (compiler_generated.txt fold lines).
#include "CChatWindow.h"
int CChatWindow::Draw()   // 0x00413b14 (CChatWindow vtable 0x005e44dc slot 3)
{
    return 0;
}

extern "C" int __cdecl ReturnZero() {   // 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line); this file's primary until. Its C users (0x004b3b8a, 0x004b3c45, 0x004c7a3e) and the dedefine.txt renames reach it by this name
    return 0;
}

#include "CBazaarSearchWnd.h"
int CBazaarSearchWnd::Draw()   // CBazaarSearchWnd vtable 0x005e3a8c slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CCharacterCreation.h"
int CCharacterCreation::Draw()   // CCharacterCreation vtable 0x005e42b0 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CCharacterSelect.h"
int CCharacterSelect::Draw()   // CCharacterSelect vtable 0x005e43b4 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CCompassWnd.h"
int CCompassWnd::Draw()   // CCompassWnd vtable 0x005e46f8 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CContextMenuManager.h"
int CContextMenuManager::OnProcessFrame()   // CContextMenuManager vtable 0x005e4b44 slot 43 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CFacePick.h"
int CFacePick::Draw()   // CFacePick vtable 0x005e4e4c slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CGroupWnd.h"
int CGroupWnd::Draw()   // CGroupWnd vtable 0x005e5470 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CInventoryWnd.h"
int CInventoryWnd::Draw()   // CInventoryWnd vtable 0x005e5884 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CHotButtonWnd.h"
int CHotButtonWnd::Draw()   // CHotButtonWnd vtable 0x005e5678 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CInspectWnd.h"
int CInspectWnd::Draw()   // CInspectWnd vtable 0x005e5780 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CMusicPlayerWnd.h"
int CMusicPlayerWnd::Draw()   // CMusicPlayerWnd vtable 0x005e5eb4 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CPlayerNotesWnd.h"
int CPlayerNotesWnd::Draw()   // CPlayerNotesWnd vtable 0x005e6418 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CQuantityWnd.h"
int CQuantityWnd::Draw()   // CQuantityWnd vtable 0x005e6620 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CSpellBookWnd.h"
int CSpellBookWnd::Draw()   // CSpellBookWnd vtable 0x005e6e48 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "SampleSound.h"   // SampleSound's slot 6 (Mac WaveInstance::GetType: 0), defined here for the twin below
InstanceType SampleSound::GetType()   // SampleSound vtable 0x005e8e24 slot 6 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return (InstanceType)0;
}

#include "CVideoModesWnd.h"
int CVideoModesWnd::Draw()   // CVideoModesWnd vtable 0x005e7584 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CTrackingWnd.h"
int CTrackingWnd::Draw()   // CTrackingWnd vtable 0x005e726c slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

#include "CSocialEditWnd.h"
int CSocialEditWnd::Draw()   // CSocialEditWnd vtable 0x005e6c40 slot 3 = 0x00413b14: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return 0;
}

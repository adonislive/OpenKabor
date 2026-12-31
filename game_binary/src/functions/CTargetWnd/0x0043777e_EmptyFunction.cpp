
// 0x0043777e EmptyFunction
// The empty function many classes share; the file follows the function its code defines first. Zeal and MMOBUGS name
// nothing at this address (MMOBUGS's list puts CTargetWnd::Init, EQClasses.cpp:818, in its run of empty functions, :791-821).
// The file was resize_window__resetwindows; the /resetwindows command's entry points here (CEverQuest_data.cpp:2159).
// CTargetWnd::Activate 0x0043777f calls it first.
void __cdecl EmptyFunction(void)   // 0x0043777e
{
    return;
}

#include "UdpManager.h"   // UdpLibrary::UdpManager (UDP)
// 0x0043777e (also: UdpLibrary::UdpManager::ProcessIcmpErrors -- empty on WIN32 in the 2003 source, called by UdpManager::GiveTime
// 0x005518d3; the same code as this function, so eqgame keeps one copy; the decided form for identical-code folds:
// both defined here, the first carries the marker)
void UdpLibrary::UdpManager::ProcessIcmpErrors()
{
}

#include "CEverQuest.h"
void CEverQuest::CshOnChannelListChange()   // CEverQuest vtable 0x005e8d74 slot 5 = 0x0043777e: the same code (empty), folded (compiler_generated.txt fold line)
{
}

#include "CInvSlotMgr.h"
void CInvSlotMgr::Process()   // 0x0043777e: the same code (empty), folded; DoPassageOfTime 0x004c131d calls it each frame
{
}

#include "CChatManager.h"
void CChatManager::Process()   // 0x0043777e: the same code (empty), folded; DoPassageOfTime 0x004c131d calls it each frame
{
}

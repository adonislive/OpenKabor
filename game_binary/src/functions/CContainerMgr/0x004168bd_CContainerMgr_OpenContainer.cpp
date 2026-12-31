#include "EqSoundManager.h"
#include "CContainerWnd.h"
// 0x004168bd CContainerMgr_OpenContainer
// Zeal's name at this address (game_ui.h:770-771, game_functions.h:73); Mac
// (__ZN13CContainerMgr13OpenContainerEP12EQ_Containeri), PPC and MMOBUGS's list (EQClasses.h:1327) too. Ours was
// openContainer, lower case.
class EqSoundManager;

#include "EQ_Container.h"
#include "CContainerMgr.h"

void CContainerMgr::OpenContainer(EQ_Container* container, int param2)   // 0x004168bd
{
    CContainerWnd* wnd = GetFreeContainerWnd();   // 0x00416345
    if (wnd) {
        int soundId = 0x91;
        unsigned char type = container->Combine;
        if (type >= 6) {
            if (type <= 7 || type == 0xA || type == 0xF) {
                soundId = 0x86;
            } else if (type > 0x11) {
                if (type <= 0x14 || type == 0x16) {
                    soundId = 0x86;
                }
            }
        }
        g_pEqSoundManager->WavePlay(soundId, 0); // 0x004d518b
        container->Open();   // Open 0x004cd7ad
        wnd->SetContainer(container, param2); // 0x0041717d
        wnd->Activate(); // 0x0041f6d3
    }
}

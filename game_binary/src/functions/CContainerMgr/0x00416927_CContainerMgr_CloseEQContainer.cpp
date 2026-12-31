#include "EqSoundManager.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "CContainerMgr.h"

// 0x00416927 CContainerMgr_CloseEQContainer
// Mac (__ZN13CContainerMgr16CloseEQContainerEP12EQ_Container), PPC (CloseEQContainer__13CContainerMgrFP12EQ_Container)
// and MMOBUGS's list (EQClasses.h:1326). Ours was closeEQContainer, lower case.
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x007d0258;

#include "EQ_Container.h"
#include "EQMisc.h"   // g_WaitingForNPC
#include "Packets.h"   // chestLock, message 0x40D7 out
void CContainerMgr::CloseEQContainer(EQ_Container* param)   // 0x00416927
{
    param->Close();   // Close 0x004cd7c5

    int soundId = 0x91;
    unsigned char type = param->Combine;
    if (type >= 6) {
        if (type <= 7 || type == 0xa || type == 0xf) {
            soundId = 0x85;
        } else if (type > 0x11) {
            if (type <= 0x14 || type == 0x16) {
                soundId = 0x85;
            }
        }
    }
    g_pEqSoundManager->WavePlay(soundId, 0); // 0x004d518b

    int cont = (int)WorldContainer;
    if (cont != 0 && cont == (int)param) {
        chestLock pkt;   // message 0x40D7: close this world container
        pkt.id = (short)g_pSelf->SpawnId;
        pkt.status = 0;
        pkt.sernbr = WorldContainerItemId;
        send_message((int)&g_world, OP_ClickObjectAction, &pkt, sizeof(pkt), 1);   // 0x0054e51a

        ClearWorldContainerItems(); // 0x0041687c

        int cont2 = (int)WorldContainer;
        if (cont2 != 0) {
            ((EQ_Container*)cont2)->~EQ_Container();   // ~EQ_Container 0x004cd789
            ::operator delete((void*)cont2);  // 0x005c63b3
        }
        WorldContainer = 0;
        WorldContainerItemId = 0;
        g_WaitingForNPC = 0;
    }
}

#include "CContainerWnd.h"

// 0x00416d9e CContainerWnd_WndNotification - test v1
#pragma optimize("s", on)

class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager

#include "EQ_Container.h"

#include "CContainerMgr.h"




#include "CSidlScreenWnd.h"
int CContainerWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00416d9e
{
    if (msg == 9) {
        if (pContainerInfo != 0) {
            g_pContainerMgr->CloseContainer(pContainerInfo, 0);   // 0x0063d6b8; 0x004169e5
            pContainerInfo->Close();   // Close 0x004cd7c5
            SetContainer(0, -1); // 0x0041717d
            return 0;
        }
    } else if (msg == 1) {
        if ((int)sender == (int)ContainerCombine) {
            unsigned char b = pContainerInfo->Combine;
            if (b >= 9 && b != 0x33) {
                HandleCombine(); // 0x00416e5b
                return 0;
            }
        } else if ((int)sender == (int)DoneButton) {
            if (pContainerInfo != 0) {
                Deactivate();
                g_pContainerMgr->CloseContainer(pContainerInfo, 0);   // 0x0063d6b8; 0x004169e5
                pContainerInfo->Close();   // Close 0x004cd7c5
                SetContainer(0, -1); // 0x0041717d
                return 0;
            }
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
#pragma optimize("", on)

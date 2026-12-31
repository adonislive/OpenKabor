#include "CMerchantWnd.h"
#include "Packets.h"   // req_merchant
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
extern int g_0x0063beb0; // oldScreenMode
// 0x004e5531 msg_req_merchantitems
// __cdecl void(req_merchant* msg), zero-cache EBX, float math

extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" int g_0x007d0258;   // g_characterStatusEffect
#include "EQ_Main.h"
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(int world, int opcode, void* buf, int size, int flag);   // 0x0054e51a

#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode


void __cdecl msg_req_merchantitems(req_merchant* msg)   // 0x004e5531
{
    int zero = 0;
    EQPlayer* merchantEntity;

    if (g_pMerchant == (EQPlayer*)zero) {
        unsigned short entityId = msg->merchant;
        if (entityId > 0 && entityId < 5000)
            merchantEntity = g_EntityArray[entityId];
        else
            merchantEntity = (EQPlayer*)zero;

        if (g_bNewUI != 0) {
            // new UI (CMerchantWnd)
            if (merchantEntity != (EQPlayer*)zero) {
                if (msg->ok == 0) {
                    g_WaitingForNPC = zero;
                    if ((g_pMerchantWnd) != 0)   // 0x0063d664
                        g_pMerchantWnd->Deactivate();   // 0x0063d664
                } else {
                    g_pMerchantWnd->Activate(   // 0x0063d664; 0x00426f18
                        merchantEntity, msg->greed);
                }
            }
        } else {
            // classic UI (EQ_Main)
            if (merchantEntity != (EQPlayer*)zero && g_pEQMain != (EQ_Main*)zero) {
                if (msg->ok == 0) {
                    int statusEffect = g_WaitingForNPC;
                    if (statusEffect > zero)
                        statusEffect = statusEffect - 1;
                    else
                        statusEffect = zero;
                    g_WaitingForNPC = statusEffect;
                    if (statusEffect != zero) {
                        eq_exception err;
                        err.newNum = statusEffect;
                        err.oldNum = -4;
                        err.msg = 0xa;
                        send_message((int)&g_world, OP_ClientError, &err, 0x5c, 1);   // 0x0054e51a
                    }
                    g_WaitingForNPC = zero;
                } else {
                    if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                        g_0x0063beb0 = 2;
                        g_ScreenMode = 1;
                        g_pEQMain->NeedsRedraw = 1;
                        g_pDisplay->ChangeVideoMode(zero); // 0x004acc0f
                    }
                    g_pMerchant = merchantEntity;
                    g_pEQMain->PriceRate = msg->greed;
                    g_pEQMain->DoMerchant( // 0x0047ef9f
                        (char)msg->ok);
                }
            }
        }
    }
}

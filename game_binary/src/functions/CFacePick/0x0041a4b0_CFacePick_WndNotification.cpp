#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "Packets.h"   // the message records this file sends
#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
class EQPlayer;
#include "CEverQuest.h"
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "CXStr.h"

#include "CDisplay.h"


#include "StringTable.h"





extern "C" void send_message(int* world, int opcode, char* data, int size, char flag);  // 0x0054e51a

#include "CFacePick.h"
#include "CCharacterCreation.h"

#pragma optimize("y", off)
// 0x0041a4b0 CFacePick::WndNotification
// 0x0041a4b0 (was the stand-in g_0x0041a4b0(int, int, int) -- the real virtual, so the vtable slot reaches it)
int CFacePick::WndNotification(CXWnd* pWnd, unsigned int msg, void* data)
{
    int direction = 0;
    int wrap;
    int i;

    if (msg == 1) {
        if (pWnd == RandomButton) {
            g_pSelf->SetDefaultFacialFeaturesByFace(-1, 1, 1); // 0x005204ee
            g_pDisplay->UpdateAppearance(g_pSelf); // 0x004a0233
            return 0;
        }

        if (pWnd == AcceptButton) {
            g_pSelf->BeardStyle = BeardStyleSel;
            g_pSelf->BeardColor = BeardColorSel;
            g_pSelf->HairStyle = HairStyleSel;
            g_pSelf->HairColor = HairColorSel;
            g_pSelf->EyeColor1 = EyeColor1Sel;
            g_pSelf->EyeColor2 = EyeColor2Sel;

            if (passed_solo == 0 &&
                (g_pCharacterCreation == 0 || g_pCharacterCreation->IsInitialized == 0))   // 0x0063d63c
            {
                EQPlayer* self = g_pSelf;
                updateFaceMsg pkt;   // message 0x4225: the new face
                pkt.Beard = (unsigned char)self->BeardStyle;
                pkt.BeardColor = (unsigned char)self->BeardColor;
                pkt.face = (unsigned char)self->Face;
                pkt.Hair = (unsigned char)self->HairStyle;
                pkt.HairColor = (unsigned char)self->HairColor;
                pkt.LeftEye = (unsigned char)self->EyeColor1;
                pkt.RightEye = (unsigned char)self->EyeColor2;
                send_message(&g_world, OP_FaceChange, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
            } else {
                g_pCharInfo->BeardStyle = g_pSelf->BeardStyle;
                g_pCharInfo->BeardColor = g_pSelf->BeardColor;
                g_pCharInfo->Face = g_pSelf->Face;
                g_pCharInfo->HairStyle = g_pSelf->HairStyle;
                g_pCharInfo->HairColor = g_pSelf->HairColor;
                g_pCharInfo->EyeColor1 = g_pSelf->EyeColor1;
                g_pCharInfo->EyeColor2 = g_pSelf->EyeColor2;
            }

            int str = (int)g_pStringTable->getString(STR_FACE_ACCEPTED, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat((char*)(str)); // 0x005380fd
            Deactivate();
            return 0;
        }

        if (pWnd == CancelButton) {
            if (g_pCharInfo) {
                g_pDisplay->SetFHEB( (EQPlayer*)(// 0x0049f915
                    (int)g_pSelf),
                    g_pCharInfo->Face,
                    1);
                g_pSelf->Face = g_pCharInfo->Face;
                g_pSelf->HairStyle = (char)g_pCharInfo->HairStyle;
                g_pSelf->HairColor = (char)g_pCharInfo->HairColor;
                g_pSelf->BeardStyle = (char)g_pCharInfo->BeardStyle;
                g_pSelf->BeardColor = (char)g_pCharInfo->BeardColor;
                g_pSelf->EyeColor1 = (char)g_pCharInfo->EyeColor1;
                g_pSelf->EyeColor2 = (char)g_pCharInfo->EyeColor2;
                g_pDisplay->UpdateAppearance(g_pSelf); // 0x004a0233
                SetFaceSelectionsFromPlayer();   // 0x0041a84c
            }
            Deactivate();
            return 0;
        }

        wrap = 0;
        for (i = 0; i < 7; i++) {
            if (pWnd == UpButton[i]) {
                direction = 1;
                goto found;
            }
            if (pWnd == DownButton[i]) {
                direction = 0;
                goto found;
            }
        }
    }

    return CSidlScreenWnd::WndNotification(pWnd, msg, data);   // 0x0056e920 (qualified: a direct call)

found:
    switch (i) {
    case 0:
        Mode = 1;
        break;
    case 1:
        Mode = 2;
        break;
    case 2:
        Mode = 2;
        wrap = 1;
        break;
    case 3:
        Mode = 3;
        break;
    case 4:
        Mode = 4;
        break;
    case 5:
        Mode = 4;
        wrap = 1;
        break;
    case 6:
        Mode = 1;
        wrap = 1;
        break;
    }
    CycleThroughFHEB(direction, wrap);   // 0x0041a8d0
    return 0;
}
#pragma optimize("y", on)

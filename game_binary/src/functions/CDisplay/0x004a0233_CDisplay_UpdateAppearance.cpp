
// 0x004a0233 CDisplay_UpdateAppearance
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"


// 0x004a0233
void CDisplay::UpdateAppearance(EQPlayer* player) {
    if (player) {
        EQPMInfo* actor = player->ActorInfo;
        if (actor) {
            int sub = (int)actor->Prototype;
            if (sub) {
                if (*(char*)(sub + 0x3b0) && (char)player->Texture == (char)0xff) {
                    SetFHEB(player, (char)player->HairStyle, 2); // 0x0049f915
                    SetFHEB(player, (char)player->BeardStyle, 4); // 0x0049f915
                    (this->*(void (CDisplay::*)(EQPlayer*, char, char))&CDisplay::SetFHEB_Color)(player, (char)player->HairColor, 2);   // 0x004a0015 (definer: int (EQPlayer*, unsigned int, char))
                    (this->*(void (CDisplay::*)(EQPlayer*, char, char))&CDisplay::SetFHEB_Color)(player, (char)player->BeardColor, 4);   // 0x004a0015; cast kept on purpose (measured): without it the code differs
                    SetEyeMaterial(player, 1, player->EyeColor2); // 0x004a0792
                    SetEyeMaterial(player, 0, player->EyeColor1); // 0x004a0792
                    SetDefaultITAttachments((int)(player), -1, 0); // 0x004a02e8
                }
            }
        }
    }
}

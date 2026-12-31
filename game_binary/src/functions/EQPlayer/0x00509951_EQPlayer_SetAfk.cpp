
// 0x00509951 EQPlayer_SetAfk
#include "EQPlayer.h"
#include "CDisplay.h"
void EQPlayer::SetAfk(int afkValue)   // 0x00509951
{
    IsAwayFromKeyboard = afkValue;
    g_pDisplay->UpdateNameSprite((EQPlayer*)((int)this)); // 0x004b0b8c
}

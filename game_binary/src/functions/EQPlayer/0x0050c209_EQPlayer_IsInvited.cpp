// 0x0050c209 EQPlayer_IsInvited
// Returns char: as MMOBUGS's bool (EQClasses.h:5604), the conversion of the field made it 7 bytes longer.
#include "EQPlayer.h"
#include "EQPMInfo.h"
char EQPlayer::IsInvited()   // 0x0050c209
{ return (char)ActorInfo->IsInvited; }

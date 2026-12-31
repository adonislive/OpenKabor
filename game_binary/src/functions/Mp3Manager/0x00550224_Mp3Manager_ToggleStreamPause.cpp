// 0x00550224 Mp3Manager::ToggleStreamPause (ours; MMOBUGS Pause, a note: ours says it toggles)
#include "SoundManager.h"
#include "Mp3Manager.h"
void Mp3Manager::ToggleStreamPause()   // 0x00550224
{ SoundMgr->ToggleStreamPause(); } // 0x0054ed8f

#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"
extern "C" {
}

// 0x00550886 AudioPlayer::~AudioPlayer: it frees the entry's two strings
#include "AudioPlayer.h"
AudioPlayer::~AudioPlayer()   // 0x00550886
{
    delete[] FullPath;  // 0x005c63b3 operator delete
    delete[] Name;  // 0x005c63b3 operator delete
}

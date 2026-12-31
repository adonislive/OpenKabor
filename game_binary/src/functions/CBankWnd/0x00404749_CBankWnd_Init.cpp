#include "CBankWnd.h"

// 0x00404749 CBankWnd_Init
// MMOBUGS's list's name (EQClasses.h, CBankWnd); ours: _ResetBankWindowState. The one other entry in that list our code
// doesn't name (EQClasses.h:764) is a const getter returning int, which doesn't fit: this returns nothing and sets two fields.
// Callers: the constructor 0x00404605 and Activate 0x00404758, as CBazaarSearchWnd::Init 0x004054e9 is called from its Activate 0x00405686.
void CBankWnd::Init()   // 0x00404749
{ SelectedMoneyType = -1; UpdateTime = 0; }

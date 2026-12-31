#include "CGemsGameWnd.h"

// 0x0041d1bf CGemsGameWnd_Init
// PPC (Init__12CGemsGameWndFv) and MMOBUGS's list (EQClasses.h:1996); Mac has no CGemsGameWnd::Init. Ours:
// InitializeGemsGameWindow. It reads the high scores (ReadHighScores 0x0041dd90), sets the twelve gem types and the
// cell size, and restarts the game (Restart 0x0041d2ac). Caller: the constructor 0x0041cd06.


void CGemsGameWnd::Init()   // 0x0041d1bf
{
    ReadHighScores(); // 0x0041dd90
    GameState = 0;
    CellWidth = GemWidth;
    GemTypes[0] = 0x2a;
    GemTypes[1] = 4;
    GemTypes[2] = 0x55;
    GemTypes[3] = 0x99;
    GemTypes[4] = 0x28;
    GemTypes[5] = 0x1c;
    GemTypes[6] = 0x96;
    GemTypes[7] = 0x26;
    GemTypes[8] = 0x15;
    GemTypes[9] = 0x33;
    GemTypes[10] = 5;
    GemTypes[11] = 0x67;
    CellHeight = GemHeight;
    GameState = 0;
    Restart(); // 0x0041d2ac
    GameState = 0;
}

// EQ_Columns.h -- shared class header.
// Base EQ_Overlay (the ctor 0x004cb823 calls the EQ_Overlay ctor); `new 0x118c`; vtable 0x005e8c58.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_COLUMNS_H
#define EQ_COLUMNS_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

struct tagRECT;                    // drawFrame 0x004cc77e's rect (Mac, PPC)

struct HS {                        // 0x28: a high score ("EQ Gems")
    int  Score;                    // +0x00
    int  Level;                    // +0x04
    char Name[0x20];               // +0x08
};

struct EQ_Cell {                   // 0x10: one board cell
    int Type;                      // +0x00 the gem, -1 = empty
    int OffsetY;                   // +0x04 the fall offset while it drops
    int Falling;                   // +0x08 set while the cell is falling
    int Replaceable;               // +0x0C TryMoveColumnCell may move onto an occupied cell only while this is set
};

struct ColumnsMatch {              // 0x0C: one matched cell
    EQ_Cell* Cell;                 // +0x00
    int Col;                       // +0x04
    int Row;                       // +0x08
};

class EQ_Columns : public EQ_Overlay {   // vtable 0x005e8c58
public:
    EQ_Columns();                                    // 0x004cb823
    void Restart();                                  // 0x004cba14
    void ReadHighScores();                           // 0x004ccc8f
    virtual ~EQ_Columns();                           // 0x004cba09 (scalar deleting dtor 0x004cb9ed; vtable slot 3)
    void AdvanceToNextWave();                                                 // 0x004cbad5 (PPC's name; ours: InitializeNewColumnBlock)
    virtual void Activate();                                                  // 0x004cbb8b (override of EQ_Overlay::Activate, vtable slot 1; Mac EQ_Columns::Activate())
    int IsPaused();                                                           // 0x004cbd2c (Mac's and PPC's name; ours: Activate_)
    void SetPause(int);                                                       // 0x004cbd33 (PPC's name; ours: SetGamePauseState)
    void UpdateColumnBlockFallTimer();                                        // 0x004cbdd6
    int GetNextBlock();                                                       // 0x004cbe13
    void draw();                                                              // 0x004cbe5f
    void drawFrame(tagRECT*);                                                 // 0x004cc77e (Mac's and PPC's name and tagRECT*; ours: DrawColumnBorders(void*))
    void drawBorders();                                                       // 0x004cc923
    void SpawnNewBlock();                                                     // 0x004cc9db
    void MoveCurBlock(int);                                                   // 0x004ccb10 (Mac's and PPC's name; ours: EQ_Colums_SetColumnState)
    void ProcessMoveCurBlock(int);                                            // 0x004ccb37 (PPC's name; ours: MoveColumnBlockHorizontally)
    int TryMoveColumnCell(int, int, int, int, int);                           // 0x004ccbb6
    void InitializeHighScores();                                              // 0x004ccc75
    void WriteHighScores();                                                   // 0x004cccf8 (Mac's name; ours: SaveHighScoresToFile)
    void CheckForNewHighScore();                                              // 0x004ccd3c (PPC's name; ours: UpdateHighScoreTable)
    void UpdateScoreBasedOnLevel(int);                                        // 0x004ccde1
    int IsSpecialKeyCode(int);                                                // 0x004cce18
    void ActivateSpecialMode(int);                                            // 0x004cce44 (PPC's name; ours: ProcessKeyCodeAndSetTimer)
    void MarkColumnCellsAsActive(int, int);                                   // 0x004cceef
    void ResetColumnCell(EQ_Cell* cell);                                      // 0x004ccf2d (does not use this; CGemsGameWnd calls it too)
    void ProcessMatches(int);                                                 // 0x004ccf42 (Mac's and PPC's name; ours: ProcessMatchedColumns)
    void CheckForMatches(int, int);                                           // 0x004ccfc4 (Mac's and PPC's name; ours: CheckAndProcessMatchingCells)
    void MakeBlockDrop(int column, int row, int isActiveBlock);                // 0x004cd3ff (Mac's and PPC's name; ours: UpdateColumnCellPosition)
    void Update();                                                            // 0x004cd581
    virtual void Deactivate();                                                // 0x004cbd20 (override of EQ_Overlay::Deactivate)
    virtual void ProcessButton(short, short);                                 // 0x004cc731 (override of EQ_Overlay::ProcessButton)

    int   PreviousGameState;        // +0x80 Restart copies GameState here, then clears GameState if this is 1, 4 or 5 (the ctor -1)
    int   GameState;                // +0x84 the game's state (Update tests 3; stores 2)
    int   ShowBorders;              // +0x88 drawBorders runs while set (the ctor 1)
    int   Unknown08C;               // +0x8C unknown: only the ctor stores it (0)
    int   ButtonRects[100][4];      // +0x90 the buttons' rects by button id: [0] the board (cell size * 10 by * 12), [1] Done, [2] Start / Restart
    HS    HighScores[10];           // +0x6D0 the high score table
    HS    Current;                  // +0x860 the running game (copied into HighScores)
    unsigned int NextFrameTime;     // +0x888 now + 0x2D - level * 2 (UpdateColumnBlockFallTimer)
    unsigned int EventTime;         // +0x88C the state and special timer (Update compares it with the clock)
    unsigned int SpecialEndTime;    // +0x890 when the active special ends (ActivateSpecialMode 0x004cce44; Update 0x004cd581 clears ActiveSpecial after it)
    int   SpecialTimeLeft;          // +0x894 SetPause 0x004cbd33 saves and restores it
    ColumnsMatch Matches[22];       // +0x898 the matched cells (CheckForMatches 0x004ccfc4 clears 22)
    int   GemTypes[12];             // +0x9A0 the gem image ids (Activate fills them; GetNextBlock picks from them)
    int   DisplayMode;              // +0x9D0 draw's switch: 1 start, 3 level up, 4 game over, 5 scores shown
    int   ActiveSpecial;            // +0x9D4 the active special gem id, -1 none (draw shows its image under "Special")
    int   MoveDirection;            // +0x9D8 MoveCurBlock 0x004ccb10 stores it; ProcessMoveCurBlock 0x004ccb37's argument
    int   FastDrop;                 // +0x9DC MoveCurBlock 0x004ccb10 sets 1 and 0; MakeBlockDrop 0x004cd3ff falls faster while set
    int   FallingCount;             // +0x9E0 the cells falling (MarkColumnCellsAsActive 0x004cceef adds, MakeBlockDrop 0x004cd3ff takes away)
    int   NewHighScoreIndex;        // +0x9E4 the new high score's row, -1 none (CheckForNewHighScore 0x004ccd3c; draw 0x004cbe5f highlights it)
    int   CellWidth;                // +0x9E8 the gem image's width
    int   CellHeight;               // +0x9EC the gem image's height
    int   Paused;                   // +0x9F0 SetPause 0x004cbd33's parameter; Update 0x004cd581 skips while set
    int   CurrentColumn;            // +0x9F4 the falling block's column (SpawnNewBlock RandNbr % 10)
    int   CurrentRow;               // +0x9F8 the falling block's row (SpawnNewBlock 0)
    int   CurrentGem;               // +0x9FC the falling gem, -1 none (SpawnNewBlock copies NextGem)
    int   NextGem;                  // +0xA00 the next gem (GetNextBlock; draw shows it under "NEXT")
    int   GemsDropped;              // +0xA04 SpawnNewBlock adds 1; the level ends at GemsForLevel
    int   GemsForLevel;             // +0xA08 level * 2 + 0x32, at most 0x190
    EQ_Cell Board[120];             // +0xA0C the 10 by 12 board, row * 10 + col
};                                                                // 0x118C bytes

#define g_pColumns g_0x007f9528        // 0x007f9528  the Columns ("EQ Gems") overlay (CEverQuest::InitOverlays news it); declared EQ_Columns* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Columns* g_0x007f9528;   // g_pColumns

#endif // EQ_COLUMNS_H

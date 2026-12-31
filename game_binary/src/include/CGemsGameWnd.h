// CGemsGameWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041cd06 calls the CSidlScreenWnd ctor); `new 0xe98`; vtable 0x005e5260.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CGEMSGAMEWND_H
#define CGEMSGAMEWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"
class CTextureAnimation;   // field_dc8's type (CTextureAnimation.h)
class CButtonWnd;
class CLabel;
struct GemCell {        // 0x10 bytes; LegalBlockMove 0x0041dc8b, MakeBlockDrop 0x0041e360, GetNextBlock 0x0041dac1
    int BlockType;      // +0x00
    int DropCount;      // +0x04
    int Falling;        // +0x08  MarkHigherBlocksFalling 0x0041dd38 sets 1 above a cleared cell; Update 0x0041e4dd drops the cells that have it (EQ_Cell's Falling)
    int Replaceable;    // +0x0C  LegalBlockMove 0x0041dc8b refuses an occupied target cell unless this is set (EQ_Overlay's EQ_Cell::Replaceable); GetNextBlock 0x0041dac1 clears it
};

struct MatchSlot {      // 0x0C bytes: one matched cell (CheckForMatches 0x0041df66 fills them, ProcessMatches 0x0041dee4 scores them)
    GemCell* cell;      // +0x00
    int      col;       // +0x04
    int      row;       // +0x08
};

struct ScoreEntry {     // 0x48 bytes: one high-score line (our local name, ClearHighScores 0x0041dd76); ReadHighScores 0x0041dd90 / WriteHighScores 0x0041ddf3 move it whole
    int  Score;         // +0x00  DoMatchScore 0x0041d432 adds to it; CheckForNewHighScore 0x0041de37 compares it
    int  Level;         // +0x04  AdvanceToNextWave 0x0041d37f counts it up; ReadHighScores 0x0041dd90 clears a line whose Level is negative
    char Name[0x40];    // +0x08  CheckForNewHighScore copies the player's name in
};

class CGemsGameWnd : public CSidlScreenWnd {   // vtable 0x005e5260
public:
    void Update();   // 0x0041e4dd
    CGemsGameWnd(int* parent);
    virtual ~CGemsGameWnd();                         // 0x0041d171 (was the stand-in g_0x0041d171_class)
    void Init();                                          // 0x0041d1bf (PPC's and MMOBUGS's list's name; ours: InitializeGemsGameWindow. Not a base virtual)
    void Activate();                                   // 0x0041d272 (Mac's, PPC's and MMOBUGS's list's name; ours: InitializeAndShowGemsGameWindow. Not a base virtual)
    void Restart();                                                           // 0x0041d2ac
    void AdvanceToNextWave();                                                     // 0x0041d37f (PPC's and MMOBUGS's list's name; ours: StartNewRound)
    void DoMatchScore(int);                                                    // 0x0041d432 (MMOBUGS's list's name; ours: UpdateScore)
    void DrawSpellGem(int, CXRect, int, bool);                               // 0x0041d469 (Mac's, PPC's and MMOBUGS's list's name and bool; ours: DrawGemSprite, with char)
    void SetPause(bool);                                             // 0x0041d88a (PPC's and MMOBUGS's list's name and bool; ours: SetGamePauseState(char))
    void TogglePause();                                              // 0x0041d930 (MMOBUGS's list's name; ours: ToggleGamePauseState)
    void SetNextUpdate();                                           // 0x0041d94c (MMOBUGS's list's name; ours: CalculateNextUpdateTime)
    int GetRndBlockImage();                                                   // 0x0041d983
    bool BadSpecial(int);                                               // 0x0041d9f2 (MMOBUGS's list's name and bool; ours: IsSpecialGemType, returning char)
    void ActivateSpecialMode(int);                                        // 0x0041da1c (PPC's and MMOBUGS's list's name; ours: ProcessSpecialGemEffect)
    void GetNextBlock();                                                      // 0x0041dac1
    void ProcessMoveCurBlock(int);                                            // 0x0041dbec (PPC's and MMOBUGS's list's name; ours: HandleGemsGameInput)
    void MoveCurBlock(int);                                          // 0x0041dc13 (Mac's, PPC's and MMOBUGS's list's name; ours: MoveBlockHorizontally)
    bool LegalBlockMove(int, int, int, int, bool);                              // 0x0041dc8b (MMOBUGS's list's name; ours: CanMoveBlock)
    void MarkHigherBlocksFalling(int, int);                                  // 0x0041dd38 (MMOBUGS's list's name; ours: MarkCellsAboveAsDropping)
    void ClearHighScores();                                          // 0x0041dd76 (MMOBUGS's list's name; ours: InitializeGemsGameScores)
    void ReadHighScores();                                            // 0x0041dd90 (MMOBUGS's list's name; ours: LoadGemsGameHighScores)
    void WriteHighScores();                                                    // 0x0041ddf3 (MMOBUGS's list's name; ours: SaveHighScores)
    void CheckForNewHighScore();                                              // 0x0041de37
    void ProcessMatches(int);                                             // 0x0041dee4 (Mac's, PPC's and MMOBUGS's list's name; ours: ProcessMatchedGems)
    void CheckForMatches(int, int);                                           // 0x0041df66
    void MakeBlockDrop(int, int, int);                                        // 0x0041e360
    void UpdateDisplay();                                            // 0x0041e6f2 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateGemsGameWindowUI)
    virtual void Deactivate();                                                // 0x0041d28e (override of CXWnd::Deactivate)
    virtual int PostDraw();                                                   // 0x0041d57c (override of CXWnd::PostDraw)
    virtual int OnProcessFrame();                                             // 0x0041d753 (override of CXWnd::OnProcessFrame)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0041d7ff (override of CSidlScreenWnd::WndNotification)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x0041d83b (override of CXWnd::HandleLButtonUp)

    unsigned char      GameActive;                  // +0x134  Activate 0x0041d272 sets it; Deactivate 0x0041d28e clears it
    unsigned char      IsPaused;                    // +0x135  SetPause 0x0041d88a stores it; TogglePause 0x0041d930 reads it. EQ_Columns has this as an int
    char               Unknown136[0x2];             // +0x136  no access found
    int                GameState;                   // +0x138  as EQ_Columns::GameState; OnProcessFrame 0x0041d753, UpdateDisplay 0x0041e6f2
    int                GameModeCopy;                // +0x13C  our local name gameModeCopy; 1 reads, 1 writes: Restart
    ScoreEntry         HighScoreEntries[10];        // +0x140  CheckForNewHighScore 0x0041de37, UpdateDisplay 0x0041e6f2; ends exactly at Current. Same shape as EQ_Columns HS with a longer name
    ScoreEntry         Current;                     // +0x410  the running game: DoMatchScore 0x0041d432, AdvanceToNextWave 0x0041d37f, CheckForNewHighScore 0x0041de37
    unsigned int       NextFrameTime;               // +0x458  SetNextUpdate 0x0041d94c; EQ_Columns::NextFrameTime - 0x430
    unsigned int       EventTime;                   // +0x45C  SetPause 0x0041d88a, Update 0x0041e4dd; EQ_Columns::EventTime - 0x430
    unsigned int       SpecialEndTime;              // +0x460  ActivateSpecialMode 0x0041da1c; EQ_Columns::SpecialEndTime - 0x430
    int                SpecialTimeLeft;             // +0x464  SetPause 0x0041d88a saves and restores it
    MatchSlot          Matches[22];                 // +0x468  CheckForMatches 0x0041df66, ProcessMatches 0x0041dee4; ends exactly at GemTypes
    int                GemTypes[12];                // +0x570  Init 0x0041d1bf fills it; GetRndBlockImage 0x0041d983 picks from it
    int                DisplayMode;                 // +0x5A0  as EQ_Columns::DisplayMode
    int                ActiveSpecial;               // +0x5A4  as EQ_Columns::ActiveSpecial; ActivateSpecialMode 0x0041da1c, PostDraw 0x0041d57c
    int                MoveDirection;               // +0x5A8  ProcessMoveCurBlock 0x0041dbec; MoveCurBlock 0x0041dc13
    int                FastDrop;                    // +0x5AC  ProcessMoveCurBlock 0x0041dbec; MakeBlockDrop 0x0041e360
    int                FallingCount;                // +0x5B0  MarkHigherBlocksFalling 0x0041dd38 adds, MakeBlockDrop 0x0041e360 takes away
    int                NewHighScoreIndex;           // +0x5B4  CheckForNewHighScore 0x0041de37; UpdateDisplay 0x0041e6f2
    int                ScrollOffset;                // +0x5B8  UpdateDisplay 0x0041e6f2 adds 3 per frame and wraps to -0x78
    float              Anim;                        // +0x5BC  our local name anim; UpdateDisplay 0x0041e6f2 and Restart 0x0041d2ac use it
    int                CellWidth;                   // +0x5C0  Init 0x0041d1bf; PostDraw 0x0041d57c
    int                CellHeight;                  // +0x5C4  Init 0x0041d1bf; PostDraw 0x0041d57c, MakeBlockDrop 0x0041e360
    int                CurrentColumn;               // +0x5C8  GetNextBlock 0x0041dac1, MoveCurBlock 0x0041dc13
    int                CurrentRow;                  // +0x5CC  GetNextBlock, MakeBlockDrop
    int                CurrentGem;                  // +0x5D0  GetNextBlock, MakeBlockDrop
    int                NextGem;                     // +0x5D4  GetNextBlock 0x0041dac1, PostDraw 0x0041d57c
    int                GemsDropped;                 // +0x5D8  GetNextBlock adds 1; Update compares it
    int                GemsForLevel;                // +0x5DC  AdvanceToNextWave 0x0041d37f
    union {                                         // +0x5E0  the 12 x 10 board; ends exactly at +0xD60
        GemCell        Board[12][10];               //         by row and column: GetNextBlock, Update, MakeBlockDrop
        GemCell        Cells[120];                  //         by x + y * 10: LegalBlockMove 0x0041dc8b
    };
    int                ColorBg[11];                 // +0xD60  our local colorBg[11]; gridColors[10] is the same array from +1
    int                ColorAlpha[11];              // +0xD8C  our local colorAlpha[11]; gridValues[10] is the same array from +1
    int                GemOffsetX;                  // +0xDB8  our local name gemOffsetX; the ctor 0x0041cd06 sets it, DrawSpellGem 0x0041d469 reads it
    int                GemOffsetY;                  // +0xDBC  our local name gemOffsetY; the ctor 0x0041cd06 sets it, DrawSpellGem 0x0041d469 reads it
    int                GemWidth;                    // +0xDC0  the ctor 0x0041cd06: GGW_SpellGem's width; Init 0x0041d1bf copies it to CellWidth; PostDraw 0x0041d57c
    int                GemHeight;                   // +0xDC4  the ctor 0x0041cd06: GGW_SpellGem's height; Init 0x0041d1bf copies it to CellHeight; PostDraw 0x0041d57c
    CTextureAnimation* GemAnim;                     // +0xDC8  our local name gemAnim; ~CGemsGameWnd 0x0041d171 and DrawSpellGem 0x0041d469 use it
    CTextureAnimation* BgFrameAnim;                 // +0xDCC  our local name bgFrameAnim; the ctor 0x0041cd06 sets it (the gem template's Background), DrawSpellGem 0x0041d469 draws it
    CTextureAnimation* HighlightAnim;               // +0xDD0  our local name highlightAnim; the ctor 0x0041cd06 sets it (the gem template's Highlight), DrawSpellGem 0x0041d469 draws it
    CButtonWnd*        StartButton;                 // +0xDD4  GetChildItem("GGW_StartButton"), xml Button
    CButtonWnd*        DoneButton;                  // +0xDD8  GetChildItem("GGW_DoneButton"), xml Button
    CLabel*            HighScores;                  // +0xDDC  GetChildItem("GGW_HighScores"), xml Label
    CLabel*            ScoreHeader;                 // +0xDE0  GetChildItem("GGW_ScoreHeader"), xml Label
    CLabel*            WaveHeader;                  // +0xDE4  GetChildItem("GGW_WaveHeader"), xml Label
    CLabel*            HighName[10];                // +0xDE8  GetChildItem("GGW_HighName%d"), xml Label
    CLabel*            HighScore[10];               // +0xE10  GetChildItem("GGW_HighScore%d"), xml Label
    CLabel*            HighWave[10];                // +0xE38  GetChildItem("GGW_HighWave%d"), xml Label
    CLabel*            GameOver;                    // +0xE60  GetChildItem("GGW_GameOver"), xml Label
    CLabel*            Instructions;                // +0xE64  GetChildItem("GGW_Instructions"), xml Label
    CLabel*            Instructions2;               // +0xE68  GetChildItem("GGW_Instructions2"), xml Label
    CLabel*            Instructions3;               // +0xE6C  GetChildItem("GGW_Instructions3"), xml Label
    CLabel*            LargeWave;                   // +0xE70  GetChildItem("GGW_LargeWave"), xml Label
    CLabel*            LargeWaveNbr;                // +0xE74  GetChildItem("GGW_LargeWaveNbr"), xml Label
    CLabel*            Paused;                      // +0xE78  GetChildItem("GGW_Paused"), xml Label
    CLabel*            Wave;                        // +0xE7C  GetChildItem("GGW_Wave"), xml Label
    CLabel*            WaveNbr;                     // +0xE80  GetChildItem("GGW_WaveNbr"), xml Label
    CLabel*            Score;                       // +0xE84  GetChildItem("GGW_Score"), xml Label
    CLabel*            ScoreNbr;                    // +0xE88  GetChildItem("GGW_ScoreNbr"), xml Label
    CLabel*            Next;                        // +0xE8C  GetChildItem("GGW_Next"), xml Label
    CLabel*            Special;                     // +0xE90  GetChildItem("GGW_Special"), xml Label
    CSidlScreenWnd*    GameView;                    // +0xE94  GetChildItem("GGW_GameView"), xml Screen

};                                                                // 0xE98 bytes

#define g_pGemsGameWnd         g_0x0063d6a4   // 0x0063d6a4  new CGemsGameWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CGemsGameWnd* g_0x0063d6a4;   // g_pGemsGameWnd

#endif // CGEMSGAMEWND_H

#include "CBazaarWnd.h"

// 0x004076f8 CBazaarWnd_OnProcessFrame
// It sits in CBazaarWnd's part of eqgame, after PostDraw 0x00407615 and before UpdateButtons 0x00407700, so CBazaarWnd's
// body is this file's primary; CBazaarSearchWnd's, CCharacterCreation's and CPlayerNotesWnd's are folds (compiler_generated.txt).

int CBazaarWnd::OnProcessFrame()   // 0x004076f8
{
    CXWnd::OnProcessFrame();   // 0x00573490
    return 0;
}

#include "CBazaarSearchWnd.h"
int CBazaarSearchWnd::OnProcessFrame()   // CBazaarSearchWnd vtable 0x005e3a8c slot 43 = 0x004076f8: the same code (base OnProcessFrame, return 0), folded (compiler_generated.txt fold line; this file's primary until)
{
    CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in ((CXWnd_t*)this)->g_0x00573490())
    return 0;
}

#include "CCharacterCreation.h"
int CCharacterCreation::OnProcessFrame()   // CCharacterCreation vtable 0x005e42b0 slot 43 = 0x004076f8: the same code (base OnProcessFrame, return 0), folded (compiler_generated.txt fold line)
{
    CXWnd::OnProcessFrame();   // 0x00573490
    return 0;
}

#include "CPlayerNotesWnd.h"
int CPlayerNotesWnd::OnProcessFrame()   // CPlayerNotesWnd vtable 0x005e6418 slot 43 = 0x004076f8: the same code (base OnProcessFrame, return 0), folded (compiler_generated.txt fold line)
{
    CXWnd::OnProcessFrame();   // 0x00573490
    return 0;
}

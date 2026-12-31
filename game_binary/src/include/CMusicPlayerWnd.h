// CMusicPlayerWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004285e3 calls the CSidlScreenWnd ctor); `new 0x37c`; vtable 0x005e5eb4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CMUSICPLAYERWND_H
#define CMUSICPLAYERWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CSliderWnd;

class CXWnd;
class CButtonWnd;
class CComboWnd;
class CMusicPlayerWnd : public CSidlScreenWnd {   // vtable 0x005e5eb4
public:
    CMusicPlayerWnd(int* parent);                                             // 0x004285e3 (the parameter as its definer and caller have it; masked-bytes work)
    void Activate();                                                          // 0x00428834 (MMOBUGS's list's name; ours: Activate__operator__. Not a base virtual)
    void AutoStart();                                                         // 0x004288c8 (MMOBUGS's list's name; ours: CheckAndResetMusicPlayer)
    void UpdateMusicPlayerComboBox();                                         // 0x00428ed2
    void UpdateButtons();                                                     // 0x00428f69 (MMOBUGS's list's name, protected there; ours: UpdateMusicPlayerControlsState)
    virtual void Deactivate();                                                // 0x0042888b (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042898d (override of CSidlScreenWnd::WndNotification)
    virtual void LoadIniInfo();                                               // 0x00429132 (override of CSidlScreenWnd::LoadIniInfo)
    virtual void StoreIniInfo();                                              // 0x0042927d (override of CSidlScreenWnd::StoreIniInfo; vtable slot 64)
    virtual int Draw();                                                       // 0x00413b14 (vtable slot 3: eqgame's shared return-0 Draw, folded)
    virtual int OnProcessFrame();                                             // 0x00428933 (override of CXWnd::OnProcessFrame; vtable slot 43)

    // the members the ctor 0x004285e3 writes, names from its former stand-in MusicPlayerWnd (masked-bytes work;
    // was char Unknown_CMusicPlayerWnd[0x37C - sizeof(CSidlScreenWnd)])

    unsigned char Activated;         // +0x134  our local name isActive; Activate 0x00428834 sets it; the ctor 0x004285e3 and Deactivate 0x0042888b clear it; OnProcessFrame 0x00428933 and ExecuteCmd 0x0054050c read it
    char          Unknown135[0x3];   // +0x135  no access found
    CXWnd*        PlayButton;        // +0x138  GetChildItem("PlayButton")
    CXWnd*        PauseButton;       // +0x13C  GetChildItem("PauseButton")
    CXWnd*        StopButton;        // +0x140  GetChildItem("StopButton")
    CXWnd*        BackButton;        // +0x144  GetChildItem("BackButton")
    CXWnd*        NextButton;        // +0x148  GetChildItem("NextButton")
    CButtonWnd*   RandomButton;      // +0x14C  GetChildItem("RandomButton"), xml Button (WndNotification reads Checked)
    CXWnd*        DeleteButton;      // +0x150  GetChildItem("DeleteButton")
    CXWnd*        AddButton;         // +0x154  GetChildItem("AddButton")
    CXWnd*        ClearButton;       // +0x158  GetChildItem("ClearButton")
    CXWnd*        SaveButton;        // +0x15C  GetChildItem("SaveButton")
    CXWnd*        SongTimer;         // +0x160  GetChildItem("SongTimer")
    CComboWnd*    SongSelector;      // +0x164  GetChildItem("SongSelector")
    CSliderWnd*   Volume;            // +0x168  GetChildItem("Volume")
    int           FileDialogMode;    // +0x16C  WndNotification: 0 for AddButton, 1 for SaveButton; the dialog reply branches on it
    int           CurrentSongIndex;  // +0x170  our local name currentSongIndex; UpdateMusicPlayerComboBox 0x00428ed2 sets it; OnProcessFrame 0x00428933 compares it with the player's current song (GetCurrentSoundIndex 0x0055033c); WndNotification 0x0042898d passes it to RemovePlaylistItem 0x0055039b
    int           LastTimerValue;    // +0x174  our local name lastTimerValue; the ctor 0x004285e3 zeroes it (when the window has its SidlPiece); OnProcessFrame 0x00428933 stores the frame timer here once more than 250 ms have passed since it last did
    char          LastM3U[0x200];    // +0x178  LoadIniInfo strcpy of ini key "LastM3U"
    unsigned char Playing;           // +0x378  LoadIniInfo 0x00429132 ini key "Playing"; AutoStart 0x004288c8 plays if set
    unsigned char FileDialogOpen;    // +0x379  the ctor 0x004285e3 clears it (when the window has its SidlPiece); WndNotification 0x0042898d sets it with the dialog and clears it on the reply; Deactivate 0x0042888b closes the dialog while set; UpdateButtons 0x00428f69 disables the Delete, Clear, Random, Save and Add buttons and SongSelector while set
    unsigned char Random;            // +0x37A  LoadIniInfo 0x00429132 ini key "Random"; AutoStart 0x004288c8 turns shuffle on if set
    char          Unknown37B[0x1];   // +0x37B  no access found
};                                                                // 0x37C bytes

#define g_pMusicPlayerWnd      g_0x0063d614   // 0x0063d614  new CMusicPlayerWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CMusicPlayerWnd* g_0x0063d614;   // g_pMusicPlayerWnd

#endif // CMUSICPLAYERWND_H

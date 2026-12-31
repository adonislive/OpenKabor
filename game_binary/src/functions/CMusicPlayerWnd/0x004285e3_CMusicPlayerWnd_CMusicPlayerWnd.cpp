#include "CSliderWnd.h"
// 0x004285e3 CMusicPlayerWnd_CMusicPlayerWnd (161 instr, ~242B)
// Twin: CContainerWnd::CContainerWnd (CSidlScreenWnd 4-arg + Style |= ... | 0x800 + 12x GetChildItem)
// __thiscall, RET 4 (parent), this=ESI, EBX zero cache, SEH frame via __EH_prolog



#include "CXStr.h"

#include "CSidlScreenWnd.h"


// the real class (vtable 0x005e5eb4), its members now in the header (masked-bytes work
// MusicPlayerWnd with these members, whose own vtable ??_7MusicPlayerWnd the ctor stored)
#include "CMusicPlayerWnd.h"
#include "CComboWnd.h"
#include "CControlTemplate.h"

// 0x004285e3 CMusicPlayerWnd::CMusicPlayerWnd
CMusicPlayerWnd::CMusicPlayerWnd(int* parent)   // 0x004285e3
    : CSidlScreenWnd((CXWnd*)parent, CXStr("MusicPlayerWnd"), -1, 0)   // 0x005fd670
{
    PlayButton    = 0;
    StopButton    = 0;
    BackButton    = 0;
    NextButton    = 0;
    PauseButton   = 0;
    RandomButton  = 0;
    DeleteButton  = 0;
    AddButton     = 0;
    ClearButton   = 0;
    SaveButton    = 0;
    SongTimer     = 0;
    SongSelector  = 0;
    Volume        = 0;
    Activated     = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        PlayButton    = (CXWnd*)GetChildItem(CXStr("PlayButton"));   // 0x005fd664
        StopButton    = (CXWnd*)GetChildItem(CXStr("StopButton"));   // 0x005fd658
        BackButton    = (CXWnd*)GetChildItem(CXStr((const char*)"BackButton"));  // 0x005fd238
        NextButton    = (CXWnd*)GetChildItem(CXStr("NextButton"));   // 0x005fd64c
        PauseButton   = (CXWnd*)GetChildItem(CXStr("PauseButton"));   // 0x005fd640
        RandomButton  = (CButtonWnd*)GetChildItem(CXStr("RandomButton"));   // 0x005fd630
        DeleteButton  = (CXWnd*)GetChildItem(CXStr("DeleteButton"));   // 0x005fcfa8
        AddButton     = (CXWnd*)GetChildItem(CXStr("AddButton"));   // 0x005fcfc4
        ClearButton   = (CXWnd*)GetChildItem(CXStr("ClearButton"));   // 0x005fd624
        SaveButton    = (CXWnd*)GetChildItem(CXStr("SaveButton"));   // 0x005fd618
        SongTimer     = (CXWnd*)GetChildItem(CXStr("SongTimer"));   // 0x005fd60c
        SongSelector  = (CComboWnd*)GetChildItem(CXStr("SongSelector"));   // 0x005fd5fc
        Volume        = (CSliderWnd*)GetChildItem(CXStr("Volume"));   // 0x005fd5f4
        if (Volume) Volume->SetNumTicks(0x15); // 0x005a6cc0
        LastTimerValue = 0;
        FileDialogOpen = 0;
    }
}

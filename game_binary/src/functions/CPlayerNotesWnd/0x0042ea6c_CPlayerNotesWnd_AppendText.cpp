#include "CEditWnd.h"
#include <time.h>  // ctime, time (the real C runtime header)
#include "CPlayerNotesWnd.h"
// v20: copy ctor uses int* pointer (matching twin CContextMenu_AddMenuItem)
#include "Interlocked.h"

extern "C" {
    // g_0x00575dc0 is a __thiscall member of CXStr_at — declared inside struct
    // g_0x00578250 is a __thiscall method on CXStr_at
    extern int g_0x005fc66c;
class CEverQuest;
}

#include "CXStr.h"
typedef CXStr CXStr_at;   // was a local stand-in (its own ctor / copy / dtor; ??1CXStr_at a second name at 0x00402247)
inline int TextLen_at(const CXStr& s) { return s.rep ? *(int*)(s.rep + 8) : 0; }   // was CXStr_at::Length(): the length (+8 in the rep), read inline




#include "StringTable.h"

#include "CEverQuest.h"


// 0x0042ea6c CPlayerNotesWnd_AppendText
void CPlayerNotesWnd::AppendText(char* msg)   // 0x0042ea6c
{
    if (!(int)SidlPiece || !PlayerNotesInput) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ERROR_FAILED_TO_ADD_NOTE_PLEASE, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        return;
    }

    int tNow = time(0);  // 0x005c664d
    CXStr_at tmp;
    CXStr_at outText;
    int pos;
    ((CXStr*)(&tmp))->PrintString((const char*)&g_0x005fc66c, ctime((const time_t *)(&tNow)));  // 0x005c788d; 0x00578110

    if (((CXStr*)(&tmp))->GetChar(TextLen_at(tmp) - 1) == '\n') { // 0x00576210
        ((CXStr*)(&tmp))->SetChar(TextLen_at(tmp) - 1, ' '); // 0x00576250
    }

    outText = operator+(operator+("[", *(CXStr*)&tmp), "]"); // 0x00576140; operator+ 0x00408195, 0x00408208; 0x005fdf00; 0x005fdefc

    ((CXStr*)(&tmp))->PrintString(" %s\n", msg); // 0x00578110; 0x005fdef4

    while (((CXStr*)(&tmp))->Find('\x12', pos)) {   // 0x00578250
        if (((CXStr*)(&tmp))->GetChar(pos + 1) != '0') // 0x00576210
            continue;
        ((CXStr*)(&tmp))->Delete(pos, 8); // 0x00577510
        if (((CXStr*)(&tmp))->Find('\x12', pos))   // 0x00578250
            ((CXStr*)(&tmp))->Delete(pos, 1); // 0x00577510
    }

    ((CXStr*)(&outText))->operator+=(*(CXStr*)(&tmp)); // 0x005770d0
    tmp = *(CXStr*)(&PlayerNotesInput->GetWindowTextA()); // 0x00576140
    ((CXStr*)(&tmp))->operator+=(*(CXStr*)(&outText)); // 0x005770d0

    if (TextLen_at(tmp) >= 10000) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ERROR_FAILED_TO_ADD_NOTE_PLEASE, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    } else {
        PlayerNotesInput->SetWindowTextA(tmp);
        SaveNotes(); // 0x0042e9cd
    }
}

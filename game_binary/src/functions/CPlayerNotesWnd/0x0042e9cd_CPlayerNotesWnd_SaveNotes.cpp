#include "CEditWnd.h"
#include <stdio.h>  // fclose, fopen, fwrite (the real C runtime header)
#include "CPlayerNotesWnd.h"
// 0x0042e9cd CPlayerNotesWnd_SaveNotes [SEH frame]


struct CXStrRep {
    int field0;
    int field4;
    int length;  // 0x8
};

struct CXStr_t_42e9cd { CXStrRep* rep; int Length() const { return rep ? rep->length : 0; } };   // this file's inline length accessor
#include "CXStr.h"



void CPlayerNotesWnd::SaveNotes()   // 0x0042e9cd
{
    int fp = ((int)fopen("notes.txt", "w"));  // 0x005c7486; 0x005fdeb8; 0x005fdef0
    if (fp && PlayerNotesInput) {
        CXStr text = PlayerNotesInput->GetWindowTextA();
        for (int i = 0; i < ((CXStr_t_42e9cd*)&text)->Length(); i++) {
            char c = text.GetChar(i);
            ((int)fwrite(&c, (size_t)(1), (size_t)(1), (FILE *)(fp)));  // 0x005c7499
        }
        fclose((FILE *)(fp));  // 0x005c72c1
    }
}

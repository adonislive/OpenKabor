#include "CNoteWnd.h"
#include "EQ_Note.h"

// 0x0042953d CNoteWnd_CheckNote
// thiscall, 1 stack param, returns bool
extern "C" char* __cdecl strncpy(char*, const char*, unsigned int);


bool CNoteWnd::CheckNote(EQ_Note* note)   // 0x0042953d
{
    if (note->Name == CurrentNote) {
        CurrentNote = 0;
        return 0;
    }
    CurrentNote = note->Name;
    strncpy(NoteBuffer, note->Name, 0x3ff);
    return 1;
}

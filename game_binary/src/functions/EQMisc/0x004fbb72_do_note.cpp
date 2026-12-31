#include <time.h>  // ctime, time (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)
#include "CPlayerNotesWnd.h"
// 0x004fbb72 /note
// A separate chat print in each inner branch.
// __cdecl (EQPlayer* unused, char* note_text) -> void

extern "C" unsigned char g_0x008092d8;




#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // g_bNewUI

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_note
// 0x004fbb72
void do_note(EQPlayer* unused, char* note_text)
{
    int zero = 0;
    char formatted_timestamp[64];
    int current_time;

    if (g_bNewUI != (char)zero) {
        if (*note_text == (char)zero) {
            g_pPlayerNotesWnd->Activate();   // 0x0063d6a0; 0x0042e915
        } else {
            g_pPlayerNotesWnd->AppendText(note_text);   // 0x0063d6a0; 0x0042ea6c
        }
        return;
    }
    current_time = time(0);  // 0x005c664d
    char* ts = ctime((const time_t *)(&current_time));  // 0x005c788d
    strcpy(formatted_timestamp, ts);  // 0x005c63c0
    int len = strlen(formatted_timestamp);  // 0x005c69d0
    if (formatted_timestamp[len - 1] == '\n') {
        formatted_timestamp[len - 1] = (char)zero;
    }
    int notes_file = ((int)fopen("notes.txt", "a"));  // 0x005c7486; 0x005fdeb8; 0x0060cbb8
    if (notes_file != zero) {
        fprintf((FILE *)(notes_file), "[%s] %s\n",formatted_timestamp, note_text);  // 0x005c7a06; 0x005fe6d8
        fclose((FILE *)(notes_file));  // 0x005c72c1
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_NOTE_SUCCESSFULLY_ADDED_TO_NOTES_TXT, (bool*)(zero))); // 0x007f9490; 0x00550efe
        return;
    }
    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_ERROR_FAILED_TO_ADD_NOTE_PLEASE, (bool*)(zero))); // 0x007f9490; 0x00550efe
}
#pragma optimize("y", on)

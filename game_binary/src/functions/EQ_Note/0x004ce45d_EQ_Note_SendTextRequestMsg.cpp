#include "CNoteWnd.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CBookWnd.h"

// 0x004ce45d EQ_Note_SendTextRequestMsg

#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" unsigned char g_0x008092d8;  // is_new_ui
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" {
    void __cdecl send_message(void*, int, void*, int, int);   // 0x0054e51a
}




#pragma optimize("y", off)
#include "EQ_Note.h"
#include "EQMisc.h"   // g_bNewUI
void EQ_Note::SendTextRequestMsg()   // 0x004ce45d
{
    char buf[1024];
    bookRequest& req = *(bookRequest*)buf;   // message 0x40CE: the type, then the text (bookRequest's text runs on into buf)
    char isBook = IsBook;
    req.type = isBook;
    char result;

    if (isBook == 0) {
        if (g_bNewUI == 0) goto send_msg;
        g_pNoteWnd->Deactivate();
        result = g_pNoteWnd->CheckNote(this); // 0x0042953d
    } else {
        if (g_bNewUI == 0) goto send_msg;
        g_pBookWnd->Deactivate();
        result = g_pBookWnd->CheckBook(Name); // 0x00408681
    }
    if (result == 0) return;

send_msg:
    strcpy(req.text, File);  // 0x005c63c0
    int len = strlen(File) + 1;  // 0x005c69d0
    send_message(&g_world, OP_ReadBook, buf, len + 1, 1);   // 0x0054e51a
}

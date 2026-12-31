#include "EQ_PC.h"
#include "EQMisc.h"   // g_Feedback / g_InspectMessage
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" unsigned char g_0x007f6b64[];   // container of the data around 0x007f6b64
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include <string.h>  // strcpy (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CFeedbackWnd.h"
// 0x0041adec CFeedbackWnd_WndNotification
// __thiscall, RET 12, SEH (__EH_prolog), this=EDI, EBX=username buf, ESI=empty str

extern "C" void  __cdecl send_message(int, int, int, int, int);     // 0x0054e51a; send_message

extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x0062ffe0[];   // ""

struct CXStr_t_41adec { int rep; int GetLength() { return rep ? *(int*)(rep + 8) : 0; } };   // this file's inline length accessor
#include "CXStr.h"
#include "CEditWnd.h"
#include "Packets.h"   // Feedback_Struct, message 0x413C out



int CFeedbackWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0041adec
{
    if ((int)sender == (int)SendButton && (*(unsigned int*)&msg) == 1) {
        char hasText = (((CXStr_t_41adec*)&FeedbackInput->GetWindowTextA())->GetLength() != 0);
        if (hasText) {
            Feedback_Struct& feedback = g_Feedback;   // message 0x413C, built in the global at 0x007f6afb
            strcpy(feedback.name, g_pCharInfo->Name);  // 0x005c63c0
            strcpy(feedback.Unknown040, g_0x0062ffe0);  // 0x005c63c0
            strcpy(feedback.Unknown060, g_0x0062ffe0);  // 0x005c63c0
            // Unknown065 .. message through their own placed symbols on purpose (measured): through feedback the code is the same,
            // but the object's relocations name 0x007f69f8 instead of 0x007f6b60 / 0x007f6b64
            strcpy(feedback.Unknown065, g_0x0062ffe0);  // feedback.Unknown065; 0x005c63c0
            feedback.canDuplicate = 0;   // 0x007f6b64
            feedback.isCrash = 0;   // 0x007f6b65 (0x007f6b65)
            strcpy(feedback.message, FeedbackInput->GetWindowTextA().operator char*());  // feedback.message; 0x005c63c0
            send_message((int)&g_world, OP_Feedback, (int)&feedback, sizeof(feedback), 1);   // 0x0054e51a
            FeedbackInput->SetWindowTextA(g_0x0062ffe0);
        }
        Deactivate();
        return 0;
    }
    if ((int)sender == (int)CancelButton && (*(unsigned int*)&msg) == 1) {
        FeedbackInput->SetWindowTextA(g_0x0062ffe0);
        Deactivate();
        return 0;
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, (int)(*(unsigned int*)&msg), data); // 0x0056e920
}

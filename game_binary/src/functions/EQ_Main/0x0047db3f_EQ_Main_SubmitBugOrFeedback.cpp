#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x0047db3f EQ_Main_SubmitBugOrFeedback
extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype)
extern "C" void __cdecl send_message(int* connectionPtr, int opCode, void* messageData, int messageSize, int isReliable);   // the definer's declaration; 0x0054e51a
#include "EQ_Main.h"
#include "Packets.h"   // Feedback_Struct: the 0x46B bytes of message 0x413C, which the old UI also sends as 0x40B3
extern "C" char g_0x007f69f8[];   // 0x007f69f8 (the block; uses below at offsets into it)
void EQ_Main::SubmitBugOrFeedback()   // 0x0047db3f
{
    Feedback_Struct* feedback = (Feedback_Struct*)(g_0x007f69f8 + 259);   // the global the old UI fills (EQ_Main::draw, CFeedbackWnd::WndNotification); 0x007f6afb
    int charId = (int)g_pCharInfo->Name;
    strcpy(feedback->name, (const char*)charId);  // 0x005c63c0
    if(!IsFeedbackReport)
        send_message((int*)&g_world, OP_Bug, feedback, sizeof(*feedback), 1);   // 0x0054e51a
    else
        send_message((int*)&g_world, OP_Feedback, feedback, sizeof(*feedback), 1);   // 0x0054e51a
}

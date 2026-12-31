#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <string.h>  // strcpy, strncpy (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CBugReportWnd.h"
#include "CButtonWnd.h"
#include "CComboWnd.h"
#include "CEditWnd.h"
// 0x00409d08 CBugReportWnd_WndNotification
// __thiscall, RET 12 (3 stack params), this=ESI, __EH_prolog SEH (cookie 0x5d86d8)
// if(msg==1): combo(0x164)->SetSTMLText return0; cancel(0x15c)->vf34 return0;
//   check150(0x150) target logic; submit(0x160) build packet + send 0x40b3.
// Everything else tail-calls CSidlScreenWnd::WndNotification (0x0056e920).

char* __cdecl UTF8_truncate(char* str, int maxLen);   // definer's C++ declaration; 0x0055601a
extern "C" void __cdecl send_message(int world, int opcode, char* buf, int size, int flag); // 0x0054e51a; send_message

class CEverQuest;
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x0062ffe0[];  // EmptyStringValue

#include "CStmlWnd.h"
struct BugTypeEntry { int col0, col1, col2; };
extern "C" BugTypeEntry g_0x005fc120[];


#include "StringTable.h"


#include "CEverQuest.h"

struct CXStr_t_409d08 { int rep; int GetLength() { return rep ? *(int*)(rep + 8) : 0; } };   // this file's inline length accessor
#include "CXStr.h"

#include "Packets.h"   // BugReport_Struct, message 0x40B3 out


int CBugReportWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00409d08
{
    if ((*(unsigned int*)&msg) == 1) {
        if ((int)sender == (int)BugTypes) {
            int choice = BugTypes->GetCurChoice(); // 0x005a18a0
            if (Prompt) {
                Prompt->SetSTMLText( // 0x00588e50
                    g_pStringTable->getString(g_0x005fc120[choice].col2, 0), // 0x007f9490; 0x00550efe
                    1, 0);
            }
            return 0;
        }
        else if (sender == CancelButton) {
            Deactivate();   // slot 34
            return 0;
        }
        else if ((int)sender == (int)TargetButton) {
            if (TargetButton->Checked) {
                if (g_pTarget != 0) {
                    SpawnId = g_pTarget->SpawnId;
                    TargetNameText = g_pTarget->Name;
                    TypeFlag = ((char)g_pTarget->Type == 0);
                    if (TargetName) {
                        TargetName->SetWindowTextA(
                            g_pEverQuest->trimName( // 0x00537d39
                                g_pTarget->Name));
                    }
                } else {
                    TargetButton->SetCheck(0); // 0x00595790
                }
            } else {
                if (TargetName) {
                    TargetName->SetWindowTextA(g_0x0062ffe0);
                }
            }
        }
        else if (sender == SendButton) {
            CXStr text = Edit->GetWindowTextA();   // slot 69
            if (((CXStr_t_409d08*)&text)->GetLength() != 0) {
                BugReport_Struct pkt;
                strcpy(pkt.reporter_name, g_pCharInfo->Name);  // 0x005c63c0
                int bugTypeIndex = 0;
                pkt.unused_0128[0] = 0;
                CComboWnd* bugTypes = BugTypes;
                pkt.target_name[0] = 0;
                pkt.text1[0] = 0;
                pkt.text2[0] = 0;
                if (bugTypes) {
                    bugTypeIndex = g_0x005fc120[bugTypes->GetCurChoice()].col0; // 0x005a18a0
                }
                strcpy(pkt.category_name,  // 0x005c63c0
                    g_pStringTable->getString(g_0x005fc120[bugTypeIndex].col1, 0)); // 0x007f9490; 0x00550efe
                // PlayerY / X / Z go into the packet as bits on purpose (measured): float copies (and float packet fields) make
                // VC6 copy through the FPU (fld / fstp) and change the code
                int playerY = *(int*)&PlayerY;
                *(int*)&pkt.heading = 0;
                *(int*)&pkt.pos_x = playerY;
                *(int*)&pkt.pos_y = *(int*)&PlayerX;
                *(int*)&pkt.pos_z = *(int*)&PlayerZ;
                int questStatus = g_pCharInfo->MinutesPlayed;
                pkt.optional_info_mask = 0;
                pkt.minutes_played = questStatus;
                if (CrashButton->Checked) pkt.optional_info_mask = 2;
                if (DupButton->Checked) pkt.optional_info_mask |= 1;
                if (FlagsButton->Checked) pkt.optional_info_mask |= 8;
                if (TargetButton->Checked) {
                    int spawnId = SpawnId;
                    pkt.optional_info_mask |= 4;
                    pkt.target_id = spawnId;
                    strcpy(pkt.target_name, TargetNameText.operator char*());  // 0x005c63c0
                }
                strncpy(pkt.bug_report, text.operator char*(), 0x402);  // 0x005c6f90
                pkt.bug_report[0x401] = 0;
                UTF8_truncate(pkt.bug_report, 0x400);   // 0x0055601a
                send_message((int)&g_world, OP_Bug, pkt.category_name, sizeof(pkt), 1);   // 0x0054e51a
                Edit->SetWindowTextA(g_0x0062ffe0);
            }
            Deactivate();   // slot 34
        }
    }
    return CSidlScreenWnd::WndNotification(sender, (int)(*(unsigned int*)&msg), data); // 0x0056e920
}

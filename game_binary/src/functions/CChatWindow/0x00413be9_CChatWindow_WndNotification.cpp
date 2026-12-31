#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <stdio.h>  // sprintf, sscanf (the real C runtime header)
#include <string.h>  // strcpy, memset (the real C runtime header)
#include "CTextEntryWnd.h"
#include "CContextMenu.h"
#include "CSidlScreenWnd.h"
#include "CChatWindow.h"
#include "CEditWnd.h"
#include "CStmlWnd.h"
#include "CChatManager.h"
// 0x00413be9 CChatWindow::WndNotification
// __thiscall, this=ESI(ECX), RET 0xc (3 stack params), SEH __EH_prolog 0x5d8b18
// sender=EDI, data=EBX(zero cache), msg=EAX. Dispatcher on msg then on data(command id).
#include "Interlocked.h"

extern "C" unsigned char g_0x00798598;   // g_defaultChatChannel (byte)
extern "C" char  g_0x0079859c[64];   // g_DefaultChannelTell (EQMisc.h, char[64])
extern "C" char  g_0x0079856c;   // InChatMode (byte)
class CEverQuest;
extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World object (by &)
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
extern "C" char  g_0x00806154;   // itoa numbuffer
extern "C" char  g_0x0062ffe0;   // EmptyStringValue
extern "C" char  g_0x005fb6b4;   // "Defaults"

extern "C" int  __cdecl send_message(void*, int, void*, int, int);    // 0x0054e51a
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);    // 0x005e3224 WritePrivateProfileStringA
#include "CXWnd.h"

#include "CXStr.h"
#include "CListWnd.h"


#include "StringTable.h"


#include "ChannelServerApi.h"   // GetChannelName 0x0049cde1



#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // ItemViewRequest_Struct (message 0x4264)



int CChatWindow::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00413be9
{
    char buf560[0x300];
    char buf260[0x100];
    char buf160[0x100];
    char buf60[0x44];
    char langStr[4];

    if ((*(unsigned int*)&msg) == 9) {
        if (IsMainWindow != 1) goto LAB_cfa;
        Show(1, 1); // 0x00572310
        goto LAB_ret0;
    }
    if ((*(unsigned int*)&msg) == 0x1f) {
        if ((int)data == 1) {
            CXStr et = ((CTextEntryWnd*)sender)->GetEntryText();   // 0x00437be4 (CTextEntryWnd.h)
            SetWindowTextA(et);
        }
        goto LAB_ret0;
    }
    if ((*(unsigned int*)&msg) == 0x1a) {
        int itemId;
        if (sender == CWChatOutput &&
            sscanf((const char*)data, "%6d%[^\0]", &itemId, &buf160) == 2) {  // 0x005c6729; 0x005fc6e4
            ItemViewRequest_Struct& req = *(ItemViewRequest_Struct*)buf60;   // message 0x4264: the item link the player clicked. Built in buf60 on purpose (measured): the 0x6 block reuses buf60 for the channel name, and a separate record local changes the frame
            memset(&req, 0, sizeof(req));  // 0x005c6810
            req.item_id = (short)itemId;
            strcpy(req.item_name, buf160);  // 0x005c63c0
            send_message(&g_world, OP_ItemLinkResponse, &req, sizeof(req), 1);   // 0x0054e51a
        }
        goto LAB_cfa;
    }
    if ((*(unsigned int*)&msg) == 6) {
        CXWnd* in = CWChatInput;
        if (sender != in || in == 0) goto LAB_cfa;
        AddHistory(((CEditWnd*)in)->GetWindowTextA());   // slot 69     // AddHistory(((CChatWnd_v*)this)->GetText()) -- by-value temp ; 0x004149d4
        char curChan = g_DefaultChannel;
        int oldChan = (unsigned char)curChan;
        int oldLang = g_DefaultLanguage;   // 0x0079859a
        if (curChan == 7 || curChan == 0x13) {
            strcpy(buf60, g_DefaultChannelTell);  // 0x005c63c0
        }
        g_DefaultLanguage = (short)DefaultLang;   // 0x0079859a
        g_DefaultChannel = (char)ChannelType;
        if (ChannelType == 7) {
            strcpy(g_DefaultChannelTell, ChannelName);  // 0x005c63c0
        } else if (ChannelType == 0x13) {
            char* s = g_pEverQuest->ChatServerApi->GetChannelName(ChannelData);   // 0x0049cde1
            if (s) strcpy(g_DefaultChannelTell, s);  // 0x005c63c0
        }
        g_pEverQuest->InterpretCmd(g_pSelf, CWChatInput->GetWindowTextA().operator char*()); // 0x0054572f
        // restore
        g_DefaultLanguage = oldLang;   // 0x0079859a
        g_DefaultChannel = oldChan;
        if ((char)oldChan == 7 || (char)oldChan == 0x13) {
            strcpy(g_DefaultChannelTell, buf60);  // 0x005c63c0
        }
        ((CXWnd*)CWChatInput)->SetWindowTextA(CXStr(&g_0x0062ffe0));
        CWChatInput->ParentWnd->SetFocus();   // SetFocus ; 0x00572290
        goto LAB_ret0;
    }
    if ((*(unsigned int*)&msg) == 0x15) {
        CXWnd* in = CWChatInput;
        if (sender != in || in == 0) goto LAB_cfa;
        unsigned char* p = (unsigned char*)data;
        if (*(int*)(p + 4) == 0xc8 && (*p & 1)) {
            HistoryBack();   // HistoryBack ; 0x0041487d
        } else if (*(int*)(p + 4) == 0xd0 && (*p & 1)) {
            HistoryForward();   // HistoryForward ; 0x004148fb
        }
        goto LAB_ret0;
    }
    if ((*(unsigned int*)&msg) != 0x13) goto LAB_cfa;

    {
        int sel = ((CListWnd*)sender)->GetItemAtPoint((*g_ppCXWndManager)->AbsMouse);   // 0x0057bd00; 0x00809c34

        if ((int)data == 0x2a) {
            ChatMgr->CreateChatWindow();   // CreateChatWindow ; 0x00410c5a
            if ((int)sender == -1) goto LAB_cfa;
            goto LAB_cfa;
        }
        if ((int)data == 0x2c) {
            g_pTextEntryWnd->Activate(this, 0,   // 0x0063d694; 0x00437958
                g_pStringTable->getString(STR_ENTER_THE_NEW_NAME_OF_THE, 0), 1, 0xf, // 0x007f9490; 0x00550efe
                GetWindowTextA().operator char*());
            goto LAB_cfab;
        }
        if ((int)data == 0x2b) {
            CChatManager* mgr = ChatMgr;
            void* cur;
            if (mgr->AlwaysChatHereIndex != -1) cur = mgr->ChatWindows[mgr->AlwaysChatHereIndex];
            else cur = 0;
            if (cur == this) {
                mgr->AlwaysChatHereIndex = -1;
                AddOutputText(CXStr(g_pStringTable->getString(STR_YOUR_CHAT_INPUT_WILL_GO_TO, 0)), 0xa); // 0x007f9490; 0x00550efe ; 0x004139a2
                ((CContextMenu*)(((CContextMenu*)sender)))->CheckMenuItem(sel, 0, 0); // 0x00417ae8
            } else {
                mgr->SetLockedActiveChatWindow((int)(this)); // 0x0041168b
                AddOutputText(CXStr(g_pStringTable->getString(STR_YOUR_CHAT_INPUT_WILL_ALWAYS_GO, 0)), 0xa); // 0x007f9490; 0x00550efe ; 0x004139a2
                ((CContextMenu*)(((CContextMenu*)sender)))->CheckMenuItem(sel, 1, 0); // 0x00417ae8
            }
            if (sel == -1) goto LAB_cfa;
            goto LAB_cfa;
        }
        if ((int)data >= 0x12c && (int)data < 0x14c) {
            int lang = (int)data - 300;
            DefaultLang = lang;     // store at 0x188 (dword via LEA)
            if (IsMainWindow == 1) {
                short curLang = (short)DefaultLang;
                g_DefaultLanguage = curLang;   // 0x0079859a
                sprintf(langStr, "%d", curLang);  // 0x005c5f6c; 0x005fb348
                WritePrivateProfileStringA(&g_0x005fb6b4, "DefaultLanguage", langStr, ".\\eqclient.ini");  // 0x005e3224; 0x005fc4cc; 0x005fb6d8
            }
            ((CContextMenu*)(((CContextMenu*)sender)))->CheckMenuItem(sel, 1, 1); // 0x00417ae8
            if (sel != -1) {
                build_token_string_PARAM((char*)((buf560 + 0x100)), (int)(STR_LANGUAGE_SET_TO), (char*)(((CListWnd*)sender)->GetItemText(sel, 1).operator char*()), 0, 0, 0, 0, 0, 0, 0, 0);
            } else {
                build_token_string_PARAM((char*)((buf560 + 0x100)), (int)(STR_LANGUAGE_SET_TO), (char*)(_itoa(lang, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            }
            AddOutputText(CXStr((buf560 + 0x100)), 0xa); // 0x004139a2
            if (sel == -1) goto LAB_cfa;
            goto LAB_cfa;
        }
        if ((int)data >= 0x64 && (int)data <= 0x8c) {
            int chan = (int)data - 100;
            CXStr outStr;
            if (sel != -1) {
                outStr = ((CListWnd*)sender)->GetItemText(sel, 1);   // CXStr::operator=(const CXStr&) 0x00576140
            } else {
                build_token_string_PARAM((char*)(buf160), (int)(STR_FILTER), (char*)(_itoa(chan, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                outStr += (const char*)buf160;   // CXStr::operator+=(const char*) 0x00577310
            }
            outStr += " ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fbefc
            void* mapWin = (void*)(ChatMgr->GetChannelMap(chan)); // 0x0041161d
            if (mapWin != this) {
                ChatMgr->SetChannelMap(chan, (int)(this)); // 0x004113f1
                outStr += (const char*)g_pStringTable->getString(STR_WILL_GO_TO_THIS_WINDOW, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
                AddOutputText(outStr, 0xa); // 0x004139a2
                ((CContextMenu*)(((CContextMenu*)sender)))->CheckMenuItem(sel, 1, 0); // 0x00417ae8
            } else {
                ChatMgr->ClearChannelMap(chan); // 0x0041140c
                outStr += (const char*)g_pStringTable->getString(STR_WILL_GO_TO_THE_MAIN_WINDOW, 0);   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
                AddOutputText(outStr, 0xa); // 0x004139a2
                ((CContextMenu*)(((CContextMenu*)sender)))->CheckMenuItem(sel, 0, 0); // 0x00417ae8
            }
            if (sel == -1) goto LAB_cfa;
            goto LAB_cfa;
        }
        if ((int)data >= 0xc8 && (int)data <= 0xd9) {
            CXStr outStr;
            if (sel != -1) {
                outStr = ((CListWnd*)sender)->GetItemText(sel, 1);   // CXStr::operator=(const CXStr&) 0x00576140
            } else {
                build_token_string_PARAM((char*)(buf160), (int)(STR_CHANNEL), (char*)(_itoa((int)data - 200, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                outStr += (const char*)buf160;   // CXStr::operator+=(const char*) 0x00577310
            }
            switch ((int)data) {
            case 0xc8: ChannelType = 8; break;
            case 0xc9: ChannelName[1] = 0; ChannelType = 7; ChannelName[0] = 0x61; break;
            case 0xca: ChannelType = 2; break;
            case 0xd9: ChannelType = 0xf; break;
            case 0xcb: ChannelType = 0; break;
            case 0xce: ChannelType = 3; break;
            case 0xcd: ChannelType = 4; break;
            case 0xcc: ChannelType = 5; break;
            case 0xcf: case 0xd0: case 0xd1: case 0xd2: case 0xd3:
            case 0xd4: case 0xd5: case 0xd6: case 0xd7: case 0xd8:
                ChannelType = 0x13; ChannelData = (int)data - 0xcf; break;
            }
            ((CContextMenu*)(((CContextMenu*)sender)))->CheckMenuItem(sel, 1, 1); // 0x00417ae8
            char* s = g_pStringTable->getString(STR_IS_NOW_THE_DEFAULT_CHANNEL_FOR, 0); // 0x007f9490; 0x00550efe
            outStr += (const char*)s;   // CXStr::operator+=(const char*) 0x00577310
            AddOutputText(outStr, 0xa); // 0x004139a2
            if ((int)sender == -1) goto LAB_cfa;
            goto LAB_cfa;
        }
        if ((int)data < 400 || (int)data > 0x1c4) {
            if (((int)data >= 500 && (int)data <= 0x225) ||
                ((int)data >= 0x28a && (int)data <= 0x2ed) ||
                ((int)data >= 0x226 && (int)data <= 0x289)) {
                CChatManager* gmgr = g_pChatManager;   // 0x0063d5d0
                CChatWindow* aw = (CChatWindow*)gmgr->GetActiveChatWindow(); // 0x0041114a
                CXStr it = ((CListWnd*)sender)->GetItemText(sel, 1);
                char* itxt = it.operator char*();
                sprintf(buf560, "%s %s ",  // 0x005c5f6c; 0x005fc6dc
                             g_pStringTable->getString(STR_TELL_COMMAND, 0), itxt); // 0x007f9490; 0x00550efe
                ((CXWnd*)aw->CWChatInput)->SetFocus();   // SetFocus ; 0x00572290
                ((CXWnd*)aw->GetInputWnd())->SetWindowTextA(CXStr(buf560));   // 0x00414ce4
                g_0x0079856c = 0;   // InChatMode
                goto LAB_ret0;
            }
            if ((int)sender == -1) goto LAB_cfa;
            goto LAB_cfa;
        }

        // (int)data in [400, 0x1c4]: toggle switch
        int categoryStringId = -1, modeStringId = -1;
        switch ((int)data) {
        case 0x190: categoryStringId = STR_YOUR_HITS; g_pChatManager->MyHitsMode = 0; modeStringId = STR_NORMAL; break;   // 0x0063d5d0
        case 0x191: categoryStringId = STR_YOUR_HITS; g_pChatManager->MyHitsMode = 1; modeStringId = STR_ABBREVIATED; break;   // 0x0063d5d0
        case 0x192: categoryStringId = STR_YOUR_HITS; g_pChatManager->MyHitsMode = 2; modeStringId = STR_NUMBER_ONLY; break;   // 0x0063d5d0
        case 0x19a: categoryStringId = STR_YOUR_MISSES; g_pChatManager->MyMissesMode = 0; modeStringId = STR_NORMAL; break;   // 0x0063d5d0
        case 0x19b: categoryStringId = STR_YOUR_MISSES; g_pChatManager->MyMissesMode = 1; modeStringId = STR_ABBREVIATED; break;   // 0x0063d5d0
        case 0x19c: categoryStringId = STR_YOUR_MISSES; g_pChatManager->MyMissesMode = 2; modeStringId = STR_MISS_ONLY; break;   // 0x0063d5d0
        case 0x1a4: categoryStringId = STR_YOU_BEING_HIT; g_pChatManager->OtherHitsMeMode = 0; modeStringId = STR_NORMAL; break;   // 0x0063d5d0
        case 0x1a5: categoryStringId = STR_YOU_BEING_HIT; g_pChatManager->OtherHitsMeMode = 1; modeStringId = STR_ABBREVIATED; break;   // 0x0063d5d0
        case 0x1a6: categoryStringId = STR_YOU_BEING_HIT; g_pChatManager->OtherHitsMeMode = 2; modeStringId = STR_NUMBER_ONLY; break;   // 0x0063d5d0
        case 0x1ae: categoryStringId = STR_YOU_BEING_MISSED; g_pChatManager->OtherMissesMeMode = 0; modeStringId = STR_NORMAL; break;   // 0x0063d5d0
        case 0x1af: categoryStringId = STR_YOU_BEING_MISSED; g_pChatManager->OtherMissesMeMode = 1; modeStringId = STR_ABBREVIATED; break;   // 0x0063d5d0
        case 0x1b0: categoryStringId = STR_YOU_BEING_MISSED; g_pChatManager->OtherMissesMeMode = 2; modeStringId = STR_MISS_ONLY; break;   // 0x0063d5d0
        case 0x1b8: categoryStringId = STR_OTHERS_HITS_CHATWINDOW; g_pChatManager->OthersHitsMode = 0; modeStringId = STR_NORMAL; break;   // 0x0063d5d0
        case 0x1b9: categoryStringId = STR_OTHERS_HITS_CHATWINDOW; g_pChatManager->OthersHitsMode = 1; modeStringId = STR_ABBREVIATED; break;   // 0x0063d5d0
        case 0x1ba: categoryStringId = STR_OTHERS_HITS_CHATWINDOW; g_pChatManager->OthersHitsMode = 2; modeStringId = STR_NUMBER_ONLY; break;   // 0x0063d5d0
        case 0x1c2: categoryStringId = STR_OTHERS_MISSES_CHATWINDOW; g_pChatManager->OthersMissesMode = 0; modeStringId = STR_NORMAL; break;   // 0x0063d5d0
        case 0x1c3: categoryStringId = STR_OTHERS_MISSES_CHATWINDOW; g_pChatManager->OthersMissesMode = 1; modeStringId = STR_ABBREVIATED; break;   // 0x0063d5d0
        case 0x1c4: categoryStringId = STR_OTHERS_MISSES_CHATWINDOW; g_pChatManager->OthersMissesMode = 2; modeStringId = STR_MISS_ONLY; break;   // 0x0063d5d0
        default: break;
        }
        sprintf(buf260, "%s %s",  // 0x005c5f6c; 0x005fc4c4
                     g_pStringTable->getString(categoryStringId, 0), // 0x007f9490; 0x00550efe
                     g_pStringTable->getString(modeStringId, 0)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(buf260); // 0x005380fd
        goto LAB_cfa;
    }

LAB_cfab:
    (*(unsigned int*)&msg) = (*(unsigned int*)&msg);
LAB_cfa:
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, (*(unsigned int*)&msg), data); // 0x0056e920
LAB_ret0:
    return 0;
}

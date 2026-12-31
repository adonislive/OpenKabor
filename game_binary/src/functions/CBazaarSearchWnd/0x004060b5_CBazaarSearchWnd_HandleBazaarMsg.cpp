#include "CButtonWnd.h"
#include "EQPlayer.h"
// ===== REFERENCE IMAGE OVERRIDE =====
// This function was verified byte-exact against
//   
//   md5 407c65c30fa4e1791d8fbebb8422d5f3
// NOT against TAKPv22\eqgame.exe. Every byte was compared and
// nothing was masked; 3 byte(s) in this range are post-link hand
// edits in v22 and are not compiler output:
//   0x00406102  v22=06  reference=08
//   0x0040613b  v22=0c  reference=14
//   0x0040613f  v22=fc  reference=f8
// Evidence: 
// Table: tools/ref_image.py (audit: py -3 tools/ref_image.py)
// ====================================
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)


#include "CBazaarSearchWnd.h"
#include "Packets.h"   // BazaarSearchResponsePacket, message 0x4211
// 0x004060b5
void CBazaarSearchWnd::HandleBazaarMsg(BazaarSearchResponsePacket* messageData)   // 0x004060b5; message 0x4211: type 7 a search result, type 0xc (a bazaarCmd, only its type read) the end of the results
{
    int msgType = messageData->BSSmsg;
    switch (msgType) {
    case 7:
        {
            char traderName[64];
            traderName[0] = 0;
            memset(&traderName[1], 0, 63);
            unsigned short traderId = messageData->BSSTraderID;   // TAKPv0.1 form: the record's +8 (v22 / EQMule: +6)
            EQPlayer* trader;
            if (traderId <= 0 || traderId >= 5000) {
                trader = 0;
            } else {
                trader = g_EntityArray[traderId];
            }
            if (trader != 0) {
                strcpy(traderName, trader->Name);  // 0x005c63c0
            }
            AddItemtoList(messageData->BSSName, // 0x00405c30 (TAKPv0.1 form: the record's +0x14 / +0xc; v22 / EQMule: +0xc / +8)
                         messageData->BSSPrice,
                         traderName,
                         messageData->BSSItemID,
                         messageData->BSSQuantity);
        }
        break;
    case 0xc:
        SortItemList(SortColumn);   // 0x0040581e (the class's own member)
        QueryButton->IsEnabled = 1;
        UpdateComboButtons(); // 0x00405e27
        break;
    }
}

extern int g_0x006f0780;
// 0x004e14cc CEverQuest::HandleCompressedItems

extern "C" int __cdecl DecompressBuffer(char*, char*, int, int);  // 0x004dbc8c; DecompressBuffer

#include "CEverQuest.h"


#include "Packets.h"   // fileList, itemRecord (message 0x41F6)
// itemCountPtr is message 0x41F6 (Packets.h's fileList: the count, then the compressed itemRecords), read through the typed
// local list. The parameter stays short*: a typed one needs a forward declaration in CEverQuest.h, which renumbers MainThread's
// and EventThread's $T labels that link_facts/scope_tables.txt pins (a reviewed edit, as ReportDeath's was).
int CEverQuest::HandleCompressedItems(short* itemCountPtr, int compressedDataSize)   // 0x004e14cc
{
    fileList* list = (fileList*)itemCountPtr;
    int decompSize = DecompressBuffer(   // 0x004dbc8c
        list->compressed,
        (char*)&g_0x006f0780,
        compressedDataSize - 2,
        0x5a800
    );
    short itemCount = list->count;
    if (decompSize != itemCount * sizeof(itemRecord)) {
        list->count = (short)((unsigned)decompSize / sizeof(itemRecord));
    }
    compressedDataSize = 0;
    if (list->count > 0) {
        itemRecord* itemData = (itemRecord*)&g_0x006f0780;
        do {
            short itemCode = itemData->type;
            if (itemCode == OP_ItemPacket) {
                msgStartIeq(itemData->item);
            } else if (itemCode == OP_ContainerPacket) {
                this->msgStartIcon(itemData->item); // 0x004e0a6d
            } else if (itemCode == OP_BookPacket) {
                this->msgStartInotes(itemData->item); // 0x004e0d29
            }
            compressedDataSize++;
            itemData++;
        } while (compressedDataSize < list->count);
    }
    return 1;
}

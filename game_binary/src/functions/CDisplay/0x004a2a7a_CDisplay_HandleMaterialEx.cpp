// 0x004a2a7a CDisplay::HandleMaterialEx

#include <stdio.h>  // sprintf (the real C runtime header)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void send_message(int world, int op, char* data, int size, int reliable);  // 0x0054e51a; send_message

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "Packets.h"   // WearChange_Struct (message 0x4092)



// 0x004a2a7a
void CDisplay::HandleMaterialEx(EQPlayer* entityPtr, int equipSlot, unsigned short materialData,
                            unsigned short contextData, unsigned long parentContext, int flag)
{
    char itemTexturePath[32];
    int prototype;

    if (entityPtr == 0) return;
    if (entityPtr->ActorInfo == 0) return;
    if ((char)(entityPtr)->Texture != -1) return;

    if (equipSlot == 0) {
        SwapHead(entityPtr, materialData, contextData, parentContext, equipSlot);
        if (materialData >= 200) {
            prototype = (int)(entityPtr)->ActorInfo->Prototype;
            if (prototype == 0 || *(char*)(prototype + 0x3b0) == 0)
                flag = 1;
        }
    }
    else {
        prototype = (int)(entityPtr)->ActorInfo->Prototype;
        if (materialData >= 200) {
            if (prototype != 0 && *(char*)(prototype + 0x3b0) == 1) {
                sprintf(itemTexturePath, "IT%d", materialData);  // 0x005c5f6c; 0x00603bd4
                UpdateItemSlot(entityPtr, equipSlot, itemTexturePath, 1);
            }
            if (SwapMaterial(entityPtr, equipSlot, 3, contextData, parentContext, entityPtr->Face) == 0)
                SwapMaterial(entityPtr, equipSlot, 3, 0, parentContext, entityPtr->Face);
        }
        else if (prototype != 0 && *(char*)(prototype + 0x3b0) == 1) {
            if ((equipSlot == 2 || equipSlot == 3)
                && entityPtr->GetArmorType(1) >= 10 // 0x00520020
                && entityPtr->GetArmorType(1) <= 16) { // 0x00520020
                materialData = (unsigned short)(entityPtr)->GetArmorType(1); // 0x00520020
                parentContext = (int)(entityPtr)->EquipmentMaterialColor[1];
            }
            if (SwapMaterial(entityPtr, equipSlot, materialData, contextData, parentContext, entityPtr->Face) == 0) {
                contextData = 0;
                SwapMaterial(entityPtr, equipSlot, materialData, contextData, parentContext, entityPtr->Face);
            }
            if (equipSlot == 1
                && ((materialData >= 10 && materialData <= 16) || (contextData >= 10 && contextData <= 16))) {
                SwapMaterial(entityPtr, 2, materialData, entityPtr->GetArmorType(2), parentContext, entityPtr->Face); // 0x00520020
                SwapMaterial(entityPtr, 3, materialData, entityPtr->GetArmorType(3), parentContext, entityPtr->Face); // 0x00520020
                SetDefaultITAttachments((int)(entityPtr), -1, parentContext);
            }
            SetDefaultITAttachments((int)(entityPtr), equipSlot, parentContext);
        }
        else {
            SwapMaterial(entityPtr, equipSlot, materialData, contextData, parentContext, entityPtr->Face);
        }
    }
    if (flag == 0) {
        WearChange_Struct wc;   // message 0x4092: this player's new material in one wear slot
        wc.spawn_id = entityPtr->SpawnId;
        wc.material = materialData;
        wc.wear_slot_id = (unsigned char)equipSlot;
        wc.color = parentContext;
        send_message((int)&g_world, OP_WearChange, (char*)&wc, sizeof(wc), 1);   // 0x0054e51a
    }
}

#include "EQ_Item.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // strlen (the real C runtime header)
// 0x004a9eb3 CDisplay_UpdateItemSlot
// Mac (__ZN8CDisplay14UpdateItemSlotEP8EQPlayerhPci) and PPC (UpdateItemSlot__8CDisplayFP8EQPlayerUcPci) name it as our
// code does: the 4-argument overload of UpdateItemSlot 0x004a9e55. The label said UpdateItemSlot2.

#include "CDisplay.h"
extern "C" char* strcpy(char*, const char*);
extern "C" int strcmp(const char*, const char*);
extern "C" int atoi(const char*);
extern "C" int strnicmp(const char*, const char*, unsigned int);
extern "C" void* memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

#include "EQMisc.h"
extern "C" int send_message(int, int, void*, int, int);  // 0x0054e51a; send_message

extern "C" {
    __declspec(selectany) int g_0x00604d7c = 0x36335449;
    __declspec(selectany) int g_0x00604d74 = 0x33315449;
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); defined in CEverQuest_data.cpp
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
}

#include "EQPMInfo.h"
#include "Packets.h"   // WearChange_Struct (message 0x4092)




#pragma optimize("y", off)
// 0x004a9eb3
char CDisplay::UpdateItemSlot(EQPlayer* entity, unsigned char slot, char* name, int arg4)
{
    char result = 0;
    int zero = 0;
    char name_buf[32];
    char number_buf[128];
    char actorTag[32];
    WearChange_Struct msg;   // message 0x4092: this player's new item model in one wear slot
    int dag;
    int localFlag;
    int msgFlag;
    int number;
    int len;
    int idx;

    EQPMInfo* actor;
    if (entity->Race != RACE_WERE_WOLF) {
    if ((int)entity != zero) {
    actor = entity->ActorInfo;
    if (actor != (EQPMInfo*)zero) {
    if ((int)actor->ActorInstance != zero) {
    if ((int)actor->ModelInfo != zero) {

    if (entity == g_pSelf) {
        switch (slot) {
        case 7:
            entity->ActorInfo->LastAttack = 0xd;
            break;
        case 8:
            entity->ActorInfo->LastAttack = 0xb;
            break;
        }
    }

    strcpy(name_buf, name);
    number_buf[0] = 0;
    if (strcmp(name_buf, (char*)&g_0x00604d7c) == 0) {
        if (entity->ActorInfo->BodyEnvironment != 0) {
            strcpy(name_buf, (char*)&g_0x00604d74);
        }
    }

    entity->GetActorTag(actorTag); // 0x0050845d

    len = strlen(name_buf);  // 0x005c69d0
    if (len > 2) {
        idx = 0;
        if (2 < len) {
            memcpy(number_buf, name_buf + 2, len - 2);
            idx = len - 2;
        }
        number_buf[idx] = 0;
    }

    if (is_number((char*)(number_buf))) {
        number = atoi(number_buf);
    } else {
        number = 0;
    }

    msgFlag = zero;

    if (slot == 8 && IsShieldModel(number)) {
        int f298 = (int)(entity)->ActorInfo->DagLeftPoint;
        if (f298 != zero) ChangeDag(f298, (char*)zero);
        localFlag = 1;
        dag = (int)(entity)->ActorInfo->DagShieldPoint;
    } else {
        dag = GetDagPointerByITS(entity, slot, zero);
        if (slot == 8) {
            int f29c = (int)(entity)->ActorInfo->DagShieldPoint;
            if (f29c != zero) ChangeDag(f29c, (char*)zero);
        }
        localFlag = zero;
    }

    if (dag == zero) goto ret_result;

    if (slot > 1) {
        if (slot != 7) {
            if (slot == 8) {

            if (entity == g_pSelf && (number == zero || localFlag == 1)) {
                EQ_Item* q = g_pCharInfo->Inventory[12];
                if ((int)q != zero && strnicmp(q->IDFile, "IT159", 5) == 0) {   // 0x00604d6c
                    ChangeDag((int)(entity)->ActorInfo->DagLeftPoint, "IT159");   // 0x00604d6c
                    msgFlag = 1;
                }
            }
            entity->ActorInfo->SecondaryItemType = GetItemType(number);
            entity->ActorInfo->SecondaryItemNumber = number;
            entity->SetArmorType(8, number); // 0x0052003c
            if (msgFlag == zero || localFlag == 1) {
                ChangeDag(dag, name_buf);
            }
            entity->SetAnimVariation();
            goto after_dispatch;
            }
            goto ret_zero;
        }

        if (entity == g_pSelf && number == zero) {
            EQ_Item* q = g_pCharInfo->Inventory[12];
            if ((int)q != zero && strnicmp(q->IDFile, "IT159", 5) == 0) {   // 0x00604d6c
                ChangeDag(dag, "IT159");   // 0x00604d6c
                msgFlag = 1;
            }
        }
        entity->ActorInfo->PrimaryItemType = GetItemType(number);
        entity->ActorInfo->PrimaryItemNumber = number;
        entity->SetArmorType(7, number); // 0x0052003c
        if (msgFlag == zero) {
            ChangeDag(dag, name_buf);
        }
        entity->SetAnimVariation();
        goto after_dispatch;
    }

    ChangeDag(dag, name_buf);
    entity->SetArmorType(slot, number); // 0x0052003c

after_dispatch:
    result = 1;
    if (entity == g_pSelf && arg4 == zero && passed_solo == 0) {
        msg.spawn_id = entity->SpawnId;
        msg.wear_slot_id = slot;
        msg.material = 0x9f;
        if (msgFlag != 1) msg.material = (unsigned short)number;
        msg.color = zero;
        send_message((int)&g_world, OP_WearChange, &msg, sizeof(msg), 1);   // 0x0054e51a
    }

ret_result:
    return result;
    }}}}}
ret_zero:
    return 0;
}
#pragma optimize("y", on)

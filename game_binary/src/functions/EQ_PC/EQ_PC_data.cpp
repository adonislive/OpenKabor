// EQ_PC_data.cpp -- EQ_PC's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0063dea4")
short g_0x0063dea4;   // 0x0063dea4 zero-fill: placed by its section name
#pragma bss_seg()
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const double g_0x005e8c78 = 0.125;   // 0x005e8c78 .rdata (bytes 000000000000c03f); ?g_0x005e8c78@@3NB; from 0x004d0568
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
__declspec(selectany) extern const unsigned char g_0x005e8c74[4] = {0x00,0x00,0x00,0x00};   // 0x005e8c74 .rdata, 4 B no definition of ours covered (after __real@4@c005a000000000000000)

// Layout checks for the EQ_OFFSET byte-offset constants (EQ_Character.h / EQ_PC.h): a value that disagrees with the class
// fails to compile here. Typedefs only -- no code, no data.
#include <stddef.h>   // offsetof
#include "EQ_PC.h"
typedef char EQ_OFFSET_check_InventoryItemId[offsetof(EQ_PC, InventoryItemId) == EQ_OFFSET(EQ_Character, InventoryItemId) ? 1 : -1];
typedef char EQ_OFFSET_check_Languages[offsetof(EQ_PC, Languages) == EQ_OFFSET(EQ_Character, Languages) ? 1 : -1];
typedef char EQ_OFFSET_check_InventoryItemState[offsetof(EQ_PC, InventoryItemState) == EQ_OFFSET(EQ_Character, InventoryItemState) ? 1 : -1];
typedef char EQ_OFFSET_check_BagItemId[offsetof(EQ_PC, BagItemId) == EQ_OFFSET(EQ_Character, BagItemId) ? 1 : -1];
typedef char EQ_OFFSET_check_BagItemState[offsetof(EQ_PC, BagItemState) == EQ_OFFSET(EQ_Character, BagItemState) ? 1 : -1];
typedef char EQ_OFFSET_check_SpellBook[offsetof(EQ_PC, SpellBook) == EQ_OFFSET(EQ_Character, SpellBook) ? 1 : -1];
typedef char EQ_OFFSET_check_MemorizedSpell[offsetof(EQ_PC, MemorizedSpell) == EQ_OFFSET(EQ_Character, MemorizedSpell) ? 1 : -1];
typedef char EQ_OFFSET_check_CursorPlatinum[offsetof(EQ_PC, CursorPlatinum) == EQ_OFFSET(EQ_Character, CursorPlatinum) ? 1 : -1];
typedef char EQ_OFFSET_check_CursorGold[offsetof(EQ_PC, CursorGold) == EQ_OFFSET(EQ_Character, CursorGold) ? 1 : -1];
typedef char EQ_OFFSET_check_CursorSilver[offsetof(EQ_PC, CursorSilver) == EQ_OFFSET(EQ_Character, CursorSilver) ? 1 : -1];
typedef char EQ_OFFSET_check_CursorCopper[offsetof(EQ_PC, CursorCopper) == EQ_OFFSET(EQ_Character, CursorCopper) ? 1 : -1];
typedef char EQ_OFFSET_check_Skills[offsetof(EQ_PC, Skills) == EQ_OFFSET(EQ_Character, Skills) ? 1 : -1];
typedef char EQ_OFFSET_check_Innates[offsetof(EQ_PC, Innates) == EQ_OFFSET(EQ_Character, Innates) ? 1 : -1];
#include "EQPlayer.h"   // EQ_OFFSET_EQPMInfo_* constants
#include "EQPMInfo.h"
typedef char EQ_OFFSET_check_EQPMInfo_ModelInfo[offsetof(EQPMInfo, ModelInfo) == EQ_OFFSET(EQPMInfo, ModelInfo) ? 1 : -1];
typedef char EQ_OFFSET_check_EQPMInfo_RecastTimeout[offsetof(EQPMInfo, RecastTimeout) == EQ_OFFSET(EQPMInfo, RecastTimeout) ? 1 : -1];
typedef char EQ_OFFSET_check_EQPMInfo_ParticleClouds[offsetof(EQPMInfo, ParticleClouds) == EQ_OFFSET(EQPMInfo, ParticleClouds) ? 1 : -1];
typedef char EQ_OFFSET_check_VehicleName[offsetof(EQ_PC, VehicleName) == EQ_OFFSET(EQ_Character, VehicleName) ? 1 : -1];
typedef char EQ_OFFSET_check_Expansions[offsetof(EQ_PC, Expansions) == EQ_OFFSET(EQ_Character, Expansions) ? 1 : -1];
typedef char EQ_OFFSET_check_Inventory[offsetof(EQ_PC, Inventory) == EQ_OFFSET(EQ_Character, Inventory) ? 1 : -1];
typedef char EQ_OFFSET_check_BankItemState[offsetof(EQ_PC, BankItemState) == EQ_OFFSET(EQ_PC, BankItemState) ? 1 : -1];
typedef char EQ_OFFSET_check_BankBagItemState[offsetof(EQ_PC, BankBagItemState) == EQ_OFFSET(EQ_PC, BankBagItemState) ? 1 : -1];
typedef char EQ_OFFSET_check_BankItemId[offsetof(EQ_PC, BankItemId) == EQ_OFFSET(EQ_PC, BankItemId) ? 1 : -1];
typedef char EQ_OFFSET_check_BankBagItemId[offsetof(EQ_PC, BankBagItemId) == EQ_OFFSET(EQ_PC, BankBagItemId) ? 1 : -1];
typedef char EQ_OFFSET_check_InventoryBankItem[offsetof(EQ_PC, InventoryBankItem) == EQ_OFFSET(EQ_PC, InventoryBankItem) ? 1 : -1];
typedef char EQ_OFFSET_check_EquipmentMaterialColor[offsetof(EQ_PC, EquipmentMaterialColor) == EQ_OFFSET(EQ_Character, EquipmentMaterialColor) ? 1 : -1];
typedef char EQ_OFFSET_check_SpellGemCanUseOffset[offsetof(EQ_PC, SpellGemCanUseOffset) == EQ_OFFSET(EQ_PC, SpellGemCanUseOffset) ? 1 : -1];

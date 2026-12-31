#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x00556900 initializeBitArrayWithFlag
struct ResetBit_stub_bm1 { void resetBitArray(); };   // 0x0055645b
struct SetBitEl_stub_bm1 { void setBitArrayElement(int, int); };   // 0x005564bf
struct BitArrayInit_bm1_t {
    void initializeBitArrayWithFlag(int flagVal);   // 0x00556900
};
struct stub_0x0055645b { void resetBitArray(); };   // definer's declaration (?resetBitArray@stub_0x0055645b@@QAEXXZ)
struct BitArray { void setBitArrayElement(unsigned index, int value); };   // definer's declaration (?setBitArrayElement@BitArray@@QAEXIH@Z)
void BitArrayInit_bm1_t::initializeBitArrayWithFlag(int flagVal) {   // 0x00556900
    ((stub_0x0055645b*)(((ResetBit_stub_bm1*)this)))->resetBitArray();   // 0x0055645b
    ((BitArray*)(((SetBitEl_stub_bm1*)this)))->setBitArrayElement(0, flagVal); // 0x005564bf
}

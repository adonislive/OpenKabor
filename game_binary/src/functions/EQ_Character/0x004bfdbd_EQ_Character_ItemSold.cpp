#include "EQ_Character.h"

// 0x004bfdbd EQ_Character_ItemSold
// MMOBUGS's list, Mac and PPC name it as our code does (ItemSold(long)); the file name also carried our old
// addCoinsFromItemSale: it adds the sale's coins. It takes long, as all three declare it (ours took int).
void EQ_Character::ItemSold(long saleAmount) {   // 0x004bfdbd
    int d = 1000;
    int q1 = saleAmount / d;
    saleAmount += q1 * -1000;
    d = 100;
    int q2 = saleAmount / d;
    saleAmount += q2 * -100;
    d = 10;
    int q3 = saleAmount / d;
    Platinum += q1;
    Gold += q2;
    Silver += q3;
    Copper += saleAmount - q3 * 10;
}

// 0x005500f1 Mp3Manager::GetSort (SortOrder: 0 ordered, 1 shuffled
// object in ECX and a raw + 0x18 read; the name is MMOBUGS's, our code has none)
#include "Mp3Manager.h"
enum Mp3Manager::SortOrder Mp3Manager::GetSort()   // 0x005500f1
{
    return (enum SortOrder)SortOrder;
}

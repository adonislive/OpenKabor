// 0x004cce18 EQ_Columns_IsSpecialKeyCode
#include "EQ_Columns.h"
int EQ_Columns::IsSpecialKeyCode(int keyCode)   // 0x004cce18
{
    int ret = 0;
    switch(keyCode) {
    case 0x801: case 0x803: case 0x806: case 0x80B: case 0x843: case 0x849: ret = 1;
    }
    return ret;
}

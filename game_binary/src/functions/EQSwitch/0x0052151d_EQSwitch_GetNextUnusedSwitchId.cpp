extern int g_0x007912a4; // the next template switch id (Mac s_iTemplateId)
extern int g_0x0079874c; // the next free switch id (the ctor raises it)

// 0x0052151d EQSwitch_GetNextUnusedSwitchId (PPC, in this slot; Mac names its static, s_iTemplateId, inside
// GetNextUnusedSwitchId; our earlier name FindAvailableSwitchID)

#include "EQSwitch.h"
unsigned char EQSwitch::GetNextUnusedSwitchId()   // 0x0052151d
{
    int i;
    if (IsTemplate) {
        for (i = 0; i < 255; i++) {
            if (!get_switch_with_id(g_NextSwitchId, 100)) { // 0x007912a4; 0x005214d5
                unsigned char id = (unsigned char)g_NextSwitchId;   // 0x007912a4
                g_NextSwitchId++;   // 0x007912a4
                return id;
            }
            g_NextSwitchId++;   // 0x007912a4
        }
    } else {
        for (i = 0; i < 255; i++) {
            if (!get_switch_with_id(g_0x0079874c, 0)) { // 0x005214d5
                unsigned char id = (unsigned char)g_0x0079874c;
                g_0x0079874c++;
                return id;
            }
            g_0x0079874c++;
        }
    }
    return 0xFF;
}

#include "Login.h"

// 0x100214f0 -- takes the guild form's input fields and its rollout away
void __cdecl destroyGuildForm()
{
    int i;

    for (i = 0; i < 3; i++) {
        if (guildFields[i]) {   // 0x1007f6e8
            input_destroy(guildFields[i]);   // 0x1007f6e8
            guildFields[i] = 0;   // 0x1007f6e8
        }
    }
    if (guildStatusRollout) {   // 0x10067d00
        rollout_destroy(guildStatusRollout);   // 0x10067d00
        guildStatusRollout = 0;   // 0x10067d00
    }
}

// 0x004aa8bc CDisplay_Render_World

#include "CDisplay.h"
// 0x004aa8bc
void CDisplay::Render_World() {
    if (RenderContext == 0) return;
    if (World == 0) return;
    RealRender_World();
}


// 0x00418a01 CCursorAttachment_~CCursorAttachment

#include "CCursorAttachment.h"
#include "CStaticAnimationTemplate.h"
#include "CTextureFont.h"

CCursorAttachment::~CCursorAttachment() {   // 0x00418a01
    if (Anim && Anim->Animation)
        Anim->Animation = 0;
    if (Anim2 && Anim2->Animation)
        Anim2->Animation = 0;
    if (QuantityFont) {
        delete QuantityFont;
        QuantityFont = 0;
    }
    if (ButtonFont) {
        delete ButtonFont;
        ButtonFont = 0;
    }
}

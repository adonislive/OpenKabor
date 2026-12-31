
// 0x004e81ef msg_spell_worn_off
// PPC's name for this handler, msg_spell_worn_off(SpellWornOffMessage*); message 0x4265 is Mac's MSG_SPELLWORNOFF. Ours was DestroyTaggedEmitters, for what it does: it destroys the particle emitters tagged with the message's two shorts through the engine's t3dParticleSystemDestroyTaggedEmitters 0x007f9c40 (:11). Before that the label and the file said t3dParticleSystemDestroyTaggedEmitters.
#include "EQGfx_Dx8.h"   // t3dParticleSystemDestroyTaggedEmitters
#include "Packets.h"   // SpellWornOffMessage

// label: message 0x4265 (Mac's MSG_SPELLWORNOFF, in Server's utils/structs/opcodes.h) is two shorts, the high and low halves of a particle tag; PPC names its record SpellWornOffMessage (Packets.h); no hint (PPC, Zeal, MMOBUGS, Mac's tables, Server's structs) gives its fields, so they are named from our code
extern "C" void __cdecl msg_spell_worn_off(SpellWornOffMessage* msg)   // 0x004e81ef
{
    int hi = msg->tagHigh;
    int lo = msg->tagLow;
    t3dParticleSystemDestroyTaggedEmitters((hi << 16) | lo);   // 0x007f9c40
}

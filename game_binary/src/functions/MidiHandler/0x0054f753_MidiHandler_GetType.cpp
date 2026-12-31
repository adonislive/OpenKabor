// 0x0054f753 MidiHandler::GetType (Mac MidiInstance::GetType): it returns 2
#include "MidiHandler.h"
InstanceType MidiHandler::GetType()   // 0x0054f753
{
    return (InstanceType)2;
}

void MidiHandler::Move(float, float, float) {}   // MidiHandler vtable 0x005e8e6c slot 7 = 0x0054f16d: the same code (ret 0Ch), folded (compiler_generated.txt fold line)

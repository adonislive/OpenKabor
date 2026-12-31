
// 0x004d6884 EqEmitterData_SetLoadString
// MMOBUGS (EQClasses.cpp:4696), Mac (__ZN13EqEmitterData13SetLoadStringEPc) and PPC name it; ours was
// EmitterData::parseEmitterDataFromCSV on a local stand-in. It fills the row from one CSV line of the .emt file (the first
// column skipped, EffectsLevel last). Caller: EmitterLoad 0x004d646a.
#include "EqEmitterData.h"
int ParserGetIntField(char**, char);   // 0x005563a1
int __cdecl ParserGetNextField(char* destBuffer, int bufferSize, char** parserIndex, char delimiter);   // definer's C++ declaration; 0x00556353
double ParserGetFpField(char**, char);   // 0x005563d9
void EqEmitterData::SetLoadString(char* csvLine)   // 0x004d6884
{
    ParserGetIntField(&csvLine, ',');   // 0x005563a1
    ParserGetNextField(this->Name, 0x20, &csvLine, ',');   // 0x00556353
    this->RequiredEnvState = ParserGetIntField(&csvLine, ',');   // 0x005563a1
    this->RequiredTimeOfDay = ParserGetIntField(&csvLine, ',');   // 0x005563a1
    this->Volume = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
    this->FadeInTime = ParserGetIntField(&csvLine, ',');   // 0x005563a1
    this->FadeOutTime = ParserGetIntField(&csvLine, ',');   // 0x005563a1
    this->LoopCount = ParserGetIntField(&csvLine, ',');   // 0x005563a1
    this->X = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
    this->Y = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
    this->Z = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
    this->MinDistance = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
    this->MaxDistance = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
    this->Scatter = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
    this->Radius = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
    this->MinDelay = ParserGetIntField(&csvLine, ',');   // 0x005563a1
    this->MaxDelay = ParserGetIntField(&csvLine, ',');   // 0x005563a1
    this->SequenceNumber = ParserGetIntField(&csvLine, ',');   // 0x005563a1
    this->EffectsLevel = (float)ParserGetFpField(&csvLine, ',');   // 0x005563d9
}

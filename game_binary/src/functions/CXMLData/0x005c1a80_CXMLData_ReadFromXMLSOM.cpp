class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x005c1a80 CXMLData::ReadFromXMLSOM (Mac, MMOBUGS EQClasses.h:4739): returns true; CXMLData::WriteToXMLSOM (EQClasses.h:4740), the
// same code, folds onto it (its compiler_generated.txt fold line)
#include "CXMLData.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
bool CXMLData::ReadFromXMLSOM(CXMLSOMDocument& doc) { return true; }   // 0x005c1a80

bool CXMLData::WriteToXMLSOM(CXMLSOMDocument& doc) { return true; }   // vtable 0x005eb16c slot 5: the same code, folded onto 0x005c1a80 (compiler_generated.txt fold line)

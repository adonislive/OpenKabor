#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005aac00 CXMLDataManager::IndexAll (Mac, MMOBUGS EQClasses.h:4790 virtual void IndexAll(); vtable slot 10): empty. rdplib's list_destroy
// (Mac _list_destroy, a free function) is the same code; this file defines list_destroy and dedefine.txt aliases IndexAll's name to
// it (CXMLDataManager::DataValidate 0x00596c00's file declares IndexAll, compiler_generated.txt)
void __cdecl list_destroy(int)   // 0x005aac00
   // its one parameter is unused (cdecl: each caller passes one argument and cleans up)
{
    return;
}

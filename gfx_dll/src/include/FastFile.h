// FastFile.h -- what the t3dFastFile exports hand out. Both are records around the class: with the bare class the
// compiler expands t3dFastFileInit 0x10029f60 and t3dFastFileClose 0x1002a2e0 differently. Their names are ours: no client has one.
#ifndef FASTFILE_H
#define FASTFILE_H

#include "FilePath.h"
#include "Share.h"
#include "PackFile.h"

struct FastFilePack {                  // an open pack file, from t3dFastFileInit 0x10029f60
    FilePath path;                     // +0x00  its path
};

struct FastFile {                      // an open file inside a pack, from t3dFastFileOpen 0x1002a150
    Share<PackFile> packedFile;        // +0x00
};

#endif

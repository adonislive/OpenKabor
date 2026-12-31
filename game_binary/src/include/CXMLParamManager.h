// CXMLParamManager.h -- shared class header.
// The UI parameter data store: a CXMLDataManager whose AllocPtr / XMLDataCopy make and copy the CParam* classes. vtable
// 0x005eb00c, 11 slots (read from the binary: 0 = the scalar deleting dtor 0x00596f20, 1 = AllocPtr 0x00596ed0, 2 =
// XMLDataCopy 0x00596f00, 3..10 = CXMLDataManager's). Members, types and access from the Mac.
#ifndef CXMLPARAMMANAGER_H
#define CXMLPARAMMANAGER_H

#include "CXMLDataManager.h"

class CXMLParamManager : public CXMLDataManager {               // vtable 0x005eb00c
public:
    virtual ~CXMLParamManager();                                // 0x00596c10; slot 0: the scalar deleting dtor 0x00596f20
    virtual CXMLData* AllocPtr(CXMLDataPtr& ptr, int type, const CXMLData* src);  // slot 1: 0x00596ed0
    virtual bool XMLDataCopy(CXMLData* dst, CXMLData* src);     // slot 2: 0x00596f00
};                                                              // 0x74 bytes

#endif // CXMLPARAMMANAGER_H

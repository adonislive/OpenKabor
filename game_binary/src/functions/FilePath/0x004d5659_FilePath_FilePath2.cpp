struct Ref_4d56cf {   // the stand-in definer's view
    virtual void dtor(int) = 0;
    int refCount;
    void decrementReferenceCount();   // 0x004d56cf
};
inline void Ref_4d56cf::decrementReferenceCount() { if (--refCount == 0) { if (this) { dtor(1); } } }   // 0x004d56cf, inline (pick any) as in the original: this object, its first caller, emits the out-of-line copy
// 0x004d5659 FilePath::FilePath(const char*) — t8
// Use MSVC extension: &temporary, which creates EBP-based temp slot

#pragma optimize("s", on)

struct Ref_4d {
    void decrementReferenceCount();   // 0x004d56cf
};

struct _PackFSData_4d {
    Ref_4d* pData;
    ~_PackFSData_4d() { if (pData) ((Ref_4d56cf*)(pData))->decrementReferenceCount(); }   // 0x004d56cf
};

struct SharedString {
    _PackFSData_4d m_pfs;
    int m_flag;

    SharedString(const char* path);
    SharedString& operator=(const SharedString& src);   // 0x004d574a
};

class CXStr;
class FilePath : public SharedString {   // the class (0x004d5787 defines its other ctor FilePath(const SharedString&))
public:
    FilePath(const char* path);
    FilePath(const SharedString& src);   // 0x004d5787 (the normalizing ctor: the temporary below)
};

// 0x004d5659
FilePath::FilePath(const char* path) : SharedString(0)
{
    SharedString sharedPath(path);
    SharedString::operator=(FilePath(sharedPath));   // 0x004d574a; FilePath 0x004d5787
}

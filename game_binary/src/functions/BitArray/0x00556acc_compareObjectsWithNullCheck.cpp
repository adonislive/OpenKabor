// 0x00556acc compareObjectsWithNullCheck
// early returns + nothrow body callees (elide state-0 init AND [EBP-4],0)

#pragma optimize("", on)

class Util {   // definer's declaration (?isObjectInvalid@Util@@QAEHXZ, 0x005566b9)
public:
    int isObjectInvalid() throw();
};
struct BitArrInner {
    char pad[0x8];
    int validField;       // +0x8
    int isObjectInvalid_member() throw();      // 0x005566b9 - nothrow
};
struct BitArr {   // definer's declaration (?compareCollections@BitArr@@QAEHPAU1@@Z, compareCollections); throw() kept from this file
    int compareCollections(BitArr* other) throw();  // 0x0055670e - nothrow
};

struct Creator {   // the ref-counted value class (BitArray family; dtor 0x00556bf1)
    BitArrInner* ptr;     // +0
    int count;            // +4

    int compareObjectsWithNullCheck(Creator other);  // 0x00556acc
    ~Creator();   // 0x00556bf1
};

int Creator::compareObjectsWithNullCheck(Creator other)
{
    int isFirstValid;
    if (this->count != 0 && !((Util*)this->ptr)->isObjectInvalid()) {
        isFirstValid = 1;
    } else {
        isFirstValid = 0;
    }

    int isSecondValid;
    if (other.count != 0 && !((Util*)other.ptr)->isObjectInvalid()) {
        isSecondValid = 1;
    } else {
        isSecondValid = 0;
    }

    if (isFirstValid == isSecondValid) {
        return ((BitArr*)this->ptr)->compareCollections((BitArr*)other.ptr);   // 0x0055670e
    }
    if (isFirstValid != 0) {
        return -1;
    }
    return 1;
}

#include "f4_common.h"
#define BSTArrayBase RealBSTArrayBase
#include "BSTArray.h"
#undef BSTArrayBase
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSScrapArray.h"

// src: PC_PDB_2019 0x142935e40

template <class T>
class FR2Vect3TC {
public:
    T x;
    T y;
    T z;
};


#define BASE_CLS BSTArrayBase
struct BASE_CLS;
void BSTArrayBase_dtor(BASE_CLS*);

struct BASE_CLS : RealBSTArrayBase {
protected:
    ~BASE_CLS() { BSTArrayBase_dtor(this); }
};
#undef BASE_CLS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

BSTArray<FR2Vect3TC<float>, BSScrapArrayAllocator>::~BSTArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
}

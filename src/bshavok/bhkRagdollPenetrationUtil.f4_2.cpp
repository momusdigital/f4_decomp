// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>

// @f4 0x141db5430  bshavok/bhkRagdollPenetrationUtil.cpp:106
// Minimal stand-ins for the Havok/BS types this object is built from.
struct hkaNpRagdollRaycastInterface {
    virtual ~hkaNpRagdollRaycastInterface() {}
};


struct ConstrainedSystem;

// The array's allocator and base subobjects are destroyed by these out-of-line
// helpers; the declarations in BSTArray.h leave them as free-function calls.
extern void BSTArrayBase_dtor(BSTArrayBase* pBase);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* pAllocator);

// ActiveSystems: the heap allocator subobject precedes the array base.
struct ActiveSystemsArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~ActiveSystemsArray() {
        if (data != 0) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class hknpBSWorld;
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface,
                                 public BSIntrusiveRefCounted {
public:
    virtual ~bhkRagdollPenetrationUtil();

    void Clear();

    ActiveSystemsArray ActiveSystems;
    const hknpBSWorld* pWorld;
};

// src: PC_PDB_2019 0x141db5430
bhkRagdollPenetrationUtil::~bhkRagdollPenetrationUtil() {
    Clear();
}

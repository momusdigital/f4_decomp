// src: PC_PDB_2019 0x14207f5b0
#include "f4_common.h"

#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned long UInt32;

template <class C, int Stat>
class RefCountBase {
public:
    virtual ~RefCountBase();

    volatile int RefCount;
};

template <int Stat>
class NewOverrideBase {};

namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC : public NewOverrideBase<Stat> {
public:
    enum {
        Flag_InList = 0x01000000u,
        Flag_Buffered = 0x80000000u,
    };

    virtual ~RefCountBaseGC();

    SF_INLINE bool IsBuffered() const { return ((RefCount >> 31) & 1) != 0; }
    SF_INLINE bool IsInList() const { return ((RefCount >> 24) & 1) != 0; }
    SF_INLINE UPInt GetRootIndex() const { return pRCCRaw & 3; }

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        mutable const RefCountBaseGC<Stat>* pNext;
        mutable const RefCountBaseGC<Stat>* pNextRoot;
    };
    union {
        mutable const RefCountBaseGC<Stat>* pPrev;
        mutable const RefCountBaseGC<Stat>* pPrevRoot;
    };
    mutable UInt32 RefCount;
};

template <int Stat>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> {
public:
    struct RootDesc {
        const RefCountBaseGC<Stat>* pRoots;
        unsigned NumRoots;
    };

    struct ListRootNode {
        void* pVTable;
        UPInt pRCCRaw;
        const RefCountBaseGC<Stat>* pNext;
        const RefCountBaseGC<Stat>* pPrev;
        UInt32 RefCount;
    };

    // Unlinks a buffered object from its root list.
    SF_INLINE void RemoveFromRoots(const RefCountBaseGC<Stat>* pchild) {
        RootDesc& root = Roots[pchild->GetRootIndex()];
        if (pchild->pPrevRoot) {
            pchild->pPrevRoot->pNextRoot = pchild->pNextRoot;
        } else {
            root.pRoots = pchild->pNextRoot;
        }
        if (pchild->pNextRoot) {
            pchild->pNextRoot->pPrevRoot = pchild->pPrevRoot;
        }
        pchild->RefCount &= ~RefCountBaseGC<Stat>::Flag_Buffered;
        pchild->pNextRoot = nullptr;
        pchild->pPrevRoot = nullptr;
        --root.NumRoots;
    }

    void AddToList(const RefCountBaseGC<Stat>* pchild);

    RootDesc Roots[3];
    RootDesc FinalizeRoots;
    void (*CollectorFunc)();
    ListRootNode ListRoot;
    const RefCountBaseGC<Stat>* pLastPtr;
};

// Moves an object into the collector's list: a buffered object not yet in the list leaves its root list first, then
// an object not in the list is linked in after the last one and marked as in the list.
template <>
void RefCountCollector<328>::AddToList(const RefCountBaseGC<328>* pchild) {
    if (pchild->IsBuffered() && !pchild->IsInList()) {
        RemoveFromRoots(pchild);
    }
    if (!pchild->IsInList()) {
        pchild->pPrev = pLastPtr->pNext->pPrev;
        pchild->pNext = pLastPtr->pNext;
        pLastPtr->pNext->pPrev = pchild;
        pLastPtr->pNext = pchild;
        pLastPtr = pchild;
        pchild->RefCount |= RefCountBaseGC<328>::Flag_InList;
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

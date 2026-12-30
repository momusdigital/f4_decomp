#include "f4_common.h"

// src: PC_PDB_2019 0x1420c7750

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC() {}

    union {
        RefCountCollector<Stat>* _pRCC;
        uint64_t pRCCRaw;
    };
    mutable const RefCountBaseGC* pNextRoot;
    mutable const RefCountBaseGC* pPrevRoot;
    mutable unsigned long RefCount;

    bool IsRoot() const { return (RefCount >> 31) & 1; }
    bool IsInList() const { return (RefCount >> 24) & 1; }
    unsigned int GetRootIndex() const { return (unsigned int)pRCCRaw & 3; }
};

template <int Stat>
class RefCountCollector {
public:
    unsigned char pad00[16];

    struct RootDesc {
        const RefCountBaseGC<Stat>* pHead;
        unsigned int Count;
        unsigned int pad0c;
    };

    RootDesc Roots[3];
    RootDesc FinalizeRoots;

    void RemoveFromRoots(const RefCountBaseGC<Stat>* root);
};

template <int Stat>
void RefCountCollector<Stat>::RemoveFromRoots(const RefCountBaseGC<Stat>* root) {
    if (!root->IsRoot() || root->IsInList())
        return;

    unsigned int gen = root->GetRootIndex();
    RootDesc& desc = Roots[gen];

    if (root->pPrevRoot)
        root->pPrevRoot->pNextRoot = root->pNextRoot;
    else
        desc.pHead = root->pNextRoot;

    if (root->pNextRoot)
        root->pNextRoot->pPrevRoot = root->pPrevRoot;

    root->RefCount &= 0x7fffffff;
    root->pNextRoot = NULL;
    root->pPrevRoot = NULL;
    desc.Count--;
}

template void RefCountCollector<328>::RemoveFromRoots(const RefCountBaseGC<328>*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

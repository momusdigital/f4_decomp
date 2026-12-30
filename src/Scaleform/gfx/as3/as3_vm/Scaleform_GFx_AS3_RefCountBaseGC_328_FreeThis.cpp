#include "f4_common.h"

namespace Scaleform {

template <int N> class NewOverrideBase { public: };

namespace GFx { namespace AS3 {

template <int N> class RefCountBaseGC;

template <int N>
class RefCountCollector
{
public:
    void RemoveFromRoots(const RefCountBaseGC<N>* proot);
};

template <int N>
class RefCountBaseGC : public NewOverrideBase<N>
{
public:
    enum { Flag_InList = 0x01000000, Flag_Root = 0x80000000, Mask_Flags = 0x70000000 };

    virtual void Dummy0();
    virtual void DestroyThis(unsigned flags);

    union {
        RefCountCollector<N>* _pRCC;
        unsigned long long pRCCRaw;
    };
    union {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;

private:
    bool IsInList() const { return (RefCount >> 24) & 1; }
    bool IsRoot() const { return (RefCount >> 31) & 1; }
    void FreeThis(RefCountCollector<N>* prcc) const;
};

// src: PC_PDB_2019 0x14209ec60
template <>
void RefCountBaseGC<328>::FreeThis(RefCountCollector<328>* prcc) const
{
    RefCount &= ~Mask_Flags;
    if (IsInList())
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        RefCount &= ~Flag_InList;
    }
    else if (IsRoot())
    {
        ((RefCountCollector<328>*)(pRCCRaw & ~3ull))->RemoveFromRoots(this);
    }
    const_cast<RefCountBaseGC*>(this)->DestroyThis(1);
}


}}}

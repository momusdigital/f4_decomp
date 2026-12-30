#include "f4_common.h"

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

template <int Stat>
class NewOverrideBase
{
};

namespace GFx
{
namespace AS3
{

template <int Stat> class RefCountBaseGC;

template <int Stat>
class RefCountCollector
{
public:
    struct RootList
    {
        const RefCountBaseGC<Stat>* pHead;
        UInt32 Count;
    };

    char pad00[0x10];
    RootList Roots[4];
    char pad50[0x94 - 0x50];
    unsigned char Flags;

    bool IsInCleanup() const { return (Flags & 8) != 0; }

    void AddRoot(const RefCountBaseGC<Stat>* root, unsigned idx);
};

template <int Stat>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <int S> friend class RefCountCollector;
public:
    enum
    {
        Mask_RefCount = 0x3FFFFF,
        Flag_DelayedRelease = 0x800000,
        Shift_InCollect = 24,
        Shift_HasFinalize = 25,
        Shift_Buffered = 31,
        Shift_State = 28,
        Mask_State = 0x7
    };
    enum
    {
        State_InUse = 0,
        State_InList = 3
    };

    virtual ~RefCountBaseGC();
    virtual void ForEachChild_GC(void* prcc, void* op) const;
    virtual void Finalize_GC();

    RefCountCollector<Stat>* GetCollector() const { return reinterpret_cast<RefCountCollector<Stat>*>(pRCCRaw & ~(UPInt)3); }
    unsigned GetRootIndex() const { return (unsigned)(pRCCRaw & 3); }

    bool IsInCollect() const { return ((RefCount >> Shift_InCollect) & 1) != 0; }
    bool HasFinalize() const { return ((RefCount >> Shift_HasFinalize) & 1) != 0; }
    bool IsBuffered() const { return ((RefCount >> Shift_Buffered) & 1) != 0; }
    unsigned GetState() const { return (RefCount >> Shift_State) & Mask_State; }
    void SetState(unsigned s) const { RefCount = (RefCount & ~(Mask_State << Shift_State)) | (s << Shift_State); }
    void SetColor(UInt32 c) const { RefCount = (RefCount & 0x0FFFFFFF) | (c << 28); }
    void SetDelayedRelease() const { RefCount |= Flag_DelayedRelease; }

private:
    void FreeThis(RefCountCollector<Stat>* prcc) const;
    void ReleaseInternal() const;

    union
    {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union
    {
        const RefCountBaseGC<Stat>* pNext;
        const RefCountBaseGC<Stat>* pNextRoot;
    };
    union
    {
        const RefCountBaseGC<Stat>* pPrev;
        const RefCountBaseGC<Stat>* pPrevRoot;
    };
    mutable UInt32 RefCount;
};

template <int Stat>
__forceinline void RefCountCollector<Stat>::AddRoot(const RefCountBaseGC<Stat>* root, unsigned idx)
{
    RootList& list = Roots[idx];
    RefCountBaseGC<Stat>* r = const_cast<RefCountBaseGC<Stat>*>(root);
    r->pNextRoot = list.pHead;
    r->pPrevRoot = 0;
    if (list.pHead)
        const_cast<RefCountBaseGC<Stat>*>(list.pHead)->pPrevRoot = root;
    ++list.Count;
    list.pHead = root;
}

template <int Stat>
void RefCountBaseGC<Stat>::ReleaseInternal() const
{
    RefCountCollector<Stat>* prcc = GetCollector();
    if ((RefCount & Mask_RefCount) == 0)
    {
        if (HasFinalize())
            const_cast<RefCountBaseGC<Stat>*>(this)->Finalize_GC();
        if (IsInCollect())
            SetDelayedRelease();
        else
            FreeThis(prcc);
    }
    else if (GetState() != State_InList)
    {
        if (IsInCollect() || IsBuffered())
            SetState(State_InList);
        else if (!prcc->IsInCleanup())
        {
            prcc->AddRoot(this, GetRootIndex());
            RefCount |= 0x80000000;
            SetState(State_InList);
        }
    }
}

// src: PC_PDB_2019 0x1420c6790
template void RefCountBaseGC<328>::ReleaseInternal() const;

}
}
}

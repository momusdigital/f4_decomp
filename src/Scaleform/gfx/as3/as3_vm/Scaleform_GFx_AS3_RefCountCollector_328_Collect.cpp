#include "f4_common.h"

// src: PC_PDB_2019 0x142085550 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
protected:
    volatile int RefCount;

public:
    virtual ~RefCountImplCore();
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors from a pointer and from another smart pointer,
// the destructor, the conversion to a pointer, operator->, each with the library's force-inline marker)
template <class T>
class Ptr
{
protected:
    T* pObject;

public:
    __forceinline Ptr(T* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    __forceinline Ptr(const Ptr<T>& from)
    {
        if (from.pObject) from.pObject->AddRef();
        pObject = from.pObject;
    }
    template <class Other>
    __forceinline Ptr(Ptr<Other>& src)
    {
        if (src) src->AddRef();
        pObject = src;
    }

    __forceinline ~Ptr()
    {
        if (pObject) pObject->Release();
    }

    __forceinline T* operator->() const { return pObject; }
    __forceinline operator T*() const { return pObject; }
};

// src: PDB 1.10.155 (enumeration, its first enumerator)
enum AmpNativeFunctionId
{
    Amp_Native_Function_Id_Invalid = -1
};

// src: PDB 1.10.155 (class, base, the first five slots)
class AmpStats : public RefCountBase<AmpStats, 2>
{
public:
    virtual ~AmpStats();

    virtual void NativePushCallstack(const char*, AmpNativeFunctionId, unsigned __int64) = 0;
    virtual void NativePopCallstack(unsigned __int64) = 0;
    virtual void AddGcRoots(unsigned long) = 0;
    virtual void AddGcFreedRoots(unsigned long) = 0;
};

namespace Alg
{
// src: PDB 1.10.155 (function template and its parameters a and b); the library forces it inline
template <typename Num>
__forceinline const Num Min(const Num a, const Num b)
{
    return (a < b) ? a : b;
}
}

namespace GFx
{
namespace AS3
{
template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class GASRefCountBase;
class STPtr;
class Value;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, members, methods, the OperationGC, Generation and States enumerators);
// the flags are literals (the PDB lacks their enumerators): the reference count is the low 22 bits, the to-be-finalized
// flag is 0x400000, delayed release 0x800000, in list 0x1000000, has finalize 0x2000000, delete last 0x8000000, the
// state bits are 28 to 30 and in root list is bit 31; the access, friend and force-inline lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

public:
    enum OperationGC
    {
        Operation_Release,
        Operation_MarkInCycle,
        Operation_ScanInUse,
        Operation_Disable,
        Operation_ScanTempInUse,
        Operation_Collect
    };

    enum Generation
    {
        Gen_NewBorn = 0,
        Gen_Young = 1,
        Gen_Old = 2,
        Gen__Reserved = 3,
        Gen_Max = Gen_Old
    };

private:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    union
    {
        mutable RefCountCollector<Id>* _pRCC;
        mutable unsigned __int64 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;

    Generation GetGen() const { return static_cast<Generation>(pRCCRaw & 3); }

    void SetGen(Generation newGen) const
    {
        pRCCRaw = (pRCCRaw & ~3) | (unsigned(newGen) & 3);
    }
    void UpgradeGen() const;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    void MarkInCycle(RefCountCollector<Id>* prcc) const;

public:
    static void ReleaseCall(RefCountCollector<Id>* prcc, const RefCountBaseGC<Id>** pchild);
    // src: PDB 1.10.155 (MarkInCycleCall, parameters prcc and pchild; the map names no copy)
    static void MarkInCycleCall(RefCountCollector<Id>* prcc, const RefCountBaseGC<Id>** pchild);
    // src: PDB 1.10.155 (ScanInUseCall, parameters prcc and pchild; the map names no copy)
    static void ScanInUseCall(RefCountCollector<Id>* prcc, const RefCountBaseGC<Id>** pchild);
    // src: PDB 1.10.155 (ScanTempInUseCall, parameters prcc and pchild; the map names no copy)
    static void ScanTempInUseCall(RefCountCollector<Id>* prcc, const RefCountBaseGC<Id>** pchild);
    // src: PDB 1.10.155 (DisableCall, parameter pchild; the map names no copy)
    static void DisableCall(RefCountCollector<Id>*, const RefCountBaseGC<Id>** pchild);

private:
    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    void ExecuteForEachChild_GC(RefCountCollector<Id>* collector, OperationGC what) const
    {
        switch (what)
        {
        case Operation_Release:
            ForEachChild_GC(collector, ReleaseCall);
            break;
        case Operation_MarkInCycle:
            ForEachChild_GC(collector, MarkInCycleCall);
            break;
        case Operation_ScanInUse:
            ForEachChild_GC(collector, ScanInUseCall);
            break;
        case Operation_ScanTempInUse:
            ForEachChild_GC(collector, ScanTempInUseCall);
            break;
        case Operation_Disable:
            ForEachChild_GC(collector, DisableCall);
            break;

        case Operation_Collect:
            ForEachChild_GC(collector, collector->CollectorFunc);
            break;
        }
    }

    __forceinline void SetInList() const
    {
        RefCount |= 0x1000000;
    }
    __forceinline void ClearInList(RefCountCollector<Id>*) const
    {
        RefCount &= ~0x1000000;
    }
    __forceinline bool IsInList() const { return (RefCount & 0x1000000) != 0; }

    __forceinline void SetInRootList() const
    {
        RefCount |= 0x80000000u;
    }
    __forceinline void ClearInRootList() const
    {
        RefCount &= ~0x80000000u;
    }
    __forceinline bool IsInRootList() const { return (RefCount & 0x80000000u) != 0; }

    __forceinline void ClearDelayedRelease() const
    {
        RefCount &= ~0x800000;
    }
    __forceinline bool IsDelayedRelease() const { return (RefCount & 0x800000) != 0; }
    __forceinline bool HasFinalize() const { return (RefCount & 0x2000000) != 0; }
    __forceinline void ClearFinalize() const { RefCount &= ~(0x2000000 | 0x400000); }

    __forceinline bool ToBeFinalized() const { return (RefCount & 0x400000) != 0; }
    __forceinline void MarkToBeFinalized() const { RefCount |= 0x400000; }

    void SetState(States newState) const
    {
        RefCount = (RefCount & ~(7 << 28)) | (((unsigned long)newState & 7) << 28);
    }
    States GetState() const { return (States)((RefCount >> 28) & 7); }
    bool IsInState(States wanted) const { return GetState() == wanted; }

    void Free_GC(RefCountCollector<Id>* prcc) const
    {
        ExecuteForEachChild_GC(prcc, Operation_Disable);
        delete this;
    }

    void RemoveFromList() const
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        RefCount &= ~0x1000000;
    }
    void ReleaseInternal() const;

public:
    bool IsDeleteLast() const { return (RefCount & 0x8000000) != 0; }

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};

// src: PDB 1.10.155 (class template, base, members, methods, the nested RootDesc, ListRootNode and Stats types); the
// flags are literals (the PDB lacks their enumerators): collecting 0x1, adding a root 0x2, in collect 0x4, marking in
// cycle 0x8, more collection required 0x10, forced clean-up 0x20; the weak proxy hash is one gap and the members after
// the flags are left out; the access and friend lines are the library's
template <int Id>
class RefCountCollector : public RefCountBase<RefCountCollector<Id>, Id>
{
    friend class RefCountBaseGC<Id>;
    friend class GASRefCountBase;

protected:
    struct RootDesc
    {
        const RefCountBaseGC<Id>* pRootHead;
        unsigned int nRoots;
    } Roots[3];
    RootDesc FinalizeRoots;
    void (*CollectorFunc)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**);

    class ListRootNode : public RefCountBaseGC<Id>
    {
    public:
        virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const;
    } ListRoot;
    const RefCountBaseGC<Id>* pLastPtr;

    unsigned char unknown088[8];
    unsigned int CurrentMaxGen;
    unsigned char Flags;

    void CleanDelayedReleaseProxies(AmpStats* ampStats);

    void AddToRootList(RootDesc& r, const RefCountBaseGC<Id>* root);

    void AddRoot(const RefCountBaseGC<Id>* root, bool force = false);

    RootDesc& GetRootDesc(const RefCountBaseGC<Id>* node)
    {
        return Roots[node->GetGen()];
    }

    bool IsExcluded(const RefCountBaseGC<Id>* node) const
    {
        return unsigned(node->GetGen()) > CurrentMaxGen;
    }

public:
    void AddToList(const RefCountBaseGC<Id>* pchild);
    void RemoveFromRoots(const RefCountBaseGC<Id>* root);

public:
    struct Stats
    {
        Ptr<AmpStats> AdvanceStats;
        unsigned int RootsNumber;
        unsigned int RootsFreedTotal;
        unsigned int ObjectsIteratedNumber;
        unsigned int ObjectsFreedTotal;
        unsigned int GensNumber;

        void ResetStats() { RootsNumber = RootsFreedTotal = ObjectsIteratedNumber = ObjectsFreedTotal = GensNumber = 0; }
    };

public:
    bool Collect(unsigned int uptoGeneration, bool upgradeGen, Stats* pstat = 0);

    bool IsAddingRoot() const { return (Flags & 0x2) != 0; }
    bool IsMarkInCycle() const { return (Flags & 0x8) != 0; }
    bool IsInCollect() const { return (Flags & 0x4) != 0; }

private:
    void HandleWeakRef(const RefCountBaseGC<Id>* pcur);
};

// src: PDB 1.10.155 (UpgradeGen); defined after the classes, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::UpgradeGen() const
{
    Generation older = GetGen();
    if (older < Gen_Max)
    {
        older = Generation(unsigned(older) + 1);
        SetGen(older);
    }
}

// src: PDB 1.10.155 (MarkInCycle, parameter prcc); defined after the classes, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::MarkInCycle(RefCountCollector<Id>* prcc) const
{
    if (!IsInState(State_InCycle))
    {
        SetState(State_InCycle);

        ExecuteForEachChild_GC(prcc, Operation_MarkInCycle);
    }
}

// src: PC_PDB_2019 0x14207f680 (function name, parameters r and root; kept copy); defined after the classes, as the
// library's header does
template <int Id>
void RefCountCollector<Id>::AddToRootList(RootDesc& r, const RefCountBaseGC<Id>* root)
{
    root->pNextRoot = r.pRootHead;
    root->pPrevRoot = 0;

    if (r.pRootHead)
        r.pRootHead->pPrevRoot = root;

    r.pRootHead = root;
    ++r.nRoots;
    root->SetInRootList();
}

// src: PC_PDB_2019 0x14207db70 (function name, parameters root and force; kept copy); defined after the classes, as
// the library's header does
template <int Id>
void RefCountCollector<Id>::AddRoot(const RefCountBaseGC<Id>* root, bool force)
{
    if (IsMarkInCycle() && !force)
        return;

    RootDesc& desc = GetRootDesc(root);
    AddToRootList(desc, root);
    root->SetState(RefCountBaseGC<Id>::State_Root);
}

// src: PC_PDB_2019 0x1420c7750 (function name, parameter root; kept copy); defined after the classes, as the library's
// header does
template <int Id>
void RefCountCollector<Id>::RemoveFromRoots(const RefCountBaseGC<Id>* root)
{
    if (root->IsInRootList() && !root->IsInList())
    {
        RootDesc& desc = GetRootDesc(root);

        if (root->pPrevRoot)
            root->pPrevRoot->pNextRoot = root->pNextRoot;
        else
            desc.pRootHead = root->pNextRoot;
        if (root->pNextRoot)
            root->pNextRoot->pPrevRoot = root->pPrevRoot;

        root->pPrevRoot = root->pNextRoot = 0;
        root->ClearInRootList();

        --desc.nRoots;
    }
}

// src: PC_PDB_2019 0x142085550
template <>
bool RefCountCollector<328>::Collect(unsigned int uptoGeneration, bool upgradeGen, Stats* pstat)
{
    Flags &= ~0x10;

    // Collection never nests and never runs while a root is being added.
    if (IsInCollect() || IsAddingRoot())
    {
        if (pstat)
        {
            pstat->ResetStats();
        }
        return false;
    }
    AmpStats* amp = (pstat != 0) ? pstat->AdvanceStats : 0;
    Flags |= 0x4;

    unsigned int rootsSeen = 0;
    unsigned int freedCount = 0;
    unsigned int visitedCount = 0;

    if (Flags & 0x20)
    {
        upgradeGen = false;
        uptoGeneration = RefCountBaseGC<328>::Gen_Max;
    }
    CurrentMaxGen = uptoGeneration;

    unsigned int genCount = uptoGeneration + 1;

    // Freeing the garbage can make new roots, so pass again while any are left.
    do
    {
        Flags |= 0x1;

        pLastPtr = &ListRoot;
        ListRoot.pNext = ListRoot.pPrev = &ListRoot;
        ListRoot.SetInList();

        unsigned int rootsThisPass = 0;
        Flags |= 0x8;
        // Take every root off its list and mark it and everything it reaches as in a cycle.
        for (unsigned int gen = 0; gen <= uptoGeneration; ++gen)
        {
            RootDesc& bucket = Roots[gen];
            const RefCountBaseGC<328>* node = bucket.pRootHead;

            while (node)
            {
                bucket.pRootHead = node->pNextRoot;
                if (bucket.pRootHead)
                    bucket.pRootHead->pPrevRoot = 0;
                node->ClearInRootList();
                --bucket.nRoots;

                if (node->IsInState(RefCountBaseGC<328>::State_Root))
                {
                    if (!IsExcluded(node))
                    {
                        AddToList(node);

                        while (node != &ListRoot)
                        {
                            const RefCountBaseGC<328>* following;

                            if (!IsExcluded(node))
                            {
                                node->MarkInCycle(this);
                                following = node->pNext;
                            }
                            else
                            {
                                // Too old for this pass: back to the roots.
                                following = node->pNext;
                                if (node->IsInList())
                                {
                                    if (pLastPtr == node)
                                        pLastPtr = node->pPrev;
                                    node->RemoveFromList();
                                }
                                if (!node->IsInRootList())
                                {
                                    node->SetState(RefCountBaseGC<328>::State_InUse);
                                    AddRoot(node, true);
                                }
                                else
                                    node->SetState(RefCountBaseGC<328>::State_Root);
                            }
                            node = following;
                        }
                    }
                    else
                    {
                        node->SetState(RefCountBaseGC<328>::State_InUse);
                        AddRoot(node, true);
                    }
                }
                node = bucket.pRootHead;
                ++rootsThisPass;
            }
        }
        Flags &= ~0x8;

        if (rootsThisPass == 0)
            break;
        rootsSeen += rootsThisPass;

        // An object still referenced from outside is in use, and so is everything it reaches; the rest is garbage.
        const RefCountBaseGC<328>* node = ListRoot.pNext;
        bool anyFinalize = false;
        while (node != &ListRoot)
        {
            ++visitedCount;
            if ((node->RefCount & 0x3fffffu) > 0)
            {
                node->SetState(RefCountBaseGC<328>::State_InUse);
                pLastPtr = node;
                node->ExecuteForEachChild_GC(this, RefCountBaseGC<328>::Operation_ScanInUse);
            }
            else
            {
                if (node->HasFinalize())
                    anyFinalize = true;
                node->SetState(RefCountBaseGC<328>::State_Garbage);
            }

            node = node->pNext;
        }

        // Garbage with a finalizer keeps what it reaches until the finalizer has run.
        if (anyFinalize)
        {
            node = ListRoot.pNext;
            pLastPtr = &ListRoot;
            while (node != &ListRoot)
            {
                if (node->IsInState(RefCountBaseGC<328>::State_Garbage))
                {
                    if (node->HasFinalize())
                    {
                        node->SetState(RefCountBaseGC<328>::State_InUse);
                        pLastPtr = node;
                        node->ExecuteForEachChild_GC(this, RefCountBaseGC<328>::Operation_ScanTempInUse);
                        node->MarkToBeFinalized();
                    }
                }
                else if (node->IsInState(RefCountBaseGC<328>::State_TempInUse))
                {
                    node->SetState(RefCountBaseGC<328>::State_InUse);
                    pLastPtr = node;
                    node->ExecuteForEachChild_GC(this, RefCountBaseGC<328>::Operation_ScanTempInUse);
                }
                node = node->pNext;
            }
        }

        // Empty the list: free the garbage (the delete-last objects wait for the second walk), let the rest go.
        node = ListRoot.pNext;
        pLastPtr = &ListRoot;
        while (node != &ListRoot)
        {
            const RefCountBaseGC<328>* following = node->pNext;
            if (node->IsInState(RefCountBaseGC<328>::State_Garbage))
            {
                if (!node->IsDeleteLast())
                {
                    node->RemoveFromList();
                    HandleWeakRef(node);
                    node->Free_GC(this);
                    ++freedCount;
                }
            }
            else
            {
                if (upgradeGen)
                {
                    node->UpgradeGen();
                }

                node->RemoveFromList();
                node->ClearInList(this);
                if (node->IsDelayedRelease())
                {
                    node->ClearDelayedRelease();
                    node->ReleaseInternal();
                }
                else
                {
                    if (node->ToBeFinalized())
                    {
                        AddToRootList(FinalizeRoots, node);
                    }
                    else
                    {
                        if (node->IsInState(RefCountBaseGC<328>::State_Root))
                        {
                            if (!node->IsInRootList())
                            {
                                // Released during the collection: it becomes a root now.
                                node->SetState(RefCountBaseGC<328>::State_InUse);
                                AddRoot(node);
                            }
                        }
                    }
                }
            }

            node = following;
        }
        node = ListRoot.pNext;
        while (node != &ListRoot)
        {
            const RefCountBaseGC<328>* following = node->pNext;

            HandleWeakRef(node);
            node->Free_GC(this);
            ++freedCount;

            node = following;
        }

        pLastPtr = &ListRoot;
        ListRoot.ClearInList(0);

        Flags &= ~0x1;

        // Run each finalizer once, then hand the object back to the newest roots.
        if (anyFinalize)
        {
            RootDesc& bucket = FinalizeRoots;
            const RefCountBaseGC<328>* node = bucket.pRootHead;

            while (node)
            {
                bucket.pRootHead = node->pNextRoot;
                if (bucket.pRootHead)
                    bucket.pRootHead->pPrevRoot = 0;
                node->ClearInRootList();

                if (node->ToBeFinalized())
                {
                    node->ClearFinalize();
                    node->Increment();
                    const_cast<RefCountBaseGC<328>*>(node)->Finalize_GC();
                    node->Decrement();

                    if (node->IsInRootList())
                        RemoveFromRoots(node);
                    node->SetState(RefCountBaseGC<328>::State_InUse);

                    node->SetGen(RefCountBaseGC<328>::Gen_NewBorn);

                    AddRoot(node);
                }
                node = bucket.pRootHead;
            }
        }
        upgradeGen = false;
    } while (Roots[0].pRootHead != 0 ||
            (uptoGeneration == RefCountBaseGC<328>::Gen_Old && Roots[RefCountBaseGC<328>::Gen_Old].pRootHead) ||
            (uptoGeneration >= RefCountBaseGC<328>::Gen_Young && Roots[RefCountBaseGC<328>::Gen_Young].pRootHead));

    if (pstat)
    {
        pstat->RootsNumber = rootsSeen;
        pstat->RootsFreedTotal = Alg::Min(rootsSeen, freedCount);
        pstat->ObjectsIteratedNumber = visitedCount;
        pstat->ObjectsFreedTotal = freedCount;
        pstat->GensNumber = genCount;
        if (amp)
        {
            amp->AddGcRoots(pstat->RootsNumber);
            amp->AddGcFreedRoots(pstat->RootsFreedTotal);
        }
    }
    Flags &= ~(0x4 | 0x20);
    CleanDelayedReleaseProxies(amp);

    return true;
}
}
}
}

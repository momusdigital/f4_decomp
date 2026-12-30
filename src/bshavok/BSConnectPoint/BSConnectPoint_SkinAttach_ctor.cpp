#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiObjectNET.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        InitialReserve(kAllocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    // src: PC_PDB_2019 (BSTArray<T>::iterator: a pointer to the element)
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

struct SkinAttachVisitor;

// src: PC_PDB_2019 (NiNode)
class NiNode
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& arFunctor) const;
};

extern const char BSTScatterTableKernel_deadbeef_BSFlattenedBoneRef[];   // the empty-chain sentinel of the fixed hash tables

// BSTStaticHashMap<NiPointer<NiAVObject>, BSFlattenedBoneRef, 256>: a hash table with fixed storage: counts at 0x0c, its sentinel at 0x18, 8 KB of entries, the entry pointers after them.
struct SkinAttachKillMap
{
    SkinAttachKillMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(BSTScatterTableKernel_deadbeef_BSFlattenedBoneRef), pEntries(0) {}

    char cData00[0x0c];
    unsigned int uiCapacity;        // 0x0c
    unsigned int uiFree;            // 0x10
    unsigned int uiLastFree;        // 0x14
    const char* pSentinel;          // 0x18
    char cFixedStorage[0x2000];     // 0x20
    void* pEntries;                 // 0x2020
};

namespace BSConnectPoint
{
    class ChildOrigin;

    // src: PC_PDB_2019 (BSConnectPoint::SkinAttach)
    class SkinAttach
    {
    public:
        SkinAttach(NiNode* apSource, NiNode* apParent, unsigned int auiAttachingFormID, unsigned char aucIndex);

    private:
        __declspec(noalias) NiNode* KillOldBones(NiNode* apSource, bool& rbkeptBones);
        void SaveOriginData(NiObjectNET* apObject, NiNode* apBoneRoot, unsigned int auiAttachingFormID, unsigned char aucIndex, bool abKeptBones);

        friend struct ::SkinAttachVisitor;

    public:
        SkinAttachKillMap KillMap;
        ChildOrigin* pOriginData;       // 0x2028 (a smart pointer in the original)
    };
}

// The visitor that collects the skinned objects under the attached node.
struct SkinAttachVisitor
{
    SkinAttachVisitor(NiNode*& arpParent, BSConnectPoint::SkinAttach* apAttach, BSScrapArray<NiObjectNET*>& arObjectsA)
        : ppParent(&arpParent), pAttach(apAttach), pObjectsA(&arObjectsA) {}

    NiNode** ppParent;
    BSConnectPoint::SkinAttach* pAttach;
    BSScrapArray<NiObjectNET*>* pObjectsA;
};

// Attaches a skinned node to a skeleton: gathers its skinned objects, drops the old bones and rebinds each object.
// src: PC_PDB_2019 0x141d6acd0
BSConnectPoint::SkinAttach::SkinAttach(NiNode* apSource, NiNode* apParent, unsigned int auiAttachingFormID, unsigned char aucIndex) : pOriginData(0)
{
    BSScrapArray<NiObjectNET*> skinnedGeomA(32);
    apSource->ForEachChild(SkinAttachVisitor(apParent, this, skinnedGeomA));
    bool bkeptBones = true;
    NiNode* pBoneRoot = KillOldBones(apSource, bkeptBones);
    for (BSScrapArray<NiObjectNET*>::iterator pIter = skinnedGeomA.begin(), pEnd = skinnedGeomA.end(); pIter != pEnd; ++pIter)
        SaveOriginData(*pIter, pBoneRoot, auiAttachingFormID, aucIndex, bkeptBones);
}

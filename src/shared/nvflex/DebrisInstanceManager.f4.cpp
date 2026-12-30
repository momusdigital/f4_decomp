// Functions of shared/nvflex/DebrisInstanceManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "MemoryManager.h"
#include <new>
#include "NiAVObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/NiNode.h"
#include "types/BSGeometry.h"

// @f4 0x140263d10  shared/nvflex/DebrisInstanceManager.cpp:62
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NVFlex_DebrisInstanceManager_AddDebrisInstance {
// src: PC_PDB_2019 0x140263d10
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern unsigned char bNVFlexInstanceDebris_uValue_str;
extern unsigned __int64 TaskQueueInterface_pInstance;
void BSCRC32_GenerateCRC_uint64(unsigned int* apCRC, unsigned __int64 auiData, unsigned int auiStart);



template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }
    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItem = (T*)data;
        if (pItem)
        {
            if (size)
            {
                for (size_t i = size; i; --i, ++pItem)
                    pItem->~T();
            }
            Deallocate();
            size = 0;
        }
    }
    BSTArrayIterator<T> begin() { return size == 0 ? 0 : (T*)data; }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : (T*)data + size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


template <class KeyT>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const KeyT& arKey) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_uint64(&uiHash, arKey, 0);
        return uiHash;
    }
};

template <class KeyT, class ValueT, class StorageT>
struct BSTScatterTableEntry
{
    KeyT Key;
    ValueT Value;
    BSTScatterTableEntry* pNext;
};

template <class EntryT>
struct BSTScatterTableHeapAllocator
{
    EntryT* pTable;
};

template <class KeyT, class ValueT, class StorageT, class HashPolicyT, class AllocatorT, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef KeyT KeyType;
    typedef ValueT ValueType;
    typedef BSTScatterTableEntry<KeyT, ValueT, StorageT> EntryType;
    typedef HashPolicyT HashPolicy;
    typedef AllocatorT AllocatorType;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) const {}
    };

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastFreeIndex;
    EntryType* pTerminator;

    EntryType* GetAt(EntryType* apTable, unsigned int auiHash, KeyType arKey) const
    {
        EntryType* pResult = 0;
        EntryType* pEntry = apTable ? &apTable[auiHash & (size_t)(uiSize - 1)] : 0;
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->Key == arKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pTerminator);
        }
        return pResult;
    }

    template <class PrevValFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue, PrevValFunctor& arFunctor)
    {
        if (!apTable || !uiFreeCount)
            return false;
        EntryType* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (pEntry->pNext)
        {
            EntryType* pIter = pEntry;
            do
            {
                if (pIter->Key == arKey)
                {
                    arFunctor(pIter->Value);
                    pIter->Value = arValue;
                    return true;
                }
                pIter = pIter->pNext;
            } while (pIter != pTerminator);

            typename Traits::HashPolicy kHash;
            unsigned int uiExistingHash = kHash(pEntry->Key);
            if ((uiExistingHash & (uiSize - 1)) != (auiHash & (uiSize - 1)))
            {
                EntryType kSaved = *pEntry;
                pEntry->Key = arKey;
                pEntry->Value = arValue;
                pEntry->pNext = pTerminator;
                return SetAt(apTable, uiExistingHash, kSaved.Key, kSaved.Value, arFunctor);
            }
            EntryType* pFree = &apTable[uiLastFreeIndex];
            while (pFree->pNext)
            {
                if (++uiLastFreeIndex >= uiSize)
                    uiLastFreeIndex = 0;
                pFree = &apTable[uiLastFreeIndex];
            }
            pFree->Key = arKey;
            pFree->Value = arValue;
            pFree->pNext = pEntry->pNext;
            pEntry->pNext = pFree;
            --uiFreeCount;
            return true;
        }
        pEntry->Key = arKey;
        pEntry->Value = arValue;
        pEntry->pNext = pTerminator;
        --uiFreeCount;
        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    void* pPad18;
    typename Traits::AllocatorType kAllocator;

    bool GetAt(KeyType arKey, ValueType& arValue) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_uint64(&uiHash, arKey, 0);
        EntryType* pEntry = BSTScatterTableKernel<Traits>::GetAt(kAllocator.pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    void SetAt(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_uint64(&uiHash, arKey, 0);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pTable, uiHash, arKey, arValue, kFunctor))
            Rehash();
    }

    void DoRehash() { Rehash(); }

private:
    void Rehash();
};

namespace NVFlex
{
    class DebrisInstanceNode;
    class DebrisInstanceGroup;

    class DebrisInstanceGroup : public NiRefObject
    {
    public:
        DebrisInstanceGroup(BSGeometry* apGeometry);
        void Add(DebrisInstanceNode* apNode);

        char pad_10[0xac];
        float m_fWorldBoundRadius;
        char pad_c0[0x48];
        unsigned __int64 m_uFlags;
        char pad_110[0xa0];
    };

    class DebrisInstanceNode : public NiRefObject
    {
    public:
        static NiPointer<DebrisInstanceNode> Interpose(BSGeometry* apGeometry);

        char pad_10[0x130];
        unsigned __int64 groupKey;
    };

    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            unsigned __int64,
            NiPointer<DebrisInstanceGroup>,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<unsigned __int64>,
            BSTScatterTableHeapAllocator<
                BSTScatterTableEntry<unsigned __int64, NiPointer<DebrisInstanceGroup>, BSTScatterTableDefaultKVStorage>
            >,
            8
        >
    > InstanceGroupMap;

    class DebrisInstanceManager : public NiRefObject
    {
    public:
        void AddDebrisInstance(NiAVObject* node);

        char pad_10[8];
        NiPointer<NiNode> m_debrisNode;
        char pad_20[8];
        InstanceGroupMap m_instanceGroups;
    };
}

using namespace NVFlex;

struct GeometryVisitor
{
    BSScrapArray<NiPointer<BSGeometry> >* geometry;
    void operator()(BSGeometry* apGeometry);
};

void BSVisit_TraverseScenegraphGeometries_lambda_8bc22d20(NiAVObject* node, GeometryVisitor* visitor);
void TaskQueueInterface_QueueNodeAttach(unsigned __int64 apInstance, DebrisInstanceGroup* apGroup, NiNode* apParent, bool abAttach, bool abSomething);

void DebrisInstanceManager::AddDebrisInstance(NiAVObject* node)
{
    if (bNVFlexInstanceDebris_uValue_str)
    {
        BSScrapArray<NiPointer<BSGeometry> > geometry;
        GeometryVisitor visitor;
        visitor.geometry = &geometry;
        BSVisit_TraverseScenegraphGeometries_lambda_8bc22d20(node, &visitor);
        BSTArrayIterator<NiPointer<BSGeometry> > itArray[1] = { geometry.begin() };
        BSTArrayIterator<NiPointer<BSGeometry> > end = geometry.end();
        for (; itArray[0] != end; ++itArray[0])
        {
            NiPointer<BSGeometry> spGeometry = *itArray[0];
            NiPointer<DebrisInstanceNode> instance = DebrisInstanceNode::Interpose(spGeometry);
            if (instance)
            {
                NiPointer<DebrisInstanceGroup> instanceGroup;
                InstanceGroupMap& groups = m_instanceGroups;
                if (!groups.GetAt(instance->groupKey, instanceGroup))
                {
                    void* storage = MemoryManager::Instance().Allocate(sizeof(DebrisInstanceGroup), 0x10, true);
                    instanceGroup = storage ? new (storage) DebrisInstanceGroup(spGeometry) : 0;
                    instanceGroup->m_uFlags |= 0x800;
                    NiNode* pDebrisNode = m_debrisNode;
                    instanceGroup->m_fWorldBoundRadius = 1.0f;
                    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, instanceGroup, pDebrisNode, true, false);
                    unsigned long long key2 = instance->groupKey;
                    unsigned int hash;
                    BSCRC32_GenerateCRC_uint64(&hash, key2, 0);
                    const unsigned int crc2 = hash;
                    InstanceGroupMap::NoOpPreviousValueFunctor kFunctor;
                    while (!groups.BSTScatterTableKernel::SetAt(groups.kAllocator.pTable, crc2, key2, instanceGroup, kFunctor))
                        groups.DoRehash();
                }
                instanceGroup->Add(instance);
            }
        }
    }
}
}   // namespace ns_NVFlex_DebrisInstanceManager_AddDebrisInstance
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

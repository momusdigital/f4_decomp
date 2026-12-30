#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <string.h>
#include "shared/HandleManager.h"
#include "types/ScrapHeap.h"

extern __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern unsigned char BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator;
    void BSTScatterTableKernel_NoOpFunctor_uint_bool_BSTScatterTableScrapAllocator(const unsigned int& arKey, const bool& arValue);
    TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
}

inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void operator delete(void* apMem)
{
    MemoryManager::Instance().Deallocate(apMem, false);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}


struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;
    float fActivateDelay;
};

class ExtraDataList
{
public:
    BSSimpleList<REF_ACTIVATE_DATA*>* GetActivateParentList() const;
};

template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

template <>
class BSSimpleList<TESObjectREFR*>
{
public:
    BSSimpleList() : m_item(0), m_pkNext(0) {}
    BSSimpleList(TESObjectREFR* const& item) : m_item(item), m_pkNext(0) {}
    ~BSSimpleList()
    {
        while (m_pkNext)
        {
            BSSimpleList* pNext = m_pkNext->m_pkNext;
            m_pkNext->m_pkNext = 0;
            delete m_pkNext;
            m_pkNext = pNext;
        }
        m_item = 0;
    }

    void RemoveAll()
    {
        while (m_pkNext)
        {
            BSSimpleList* pNext = m_pkNext->m_pkNext;
            m_pkNext->m_pkNext = 0;
            delete m_pkNext;
            m_pkNext = pNext;
        }
        m_item = 0;
    }

    bool IsEmpty() const { return !m_pkNext && !m_item; }

    void AddHead(TESObjectREFR* item)
    {
        if (!item)
            return;
        if (m_item)
        {
            BSSimpleList* pNode = new BSSimpleList(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
            m_item = item;
        }
        else
        {
            m_item = item;
        }
    }

    void RemoveHead()
    {
        if (m_pkNext)
        {
            BSSimpleList* pNext = m_pkNext;
            m_pkNext = pNext->m_pkNext;
            m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            delete pNext;
        }
        else
        {
            m_item = 0;
        }
    }

    TESObjectREFR* m_item;
    BSSimpleList* m_pkNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key KeyValue;
    Value MappedValue;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, arKey, 0);
        return crc;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator()
        : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
    {
    }

    Entry* Allocate(unsigned int auiCount)
    {
        return static_cast<Entry*>(pThreadScrapHeap->Allocate(static_cast<size_t>(auiCount) * sizeof(Entry), 16));
    }

    void Deallocate(Entry* apEntries)
    {
        pThreadScrapHeap->Deallocate(apEntries);
    }

    ScrapHeap* pThreadScrapHeap;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
    static const unsigned int INITIAL_SIZE = N;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const mapped_type&) {}
    };

    BSTScatterTableKernel()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pTerminator(reinterpret_cast<entry_type*>(&BSTScatterTableKernel_deadbeef_uint_bool_BSTScatterTableScrapAllocator))
    {
    }

    entry_type* GetFreeEntry(entry_type* apEntries);

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);

    bool MoveEntry(entry_type* apEntries, unsigned int auiHash, entry_type* apSource);

    entry_type* FindEntry(entry_type* apEntries, unsigned int auiHash, const key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->KeyValue == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
typename BSTScatterTableKernel<Traits>::entry_type* BSTScatterTableKernel<Traits>::GetFreeEntry(entry_type* apEntries)
{
    entry_type* pFound = 0;
    if (uiFree)
    {
        do
        {
            uiLastFree = (uiLastFree - 1) & (uiSize - 1);
            entry_type* pEntry = &apEntries[uiLastFree];
            if (!pEntry->pNext)
                pFound = pEntry;
        } while (!pFound);
        --uiFree;
    }
    return pFound;
}

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;

    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        pEntry->KeyValue = arKey;
        pEntry->MappedValue = arValue;
        pEntry->pNext = pTerminator;
        --uiFree;
        return true;
    }

    entry_type* pCurr = pEntry;
    do
    {
        if (pCurr->KeyValue == arKey)
        {
            arFunctor(pCurr->MappedValue);
            pCurr->MappedValue = arValue;
            return true;
        }
        pCurr = pCurr->pNext;
    } while (pCurr != pTerminator);

    entry_type* pFree = GetFreeEntry(apEntries);
    if (!pFree)
        return false;

    unsigned int uiExistingHash = this->operator()(pEntry->KeyValue);
    entry_type* pOwner = &apEntries[uiExistingHash & (uiSize - 1)];
    if (pEntry == pOwner)
    {
        pFree->KeyValue = arKey;
        pFree->MappedValue = arValue;
        pFree->pNext = pEntry->pNext;
        pEntry->pNext = pFree;
    }
    else
    {
        while (pOwner->pNext != pEntry)
            pOwner = pOwner->pNext;
        memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
        pOwner->pNext = pFree;
        pEntry->KeyValue = arKey;
        pEntry->MappedValue = arValue;
        pEntry->pNext = pTerminator;
    }
    return true;
}

template <class Traits>
bool BSTScatterTableKernel<Traits>::MoveEntry(entry_type* apEntries, unsigned int auiHash, entry_type* apSource)
{
    if (!apEntries)
        return false;

    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        memcpy_s(pEntry, sizeof(entry_type), apSource, sizeof(entry_type));
        pEntry->pNext = pTerminator;
        --uiFree;
        return true;
    }

    entry_type* pFree = GetFreeEntry(apEntries);
    unsigned int uiExistingHash = this->operator()(pEntry->KeyValue);
    entry_type* pOwner = &apEntries[uiExistingHash & (uiSize - 1)];
    if (pEntry == pOwner)
    {
        memcpy_s(pFree, sizeof(entry_type), apSource, sizeof(entry_type));
        pFree->pNext = pEntry->pNext;
        pEntry->pNext = pFree;
    }
    else
    {
        while (pOwner->pNext != pEntry)
            pOwner = pOwner->pNext;
        memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
        pOwner->pNext = pFree;
        memcpy_s(pEntry, sizeof(entry_type), apSource, sizeof(entry_type));
        pEntry->pNext = pTerminator;
    }
    return true;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase() : pTable(0) {}
    ~BSTScatterTableBase();

    template <class Functor>
    bool SetAtImpl(const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        unsigned int hash = this->operator()(arKey);
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, hash, arKey, arValue, arFunctor))
        {
            Rehash();
        }
        return true;
    }

    bool SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor noop;
        return SetAtImpl(arKey, arValue, noop);
    }

    bool GetAtImpl(const key_type& arKey, mapped_type& arValueOut) const
    {
        unsigned int hash = this->operator()(arKey);
        entry_type* pEntry = this->FindEntry(pTable, hash, arKey);
        bool bFound = (pEntry != 0);
        if (bFound)
        {
            arValueOut = pEntry->MappedValue;
        }
        return bFound;
    }

    template <class Functor>
    void KillTable(Functor arFunctor, bool abDeallocate)
    {
        if (pTable)
        {
            unsigned int uiCount = this->uiSize;
            entry_type* pEntry = pTable;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    arFunctor(pEntry->KeyValue, pEntry->MappedValue);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abDeallocate)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    void Clear(bool abDeallocate = true)
    {
        KillTable(&BSTScatterTableKernel_NoOpFunctor_uint_bool_BSTScatterTableScrapAllocator, abDeallocate);
    }

private:
    void Rehash();

    entry_type* pTable;
};

template <class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
    if (pTable)
    {
        KillTable(&BSTScatterTableKernel_NoOpFunctor_uint_bool_BSTScatterTableScrapAllocator, true);
    }
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int uiOldSize = this->uiSize;
    entry_type* pOldTable = pTable;
    unsigned int uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::INITIAL_SIZE;
    entry_type* pNewTable = this->Allocate(uiNewSize);
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    pTable = pNewTable;
    if (pNewTable)
    {
        for (unsigned int i = 0; i < uiNewSize; ++i)
            pNewTable[i].pNext = 0;
    }
    if (pOldTable)
    {
        entry_type* pCurr = pOldTable;
        while (uiOldSize)
        {
            --uiOldSize;
            if (pCurr->pNext)
            {
                unsigned int uiHash = this->operator()(pCurr->KeyValue);
                this->MoveEntry(pTable, uiHash, pCurr);
            }
            ++pCurr;
        }
        this->Deallocate(pOldTable);
    }
}

template <class Key, class Value>
struct BSTScrapScatterTable
    : public BSTScatterTableBase<
        BSTScatterTableTraits<
            Key,
            Value,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<Key>,
            BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
            8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    bool SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        return this->SetAtImpl(arKey, arValue);
    }

    bool GetAt(const key_type& arKey, mapped_type& arValueOut) const
    {
        return this->GetAtImpl(arKey, arValueOut);
    }
};

template <class Key, class Value, template <class, class> class TableType>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, TableType<Key, Value> > >
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTHashMap<Key, Value, BSTScrapScatterTable>
{
};

struct BSAutoMemoryContext
{
    BSAutoMemoryContext(unsigned int aiContext)
        : iSaved(etMemContextS)
    {
        etMemContextS = aiContext;
    }
    ~BSAutoMemoryContext()
    {
        etMemContextS = iSaved;
    }

    unsigned int iSaved;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsInitialized() const { return static_cast<bool>((iFormFlags >> 3) & 1); }
    bool CheckActivateParentLoop();

    unsigned char pad_0030[0xd0];
    ExtraDataList* pExtraList; // +0x100
};

static inline TESObjectREFR* LookupRefByFormID(unsigned int auiFormID)
{
    if (auiFormID)
    {
        TESForm* pForm = TESForm_GetFormByNumericID(auiFormID);
        if (pForm)
            return pForm->IsReference();
    }
    return 0;
}

// src: PC_PDB_2019 0x1404812d0
bool TESObjectREFR::CheckActivateParentLoop()
{
    bool bNoLoop = true;
    BSAutoMemoryContext memContext(0x64);
    BSTScrapHashMap<unsigned int, bool> checkedmap;
    BSSimpleList<TESObjectREFR*> todoList;

    BSSimpleList<REF_ACTIVATE_DATA*>* pList = pExtraList->GetActivateParentList();
    if (pList)
    {
        BSSimpleList<REF_ACTIVATE_DATA*>* pIter = pList;
        while (pIter && (pIter->m_pkNext || pIter->m_item))
        {
            REF_ACTIVATE_DATA* pData = pIter->m_item;
            pIter = pIter->m_pkNext;
            if (IsInitialized())
            {
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pData->hActivateRef, spref);
                if (spref)
                    todoList.AddHead(spref);
            }
            else
            {
                TESObjectREFR* pRef = LookupRefByFormID(pData->hActivateRef.iBits);
                if (pRef)
                    todoList.AddHead(pRef);
            }
        }
    }

    while (!todoList.IsEmpty() && bNoLoop)
    {
        TESObjectREFR* pCurr = todoList.m_item;
        todoList.RemoveHead();
        if (pCurr->GetFormID() == GetFormID())
        {
            bNoLoop = false;
        }
        else
        {
            checkedmap.SetAt(pCurr->GetFormID(), true);
            BSSimpleList<REF_ACTIVATE_DATA*>* pParentList = pCurr->pExtraList->GetActivateParentList();
            if (pParentList)
            {
                BSSimpleList<REF_ACTIVATE_DATA*>* pIter = pParentList;
                while (pIter && (pIter->m_pkNext || pIter->m_item))
                {
                    REF_ACTIVATE_DATA* pData = pIter->m_item;
                    pIter = pIter->m_pkNext;
                    TESObjectREFR* pParent = 0;
                    if (pCurr->IsInitialized())
                    {
                        NiPointer<TESObjectREFR> spref;
                        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pData->hActivateRef, spref);
                        pParent = spref;
                    }
                    else
                    {
                        pParent = LookupRefByFormID(pData->hActivateRef.iBits);
                    }

                    if (pParent)
                    {
                        bool bChecked = false;
                        if (!checkedmap.GetAt(pParent->GetFormID(), bChecked) || !bChecked)
                            todoList.AddHead(pParent);
                    }
                }
            }
        }
    }

    checkedmap.Clear();
    todoList.RemoveAll();
    return bNoLoop;
}

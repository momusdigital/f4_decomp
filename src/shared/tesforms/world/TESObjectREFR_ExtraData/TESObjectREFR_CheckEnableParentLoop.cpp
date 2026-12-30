#include "f4_common.h"
// Add only the missing nonvirtual member declaration to the shared layout.
#define bPredestroyed bPredestroyed; bool CheckEnableParentLoop()
#include "TESObjectREFR.h"
#undef bPredestroyed
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "types/ScrapHeap.h"

extern unsigned char BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator[];

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
struct ScatterTableBase;
void BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(ScatterTableBase* apTable);
void BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator(ScatterTableBase* apTable);

class ExtraDataList
{
  public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetEnableStateParent() const;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

// Our short names for the handle entry and the scatter table specializations.
// The resolver checks that the occupied entry still belongs to this handle.
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (arOut->m_uiRefCount >> 11) != iIndex)
            arOut = nullptr;
    }
    else
    {
        arOut = nullptr;
    }
    return arOut != nullptr;
}

struct ScatterEntry
{
    ScatterEntry(TESObjectREFR* apKey, bool abValue, ScatterEntry* apNext) : Key(apKey), Value(abValue), pNext(apNext)
    {
    }
    TESObjectREFR* Key;
    bool Value;
    ScatterEntry* pNext;
};

// The two empty kernel bases occupy offsets zero and one in the PDB.
// Q14: Represent the base subobjects as members throughout the map.
struct ScatterTableTraits
{
};
struct ScatterHashPolicy
{
    static unsigned int GetHash(TESObjectREFR* key)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(key), 0);
        return uiHash;
    }
};

struct ScatterTableBase
{
    ScatterTableBase()
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pTerminator = reinterpret_cast<ScatterEntry*>(&BSTScatterTableKernel_deadbeef_TESObjectREFR_bool_BSTScatterTableScrapAllocator[0]);
        pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        pTable = nullptr;
    }
    ~ScatterTableBase() { BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(this); }

    __forceinline unsigned int GetHash(TESObjectREFR* apKey) const { return hashPolicy.GetHash(apKey); }
    // Q14: Keep the inline map and kernel layers around the out-of-line rehash.
    __forceinline void Rehash() { BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator(this); }
    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* apEntries)
    {
        ScatterEntry* pNewEntry = nullptr;
        if (uiFree != 0)
        {
            // Q14: Retain the bucket mask throughout the circular search.
            unsigned int uiMask = uiSize - 1;
            do
            {
                uiLastFree = (uiLastFree - 1) & uiMask;
                ScatterEntry* pEntry = &apEntries[uiLastFree];
                if (pEntry->pNext == nullptr)
                    pNewEntry = pEntry;
            } while (pNewEntry == nullptr);
            --uiFree;
        }
        return pNewEntry;
    }
    __forceinline bool SetAt(ScatterEntry* apEntries, unsigned int auiHash, TESObjectREFR* apKey, bool abValue)
    {
        if (!apEntries)
            return false;
        ScatterEntry* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
        {
            --uiFree;
        }
        else
        {
            ScatterEntry* pCurrent = pEntry;
            do
            {
                if (pCurrent->Key == apKey)
                {
                    pCurrent->Value = abValue;
                    return true;
                }
                pCurrent = pCurrent->pNext;
            } while (pCurrent != pTerminator);
            ScatterEntry* pNewEntry = GetNewEntry(pTable);
            if (!pNewEntry)
                return false;
            unsigned int uiHomeHash = GetHash(pEntry->Key);
            ScatterEntry* pHome = &pTable[uiHomeHash & (uiSize - 1)];
            if (pEntry == pHome)
            {
                new (pNewEntry) ScatterEntry(apKey, abValue, pEntry->pNext);
                pEntry->pNext = pNewEntry;
                return true;
            }
            ScatterEntry* pPredecessor = pHome;
            while (pPredecessor->pNext != pEntry)
                pPredecessor = pPredecessor->pNext;
            memcpy_s(pNewEntry, sizeof(ScatterEntry), pEntry, sizeof(ScatterEntry));
            pPredecessor->pNext = pNewEntry;
        }
        // Q14: Write the value before the key in the empty or displaced bucket.
        pEntry->Value = abValue;
        pEntry->Key = apKey;
        pEntry->pNext = pTerminator;
        return true;
    }
    __forceinline void Insert(TESObjectREFR* apKey, bool abValue)
    {
        unsigned int uiHash = GetHash(apKey);
        while (!SetAt(pTable, uiHash, apKey, abValue))
            Rehash();
    }
    __forceinline bool GetAt(TESObjectREFR* apKey, bool& arValue) const
    {
        ScatterEntry* pEntry = FindEntry(apKey);
        bool bFound = pEntry != nullptr;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }
    __forceinline ScatterEntry* FindEntry(TESObjectREFR* apKey) const
    {
        unsigned int uiHash = GetHash(apKey);
        ScatterEntry* pEntries = pTable;
        ScatterEntry* pFound = nullptr;
        if (pEntries)
        {
            ScatterEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == apKey)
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

    void AllocateTable(unsigned int uiNewSize);
    ScatterTableTraits traits;
    ScatterHashPolicy hashPolicy;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    ScatterEntry* pTable;
};


// @f4-second-body 0x140486810
ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator(ScatterTableBase* apTable, ScatterEntry* apEntries)
{
    return apTable->GetNewEntry(apEntries);
}

// Q14: SetAt has a single result and only reads the kernel when storage exists.
// @f4-second-body 0x140486f70
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2(ScatterTableBase* apTable, ScatterEntry* apEntries, unsigned int auiHash, ScatterEntry* apSource)
{
    bool bResult = false;
    if (apEntries)
    {
        ScatterEntry* pEntry = &apEntries[auiHash & (apTable->uiSize - 1)];
        if (!pEntry->pNext)
        {
            memcpy_s(pEntry, sizeof(ScatterEntry), apSource, sizeof(ScatterEntry));
            pEntry->pNext = apTable->pTerminator;
            --apTable->uiFree;
        }
        else
        {
            ScatterEntry* pNewEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_bool_BSTScatterTableScrapAllocator(apTable, apEntries);
            ScatterEntry* pHome = &apEntries[apTable->GetHash(pEntry->Key) & (apTable->uiSize - 1)];
            if (pEntry == pHome)
            {
                memcpy_s(pNewEntry, sizeof(ScatterEntry), apSource, sizeof(ScatterEntry));
                pNewEntry->pNext = pEntry->pNext;
                pEntry->pNext = pNewEntry;
            }
            else
            {
                while (pHome->pNext != pEntry)
                    pHome = pHome->pNext;
                memcpy_s(pNewEntry, sizeof(ScatterEntry), pEntry, sizeof(ScatterEntry));
                pHome->pNext = pNewEntry;
                memcpy_s(pEntry, sizeof(ScatterEntry), apSource, sizeof(ScatterEntry));
                pEntry->pNext = apTable->pTerminator;
            }
        }
        bResult = true;
    }
    return bResult;
}

// Q14: Inline allocation and initialization together. Both rehash walks count down.
__forceinline void ScatterTableBase::AllocateTable(unsigned int uiNewSize)
{
    ScatterEntry* pNewTable =
        static_cast<ScatterEntry*>(pThreadScrapHeap->Allocate(uiNewSize * sizeof(ScatterEntry), 16));
    uiSize = uiNewSize;
    uiFree = uiNewSize;
    pTable = pNewTable;
    uiLastFree = uiNewSize;
    if (pNewTable)
    {
        ScatterEntry* pEntry = pNewTable;
        while (uiNewSize)
        {
            --uiNewSize;
            pEntry->pNext = nullptr;
            ++pEntry;
        }
    }
}

// @f4-second-body 0x140486b80
void BSTScatterTableBase_Rehash_TESObjectREFR_bool_BSTScatterTableScrapAllocator(ScatterTableBase* apTable)
{
    unsigned int uiOldSize = apTable->uiSize;
    ScatterEntry* pOldTable = apTable->pTable;
    unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    apTable->AllocateTable(uiNewSize);
    if (pOldTable)
    {
        ScatterEntry* pEntry = pOldTable;
        while (uiOldSize)
        {
            --uiOldSize;
            if (pEntry->pNext)
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_bool_TESObjectREFR_ExtraData_2(apTable, apTable->pTable, apTable->GetHash(pEntry->Key), pEntry);
            ++pEntry;
        }
        apTable->pThreadScrapHeap->Deallocate(pOldTable);
    }
}

void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(ScatterEntry* apEntry, bool* apValue);

// @f4-second-body 0x140486090
void BSTScatterTableBase_dtor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(ScatterTableBase* apTable)
{
    if (apTable->pTable)
    {
        ScatterEntry* pEntry = apTable->pTable;
        for (unsigned int i = apTable->uiSize; i != 0;)
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_bool_BSTScatterTableScrapAllocator(pEntry, &pEntry->Value);
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
        apTable->pThreadScrapHeap->Deallocate(apTable->pTable);
        apTable->uiSize = 0;
        apTable->pTable = nullptr;
    }
    else
    {
        apTable->uiSize = 0;
    }
    apTable->uiFree = 0;
    apTable->uiLastFree = 0;
}

struct ScatterHashMap
{
    __forceinline void Insert(TESObjectREFR* apKey, bool abValue) { kTable.Insert(apKey, abValue); }
    __forceinline bool GetAt(TESObjectREFR* apKey, bool& arValue) const { return kTable.GetAt(apKey, arValue); }
    struct HashMapTraits
    {
    } traits;
    ScatterTableBase kTable;
};

// src: PC_PDB_2019 AutoMemContext
class AutoMemContext
{
  public:
    // Q14: Take only the context number; the PDB constructor also takes a flag, a file and a line.
    explicit AutoMemContext(uint32_t aiMemContext) : iOldMemContext(etMemContextS) { etMemContextS = aiMemContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

  private:
    uint32_t iOldMemContext;
};

// Our names for the reference helpers below.
static inline void ReleaseRef(TESObjectREFR* apObject)
{
    if (apObject)
        apObject->DecRefCount();
}

static inline TESObjectREFR* AddRef(TESObjectREFR* apObject)
{
    if (apObject)
        apObject->IncRefCount();
    return apObject;
}

static inline void AssignRef(TESObjectREFR*& arpObject, TESObjectREFR* apNew)
{
    if (arpObject != apNew)
    {
        TESObjectREFR* pOld = arpObject;
        if (apNew)
            apNew->IncRefCount();
        arpObject = apNew;
        if (pOld)
            pOld->DecRefCount();
    }
}

// Q14: Bind the returned handle by reference and return its owner by value.
static inline NiPointer<TESObjectREFR> ResolveParent(TESObjectREFR& ref)
{
    const ObjectRefHandle& parent = ref.spExtraList.pPtr->GetEnableStateParent();
    NiPointer<TESObjectREFR> result;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(parent, result);
    return result;
}

// Q14: One loop step as an inline helper (our name). It moves the traversal reference to the parent and returns false
// when the chain ends or reaches a reference that was already checked.
static __forceinline bool AdvanceToParent(TESObjectREFR*& arpCurrent, ScatterHashMap& arCheckedMap)
{
    arCheckedMap.Insert(arpCurrent, true);
    if (static_cast<bool>((arpCurrent->iFormFlags >> 3) & 1))
    {
        AssignRef(arpCurrent, ResolveParent(*arpCurrent));
    }
    else
    {
        // Q14: Extend the temporary handle's lifetime through the numeric lookup.
        const ObjectRefHandle& parentHandle = arpCurrent->spExtraList.pPtr->GetEnableStateParent();
        if (parentHandle.iBits == 0)
            return false;
        TESForm* pForm = TESForm_GetFormByNumericID(parentHandle.iBits);
        AssignRef(arpCurrent, pForm ? pForm->IsReference() : nullptr);
    }
    if (!arpCurrent)
        return false;
    bool bChecked = false;
    if (arCheckedMap.GetAt(arpCurrent, bChecked) && bChecked)
        return false;
    return true;
}

// src: PC_PDB_2019 0x140481c80
bool TESObjectREFR::CheckEnableParentLoop()
{
    bool bContinue = true;
    AutoMemContext context(100);
    ScatterHashMap checkedmap;
    NiPointer<TESObjectREFR> sphcheck = ResolveParent(*this);
    // Q14: Retain a separate traversal reference and release it before sphcheck.
    TESObjectREFR* pCurrent = AddRef(sphcheck);
    while (pCurrent && bContinue)
    {
        if (pCurrent == this)
        {
            bContinue = false;
        }
        else if (!AdvanceToParent(pCurrent, checkedmap))
        {
            // Q14: Return from inside the loop instead of leaving it with break.
            ReleaseRef(pCurrent);
            return bContinue;
        }
    }
    ReleaseRef(pCurrent);
    return bContinue;
}

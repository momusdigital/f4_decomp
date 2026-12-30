// Functions of game/ai/combat/CombatInventory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/ScatterEntry.h"
#include "shared/AlwaysMatchFunctor.h"
#include "Actor.h"

// @f4 0x141045770  game/ai/combat/CombatInventory.cpp:384
namespace ns_CombatInventory_lambda_26edd084_operator_call {
class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class MagicItem
{
public:
    float GetCost(class Actor* apCaster) const;
};

// The weapon form: its enchantment and its weapon type.
class TESObjectWEAP : public TESForm
{
public:
    unsigned char unk020[0xb0];
    MagicItem* pEnchantment;   // 0xd0
    unsigned char unk0d8[0x1f7];
    unsigned char cWeaponType;   // 0x2cf
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char unk00[0x10];
        Stack* spNextStack;       // 0x10: BSTSmartPointer<Stack>
        ExtraDataList* spExtra;   // 0x18
    };

    bool IsQuestObject(unsigned int auiStackIndex) const;

    TESForm* pObject;     // 0x0
    Stack* spStackData;   // 0x8: BSTSmartPointer<Stack>
};


bool BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectInstance(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, AlwaysMatchFunctor& arFunctor);
bool BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, const unsigned int& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_BGSObjectInstance_uint(void* apKernel);

// The set of object instances still to visit.
struct ObjectInstanceSet
{
    void* pVtable;
    unsigned int uiSize;      // 0x8
    unsigned int uiFree;      // 0xc
    unsigned int uiLastFree;  // 0x10
    unsigned int uiPad14;
    ScatterEntry* pSentinel;   // 0x18
    void* pAllocator;                    // 0x20
    ScatterEntry* pEntries;    // 0x28

    bool Remove(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectInstance(&uiSize, pEntries, uiHash, arKey, functor);
    }
};

// Object instance to count.
struct ObjectInstanceCountMap
{
    unsigned int uiSize;      // 0x0
    unsigned int uiFree;      // 0x4
    unsigned int uiLastFree;  // 0x8
    unsigned int uiPad0c;
    ScatterEntry* pSentinel;   // 0x10
    void* pAllocator;                    // 0x18
    ScatterEntry* pEntries;    // 0x20

    static unsigned int CalculateHash(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        return uiHash;
    }

    void Insert(const BGSObjectInstance& arKey, unsigned int auiValue)
    {
        unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(this, pEntries, uiHash, arKey, auiValue, functor))
            BSTScatterTableBase_Rehash_BGSObjectInstance_uint(this);
    }
};

class CombatInventory
{
public:
    friend struct AddItemFunctor;

protected:
    bool AddItem(const BGSObjectInstance& arObjInstance);

public:
    unsigned char unk000[0xf0];
    ObjectInstanceCountMap kItemCounts;   // 0xf0
};

// The captures of the stack visitor that totals the item count.
struct CountStacksFunctor
{
    BGSObjectInstance* pObjInstance;
    float* pCost;
    unsigned int* pCount;
    CombatInventory* pInventory;
};

void BGSInventoryItem_ForEachStack_lambda_50067714(BGSInventoryItem* apItem, CountStacksFunctor* apVisitor);   // BGSInventoryItem::ForEachStack<lambda>

static float GetEnchantmentCost(const BGSObjectInstance& arObjInstance)
{
    TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
    if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
        return pWeapon->pEnchantment->GetCost(nullptr);
    return 0.0f;
}

// The item visitor of CombatInventory::Init (captures the inventory).
struct AddItemFunctor
{
    __forceinline void operator()(const BGSObjectInstance& arObjInstance, BGSInventoryItem& arItem) const
    {
        CombatInventory* pInventory = pThis;
        if ((arItem.pObject->cFormType != 0x30 || !arItem.IsQuestObject(0)) && pInventory->AddItem(arObjInstance))
        {
            unsigned int uiCount = 0;
            float fCost;
            TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
            if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
                fCost = pWeapon->pEnchantment->GetCost(nullptr);
            else
                fCost = 0.0f;
            CountStacksFunctor kVisitor = { const_cast<BGSObjectInstance*>(&arObjInstance), &fCost, &uiCount, pInventory };
            BGSInventoryItem_ForEachStack_lambda_50067714(&arItem, &kVisitor);
            pInventory->kItemCounts.Insert(arObjInstance, uiCount);
        }
    }

    CombatInventory* pThis;
};

// The per-item stack visitor of CombatInventory::Init.
struct AddStacksFunctor
{
    BSContainer::ForEachResult CombatInventory_lambda_26edd084_operator_call(BGSInventoryItem::Stack& arStack) const;

    bool* pbFound;
    BGSInventoryItem* pItem;
    AddItemFunctor* pAddItem;
};

// src: PC_PDB_2019 0x141045770
BSContainer::ForEachResult AddStacksFunctor::CombatInventory_lambda_26edd084_operator_call(BGSInventoryItem::Stack& arStack) const
{
    TBO_InstanceData* pInstanceData = arStack.spExtra->GetInstanceData();
    if (pInstanceData || !*pbFound)
    {
        BGSObjectInstance objInstance(pItem->pObject, pInstanceData);
        (*pAddItem)(objInstance, *pItem);
    }
    *pbFound = *pbFound || !pInstanceData;
    return BSContainer::Continue;
}
}   // namespace ns_CombatInventory_lambda_26edd084_operator_call

// @f4 0x141045e10  game/ai/combat/CombatInventory.cpp:552
namespace ns_CombatInventory_lambda_be1f6e86_operator_call {
class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor; src: reasoned

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class MagicItem
{
public:
    float GetCost(class Actor* apCaster) const;
};

// The weapon form: its enchantment and its weapon type.
class TESObjectWEAP : public TESForm
{
public:
    unsigned char unk020[0xb0];
    MagicItem* pEnchantment;   // 0xd0
    unsigned char unk0d8[0x1f7];
    unsigned char cWeaponType;   // 0x2cf
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char unk00[0x18];
        ExtraDataList* spExtra;   // 0x18
    };

    bool IsQuestObject(unsigned int auiStackIndex) const;

    TESForm* pObject;   // 0x0
};

struct ScatterEntry_141045e10;
struct AlwaysMatchFunctor_141045e10 {};
struct NoOpPreviousValueFunctor_141045e10 {};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectInstance(void* apKernel, ScatterEntry_141045e10* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, AlwaysMatchFunctor_141045e10& arFunctor);
bool BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(void* apKernel, ScatterEntry_141045e10* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, const unsigned int& arValue,
                   NoOpPreviousValueFunctor_141045e10& arFunctor);
void BSTScatterTableBase_Rehash_BGSObjectInstance_uint(void* apKernel);

// The kernel of the set of object instances still to visit.
struct ObjectInstanceSetKernel_141045e10
{
    unsigned int uiSize;      // 0x0
    unsigned int uiFree;      // 0x4
    unsigned int uiLastFree;  // 0x8
    unsigned int uiPad0c;
    ScatterEntry_141045e10* pSentinel;   // 0x10
    void* pAllocator;                    // 0x18
    ScatterEntry_141045e10* pEntries;    // 0x20

    // src: reasoned
    bool Remove(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        AlwaysMatchFunctor_141045e10 functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectInstance(this, pEntries, uiHash, arKey, functor);
    }
};

// The set of object instances still to visit.
struct ObjectInstanceSet_141045e10
{
    void* pUnk00;                                 // 0x0
    ObjectInstanceSetKernel_141045e10 kKernel;   // 0x8
};

// Object instance to count.
struct ObjectInstanceCountMap_141045e10
{
    unsigned int uiSize;      // 0x0
    unsigned int uiFree;      // 0x4
    unsigned int uiLastFree;  // 0x8
    unsigned int uiPad0c;
    ScatterEntry_141045e10* pSentinel;   // 0x10
    void* pAllocator;                    // 0x18
    ScatterEntry_141045e10* pEntries;    // 0x20

    // src: reasoned
    static unsigned int CalculateHash(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        return uiHash;
    }

    // src: reasoned
    void Insert(const BGSObjectInstance& arKey, const unsigned int& arValue)
    {
        unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor_141045e10 functor;
        while (!BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(this, pEntries, uiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSObjectInstance_uint(this);
    }
};

class CombatInventoryItemDataMap
{
public:
    void SetCount(const BGSObjectInstance& arObjInstance, unsigned int auiCount)
    {
        kCounts.Insert(arObjInstance, auiCount);
    }

    void* pUnk00;                               // 0x0
    ObjectInstanceCountMap_141045e10 kCounts;   // 0x8
};

class CombatInventory;

// The stack visitor of CombatInventory::StoreItemData that totals the item count.
struct lambda_50067714015d3baec1dc0fb693f381d2
{
    const BGSObjectInstance* pObjInstance;
    float* pCost;
    unsigned int* pCount;
    CombatInventory* pThis;
};

BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_50067714(const BGSInventoryItem* apItem, lambda_50067714015d3baec1dc0fb693f381d2& arFunctor);

class CombatInventory
{
public:
    friend struct lambda_be1f6e86120b40297901aae7a89ec023;

protected:
    bool AddItem(const BGSObjectInstance& arObjInstance);

    __forceinline void StoreItemData(const BGSObjectInstance& arObjInstance, const BGSInventoryItem& arItem)
    {
        unsigned int uiCount = 0;
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
        float fCost = (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8) ? pWeapon->pEnchantment->GetCost(nullptr) : 0.0f;
        lambda_50067714015d3baec1dc0fb693f381d2 kCountStacks = { &arObjInstance, &fCost, &uiCount, this };
        BGSInventoryItem_ForEachStack_lambda_50067714(&arItem, kCountStacks);
        kItemData.SetCount(arObjInstance, uiCount);
    }

public:
    unsigned char unk000[0xe8];
    CombatInventoryItemDataMap kItemData;   // 0xe8
};

// The stack visitor that adds each stack of an item to the combat inventory.
struct lambda_be1f6e86120b40297901aae7a89ec023
{
    bool* pbFound;
    BGSInventoryItem* pItem;
    ObjectInstanceSet_141045e10* pRemaining;
    CombatInventory** ppInventory;

    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) const;
};

// src: PC_PDB_2019 0x141045e10
BSContainer::ForEachResult lambda_be1f6e86120b40297901aae7a89ec023::operator()(BGSInventoryItem::Stack& arStack) const
{
    TBO_InstanceData* pInstanceData = arStack.spExtra->GetInstanceData();
    if (pInstanceData || !*pbFound)
    {
        BGSObjectInstance objInstance(pItem->pObject, pInstanceData);
        if (!pRemaining->kKernel.Remove(objInstance))
        {
            BGSInventoryItem* pInvItem = pItem;
            CombatInventory* pInventory = *ppInventory;
            if ((pInvItem->pObject->cFormType != 0x30 || !pInvItem->IsQuestObject(0)) && pInventory->AddItem(objInstance))
                pInventory->StoreItemData(objInstance, *pInvItem);
        }
        else
        {
            (*ppInventory)->StoreItemData(objInstance, *pItem);
        }
    }
    *pbFound = *pbFound || !pInstanceData;
    return BSContainer::Continue;
}
}   // namespace ns_CombatInventory_lambda_be1f6e86_operator_call

// @f4 0x141048620  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_26edd084 {
class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class MagicItem
{
public:
    float GetCost(class Actor* apCaster) const;
};

// The weapon form: its enchantment and its weapon type.
class TESObjectWEAP : public TESForm
{
public:
    unsigned char unk020[0xb0];
    MagicItem* pEnchantment;   // 0xd0
    unsigned char unk0d8[0x1f7];
    unsigned char cWeaponType;   // 0x2cf
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char unk00[0x10];
        Stack* spNextStack;       // 0x10: BSTSmartPointer<Stack>
        ExtraDataList* spExtra;   // 0x18
    };

    bool IsQuestObject(unsigned int auiStackIndex) const;

    TESForm* pObject;     // 0x0
    Stack* spStackData;   // 0x8: BSTSmartPointer<Stack>
};


bool BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectInstance(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, AlwaysMatchFunctor& arFunctor);
bool BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, const unsigned int& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_BGSObjectInstance_uint(void* apKernel);

// The set of object instances still to visit.
struct ObjectInstanceSet
{
    void* pVtable;
    unsigned int uiSize;      // 0x8
    unsigned int uiFree;      // 0xc
    unsigned int uiLastFree;  // 0x10
    unsigned int uiPad14;
    ScatterEntry* pSentinel;   // 0x18
    void* pAllocator;                    // 0x20
    ScatterEntry* pEntries;    // 0x28

    bool Remove(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectInstance(&uiSize, pEntries, uiHash, arKey, functor);
    }
};

// Object instance to count.
struct ObjectInstanceCountMap
{
    unsigned int uiSize;      // 0x0
    unsigned int uiFree;      // 0x4
    unsigned int uiLastFree;  // 0x8
    unsigned int uiPad0c;
    ScatterEntry* pSentinel;   // 0x10
    void* pAllocator;                    // 0x18
    ScatterEntry* pEntries;    // 0x20

    static unsigned int CalculateHash(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        return uiHash;
    }

    void Insert(const BGSObjectInstance& arKey, unsigned int auiValue)
    {
        unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(this, pEntries, uiHash, arKey, auiValue, functor))
            BSTScatterTableBase_Rehash_BGSObjectInstance_uint(this);
    }
};

class CombatInventory
{
public:
    friend struct AddItemFunctor;

protected:
    bool AddItem(const BGSObjectInstance& arObjInstance);

public:
    unsigned char unk000[0xf0];
    ObjectInstanceCountMap kItemCounts;   // 0xf0
};

// The captures of the stack visitor that totals the item count.
struct CountStacksFunctor
{
    BGSObjectInstance* pObjInstance;
    float* pCost;
    unsigned int* pCount;
    CombatInventory* pInventory;
};

void BGSInventoryItem_ForEachStack_lambda_50067714(BGSInventoryItem* apItem, CountStacksFunctor* apVisitor);   // BGSInventoryItem::ForEachStack<lambda>

static float GetEnchantmentCost(const BGSObjectInstance& arObjInstance)
{
    TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
    if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
        return pWeapon->pEnchantment->GetCost(nullptr);
    return 0.0f;
}

// The item visitor of CombatInventory::Init (captures the inventory).
struct AddItemFunctor
{
    __forceinline void operator()(const BGSObjectInstance& arObjInstance, BGSInventoryItem& arItem) const
    {
        CombatInventory* pInventory = pThis;
        if ((arItem.pObject->cFormType != 0x30 || !arItem.IsQuestObject(0)) && pInventory->AddItem(arObjInstance))
        {
            unsigned int uiCount = 0;
            float fCost;
            TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
            if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
                fCost = pWeapon->pEnchantment->GetCost(nullptr);
            else
                fCost = 0.0f;
            CountStacksFunctor kVisitor = { const_cast<BGSObjectInstance*>(&arObjInstance), &fCost, &uiCount, pInventory };
            BGSInventoryItem_ForEachStack_lambda_50067714(&arItem, &kVisitor);
            pInventory->kItemCounts.Insert(arObjInstance, uiCount);
        }
    }

    CombatInventory* pThis;
};

// The per-item stack visitor of CombatInventory::Init.
struct AddStacksFunctor
{
    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* pInstanceData = arStack.spExtra->GetInstanceData();
        if (pInstanceData || !*pbFound)
        {
            BGSObjectInstance objInstance(pItem->pObject, pInstanceData);
            (*pAddItem)(objInstance, *pItem);
        }
        *pbFound = *pbFound || !pInstanceData;
        return BSContainer::Continue;
    }

    bool* pbFound;
    BGSInventoryItem* pItem;
    AddItemFunctor* pAddItem;
};

// src: PC_PDB_2019 0x141048620
BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_26edd084(const BGSInventoryItem* apItem, const AddStacksFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BGSInventoryItem::Stack* pStack = apItem->spStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->spNextStack)
        eResult = arFunctor(*pStack);
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_26edd084

// @f4 0x1410488a0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_be1f6e86 {
class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class MagicItem
{
public:
    float GetCost(class Actor* apCaster) const;
};

// The weapon form: its enchantment and its weapon type.
class TESObjectWEAP : public TESForm
{
public:
    unsigned char unk020[0xb0];
    MagicItem* pEnchantment;   // 0xd0
    unsigned char unk0d8[0x1f7];
    unsigned char cWeaponType;   // 0x2cf
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char unk00[0x10];
        Stack* spNextStack;       // 0x10: BSTSmartPointer<Stack>
        ExtraDataList* spExtra;   // 0x18
    };

    bool IsQuestObject(unsigned int auiStackIndex) const;

    TESForm* pObject;     // 0x0
    Stack* spStackData;   // 0x8: BSTSmartPointer<Stack>
};


bool BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectInstance(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, AlwaysMatchFunctor& arFunctor);
bool BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, const unsigned int& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_BGSObjectInstance_uint(void* apKernel);

// The set of object instances still to visit.
struct ObjectInstanceSetTable
{
    unsigned int uiSize;      // 0x8
    unsigned int uiFree;      // 0xc
    unsigned int uiLastFree;  // 0x10
    unsigned int uiPad14;
    ScatterEntry* pSentinel;   // 0x18
    void* pAllocator;                    // 0x20
    ScatterEntry* pEntries;    // 0x28
    bool Remove(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_BGSObjectInstance(this, pEntries, uiHash, arKey, functor);
    }
};
struct ObjectInstanceSetBase
{
    void* pVtable;
};
struct ObjectInstanceSet : public ObjectInstanceSetBase, public ObjectInstanceSetTable
{
};
// Object instance to count.
struct ObjectInstanceCountMap
{
    unsigned int uiSize;      // 0x0
    unsigned int uiFree;      // 0x4
    unsigned int uiLastFree;  // 0x8
    unsigned int uiPad0c;
    ScatterEntry* pSentinel;   // 0x10
    void* pAllocator;                    // 0x18
    ScatterEntry* pEntries;    // 0x20

    static unsigned int CalculateHash(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        return uiHash;
    }

    void Insert(const BGSObjectInstance& arKey, unsigned int auiValue)
    {
        unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSObjectInstance_NoOpPreviousValueFunctor(this, pEntries, uiHash, arKey, auiValue, functor))
            BSTScatterTableBase_Rehash_BGSObjectInstance_uint(this);
    }
};

class CombatInventory
{
public:
    friend struct AddItemFunctor;

protected:
    bool AddItem(const BGSObjectInstance& arObjInstance);

public:
    unsigned char unk000[0xf0];
    ObjectInstanceCountMap kItemCounts;   // 0xf0
};

// The captures of the stack visitor that totals the item count.
struct CountStacksFunctor
{
    BGSObjectInstance* pObjInstance;
    float* pCost;
    unsigned int* pCount;
    CombatInventory* pInventory;
};

void BGSInventoryItem_ForEachStack_lambda_50067714(BGSInventoryItem* apItem, CountStacksFunctor* apVisitor);   // BGSInventoryItem::ForEachStack<lambda>

static float GetEnchantmentCost(const BGSObjectInstance& arObjInstance)
{
    TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
    if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
        return pWeapon->pEnchantment->GetCost(nullptr);
    return 0.0f;
}

// The item visitor of CombatInventory::Init (captures the inventory).
struct AddItemFunctor
{
    __forceinline void operator()(const BGSObjectInstance& arObjInstance, BGSInventoryItem& arItem) const
    {
        CombatInventory* pInventory = pThis;
        if ((arItem.pObject->cFormType != 0x30 || !arItem.IsQuestObject(0)) && pInventory->AddItem(arObjInstance))
        {
            unsigned int uiCount = 0;
            float fCost;
            TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
            if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
                fCost = pWeapon->pEnchantment->GetCost(nullptr);
            else
                fCost = 0.0f;
            CountStacksFunctor kVisitor = { const_cast<BGSObjectInstance*>(&arObjInstance), &fCost, &uiCount, pInventory };
            BGSInventoryItem_ForEachStack_lambda_50067714(&arItem, &kVisitor);
            pInventory->kItemCounts.Insert(arObjInstance, uiCount);
        }
    }

    __forceinline void CountItem(const BGSObjectInstance& arObjInstance, BGSInventoryItem& arItem) const
    {
        CombatInventory* pInventory = pThis;
        unsigned int uiCount = 0;
        float fCost;
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
        if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
            fCost = pWeapon->pEnchantment->GetCost(nullptr);
        else
            fCost = 0.0f;
        CountStacksFunctor kVisitor = { const_cast<BGSObjectInstance*>(&arObjInstance), &fCost, &uiCount, pInventory };
        BGSInventoryItem_ForEachStack_lambda_50067714(&arItem, &kVisitor);
        pInventory->kItemCounts.Insert(arObjInstance, uiCount);
    }

    CombatInventory* pThis;
};

// The per-item stack visitor of CombatInventory::Update: items seen before are only re-counted.
struct UpdateStacksFunctor
{
    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* pInstanceData = arStack.spExtra->GetInstanceData();
        if (pInstanceData || !*pbFound)
        {
            BGSObjectInstance objInstance(pItem->pObject, pInstanceData);
            if (!pRemaining->Remove(objInstance))
                (*pAddItem)(objInstance, *pItem);
            else
                pAddItem->CountItem(objInstance, *pItem);
        }
        *pbFound = *pbFound || !pInstanceData;
        return BSContainer::Continue;
    }

    bool* pbFound;
    BGSInventoryItem* pItem;
    ObjectInstanceSet* pRemaining;
    AddItemFunctor* pAddItem;
};

// src: PC_PDB_2019 0x1410488a0
BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_be1f6e86(const BGSInventoryItem* apItem, const UpdateStacksFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BGSInventoryItem::Stack* pStack = apItem->spStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->spNextStack)
        eResult = arFunctor(*pStack);
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_be1f6e86

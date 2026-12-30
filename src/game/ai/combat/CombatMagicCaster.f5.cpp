// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <DirectXMath.h>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/HandleManager.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "shared/BGSObjectInstance.h"
#include "TESObjectREFR.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/CombatUtilities.h"

// @f4 0x141054cc0  game/ai/combat/CombatMagicCaster.cpp:547
namespace ns_CombatMagicCaster_CheckCost {

// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up (the handle itself is left as it is). The game compiles this template member out of line in
    // every file that uses it, and the caller depends on its body being visible.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

class ActorValueInfo;
class MagicItem;

namespace MagicSystem
{
enum CastingSource
{
    CS_LEFT_HAND,
    CS_RIGHT_HAND,
    CS_VOICE,
    CS_INSTANT
};
}

namespace MagicUtilities
{
const ActorValueInfo* GetAssociatedResource(const MagicItem* apItem, MagicSystem::CastingSource aeSource);
}

// The actor-value interface every reference has.
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char cRefData[0x58 - 0x30];   // 0x30
    ActorValueOwner kActorValues;  // 0x58 (the ActorValueOwner base)
};

class Actor : public TESObjectREFR
{
public:
    MagicSystem::CastingSource GetMagicCastingSource(const BGSEquipSlot* apEquipSlot) const;   // GetMagicCastingSource
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the null actor handle

// A handle with the object it was last resolved to; the pointer, if set, wins.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const NiPointer<T>& arCached, const BSPointerHandle<T>& arHandle)
        : m_pObject(arCached)
        , m_hHandle(arCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}

    T* m_pObject;
    BSPointerHandle<T> m_hHandle;
};

// The object a combat handle stands for, held for the scope.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.m_hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.m_hHandle, m_spObject);
            m_pObject = m_spObject;
        }
        else
        {
            m_pObject = arProxy.m_pObject;
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer<T> m_spObject;
    T* m_pObject;
};

// src: PC_PDB_2019 (layout)
class CombatController
{
public:
    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, GetAttackerHandle()); }

    char cEventSource[0x68];              // 0x000 CombatEventSource and the group/state/inventory pointers
    BSPointerHandle<Actor> hAttacker;     // 0x068
    char cControllerData[0x178 - 0x6C];   // 0x06C
    NiPointer<Actor> spCachedAttacker;    // 0x178
};

// The magic item a combat caster uses.  src: PC_PDB_2019 (name); fields reasoned
class CombatInventoryItemMagic
{
public:
    void IncRefCount();
    unsigned int DecRefCount();

    const BGSEquipSlot* QEquipSlot() const { return pEquipSlot; }
    float QCost() const { return fCost; }

    char cItemData[0x28];
    const BGSEquipSlot* pEquipSlot;   // 0x28
    char cPad30[0x48 - 0x30];
    float fCost;                // 0x48
};

// src: PC_PDB_2019 (layout)
class CombatMagicCaster
{
public:
    bool CheckCost(const CombatController* apCombatController) const;

    char cFormObject[0x10];                         // 0x00 CombatFormObject
    NiPointer<CombatInventoryItemMagic> spMagicItem; // 0x10
    MagicItem* pMagic;                              // 0x18
};

// src: PC_PDB_2019 0x141054cc0
// Whether the attacker has enough of the spell's resource (its actor value) to pay the cost.
bool CombatMagicCaster::CheckCost(const CombatController* apCombatController) const
{
    bool bCanPay = true;
    if (0.0f < spMagicItem->QCost())
    {
        CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());
        const MagicSystem::CastingSource eSource = spattacker->GetMagicCastingSource(spMagicItem->QEquipSlot());
        const ActorValueInfo* pResource = MagicUtilities::GetAssociatedResource(pMagic, eSource);
        if (pResource)
            bCanPay = spMagicItem->QCost() < spattacker->kActorValues.GetActorValue(*pResource);
    }
    return bCanPay;
}
}   // namespace ns_CombatMagicCaster_CheckCost

// @f4 0x141056960  game/ai/combat/CombatMagicCaster.cpp:1345
namespace ns_CombatMagicCasterSummon_CheckShouldEquip {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Simplified scatter table: the real templates take more parameters (BSTScatterTableTraits<Key, Value,
// BSTScatterTableDefaultKVStorage, ...>); field names and offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

extern float AITimer_fTimer;  // current AI time (guess)

class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred

    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }
};

extern CombatBlackboardKey<AITimer> MagicSummonRestrictionTimerKey;  // the blackboard key of a summon cast timer (guess)

class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& aKey) const;
};

class Actor;
class CombatController;

// Layout from its constructor (0x14108c6b0); the names are guesses.
class CombatState
{
public:
    bool CheckTargetEngaged() const;

    uint64_t uiUnknown00;                  // meaning unknown
    uint64_t uiUnknown08;                  // meaning unknown
    uint64_t uiUnknown10;                  // meaning unknown
    CombatController* pCombatController;   // +0x18
    bool bUnknown20;                       // +0x20 meaning unknown
};

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    bool IsFleeing() const;
};

class MagicItem;
class EffectItem;
class CombatInventoryItemResource;

class CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual ~CombatInventoryItem();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10() = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual float CalculateScore(CombatController* apCombatController) const = 0;
    virtual CombatInventoryItem* Clone() const = 0;
    virtual bool CheckBusy(CombatController* apCombatController) const;
    virtual void UnknownVirtual60();
    virtual bool GetResource(CombatController* apCombatController, CombatInventoryItemResource& arResource) const;
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual void UnknownVirtualA0() = 0;
    virtual void UnknownVirtualA8() = 0;
    virtual MagicItem* GetMagicItem() const;  // reasoned name: returns the form of the BGSObjectInstance at +0x10

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    EffectItem* pEffect;   // +0x38
    float fDuration;       // +0x40
    float fMagnitude;      // +0x44
    float fCost;           // +0x48
};

extern SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration;

class CombatFormObject : public NiRefObject {};

class CombatMagicCaster : public CombatFormObject
{
protected:
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget,
        const CombatInventoryItemMagic* apMagicItem);

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

class CombatMagicCasterSummon : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141056960
bool CombatMagicCasterSummon::CheckShouldEquip(const CombatController* apCombatController,
    const CombatInventoryItemMagic* apMagicItem)
{
    bool bEquip = false;
    if (!apCombatController->IsFleeing() && apCombatController->pCombatBlackboard->GetValue(MagicSummonRestrictionTimerKey).IsExpired()
        && CheckCost(apCombatController, apMagicItem))
    {
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
        if (!CheckAlreadyCast(spattacker.pPointer, apMagicItem->GetMagicItem())
            && CheckTargetValid(apCombatController, spattacker.pPointer, apMagicItem))
        {
            if (apMagicItem->fDuration > fCombatMagicDefaultLongDuration.uValue.f)
                bEquip = apCombatController->pCombatState->bUnknown20;
            else
                bEquip = apCombatController->pCombatState->CheckTargetEngaged();
        }
    }
    return bEquip;
}
}   // namespace ns_CombatMagicCasterSummon_CheckShouldEquip

// @f4 0x141056ac0  game/ai/combat/CombatMagicCaster.cpp:1372
namespace ns_CombatMagicCasterSummon_CheckStartCast {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Simplified scatter table: the real templates take more parameters (BSTScatterTableTraits<Key, Value,
// BSTScatterTableDefaultKVStorage, ...>); field names and offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

enum COMBAT_STANCE : int;

extern float AITimer_fTimer;  // current AI time (guess)

class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred

    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }
};

extern CombatBlackboardKey<AITimer> MagicSummonRestrictionTimerKey;  // the blackboard key of a summon cast timer (guess)

class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& aKey) const;
};

class Actor;
class CombatController;

// Layout from its constructor (0x14108c6b0); the names are guesses.
class CombatState
{
public:
    bool CheckTargetEngaged() const;

    BSTArray<class CombatUnreachableTarget, BSTArrayHeapAllocator> unreachableTargets;
    CombatController* pCombatController;   // +0x18
    bool uiUnknown20; // meaning unknown
};

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};


class CombatInventoryItemSlot
{
public:
    const class BGSEquipSlot* pEquipSlot;
    unsigned short uiUnknown08; // meaning unknown
    unsigned short uiUnknown0A; // meaning unknown
};

class CombatInventoryItem : public NiRefObject
{
    BGSObjectInstance object;
    float fUnknown20; // meaning unknown
    unsigned int uiFlags;
    CombatInventoryItemSlot slot;
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    class EffectItem* pEffect;
    float fDuration;
};

class MagicItem;
extern SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration;

class CombatFormObject : public NiRefObject {};

class CombatMagicCaster : public CombatFormObject
{
protected:
    bool CheckCost(const CombatController* apCombatController) const;
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget,
        const CombatInventoryItemMagic* apMagicItem);

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

class CombatMagicCasterSummon : public CombatMagicCaster
{
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141056ac0
bool CombatMagicCasterSummon::CheckStartCast(const CombatController* apCombatController)
{
    bool startCast = false;
    if (apCombatController->pCombatBlackboard->GetValue(MagicSummonRestrictionTimerKey).IsExpired())
    {
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
            apCombatController->spCachedAttacker, apCombatController->hAttacker));
        if (CheckCost(apCombatController) && !CheckAlreadyCast(spattacker.pPointer, pMagic)
            && CheckTargetValid(apCombatController, spattacker.pPointer, spMagicItem))
        {
            if (spMagicItem->fDuration > fCombatMagicDefaultLongDuration.uValue.f)
                startCast = apCombatController->pCombatState->uiUnknown20;
            else
                startCast = apCombatController->pCombatState->CheckTargetEngaged();
        }
    }
    return startCast;
}
}   // namespace ns_CombatMagicCasterSummon_CheckStartCast

// @f4 0x141057c00  game/ai/combat/CombatMagicCaster.cpp:1703
namespace ns_CombatMagicCasterInvisibility_CheckShouldEquip {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Simplified scatter table: the real templates take more parameters (BSTScatterTableTraits<Key, Value,
// BSTScatterTableDefaultKVStorage, ...>); field names and offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;


class Actor;
class CombatController;

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    bool IsFleeing() const;
    bool IsTargetReachable(float afDistance) const;
};

class MagicItem;
class EffectItem;

class CombatInventoryItem
{
public:
    enum CATEGORY : int {};
    enum TYPE : int {};

    // Slots this function does not use are placeholders.
    virtual ~CombatInventoryItem();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual float CalculateScore(CombatController* apCombatController) const = 0;
    virtual CombatInventoryItem* Clone() const = 0;
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint32_t uiUnknown20;  // meaning unknown
    TYPE eType;            // +0x24, the value CombatEquipment::GetItemType returns
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual void UnknownVirtualA0() = 0;
    virtual void UnknownVirtualA8() = 0;
    virtual MagicItem* GetMagicItem() const;  // reasoned name: returns the form of the BGSObjectInstance at +0x10

    EffectItem* pEffect;   // +0x38
    float fDuration;       // +0x40
    float fMagnitude;      // +0x44
    float fCost;           // +0x48
};

class EquipSlotData;
class CombatEquippedItem;

// Layout from other functions of the same class; the field names are guesses.
class CombatEquipment
{
public:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;  // name guessed
    float fUnknown18;      // meaning unknown
    float fUnknown1C;      // meaning unknown
    float fUnknown20;      // meaning unknown
    float fUnknown24;      // meaning unknown
    uint16_t uiUnknown28;  // meaning unknown
};

class CombatInventory
{
public:
    CombatInventoryItem* GetItem(CombatInventoryItem::CATEGORY aeCategory, unsigned int auiIndex) const;

    CombatController* pCombatController;                                                 // +0x000
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> InventoryArray[7];   // +0x008, one per category
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;                 // +0x0B0
    BSTArray<TESForm*, BSTArrayHeapAllocator> SecondaryItemArray;                        // +0x0C8
    const BSTArray<EquipSlotData, BSTArrayHeapAllocator>* pEquipSlotArray;               // +0x0E0
    BSTHashMap<BGSObjectInstance, unsigned int> ItemDataMap;                             // +0x0E8 real: CombatInventoryItemDataMap
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> DefaultEquipmentArray;            // +0x118
    CombatEquipment DesiredEquipment;                                                    // +0x130
    CombatEquipment CurrentEquipment;                                                    // +0x160
    BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;               // +0x190
    AITimer UpdateTimer;                                                                 // +0x1A8
    float fMaxRange;                                                                     // +0x1B0
    float fOptimalMinRange;                                                              // +0x1B4
    float fOptimalMaxRange;                                                              // +0x1B8
    float fActorExtents;                                                                 // +0x1BC
    float fActorCollisionExtents;                                                        // +0x1C0
    float fEffectiveDistanceMin;                                                         // +0x1C4
};

extern SettingT<GameSettingCollection> fCombatMagicInvisibilityDistance;

class CombatFormObject : public NiRefObject {};

class CombatMagicCaster : public CombatFormObject
{
protected:
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

class CombatMagicCasterInvisibility : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141057c00
bool CombatMagicCasterInvisibility::CheckShouldEquip(const CombatController* apCombatController,
    const CombatInventoryItemMagic* apMagicItem)
{
    bool bEquip = false;
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    if (CheckCost(apCombatController, apMagicItem) && !CheckAlreadyCast(spattacker.pPointer, apMagicItem->GetMagicItem()))
    {
        if (apCombatController->IsFleeing())
        {
            bEquip = true;
        }
        else
        {
            CombatInventory* pInventory = apCombatController->pCombatInventory;
            if (pInventory->fEffectiveDistanceMin > fCombatMagicInvisibilityDistance.uValue.f)
            {
                CombatInventoryItem* pItem = pInventory->GetItem(CombatInventoryItem::CATEGORY(0), 0);
                if (pItem && (pItem->eType & 0xF0) == 0x10 && apCombatController->IsTargetReachable(0.0f))
                    bEquip = true;
            }
        }
    }
    return bEquip;
}
}   // namespace ns_CombatMagicCasterInvisibility_CheckShouldEquip

// @f4 0x141059240  game/ai/combat/CombatMagicCaster.cpp:2107
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMagicCasterReanimate_FindTarget {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    explicit NiPoint3A(DirectX::FXMVECTOR aValue) { _mm_store_ps(&x, aValue); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};

struct OBJ_REFR
{
    NiPoint3A Angle;     // +00 name guessed
    NiPoint3A Location;  // +10 name guessed
};

class TESForm
{
public:
    virtual ~TESForm();
    unsigned char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char pad30[0x90];
    OBJ_REFR data;   // +0xc0
};

class Actor : public TESObjectREFR
{
public:
    unsigned short GetLevel() const;
    float GetHeight() const;
};

namespace MagicUtilities
{
    bool CanBeReanimated(Actor& arActor);
}

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

// The engine's array: an allocator holding the buffer, then the item count.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<unsigned int>(arspObject.m_pObject->uiRefCount) >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<unsigned int>(arspObject.m_pObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}
};

// Keeps the object of a handle alive while it is used (the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject.m_pObject;
    }
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatController
{
public:
    unsigned char pad00[0x68];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char pad70[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

class BGSExplosion
{
public:
    unsigned char pad00[0x130];
    float fVerticalOffsetMult;   // +0x130 name is a guess
};

class EffectSetting
{
public:
    unsigned char pad00[0xe8];
    BGSExplosion* pExplosion;    // +0xe8 name is a guess
    unsigned int uiPadF0;
    unsigned int eDelivery;      // +0xf4 name is a guess
};

class EffectItem
{
public:
    int GetArea() const;

    unsigned char pad00[0x10];
    EffectSetting* pEffectSetting;   // +0x10
};

class CombatInventoryItemMagic
{
public:
    unsigned char pad00[0x38];
    EffectItem* pEffect;   // +0x38 name is a guess
};

class ProcessLists
{
public:
    unsigned char pad00[0x40];
    BSTArray<ActorHandle> HighActorHandleArray;   // +0x40
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern SettingT<GameSettingCollection> fCombatMagicReanimateDistance;
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

class CombatMagicCaster
{
protected:
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget, const CombatInventoryItemMagic* apMagicItem);
    static bool FindAreaEffectTargets(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem,
        const NiPoint3& arLocation, float afRadius, BSScrapArray<ActorHandle>& arTargetArray);
};

class CombatMagicCasterReanimate : public CombatMagicCaster
{
protected:
    static ActorHandle FindTarget(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141059240
ActorHandle CombatMagicCasterReanimate::FindTarget(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    ActorHandle htarget = BSUntypedPointerHandle_21_5_hNull;
    unsigned int uiHighestLevel = 0;
    CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());

    unsigned int eDelivery = apMagicItem->pEffect->pEffectSetting->eDelivery;
    if (eDelivery == 3)
    {
        ProcessLists* pProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        for (unsigned int i = 0; i < pProcessLists->HighActorHandleArray.size; ++i)
        {
            CombatHandlePtr<Actor> spactor(pProcessLists->HighActorHandleArray[i]);
            if (spactor.pObject && MagicUtilities::CanBeReanimated(*spactor.pObject))
            {
                unsigned int uiLevel = spactor.pObject->GetLevel();
                if (uiLevel > uiHighestLevel)
                {
                    float fMaxDistance = fCombatMagicReanimateDistance.uValue.f;
                    if (CombatUtilities::CalculateDistanceSquared(spattacker.pObject, spactor.pObject) < fMaxDistance * fMaxDistance
                        && CheckTargetValid(apCombatController, spactor.pObject, apMagicItem))
                    {
                        uiHighestLevel = uiLevel;
                        htarget = pProcessLists->HighActorHandleArray[i];
                    }
                }
            }
        }
    }
    else if (eDelivery == 0)
    {
        if (apMagicItem->pEffect->GetArea() > 0)
        {
            BSScrapArray<ActorHandle> targetArray;
            BGSExplosion* pExplosion = apMagicItem->pEffect->pEffectSetting->pExplosion;
            float fVerticalOffsetMult = pExplosion ? pExplosion->fVerticalOffsetMult : 0.0f;
            NiPoint3A offset(pExplosion ? NiPoint3(0.0f, 0.0f, spattacker.pObject->GetHeight() * fVerticalOffsetMult) : NiPoint3_ZERO);
            float fUnitsPerFoot = fMagicUnitsPerFoot.uValue.f;
            NiPoint3A sum(DirectX::XMVectorAdd(spattacker.pObject->data.Location, offset));
            NiPoint3 areaEffectLocation(sum.x, sum.y, sum.z);
            if (FindAreaEffectTargets(apCombatController, apMagicItem, areaEffectLocation,
                    static_cast<float>(apMagicItem->pEffect->GetArea()) * fUnitsPerFoot, targetArray))
                htarget = apCombatController->hAttacker;
        }
    }

    return htarget;
}
}   // namespace ns_CombatMagicCasterReanimate_FindTarget
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14105c670  game/ai/combat/CombatMagicCaster.cpp:744
namespace ns_CombatMagicCaster_FindAreaEffectTarget_lambda_f3c0c492 {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};



// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d89690
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only; the reference it stands for is dropped by CombatHandlePtrProxy below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : pObject(0) {}
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(CombatHandlePtr<T> aPtr)
    {
        if (aPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = aPtr.pObject;
        }
    }
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtr<Actor> GetAttackerPtr() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

class CombatInventoryItemMagic;


// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (ProcessLists)
// src: reasoned layout (the handles of the actors in high process at 40)
class ProcessLists
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t MovementSyncSema_hSemaphore;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    BSTArray<BSPointerHandle<Actor> > highActorHandles;    // 40
};

// src: PC_PDB_2019 (ProcessLists::pinstanceS)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
// src: reasoned name (the player character)
extern Actor* pPlayer_2;

// src: PC_PDB_2019 (<lambda_f3c0c4924825e2e34b614bd89615dabb>, the caller's test of a candidate target)
struct lambda_f3c0c4924825e2e34b614bd89615dabb
{
};

// src: PC_PDB_2019 0x14105a0a0 (<lambda_f3c0c4924825e2e34b614bd89615dabb>::operator())
bool CombatMagicCaster_lambda_f3c0c492_operator_call(const lambda_f3c0c4924825e2e34b614bd89615dabb* apThis, Actor* apAttacker, Actor* apTarget);

struct lambda_046db60ea36cc45748cbc251cb19c566;

// src: PC_PDB_2019 (CombatMagicCaster)
class CombatMagicCaster
{
public:
    template <class F>
    static BSPointerHandle<Actor> FindAreaEffectTarget(const CombatController* apCombatController,
        const CombatInventoryItemMagic* apMagicItem, const NiPoint3& arLocation, float afRadius, const F& arFunctor);

protected:
    friend struct lambda_046db60ea36cc45748cbc251cb19c566;

    // src: PC_PDB_2019 0x141054800
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget,
        const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 (<lambda_046db60ea36cc45748cbc251cb19c566>: tests one actor and keeps the first that passes)
struct lambda_046db60ea36cc45748cbc251cb19c566
{
    CombatHandlePtrProxy<Actor>& spattacker;
    const NiPoint3& arLocation;
    float& afRadius;
    const CombatController*& apCombatController;
    const CombatInventoryItemMagic*& apMagicItem;
    const lambda_f3c0c4924825e2e34b614bd89615dabb& arFunctor;
    BSPointerHandle<Actor>& hresult;

    // Keeps the actor as the result when it is not the attacker, is inside the radius, is a valid target for the
    // spell and passes the caller's test; the search goes on while no result has been found.
    BSContainer::ForEachResult operator()(Actor* apActor) const
    {
        if (apActor != spattacker.pObject) {
            // Q14: the squared distance is kept in a local before the radius test; tested in one chained condition,
            // the radius is read before the distance call and kept in a saved float register (42 bytes longer).
            float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apActor, arLocation);
            if (fDistanceSquared < afRadius * afRadius
                && CombatMagicCaster::CheckTargetValid(apCombatController, apActor, apMagicItem)
                // Q14: the attacker is read through GetPointer(); read as the member, the address of the proxy is
                // loaded into rdx instead of rax.
                && CombatMagicCaster_lambda_f3c0c492_operator_call(&arFunctor, spattacker.GetPointer(), apActor))
                hresult = apActor->GetActorHandle();
        }
        return hresult.m_handle.m_handle == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 (<lambda_ac43a5024e63dc020ebdd3c33b873008>: looks each handle up and hands the actor on to the
// lambda it captured by reference)
struct lambda_ac43a5024e63dc020ebdd3c33b873008
{
    const lambda_046db60ea36cc45748cbc251cb19c566& rfunctor;
};

// src: PC_PDB_2019 0x14105c670
template <>
BSPointerHandle<Actor> CombatMagicCaster::FindAreaEffectTarget<lambda_f3c0c4924825e2e34b614bd89615dabb>(
    const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem,
    const NiPoint3& arLocation, float afRadius, const lambda_f3c0c4924825e2e34b614bd89615dabb& arFunctor)
{
    // No target yet; look up the actor the combat controller fights for.
    BSPointerHandle<Actor> hresult(BSUntypedPointerHandle_21_5_hNull);
    CombatHandlePtrProxy<Actor> spattacker(apCombatController->GetAttackerPtr());
    Actor* pPlayer = pPlayer_2;
    ProcessLists* pProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    lambda_046db60ea36cc45748cbc251cb19c566 testActor = { spattacker, arLocation, afRadius, apCombatController,
        apMagicItem, arFunctor, hresult };
    // The player is tested first; when the player is not taken, every actor in high process is tested.
    if (testActor(pPlayer) == BSContainer::kContinue) {
        lambda_ac43a5024e63dc020ebdd3c33b873008 testHandle = { testActor };
        pProcessLists->highActorHandles.ForEach(testHandle);
    }
    return hresult;
}
}   // namespace ns_CombatMagicCaster_FindAreaEffectTarget_lambda_f3c0c492

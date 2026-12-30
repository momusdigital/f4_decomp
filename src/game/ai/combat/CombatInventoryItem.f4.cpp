// Functions of game/ai/combat/CombatInventoryItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "shared/BGSEquipIndex.h"
#include "shared/CombatRange.h"
#include "shared/HandleManager.h"
#include "shared/BGSObjectInstance.h"
#include "shared/TESObjectWEAP.h"
#include "BSTEventSink.h"
#include "shared/BGSObjectInstanceT.h"
#include "BSPointerHandle.h"
#include "AIProcess.h"
#include "shared/CombatState.h"
#include "BSHandleRefObject.h"
#include "TESFileContainer.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTSingletonImplicit.h"
#include "ActorValue.h"
#include "shared/CombatInventory.h"
#include "shared/CombatViewController.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSKeywordForm.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/CombatBlackboard.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatGroup.h"
#include "types/TESCombatStyle.h"
#include "types/CombatEventSource.h"
#include "types/CombatInventoryItemSlot.h"
#include "types/BGSMaterialSwap.h"

// @f4 0x14104da10  game/ai/combat/CombatInventoryItem.cpp:177
namespace ns_CombatInventoryItem_ctor_BGSObjectInstance {
// src: PC_PDB_2019 0x14104da10 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : unk08(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(BGSObjectInstance const&);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

struct CombatFlagsT_int
{
    CombatFlagsT_int() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct CombatInventoryItemSlot
{
    CombatInventoryItemSlot() : unk00(0), unk08(0) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem(BGSObjectInstance const&, float);

    BGSObjectInstance Item;   // 10
    float fScore;   // 20
    CombatFlagsT_int Flags;   // 24 CombatFlagsT<int>
    CombatInventoryItemSlot Slot;   // 28 CombatInventoryItemSlot
};

CombatInventoryItem::CombatInventoryItem(BGSObjectInstance const& arItem, float afScore)
    : Item(arItem), fScore(afScore), Flags(), Slot()
{
}
}   // namespace ns_CombatInventoryItem_ctor_BGSObjectInstance

// @f4 0x14104e660  game/ai/combat/CombatInventoryItem.cpp:379
namespace ns_CombatInventoryItemRanged_ctor_BGSObjectInstance {
extern float fCombatInventoryOptimalWeaponRangeDamagePercent_uValue_str;
extern float fCombatInventoryOptimalWeaponRangeMax_uValue_str;
extern float fCombatInventoryOptimalWeaponRangeScopeMax_uValue_str;
extern float fCombatInventoryOptimalRangePercent_uValue_str;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pPtr;
};


class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class TESObjectWEAP : public TESForm
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        char pad10[0xc0];
        float fMinRange;   // d0
        float fMaxRange;   // d4
        char padd8[8];
        float fUnkE0;  // e0
        char pade4[0x2c];
        struct Flags
        {
            unsigned int uiLow : 21;
            unsigned int bFlag21 : 1;
            unsigned int uiHigh : 10;
        };
        Flags kFlags;  // 110
    };

    char pad020[0x178];
    InstanceData weaponData;  // 198
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}

    typename T::InstanceData* GetInstanceData() const { return static_cast<typename T::InstanceData*>(spInstanceData.pPtr); }
    T* GetObject() const { return static_cast<T*>(pObject); }

    float GetMinRange() const { return GetInstanceData() ? GetInstanceData()->fMinRange : GetObject()->weaponData.fMinRange; }
    float GetMaxRange() const { return GetInstanceData() ? GetInstanceData()->fMaxRange : GetObject()->weaponData.fMaxRange; }
    float GetUnkE0() const { return GetInstanceData() ? GetInstanceData()->fUnkE0 : GetObject()->weaponData.fUnkE0; }
    bool GetFlag21() const { return GetInstanceData() ? (bool)GetInstanceData()->kFlags.bFlag21 : (bool)GetObject()->weaponData.kFlags.bFlag21; }
};


class CombatInventoryItemComposite
{
public:
    CombatInventoryItemComposite(const BGSObjectInstance& arItem, TESForm* apAmmo, float afScore);
    virtual ~CombatInventoryItemComposite();
    char pad08[0x38];
};

class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    CombatInventoryItemRanged(const BGSObjectInstance& arItem, TESForm* apAmmo, float afScore, const CombatRange& arRange);
    virtual ~CombatInventoryItemRanged();

    CombatRange Range;     // 40
    float fOptimalRange;   // 48
};

// src: PC_PDB_2019 0x14104e660
CombatInventoryItemRanged::CombatInventoryItemRanged(const BGSObjectInstance& arItem, TESForm* apAmmo, float afScore, const CombatRange& arRange)
    : CombatInventoryItemComposite(arItem, apAmmo, afScore), Range(arRange)
{
    BGSObjectInstanceT<TESObjectWEAP> weapon(arItem.pObject, arItem.spInstanceData.pPtr);
    float fMinRange = weapon.GetMinRange();
    float fMaxRange = weapon.GetMaxRange();
    float fAccuracy = weapon.GetUnkE0();
    float fRange = fMaxRange;
    if (!(fAccuracy >= 1.0f))
    {
        float fT = (fCombatInventoryOptimalWeaponRangeDamagePercent_uValue_str - fAccuracy) / (1.0f - fAccuracy);
        fT = fT > 0.0f ? fT : 0.0f;
        fRange = (fMaxRange - fMinRange) * (1.0f - fT) + fMinRange;
    }
    float fCap = weapon.GetFlag21() ? fCombatInventoryOptimalWeaponRangeScopeMax_uValue_str : fCombatInventoryOptimalWeaponRangeMax_uValue_str;
    if (fRange >= fCap)
    {
        fRange = fCap;
    }
    float fOptimal = (Range.fMaxRange - Range.fMinRange) * fCombatInventoryOptimalRangePercent_uValue_str + Range.fMinRange;
    if (fOptimal >= fRange)
    {
        fOptimal = fRange;
    }
    fOptimalRange = fOptimal;
}
}   // namespace ns_CombatInventoryItemRanged_ctor_BGSObjectInstance

// @f4 0x14104e890  game/ai/combat/CombatInventoryItem.cpp:423
namespace ns_CombatInventoryItemRanged_CalculateScore_BGSObjectInstanceT_TESObjectWEAP {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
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

    T* m_pObject;
};

class BSPointerHandleManagerEntry {
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer.m_pObject->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr) {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    uint32_t hTarget_iBits;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pCurrentCombatStyle;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    Actor* pAttacker;
};



template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class TESAmmo : public TESForm {};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor* apActor, const BGSObjectInstance& arInstance, TESForm* apForm);
};

class CombatInventoryItemRanged {
public:
    static float CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        TESAmmo* apAmmo);
    static float CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        TESAmmo* apAmmo, float afMaxRange);
};

// src: PC_PDB_2019 0x14104e890
float CombatInventoryItemRanged::CalculateScore(CombatController* apCombatController,
    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESAmmo* apAmmo) {
    CombatHandlePtrProxy<Actor> spattacker(apCombatController->GetAttacker());
    return CalculateScore(apCombatController, arWeapon, apAmmo,
        CombatUtilities::CalculateItemMaxRange(spattacker.GetPointer(), arWeapon, apAmmo));
}
}   // namespace ns_CombatInventoryItemRanged_CalculateScore_BGSObjectInstanceT_TESObjectWEAP

// @f4 0x14104e970  game/ai/combat/CombatInventoryItem.cpp:435
namespace ns_CombatInventoryItemRanged_CalculateScore_float {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08 (name is a guess)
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

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};


class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};




class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
};

class Actor : public TESObjectREFR
{
};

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
    CombatHandlePtrProxy() : pPointer(0) {}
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


class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;

// Partial layout: the event map at +0x00 is not modelled.
class CombatEventSource
{
public:
    uint64_t uiUnknown00;  // Map (BSTHashMap), not used here
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    BSSpinLock Lock;                  // +0x30
    unsigned int uiRegisteredEvents;  // +0x38
    unsigned int uiModifiedCount;     // +0x3C
};

class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;

class CombatController : public CombatEventSource
{
public:
    enum COMBAT_STANCE : int {};

    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;                          // UpdateTimer (AITimer), not modelled
    float fLowMovementDelta;                       // +0x90
    uint64_t uiUnknown98;                          // AimControllerArray (BSTArray), not modelled
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    CombatAimController* pActiveAimController;     // +0xB0
    CombatAimController* pCurrentAimController;    // +0xB8
    uint64_t uiUnknownC0;                          // ViewControllerArray (BSTArray), not modelled
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    CombatViewController* pActiveViewController;   // +0xD8
    uint64_t uiUnknownE0;                          // CombatAreaArray (BSTArray), not modelled
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    CombatArea* pActiveCombatArea;                 // +0xF8
    uint64_t uiUnknown100;                         // TargetSelectorArray (BSTArray), not modelled
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;  // +0x118
    CombatTargetSelector* pActiveTargetSelector;   // +0x120
    uint64_t uiUnknown128;                         // CombatObjectArray (BSTArray), not modelled
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;                         // BehaviorTreeMap (BSTHashMap), not modelled
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    uint64_t uiUnknown168;
    unsigned int uiCacheCount;                     // +0x170
    NiPointer<Actor> spCachedAttacker;             // +0x178
    NiPointer<Actor> spCachedTarget;               // +0x180
    bool bFirstUpdate;                             // +0x188
    bool bStopCombat;                              // +0x189
    bool bStoppingCombat;                          // +0x18A
    bool bPaused;                                  // +0x18B
    bool bInactive;                                // +0x18C
};



class TESObjectWEAP;
class TESAmmo;

class CombatFormulas
{
public:
    static float CalcCombatWeaponDPS(TESForm* apAttacker, TESForm* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        const TESAmmo* apAmmo, TESCombatStyle* apCombatStyle);  // parameter names are guesses
};

class CombatInventoryItemRanged
{
public:
    static float CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        TESAmmo* apAmmo, float afMaxRange);
};

extern SettingT<GameSettingCollection> fCombatRangedDistance;
extern SettingT<GameSettingCollection> fCombatInventoryRangedScoreMult;

// src: PC_PDB_2019 0x14104e970
float CombatInventoryItemRanged::CalculateScore(CombatController* apCombatController,
    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESAmmo* apAmmo, float afMaxRange)
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    CombatHandlePtr<Actor> sptarget(CombatHandlePtrProxy<Actor>(apCombatController->spCachedTarget, apCombatController->hTarget));
    float fScore = CombatFormulas::CalcCombatWeaponDPS(spattacker.pPointer, sptarget.pPointer, arWeapon, apAmmo,
        apCombatController->pCurrentCombatStyle);
    if (afMaxRange > fCombatRangedDistance.uValue.f)
        fScore *= fCombatInventoryRangedScoreMult.uValue.f;
    return fScore;
}
}   // namespace ns_CombatInventoryItemRanged_CalculateScore_float

// @f4 0x14104ef00  game/ai/combat/CombatInventoryItem.cpp:494
namespace ns_CombatInventoryItemThrown_CheckBusy {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::GetEquipIndex)
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::IsMidAttack)
    bool IsMidAttack(BGSEquipIndex aEquipIndex) const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The handle that points at nothing.
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The combat state of one actor; the members up to the cached attacker are not used here.  src: PC_PDB_2019 CombatController (layout)
class CombatController {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    uint32_t hTarget_iBits;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    NiPointer<Actor> spCachedAttacker;
};



// An item in a combat inventory; the bases are not modelled.  src: PC_PDB_2019 CombatInventoryItem (layout)
class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();

    uint32_t uiRefCount;
    BGSObjectInstance Item;
    float fScore;
    int32_t Flags;
    CombatInventoryItemSlot Slot;
};

// src: PC_PDB_2019 CombatInventoryItemThrown
class CombatInventoryItemThrown : public CombatInventoryItem {
public:
    virtual bool CheckBusy(CombatController* apCombatController) const;
};

// Busy while the attacker is in the middle of an attack with the item's slot.
// src: PC_PDB_2019 0x14104ef00
bool CombatInventoryItemThrown::CheckBusy(CombatController* apCombatController) const
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    return spattacker->IsMidAttack(spattacker->GetEquipIndex(Slot.pEquipSlot));
}
}   // namespace ns_CombatInventoryItemThrown_CheckBusy

// @f4 0x14104f360  game/ai/combat/CombatInventoryItem.cpp:544
namespace ns_CombatInventoryItemShield_CalculateScore_BGSObjectInstanceT {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The handle that points at nothing.
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The combat state of one actor; the members up to the cached attacker are not used here.  src: PC_PDB_2019 CombatController (layout)
class CombatController {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    uint32_t hTarget_iBits;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    NiPointer<Actor> spCachedAttacker;
};


// The per-instance data of an object.  src: PC_PDB_2019 TBO_InstanceData
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* pObj;
};

class EnchantmentItem;

// An armor; the bases before the instance data are not modelled.  src: PC_PDB_2019 TESObjectARMO (layout)
class TESObjectARMO : public TESForm {
public:
    // src: PC_PDB_2019 TESObjectARMO::InstanceData
    class InstanceData : public TBO_InstanceData {
    public:
        void* pEnchantments;
        void* pMaterialSwapA;
        BGSBlockBashData* pBlockBashData;
        BGSKeywordForm* pKeywords;
        void* pDamageTypesA;
        void* pActorValuesA;
        float fWeight;
        float fColorRemappingIndex;
        uint32_t uiValue;
        uint32_t uiHealth;
        int32_t eStaggerRating;
        uint16_t usRating;
        uint16_t usIndex;
    };

    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName_StringData_pData;
    uint64_t unk078;
    uint64_t pFormRace;
    uint64_t unk088;
    uint64_t pFormEnchanting;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t pData;
    uint64_t unk0b0;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t ConstraintTemplate_cModel_pData;
    uint64_t ConstraintTemplate_pTexturesA;
    uint64_t ConstraintTemplate_pMaterialsA;
    uint64_t ConstraintTemplate_pAddonsA;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t pEquipSlot;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t pKeywordsA;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t pInstanceNamingRules;
    InstanceData data;
};

// An object with its instance data.  src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 BGSObjectInstanceT<TESObjectARMO>
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

// src: PC_PDB_2019 CombatInventoryItemShield
class CombatInventoryItemShield {
public:
    static float CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectARMO>& arShield);
};

// The shield's score is its armor rating.
// src: PC_PDB_2019 0x14104f360
float CombatInventoryItemShield::CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectARMO>& arShield)
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    return static_cast<float>(arShield.spInstanceData.pObj
        ? static_cast<const TESObjectARMO::InstanceData*>(arShield.spInstanceData.pObj)->usRating
        : static_cast<const TESObjectARMO*>(arShield.pObject)->data.usRating);
}
}   // namespace ns_CombatInventoryItemShield_CalculateScore_BGSObjectInstanceT

// @f4 0x14104f800  game/ai/combat/CombatInventoryItem.cpp:592
namespace ns_CombatInventoryItemOneHandedBlock_CheckShouldEquip {
class Actor;
class CombatAimController;
class CombatArea;
class CombatBehaviorController;
class CombatBlackboard;
class CombatController;
class CombatGroup;
class CombatInventory;
class CombatObject;
class CombatTargetSelector;
class CombatViewController;
class HandleManager;
class TESCombatStyle;

template <int Bits1, int Bits2>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : m_uiHandle(arOther.m_uiHandle)
    {
    }
};

template <typename T, typename HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleType
{
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <typename T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) {}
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
                _InterlockedIncrement(&apObject->handleRef.m_uiRefCount);
            T* pPrevious = m_pObject;
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr);
};

// One slot of the global handle table: age and in-use bits plus the object's handle-reference base.
struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <typename T, typename Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr)
{
    const uint32_t uiValue = arHandle.m_uiHandle;
    if (uiValue == 0)
    {
        arSmartPtr = 0;
        return false;
    }

    const uint32_t uiIndex = uiValue & 0x1fffff;
    const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    arSmartPtr = rEntry.pObject ? T::FromHandleRef(rEntry.pObject) : 0;
    if ((rEntry.uiBits & 0x4000000) != 0 && (rEntry.uiBits & 0x3e00000) == (uiValue & 0x3e00000) &&
        (static_cast<uint32_t>(arSmartPtr.m_pObject->handleRef.m_uiRefCount) >> 11) == uiIndex)
    {
        return true;
    }
    arSmartPtr = 0;
    return false;
}

struct ActorFormHeader
{
    void* vftable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint32_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPad0;
    uint16_t formPad1;
};

struct ActorRefBody
{
    uint64_t animationGraphHolder0;
    uint64_t animationGraphHolder1;
    uint64_t animationGraphHolder2;
    uint64_t animationGraphHolder3;
    uint64_t animationGraphHolder4;
    uint64_t animationGraphHolder5;
    uint64_t animationGraphHolder6;
    uint64_t animationGraphHolder7;
    uint64_t animationGraphHolder8;
    uint64_t animationGraphHolder9;
    uint64_t animationGraphHolder10;
    uint64_t animationGraphHolder11;
    uint64_t animationGraphHolder12;
    uint64_t animationGraphHolder13;
    uint64_t animationGraphHolder14;
    uint64_t animationGraphHolder15;
    uint64_t animationGraphHolder16;
    uint64_t animationGraphHolder17;
    uint64_t animationGraphHolder18;
    uint64_t animationGraphHolder19;
    uint64_t animationGraphHolder20;
    uint64_t animationGraphHolder21;
    uint64_t animationGraphHolder22;
    uint64_t animationGraphHolder23;
    uint64_t refState0;
    uint64_t refState1;
    uint64_t refState2;
    uint64_t refState3;
    uint64_t refState4;
    uint64_t refState5;
    uint64_t refState6;
    uint64_t refState7;
    uint64_t refState8;
    uint64_t refState9;
    uint64_t refState10;
    uint64_t refState11;
    uint64_t refState12;
    uint64_t refState13;
    uint64_t refState14;
    uint64_t refState15;
    uint64_t actorValues0;
    uint64_t actorValues1;
    uint64_t actorValues2;
    uint64_t actorValues3;
    uint64_t actorValues4;
    uint64_t actorValues5;
    uint64_t actorValues6;
    uint64_t actorValues7;
    uint64_t actorValues8;
    uint64_t actorValues9;
    uint64_t actorValues10;
    uint64_t actorValues11;
    uint64_t actorValues12;
    uint64_t actorValues13;
    uint64_t actorValues14;
    uint64_t actorValues15;
    uint64_t actorValues16;
    uint64_t actorValues17;
    uint64_t actorValues18;
    uint64_t actorValues19;
    uint64_t actorData0;
    uint64_t actorData1;
    uint64_t actorData2;
    uint64_t actorData3;
    uint64_t actorData4;
    uint64_t actorData5;
    uint64_t actorData6;
    uint64_t actorData7;
    uint64_t actorData8;
    uint64_t actorData9;
    uint64_t actorData10;
    uint64_t actorData11;
    uint64_t actorData12;
    uint64_t actorData13;
    uint64_t actorData14;
    uint64_t actorData15;
    uint64_t actorData16;
    uint64_t actorData17;
    uint64_t actorData18;
    uint64_t actorData19;
    uint64_t actorData20;
    uint64_t actorData21;
    uint64_t actorData22;
    uint64_t actorData23;
    uint64_t actorData24;
    uint64_t actorData25;
    uint64_t actorData26;
    uint64_t actorData27;
    uint64_t actorData28;
    uint64_t actorData29;
};



extern const BGSEquipIndex BGSEquipIndex_DEFAULT;

class TESObjectREFR
{
public:
    const BGSEquipSlot* GetEquipSlot(BGSEquipIndex aIndex) const;
};

class Actor : public TESObjectREFR
{
public:
    ActorFormHeader formHeader;
    BSHandleRefObject handleRef;
    ActorRefBody body;
    AIProcess* pCurrentProcess;

    void DecRefCount() { handleRef.DecRefCount(); }

    static Actor* FromHandleRef(BSHandleRefObject* apObject)
    {
        return reinterpret_cast<Actor*>(reinterpret_cast<uint8_t*>(apObject) - 0x20);
    }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long m_uiRefCount;

    long DecRefCount()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

class TESForm
{
public:
    virtual ~TESForm();
};

class TESObjectWEAP : public TESForm
{
public:
    uint8_t weaponBody[0x2c7];
    uint8_t ucWeaponType;

    // Hand-to-hand (0) and dagger (2) weapons do not block.
    bool CanBlock() const { return ucWeaponType != 0 && ucWeaponType != 2; }
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && p->DecRefCount() == 0)
            delete p;
    }

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && pInstanceData == arOther.pInstanceData;
    }
};


struct CachedActorHandle
{
    Actor* pCached;
    BSPointerHandle<Actor> hHandle;

    CachedActorHandle(Actor* apCached, BSPointerHandle<Actor> ahHandle)
        : pCached(apCached)
        , hHandle(apCached ? BSUntypedPointerHandle_21_5_hNull : ahHandle)
    {
    }
};

struct CachedActorPtr
{
    NiPointer<Actor> spSmartPtr;
    Actor* pActor;

    CachedActorPtr(const CachedActorHandle& arSource)
    {
        if (arSource.hHandle.m_uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hHandle, spSmartPtr);
            pActor = spSmartPtr.get();
        }
        else
        {
            pActor = arSource.pCached;
        }
    }

    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }
};

struct CombatEventSource
{
    void* vftable;
    uint64_t eventSinks0;
    uint64_t eventSinks1;
    uint64_t eventSinks2;
    uint64_t eventLock0;
    uint64_t eventLock1;
    uint64_t eventState0;
    uint64_t eventState1;
};

struct CombatBehaviorTreeMapStorage
{
    uint64_t tableSize;
    uint64_t tableFreeCount;
    uint64_t tableFreeOffset;
    uint64_t tableSentinel;
    uint64_t tableAllocator;
    uint64_t tableEntries;
};

struct CombatArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    uint32_t eCurrentStance;
    uint32_t eDesiredStance;
    uint32_t stancePad;
    TESCombatStyle* pCurrentCombatStyle;
    float updateTimerEnd;
    float updateTimerLength;
    float fLowMovementDelta;
    uint32_t moveDeltaPad;
    CombatArrayStorage AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    CombatArrayStorage ViewControllerArray;
    CombatViewController* pActiveViewController;
    CombatArrayStorage CombatAreaArray;
    CombatArea* pActiveCombatArea;
    CombatArrayStorage TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    CombatArrayStorage CombatObjectArray;
    CombatBehaviorTreeMapStorage BehaviorTreeMap;
    uint32_t uiCacheCount;
    uint32_t cacheCountPad;
    Actor* spCachedAttacker;

    bool IsFleeing() const;
    CombatInventory* GetCombatInventory() const { return pCombatInventory; }

    CachedActorHandle GetAttackerHandle() const
    {
        return CachedActorHandle(spCachedAttacker, hAttacker);
    }
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    uint64_t refCount;
    BGSObjectInstance kItem;
    uint32_t uiScore;
    uint32_t uiReserved : 4;
    uint32_t eItemType : 4;
    uint32_t uiUnusedBits : 24;

    BGSObjectInstance GetObjectInstance() const { return kItem; }
};

class CombatEquipment
{
public:
    CombatInventoryItem* GetItem(uint16_t ausSlot) const;
};

namespace CombatInventoryItemSlot
{
    struct Slots
    {
        uint16_t usPrimary;
        uint16_t usSecondary;

        Slots() {}
    };
}

class CombatInventory
{
public:
    uint8_t inventoryBody[0x160];
    CombatEquipment kEquipment;

    CombatInventoryItemSlot::Slots GetSlots(const BGSEquipSlot* apSlot) const;
};

class CombatInventoryItemShield : public CombatInventoryItem
{
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItemShield
{
public:
    virtual bool CheckShouldEquip(CombatController* apCombatController) const;
};

// src: PC_PDB_2019 0x14104f800
bool CombatInventoryItemOneHandedBlock::CheckShouldEquip(CombatController* apCombatController) const
{
    bool bShouldEquip = false;
    if (!apCombatController->IsFleeing())
    {
        CachedActorPtr spattacker(apCombatController->GetAttackerHandle());
        CombatInventoryItemSlot::Slots primarySlots =
            apCombatController->GetCombatInventory()->GetSlots(spattacker->GetEquipSlot(BGSEquipIndex_DEFAULT));
        CombatInventoryItem* pItem = apCombatController->GetCombatInventory()->kEquipment.GetItem(primarySlots.usPrimary);
        if (pItem && pItem->eItemType == 1)
        {
            TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(pItem->GetObjectInstance().pObject);
            if (pWeapon->CanBlock())
                bShouldEquip = true;
        }
    }
    return bShouldEquip;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_CheckShouldEquip

// @f4 0x14104fb20  game/ai/combat/CombatInventoryItem.cpp:645
namespace ns_CombatInventoryItemTorch_CalculateScore_TESObjectLIGH {


class TESFileArray;





class ActorValueInfo;


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }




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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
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
    CombatHandlePtrProxy() : pPointer(0) {}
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



extern const float real_3c23d70a;

class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178
};

class TESObjectLIGH;

class CombatInventoryItemTorch
{
public:
    static float CalculateScore(CombatController* apCombatController, TESObjectLIGH*);
};

// src: PC_PDB_2019 0x14104fb20
float CombatInventoryItemTorch::CalculateScore(CombatController* apCombatController, TESObjectLIGH*)
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    ActorValue& rActorValues = ActorValue::QInstance();
    return spattacker.pPointer->GetActorValue(*rActorValues.pBLOCK) * real_3c23d70a;
}
}   // namespace ns_CombatInventoryItemTorch_CalculateScore_TESObjectLIGH

// @f4 0x14104fd20  game/ai/combat/CombatInventoryItem.cpp:663
namespace ns_CombatInventoryItemTorch_CheckShouldEquip {
class Actor;
class AIProcess;
class CombatAimController;
class CombatArea;
class CombatController;
class CombatObject;
class CombatTargetSelector;

template <int Bits1, int Bits2>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : m_uiHandle(arOther.m_uiHandle)
    {
    }
};

template <typename T, typename HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleType
{
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;


template <typename T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr);
};

struct ActorFormHeader
{
    void* vftable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint32_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPad0;
    uint16_t formPad1;
};

struct ActorRefBody
{
    uint64_t animationGraphHolder0;
    uint64_t animationGraphHolder1;
    uint64_t animationGraphHolder2;
    uint64_t animationGraphHolder3;
    uint64_t animationGraphHolder4;
    uint64_t animationGraphHolder5;
    uint64_t animationGraphHolder6;
    uint64_t animationGraphHolder7;
    uint64_t animationGraphHolder8;
    uint64_t animationGraphHolder9;
    uint64_t animationGraphHolder10;
    uint64_t animationGraphHolder11;
    uint64_t animationGraphHolder12;
    uint64_t animationGraphHolder13;
    uint64_t animationGraphHolder14;
    uint64_t animationGraphHolder15;
    uint64_t animationGraphHolder16;
    uint64_t animationGraphHolder17;
    uint64_t animationGraphHolder18;
    uint64_t animationGraphHolder19;
    uint64_t animationGraphHolder20;
    uint64_t animationGraphHolder21;
    uint64_t animationGraphHolder22;
    uint64_t animationGraphHolder23;
    uint64_t refState0;
    uint64_t refState1;
    uint64_t refState2;
    uint64_t refState3;
    uint64_t refState4;
    uint64_t refState5;
    uint64_t refState6;
    uint64_t refState7;
    uint64_t refState8;
    uint64_t refState9;
    uint64_t refState10;
    uint64_t refState11;
    uint64_t refState12;
    uint64_t refState13;
    uint64_t refState14;
    uint64_t refState15;
    uint64_t actorValues0;
    uint64_t actorValues1;
    uint64_t actorValues2;
    uint64_t actorValues3;
    uint64_t actorValues4;
    uint64_t actorValues5;
    uint64_t actorValues6;
    uint64_t actorValues7;
    uint64_t actorValues8;
    uint64_t actorValues9;
    uint64_t actorValues10;
    uint64_t actorValues11;
    uint64_t actorValues12;
    uint64_t actorValues13;
    uint64_t actorValues14;
    uint64_t actorValues15;
    uint64_t actorValues16;
    uint64_t actorValues17;
    uint64_t actorValues18;
    uint64_t actorValues19;
    uint64_t actorData0;
    uint64_t actorData1;
    uint64_t actorData2;
    uint64_t actorData3;
    uint64_t actorData4;
    uint64_t actorData5;
    uint64_t actorData6;
    uint64_t actorData7;
    uint64_t actorData8;
    uint64_t actorData9;
    uint64_t actorData10;
    uint64_t actorData11;
    uint64_t actorData12;
    uint64_t actorData13;
    uint64_t actorData14;
    uint64_t actorData15;
    uint64_t actorData16;
    uint64_t actorData17;
    uint64_t actorData18;
    uint64_t actorData19;
    uint64_t actorData20;
    uint64_t actorData21;
    uint64_t actorData22;
    uint64_t actorData23;
    uint64_t actorData24;
    uint64_t actorData25;
    uint64_t actorData26;
    uint64_t actorData27;
    uint64_t actorData28;
    uint64_t actorData29;
};

class Actor
{
public:
    ActorFormHeader formHeader;
    BSHandleRefObject handleRef;
    ActorRefBody body;
    AIProcess* pCurrentProcess;

    void DecRefCount() { handleRef.DecRefCount(); }
    bool CalculateDarkEnoughForTorch();
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long m_uiRefCount;

    long DecRefCount()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && p->DecRefCount() == 0)
            delete p;
    }

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && pInstanceData == arOther.pInstanceData;
    }
};

class AIProcess
{
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
};

struct CachedActorHandle
{
    Actor* pCached;
    BSPointerHandle<Actor> hHandle;

    CachedActorHandle(Actor* apCached, BSPointerHandle<Actor> ahHandle)
        : pCached(apCached)
        , hHandle(apCached ? BSUntypedPointerHandle_21_5_hNull : ahHandle)
    {
    }
};

struct CachedActorPtr
{
    NiPointer<Actor> spSmartPtr;
    Actor* pActor;

    CachedActorPtr(const CachedActorHandle& arSource)
    {
        if (arSource.hHandle.m_uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hHandle, spSmartPtr);
            pActor = spSmartPtr.get();
        }
        else
        {
            pActor = arSource.pCached;
        }
    }

    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }
};


struct CombatBehaviorTreeMapStorage
{
    uint64_t tableSize;
    uint64_t tableFreeCount;
    uint64_t tableFreeOffset;
    uint64_t tableSentinel;
    uint64_t tableAllocator;
    uint64_t tableEntries;
};

struct CombatArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    uint32_t eCurrentStance;
    uint32_t eDesiredStance;
    uint32_t stancePad;
    TESCombatStyle* pCurrentCombatStyle;
    float updateTimerEnd;
    float updateTimerLength;
    float fLowMovementDelta;
    uint32_t moveDeltaPad;
    CombatArrayStorage AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    CombatArrayStorage ViewControllerArray;
    CombatViewController* pActiveViewController;
    CombatArrayStorage CombatAreaArray;
    CombatArea* pActiveCombatArea;
    CombatArrayStorage TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    CombatArrayStorage CombatObjectArray;
    CombatBehaviorTreeMapStorage BehaviorTreeMap;
    uint32_t uiCacheCount;
    uint32_t cacheCountPad;
    Actor* spCachedAttacker;

    bool IsFleeing() const;

    CachedActorHandle GetAttackerHandle() const
    {
        return CachedActorHandle(spCachedAttacker, hAttacker);
    }
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    uint64_t refCount;
    BGSObjectInstance kItem;
    uint64_t itemPadding;
    BGSEquipSlot* pEquipSlot;
    uint64_t scoreData;

    BGSObjectInstance GetObjectInstance() const { return kItem; }
};

class CombatInventoryItemTorch : public CombatInventoryItem
{
public:
    float fMaxRange;

    virtual bool CheckShouldEquip(CombatController* apCombatController) const;
};

// src: PC_PDB_2019 0x14104fd20
bool CombatInventoryItemTorch::CheckShouldEquip(CombatController* apCombatController) const
{
    if (!apCombatController->IsFleeing())
    {
        CachedActorPtr spattacker(apCombatController->GetAttackerHandle());
        bool bEquipped;
        {
            BGSObjectInstance item = GetObjectInstance();
            AIProcess* pProcess = spattacker->pCurrentProcess;
            bEquipped = (item == pProcess->GetEquippedItem(pEquipSlot));
        }
        if (bEquipped)
            return true;
        return spattacker->CalculateDarkEnoughForTorch();
    }
    return false;
}
}   // namespace ns_CombatInventoryItemTorch_CheckShouldEquip

// @f4 0x14104ffe0  game/ai/combat/CombatInventoryItem.cpp:706
#pragma push_macro("LocalBGSObjectInstance")
#pragma push_macro("LocalCombatInventoryItemMagic")
#pragma push_macro("LocalCombatInventoryItem")
#pragma push_macro("LocalCombatRange")
#pragma push_macro("LocalNiRefObject")
#pragma push_macro("LocalTBO_InstanceData")
namespace ns_CombatInventoryItemMagic_ctor_TESForm {
#define LocalNiRefObject NiRefObject
#define LocalTBO_InstanceData TBO_InstanceData
#define LocalBGSObjectInstance BGSObjectInstance
#define LocalCombatInventoryItem CombatInventoryItem
#define LocalCombatInventoryItemMagic CombatInventoryItemMagic
#define LocalCombatRange CombatRange

extern volatile long NiRefObject_ms_uiObjects;   // live LocalNiRefObject count

class TESForm;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class LocalNiRefObject
{
public:
    LocalNiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~LocalNiRefObject() throw();

    volatile long refCount;   // 0x08
};

class LocalTBO_InstanceData : public LocalNiRefObject
{
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class LocalBGSObjectInstance
{
public:
    LocalBGSObjectInstance(TESForm* apObject, LocalTBO_InstanceData* apInstanceData) throw();
    LocalBGSObjectInstance(const LocalBGSObjectInstance& arOther) throw();
    ~LocalBGSObjectInstance() throw()
    {
        LocalTBO_InstanceData* p = pInstanceData;
        if (p && AtomicDecrement(&p->refCount) == 0)
            delete p;
    }

    TESForm* pObject;
    LocalTBO_InstanceData* pInstanceData;
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class LocalCombatInventoryItem : public LocalNiRefObject
{
public:
    LocalCombatInventoryItem(const LocalBGSObjectInstance& aItem, float afScore) throw()
        : item(aItem), fScore(afScore), v24(0), v28(0), v30(0) {}
    virtual ~LocalCombatInventoryItem() throw();

    LocalBGSObjectInstance item;    // 0x10
    float fScore;              // 0x20
    uint32_t v24;
    void* v28;
    uint32_t v30;
};

struct LocalCombatRange
{
    LocalCombatRange() throw() : a(0), b(0) {}
    float a;
    float b;
    float c;
};

// src: RTTI (vtable ??_7CombatInventoryItemMagic@@6B@)
class LocalCombatInventoryItemMagic : public LocalCombatInventoryItem
{
public:
    LocalCombatInventoryItemMagic(TESForm* apItem, float afScore) throw();
    virtual ~LocalCombatInventoryItemMagic() throw();
    static LocalBGSObjectInstance MakeInst(TESForm* p) { LocalBGSObjectInstance r(p, 0); return r; }

    void* pEffect;
    float fDuration;
    float fMagnitude;
    float fCost;
    LocalCombatRange Range;
};

// addr: 0x14104ffe0
// src: PC_PDB_2019 0x14104ffe0

LocalCombatInventoryItemMagic::LocalCombatInventoryItemMagic(TESForm* apItem, float afScore) throw()
    : LocalCombatInventoryItem(MakeInst(apItem), afScore), pEffect(0), fDuration(0), fMagnitude(0), fCost(0)
{
}
}   // namespace ns_CombatInventoryItemMagic_ctor_TESForm
#pragma pop_macro("LocalBGSObjectInstance")
#pragma pop_macro("LocalCombatInventoryItemMagic")
#pragma pop_macro("LocalCombatInventoryItem")
#pragma pop_macro("LocalCombatRange")
#pragma pop_macro("LocalNiRefObject")
#pragma pop_macro("LocalTBO_InstanceData")

// @f4 0x1410500a0  game/ai/combat/CombatInventoryItem.cpp:730
namespace ns_CombatInventoryItemMagic_GetResource {
class ActorValueInfo;
class MagicItem;

namespace MagicSystem {
enum CastingSource { kLeftHand, kRightHand, kOther, kInstant };
}

class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits) { this->iBits = bits; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// PDB: static member BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer; written as a
// free function (rule 1: no class or template member as a second body), same parameters and body.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &aHandle,
                   NiPointer<Actor> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *actor, ActorHandle ref)
      : direct(actor), handle(actor ? BSUntypedPointerHandle_21_5_hNull : ref) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
class CombatController {
public:
    char controllerData[0x68];
    ActorHandle hAttacker, hTarget;
    char combatState[0x108];
    Actor* spCachedAttacker;
};
struct CombatInventoryItemResource {
    const ActorValueInfo* pActorValue;
    float fValue;
    CombatInventoryItemResource(const ActorValueInfo* av, float v) : pActorValue(av), fValue(v) {}
};

// The listing passes the +0x28 slot pointer (8-byte load into rdx), not a 4-byte BGSEquipIndex as the PDB prototype says.
extern MagicSystem::CastingSource Actor_GetMagicCastingSource_BGSEquipSlot(const Actor* apActor, const BGSEquipSlot* apSlot);
namespace MagicUtilities {
const ActorValueInfo* GetAssociatedResource(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
}

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetMinRange();
    virtual void GetMaxRange();
    virtual void GetOptimalRange();
    virtual void GetEquipRange();
    virtual void CalculateScore();
    virtual void Clone();
    virtual void CheckBusy();
    virtual void CheckShouldEquip();
    virtual void GetResource();
    virtual void Equip();
    virtual void Unequip();
    virtual void IsValid();
    virtual void GetDescription();
    virtual void GetType();
    virtual void GetEquipType();
    virtual void GetCategory();
    virtual void Unk15();
    char itemHeader[0x20];
    const BGSEquipSlot* pEquipSlot;
    char itemState[0x38 - 0x30];
};
class EffectItem;
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    // vtable slot 22 (call [rax + 0xb0]); the other slots are placeholders
    virtual const MagicItem* GetMagicItem() const;
    virtual bool GetResource(CombatController* apCombatController, CombatInventoryItemResource& arResource) const;
    EffectItem* pEffect;
    float fDuration, fMagnitude, fCost;
};

// src: PC_PDB_2019 0x1410500a0
bool CombatInventoryItemMagic::GetResource(CombatController* apCombatController, CombatInventoryItemResource& arResource) const {
    bool bResult = false;
    if (!(fCost <= 0.0f)) {
        ActorRef spattacker(ActorSource(apCombatController->spCachedAttacker, apCombatController->hAttacker));
        MagicSystem::CastingSource source = Actor_GetMagicCastingSource_BGSEquipSlot(spattacker.actor, pEquipSlot);
        arResource = CombatInventoryItemResource(MagicUtilities::GetAssociatedResource(GetMagicItem(), source), fCost);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatInventoryItemMagic_GetResource

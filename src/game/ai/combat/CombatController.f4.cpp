// Functions of game/ai/combat/CombatController in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "AITimer.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <new>
#include <stdlib.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "shared/ActorStance.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatEvent.h"
#include "shared/CombatEventT.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/CombatViewController.h"
#include "shared/HandleManager.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTSingletonImplicit.h"
#include "shared/TESObjectWEAP.h"
#include "NiAVObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/CombatPtr.h"
#include "shared/ActorHandle.h"
#include "shared/IAIWorldLocation.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSObjectInstanceT.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/CombatBehaviorController.h"
#include "types/TESCombatStyle.h"
#include "types/TESPackage.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectBase.h"
#include "types/CombatEventSource.h"
#include "types/BGSWorldLocation.h"
#include "types/ExtraDataList.h"
#include "types/CombatDelegateBase.h"
#include "types/CombatDialogueManager.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BGSLocation.h"
#include "types/CombatManager.h"
#include "types/CombatBehaviorTreeManager.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BaseExtraList.h"
#include "types/BSAnimationGraphManager.h"
#include "enums/ACTOR_COMBAT_STATE.h"

// @f4 0x14089cc70  game/ai/combat/CombatController.cpp:154
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatController_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    T* pObject;
};

class HandleManager;

template <class T, class H = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const ActorHandle& handle, NiPointer<T>& smartPointer);
};

class CombatPtr {
public:
    void* pData;
    void* pData2;
};

void CombatPtr_ctor(CombatPtr* out, void* controller);
void Actor_ClearLookAtTarget(Actor* actor);

class TESDataHandler {
public:
    unsigned char pad_0000[0x100d];
    bool bFlag100d;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;
extern uint32_t CombatEventT_CombatPathStartedEvent_uiEventID;

template <class T>
inline void GameDelete(T* object) {
    if (object) {
        object->~T();
        MemoryManager::Instance().Deallocate(object, false);
    }
}

class CombatGroup {
public:
    void DecrementAttackerCount(Actor* attacker);
    void RemoveMember(Actor* member);
};
class CombatState { public: ~CombatState(); };
class CombatInventory { public: ~CombatInventory(); };
class CombatBlackboard { public: ~CombatBlackboard(); };
class CombatBehaviorController { public: ~CombatBehaviorController(); };

class CombatAimController {
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetObjectType(); virtual void SaveGame(); virtual void LoadGame();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void CheckExactAim(); virtual void GetTargetLocation(); virtual void Update(); virtual void ClearCombatController();
};
class CombatViewController {
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetObjectType(); virtual void SaveGame(); virtual void LoadGame();
    virtual void Update(); virtual void ClearCombatController();
};
class CombatArea : public NiRefObject {
public:
    virtual void GetObjectType(); virtual void SaveGame(); virtual void LoadGame(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void CheckStraightLine(); virtual void GetWorldLocation(); virtual void SetupPathingRequest(); virtual void CalculateDistance();
    virtual void Update(); virtual void ClearCombatController();
};
class CombatTargetSelector : public NiRefObject {
public:
    virtual void GetObjectType(); virtual void SaveGame(); virtual void LoadGame(); virtual void Update(); virtual void SelectTarget();
    virtual void ClearCombatController();
};
class CombatObject : public NiRefObject {};
class CombatDelegateBase;

template <class T>
struct BSTArrayTrivial {
    static const bool value = false;
};
template <class T> struct BSTArrayTrivial<T*> { static const bool value = true; };

template <class T, bool Trivial = BSTArrayTrivial<T>::value>
struct BSTArrayDestructHelper {
    static void Destruct(T* apData, uint32_t aCount) {
        for (uint32_t i = 0; i < aCount; ++i) {
            apData[i].~T();
        }
    }
};
template <class T>
struct BSTArrayDestructHelper<T, true> {
    static void Destruct(T*, uint32_t) {}
};

template <class T>
class CombatArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~CombatArray() {
        T* pBuf = static_cast<T*>(data);
        if (pBuf) {
            BSTArrayDestructHelper<T>::Destruct(pBuf, size);
            Deallocate();
            size = 0;
        }
    }
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    void* QBuffer() { return (uiCapacity & 0x80000000) ? &pHeap : pHeap; }
    uint32_t uiCapacity;
    void* pHeap;
    unsigned char pad_0010[0x28];
};

class CombatDelegateArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~CombatDelegateArray() {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
};

struct DelegateEntry {
    uint32_t uiKey;
    CombatDelegateArray* pValue;
    DelegateEntry* pNext;
};

struct _BSTScatterTableBase_dtor_CombatController_2 {
    ~_BSTScatterTableBase_dtor_CombatController_2();
    unsigned char data[0x28];
};

struct _BSTScatterTableBase_dtor_CombatDelegateBase {
    ~_BSTScatterTableBase_dtor_CombatDelegateBase();
    uint32_t uiPad;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorPad;
    DelegateEntry* pEntries;
    void* pPad;
};

struct DelegateMap : _BSTScatterTableBase_dtor_CombatDelegateBase {
    __forceinline ~DelegateMap() {
        if (pEntries) {
            DelegateEntry* entry = pEntries;
            uint32_t i = uiCapacity;
            while (i != 0) {
                --i;
                if (entry->pNext) {
                    GameDelete(entry->pValue);
                    entry->pNext = 0;
                }
                ++entry;
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }
};

class CombatEventSource {
public:
    __forceinline ~CombatEventSource() {}
protected:
    void Unregister(uint32_t event, const CombatPtr& ptr);

    void* pLock;
    DelegateMap DelegateTable;
    void* pPad38;
};

template <class T>
struct CombatHandlePtrProxy {
    CombatHandlePtrProxy(T* apObj, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle)
        : pObject(apObj) {
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >* pH = apObj ? &BSUntypedPointerHandle_21_5_hNull : &aHandle;
        hObject.iBits = pH->iBits;
    }
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
struct CombatHandlePtr {
    explicit CombatHandlePtr(const CombatHandlePtrProxy<T>& aProxy) : spObject() {
        if (aProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aProxy.hObject, spObject);
            pObject = spObject.pObject;
        } else {
            pObject = aProxy.pObject;
        }
    }
    T* get() const { return pObject; }
    NiPointer<T> spObject;
    T* pObject;
};

class CombatController : public CombatEventSource {
public:
    ~CombatController();
    bool UpdateStance();

    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.pObject, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.pObject, hTarget);
    }

    CombatGroup* pCombatGroup;                              // 0x40
    CombatState* pCombatState;                              // 0x48
    CombatInventory* pCombatInventory;                      // 0x50
    CombatBlackboard* pCombatBlackboard;                    // 0x58
    CombatBehaviorController* pBehaviorController;          // 0x60
    ActorHandle hAttacker;                                  // 0x68
    ActorHandle hTarget;                                    // 0x6c
    unsigned char pad_0070[0x28];
    CombatArray<CombatAimController*> AimControllerArray;   // 0x98
    unsigned char pad_00b0[0x10];
    CombatArray<CombatViewController*> ViewControllerArray; // 0xc0
    CombatViewController* pActiveViewController;            // 0xd8
    CombatArray<NiPointer<CombatArea> > CombatAreaArray;    // 0xe0
    CombatArea* pActiveCombatArea;                          // 0xf8
    CombatArray<CombatTargetSelector*> TargetSelectorArray; // 0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;// 0x118
    CombatTargetSelector* pActiveTargetSelector;            // 0x120
    CombatArray<NiPointer<CombatObject> > CombatObjectArray;// 0x128
    void* pBehaviorTreeMapPad;                              // 0x140
    _BSTScatterTableBase_dtor_CombatController_2 BehaviorTreeMap;                         // 0x148
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

// src: PC_PDB_2019 0x14089cc70
CombatController::~CombatController() {
    CombatPtr attackerPtr;
    CombatPtr_ctor(&attackerPtr, this);
    Unregister(CombatEventT_CombatPathStateChangeEvent_uiEventID, attackerPtr);
    CombatPtr targetPtr;
    CombatPtr_ctor(&targetPtr, this);
    Unregister(CombatEventT_CombatPathStartedEvent_uiEventID, targetPtr);

    CombatHandlePtr<Actor> spattacker(GetAttacker());
    CombatHandlePtr<Actor> sptarget(GetTarget());

    Actor* attacker = spattacker.get();
    Actor* target = sptarget.get();

    if (attacker && target && pCombatGroup && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bFlag100d)
        pCombatGroup->DecrementAttackerCount(target);

    GameDelete(pBehaviorController);
    UpdateStance();

    if (attacker && pCombatGroup)
        pCombatGroup->RemoveMember(attacker);

    GameDelete(pCombatState);
    GameDelete(pCombatInventory);
    GameDelete(pCombatBlackboard);

    for (uint32_t i = 0; i < AimControllerArray.size; ++i)
        AimControllerArray[i]->ClearCombatController();

    {
        CombatArray<CombatViewController*>& rViews = this ? ViewControllerArray : ViewControllerArray;
        struct Iter { CombatViewController** p; };
        Iter it = { rViews.begin() };
        Iter* pIt = &it;
        CombatViewController** end = rViews.end();
        for (; pIt->p != end; ++pIt->p)
            (*pIt->p)->ClearCombatController();
    }

    for (uint32_t i = 0; i < CombatAreaArray.size; ++i)
        CombatAreaArray[i].pObject->ClearCombatController();

    for (uint32_t i = 0; i < TargetSelectorArray.size; ++i)
        TargetSelectorArray[i]->ClearCombatController();

    if (attacker)
        Actor_ClearLookAtTarget(attacker);
}
}   // namespace ns_CombatController_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14089d3b0  game/ai/combat/CombatController.cpp:246
namespace ns_CombatController_Update {
class Actor;
class CombatGroup;
class TESCombatStyle;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};


class TESFile;


// src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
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

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied by value into the lookup proxy.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    bool IsValid() const { return this->iBits != 0; }
};

typedef BSPointerHandle<Actor> ActorHandle;

// The handle that names no object.
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor)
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

// A cached object, or the handle to look it up by when nothing is cached.
template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    ActorHandle handle;

    CombatHandlePtrProxy(T* apCached, const ActorHandle& ahFallback)
        : pObject(apCached)
        , handle(apCached ? BSUntypedPointerHandle_21_5_hNull : ahFallback) {}
};

// Holds a reference to the looked-up object for as long as it is in scope.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) : spObject()
    {
        if (arProxy.handle.IsValid()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.handle, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 (CombatState, reduced)
class CombatState {
public:
    void Update();

    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCombatController;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t fPathStartedTimeStamp_fTimeStamp;
    bool bInitializing;
};

class CombatInventory {
public:
    void Update();
};


// src: PC_PDB_2019 COMBAT_STANCE
enum COMBAT_STANCE {
    COMBAT_STANCE_NONE = 0
};

// src: PC_PDB_2019 (CombatEventSource, reduced)
class CombatEventSource {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    BSSpinLock lock;  // +0x30
    uint64_t unk38;
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController : public CombatEventSource {
public:
    bool CheckShouldUpdate();
    void FirstUpdate();
    bool UpdateStance();
    void Update();

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle()); }

protected:
    void UpdateCombatArea();
    void UpdateAimControllers();
    void UpdateViewControllers();

public:
    CombatGroup* pCombatGroup;                    // +0x40
    CombatState* pCombatState;                    // +0x48
    CombatInventory* pCombatInventory;            // +0x50
    CombatBlackboard* pCombatBlackboard;          // +0x58
    CombatBehaviorController* pBehaviorController;  // +0x60
    ActorHandle hAttacker;                        // +0x68
    ActorHandle hTarget;                          // +0x6c
    ActorHandle hLastTarget;                      // +0x70
    COMBAT_STANCE eCurrentStance;                 // +0x74
    COMBAT_STANCE eDesiredStance;                 // +0x78
    TESCombatStyle* pCurrentCombatStyle;          // +0x80
    uint64_t UpdateTimer;                         // +0x88
    float fLowMovementDelta;                      // +0x90
    uint64_t AimControllerArray[3];               // +0x98
    CombatAimController* pActiveAimController;    // +0xb0
    CombatAimController* pCurrentAimController;   // +0xb8
    uint64_t ViewControllerArray[3];              // +0xc0
    CombatViewController* pActiveViewController;  // +0xd8
    uint64_t CombatAreaArray[3];                  // +0xe0
    CombatArea* pActiveCombatArea;                // +0xf8
    uint64_t TargetSelectorArray[3];              // +0x100
    CombatTargetSelector* spDefaultTargetSelector;  // +0x118
    CombatTargetSelector* pActiveTargetSelector;  // +0x120
    uint64_t CombatObjectArray[3];                // +0x128
    uint64_t BehaviorTreeMap[6];                  // +0x140
    uint32_t uiCacheCount;                        // +0x170
    NiPointer<Actor> spCachedAttacker;            // +0x178
    NiPointer<Actor> spCachedTarget;              // +0x180
    bool bFirstUpdate;                            // +0x188
    bool bStopCombat;                             // +0x189
    bool bStoppingCombat;                         // +0x18a
    bool bPaused;                                 // +0x18b
    bool bInactive;                               // +0x18c
};

// src: PC_PDB_2019 0x14089d3b0
void CombatController::Update()
{
    if (CheckShouldUpdate()) {
        BSAutoLock<BSSpinLock> locker(lock);
        CombatHandlePtr<Actor> spattacker(GetAttacker());
        const bool bWasFirstUpdate = !bFirstUpdate;
        if (!bFirstUpdate) {
            FirstUpdate();
            bFirstUpdate = true;
        }
        pCombatState->Update();
        if (!bStopCombat && !bPaused && !bWasFirstUpdate && !pCombatState->bInitializing) {
            UpdateCombatArea();
            pCombatInventory->Update();
            pBehaviorController->Update();
            UpdateAimControllers();
            UpdateViewControllers();
            if (eCurrentStance != eDesiredStance && eDesiredStance) {
                UpdateStance();
            }
            hLastTarget = hTarget;
        }
    }
}
}   // namespace ns_CombatController_Update

// @f4 0x14089d540  game/ai/combat/CombatController.cpp:285
namespace ns_CombatController_UpdateLow {


class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0xd0];
    ExtraDataList* pExtraDataList;
};

bool Actor_IsPathing(Actor* apActor);


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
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
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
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

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
};

extern float fCombatLowCombatUpdateTime_uValue_str;
extern float AITimer_fTimer;

struct AITimer
{
    float fStartTime;
    float fTargetTime;

    void SetTimer(float afDuration)
    {
        fTargetTime = (AITimer_fTimer + afDuration) - fStartTime;
    }

    float GetEndTime() const { return fStartTime + fTargetTime; }
    void SetLowTimer() { fTargetTime = (AITimer_fTimer + fCombatLowCombatUpdateTime_uValue_str) - fStartTime; }
    bool IsExpired() const
    {
        return (AITimer_fTimer - fStartTime) >= fTargetTime;
    }
};

class CombatState
{
public:
    void UpdateLow();
};


class CombatController
{
public:
    unsigned char pad00[0x48];
    CombatState* pCombatState;
    unsigned char pad50[0x10];
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char pad70[0x18];
    AITimer UpdateTimer;
    float fLowMovementDelta;
    unsigned char pad94[0xe4];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }

    bool CheckShouldUpdate();
    void FirstUpdate();
    void UpdateLow();

protected:
    void UpdateCombatArea();
};

// src: PC_PDB_2019 0x14089d540
void CombatController::UpdateLow()
{
    if (!CheckShouldUpdate())
        return;

    if (!bFirstUpdate)
    {
        FirstUpdate();
        bFirstUpdate = true;
    }

    CombatHandlePtr<Actor> spattacker(GetAttacker());
    CombatHandlePtr<Actor> sptarget(GetTarget());

    if (fLowMovementDelta < 0.0f)
    {
        UpdateTimer.SetLowTimer();
        fLowMovementDelta = 0.0f;
    }

    if (UpdateTimer.IsExpired())
    {
        pCombatState->UpdateLow();
        UpdateCombatArea();
        pBehaviorController->Update();

        if (Actor_IsPathing(spattacker.get()))
        {
            fLowMovementDelta = (AITimer_fTimer - UpdateTimer.GetEndTime()) + fCombatLowCombatUpdateTime_uValue_str;
            spattacker->pExtraDataList->AddBadPositionExtra();
        }

        UpdateTimer.SetLowTimer();
    }
}
}   // namespace ns_CombatController_UpdateLow

// @f4 0x14089d990  game/ai/combat/CombatController.cpp:389
namespace ns_CombatController_TakeHit {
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

    operator T*() const;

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

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this);
}

// A BSTHashMap with the default scatter table; its members are not used here.  src: PC_PDB_2019 (BSTScatterTable layout, 48 bytes)
struct Unknown_HashMap {
    uint64_t uiTraits;
    uint32_t uiUnused08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorState;
    void* pEntries;
};

// A BSTArray<T> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class CombatGroup;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class EffectItem;

// Sent when the actor is hit.  src: PC_PDB_2019 CombatActorHitEvent
class CombatActorHitEvent : public CombatEventT<CombatActorHitEvent> {
public:
    CombatActorHitEvent(Actor* apAttacker, Actor* apTarget) : pAttacker(apAttacker), pTarget(apTarget) {}

    Actor* pAttacker;
    Actor* pTarget;
};

// Sends combat events to registered delegates.  src: PC_PDB_2019 CombatEventSource (layout)
class CombatEventSource {
protected:
    // src: f4decomp_symbols.json (CombatEventSource::NotifyInternal<const CombatActorHitEvent>)
    template <class T>
    bool NotifyInternal(T& arEvent);

public:
    Unknown_HashMap Map;
    uint32_t uiLockOwningThread;
    uint32_t uiLockCount;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;
};


// The combat state of one actor.  src: PC_PDB_2019 CombatController (layout)
class CombatController : public CombatEventSource {
public:
    // src: f4decomp_symbols.json (CombatController::AttackedBy)
    void AttackedBy(Actor* apAttacker);
    void TakeHit(Actor* apAttacker, EffectItem*);

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    int32_t eCurrentStance;
    int32_t eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    Unknown_Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown_Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown_Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown_Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown_Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown_HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// Notes the attacker and tells the listeners that this actor was hit.
// src: PC_PDB_2019 0x14089d990
void CombatController::TakeHit(Actor* apAttacker, EffectItem*)
{
    AttackedBy(apAttacker);
    NotifyInternal<const CombatActorHitEvent>(CombatActorHitEvent(apAttacker, CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker)));
}
}   // namespace ns_CombatController_TakeHit

// @f4 0x14089da50  game/ai/combat/CombatController.cpp:400
namespace ns_CombatController_AttackedBy {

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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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

    operator T*() const;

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

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this);
}

// A BSTHashMap with the default scatter table; its members are not used here.  src: PC_PDB_2019 (BSTScatterTable layout, 48 bytes)
struct Unknown_HashMap {
    uint64_t uiTraits;
    uint32_t uiUnused08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorState;
    void* pEntries;
};

// A BSTArray<T> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};



// The combat state of an actor.  src: PC_PDB_2019 CombatState
class CombatState {
public:
    // src: f4decomp_symbols.json (CombatState::DamagedByAttacker)
    void DamagedByAttacker(Actor*, float afDamage);
};
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

// Sends combat events to registered delegates.  src: PC_PDB_2019 CombatEventSource (layout)
class CombatEventSource {
public:
    Unknown_HashMap Map;
    uint32_t uiLockOwningThread;
    uint32_t uiLockCount;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;
};


// The combat state of one actor.  src: PC_PDB_2019 CombatController (layout)
class CombatController : public CombatEventSource {
public:
    void AttackedBy(Actor* apAttacker);
    // src: f4decomp_symbols.json (CombatController::SetInactive)
    void SetInactive(bool abValue);

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    int32_t eCurrentStance;
    int32_t eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    Unknown_Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown_Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown_Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown_Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown_Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown_HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// Makes the controller active, tells the combat state about the attacker and tells the group that its member was
// attacked.
// src: PC_PDB_2019 0x14089da50
void CombatController::AttackedBy(Actor* apAttacker)
{
    SetInactive(false);
    pCombatState->DamagedByAttacker(apAttacker, 0.0f);
    if (pCombatGroup) {
        pCombatGroup->NotifyMemberAttacked(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker), apAttacker);
    }
}
}   // namespace ns_CombatController_AttackedBy

// @f4 0x14089df70  game/ai/combat/CombatController.cpp:528
namespace ns_CombatController_CheckValidTarget {


// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        enum
        {
            INDEX_MASK = (1u << 21) - 1,
            AGE_MASK = ((1u << 5) - 1) << 21,
            IN_USE_BIT = 1u << 26
        };
        unsigned int iHandle = ahHandle.iBits;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & INDEX_MASK;
            unsigned int uiAge = iHandle & AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & IN_USE_BIT) || (rEntry.iBits & AGE_MASK) != uiAge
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

extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                                             // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        // with a cached pointer the handle is left empty
        hObject.iBits = (apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject).iBits;
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
};


class CombatUtilities
{
public:
    static float CalculateBoundDistanceSquared(const TESObjectREFR& arRef, const NiPoint3& arPoint);
};

extern SettingT<GameSettingCollection> fCombatTargetRefValidMinDistance;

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

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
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
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

template <class T, int N> class BSTSmallArray;

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*, BSTDefaultScatterTable> delegates; // name and value type inferred
    BSSpinLock Lock; // name inferred from Register
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    bool CheckValidTarget(TESObjectREFR& arRef) const;

    CombatGroup* pCombatGroup;                                                   // +40
    class CombatState* pCombatState;                                             // +48
    class CombatInventory* pCombatInventory;                                     // +50
    class CombatBlackboard* pCombatBlackboard;                                   // +58
    class CombatBehaviorController* pBehaviorController;                         // +60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;            // +68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;              // +6C
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;          // +70
    COMBAT_STANCE eCurrentStance;                                                // +74
    COMBAT_STANCE eDesiredStance;                                                // +78
    class TESCombatStyle* pCurrentCombatStyle;                                   // +80
    AITimer UpdateTimer;                                                         // +88
    float fLowMovementDelta;                                                     // +90
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;     // +98
    class CombatAimController* pActiveAimController;                             // +B0
    class CombatAimController* pCurrentAimController;                            // +B8
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;   // +C0
    class CombatViewController* pActiveViewController;                           // +D8
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;       // +E0
    class CombatArea* pActiveCombatArea;                                         // +F8
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;   // +100
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;               // +118
    class CombatTargetSelector* pActiveTargetSelector;                           // +120
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;   // +128
    BSTHashMap<BSFixedString, const CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;      // +140
    unsigned int uiCacheCount;                                                   // +170
    NiPointer<Actor> spCachedAttacker;                                           // +178
    NiPointer<Actor> spCachedTarget;                                             // +180
};

// src: PC_PDB_2019 0x14089df70
bool CombatController::CheckValidTarget(TESObjectREFR& arRef) const
{
    bool bValid = false;
    Actor* pActor = arRef.cFormType == 0x41 ? static_cast<Actor*>(&arRef) : 0;
    if (pActor)
    {
        if (pCombatGroup)
            bValid = pCombatGroup->IsTarget(pActor);
    }
    else
    {
        float fMinDistance = fCombatTargetRefValidMinDistance.uValue.f;
        Actor* pAttacker = CombatHandlePtr<Actor>(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker));
        bValid = CombatUtilities::CalculateBoundDistanceSquared(arRef, pAttacker->data.Location) > fMinDistance * fMinDistance;
    }
    return bValid;
}
}   // namespace ns_CombatController_CheckValidTarget

// @f4 0x14089e060  game/ai/combat/CombatController.cpp:199
namespace ns_CombatController_FirstUpdate {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class Actor;
class CombatController;
extern void CombatInventory_Init(CombatInventory *self);
extern void CombatState_DoInitialUpdate(CombatState *self);
extern void Actor_StopMoving(Actor *self, float afDecelerationMult);
extern int CombatGroup_GetTargetDetectionLevel(CombatGroup const *self, class Actor * apTarget);
extern bool Actor_IsInActiveCombat(Actor const *self);
extern bool CombatGroup_GetTargetObserved(CombatGroup const *self, class Actor * apTarget);
extern bool CombatDialogueManager_StartDialogue_CombatController(CombatDialogueManager const *self, class CombatController * apCombatController, int aiDialogueType, int aiDialogueTopic, bool abInterrupt, float afOverrideTimer);
extern void Actor_NotifyCombatStateChanged(Actor *self, int aeState);
extern CombatDialogueManager *BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  void FirstUpdate();
};

// src: PC_PDB_2019 0x14089e060
void CombatController::FirstUpdate() {
  ActorRef spattacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  CombatInventory_Init(pCombatInventory);
  CombatState_DoInitialUpdate(pCombatState);
  Actor_StopMoving(spattacker.actor, 1.0f);
  ActorRef sptarget(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  if (sptarget.actor) {
    bool detected = CombatGroup_GetTargetDetectionLevel(pCombatGroup, sptarget.actor) > 0;
    if (Actor_IsInActiveCombat(spattacker.actor)) {
      int topic = detected ? 0x42 : (CombatGroup_GetTargetObserved(pCombatGroup, sptarget.actor) ? 0x43 : 0x41);
      CombatDialogueManager_StartDialogue_CombatController(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, this, 5, topic, true, -1.0f);
    }
    Actor_NotifyCombatStateChanged(spattacker.actor, detected ? 1 : 2);
  }
}
}   // namespace ns_CombatController_FirstUpdate

// @f4 0x14089e290  game/ai/combat/CombatController.cpp:1023
namespace ns_CombatController_ShouldStopCombat {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  bool bFirstUpdate, bStopCombat, bStoppingCombat;
  bool ShouldStopCombat();
};
extern bool TESObjectREFR_IsCellAttached(const TESObjectREFR *);
extern bool Actor_IsMeleeAttacking(const Actor *);
extern bool Actor_IsBashing(const Actor *);

// src: PC_PDB_2019 0x14089e290
bool CombatController::ShouldStopCombat() {
  if (bStopCombat)
    return true;
  ActorRef sptarget(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  if (!sptarget.actor) {
    ActorRef spattacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
    if (TESObjectREFR_IsCellAttached(spattacker.actor) &&
        (Actor_IsMeleeAttacking(spattacker.actor) || Actor_IsBashing(spattacker.actor))) {
      bStoppingCombat = true;
      return false;
    }
    return true;
  }
  bStoppingCombat = false;
  return false;
}
}   // namespace ns_CombatController_ShouldStopCombat

// @f4 0x14089e440  game/ai/combat/CombatController.cpp:806
namespace ns_CombatController_SetTarget {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x380 - sizeof(TESObjectREFR)];
  unsigned combatTarget;
  bool IsDead(bool check) {
    struct Methods {
      void *existing[192];
      bool (*isDead)(Actor *, bool);
    };
    return (*reinterpret_cast<Methods **>(this))->isDead(this, check);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
inline ActorHandle GetTargetHandle(Actor *actor) {
  if (actor && !(actor->refCount & 0x3ff))
    return BSUntypedPointerHandle_21_5_hNull;
  return ActorManager::CreateHandle(actor);
}
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatController;
class CombatGroup {
public:
  char data[0x98];
  unsigned targetCount;
};
extern CombatDialogueManager *BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern void CombatGroup_DecrementAttackerCount(CombatGroup *, Actor *);
extern void CombatGroup_IncrementAttackerCount(CombatGroup *, Actor *);
extern bool Actor_IsInActiveCombat(const Actor *);
extern bool CombatDialogueManager_StartDialogue_CombatController(const CombatDialogueManager *, CombatController *,
                          int, int, bool, float);
extern void Actor_NotifyCombatStateChanged(Actor *, int);
extern void CombatController_TargetChanged(CombatController *);
class CombatController {
public:
  char eventSource[0x40];
  CombatGroup *pCombatGroup;
  char stateData[0x20];
  ActorHandle hAttacker, hTarget;
  char behavior[0x100];
  unsigned uiCacheCount;
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
  void SetTarget(Actor *);
};
// src: PC_PDB_2019 0x14089e440
void CombatController::SetTarget(Actor *apTarget) {
  ActorRef spattacker(
      ActorSource(spCachedAttacker.ptr, ActorHandle(hAttacker)));
  ActorRef sptarget(ActorSource(spCachedTarget.ptr, ActorHandle(hTarget)));
  if (apTarget == sptarget.actor)
    return;
  if (sptarget.actor && pCombatGroup)
    CombatGroup_DecrementAttackerCount(pCombatGroup, sptarget.actor);
  hTarget = GetTargetHandle(apTarget);
  spattacker.actor->combatTarget = hTarget.value;
  if (uiCacheCount)
    spCachedTarget.Set(apTarget);
  if (!spattacker.actor->IsDead(false) && sptarget.actor && !apTarget) {
    if (sptarget.actor->IsDead(false) && pCombatGroup->targetCount <= 0u) {
      if (Actor_IsInActiveCombat(spattacker.actor))
        CombatDialogueManager_StartDialogue_CombatController(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, this, 5, 0x46, false, -1.0f);
      Actor_NotifyCombatStateChanged(spattacker.actor, ACTOR_COMBAT_STATE_NONE);
    }
  } else if (apTarget)
    CombatGroup_IncrementAttackerCount(pCombatGroup, apTarget);
  CombatController_TargetChanged(this);
}
}   // namespace ns_CombatController_SetTarget

// @f4 0x14089e680  game/ai/combat/CombatController.cpp:843
namespace ns_CombatController_CanChangeTarget {
extern BGSEquipIndex BGSEquipIndex_INVALID;


class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;

    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;
};

bool Actor_IsMidMeleeAttack(const Actor* apActor);

class CombatTargetSelector
{
public:
    static bool IsValidTarget(Actor* apAttacker, Actor* apTarget);
};


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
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
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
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

    operator T*() const;
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
};

template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    CombatHandlePair<T> pair;
    pair.spObject.m_pObject = 0;
    if (hObject.uiHandle != 0)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, pair.spObject);
        pair.pObject = pair.spObject.m_pObject;
        if (pair.spObject.m_pObject)
            pair.spObject.m_pObject->refObj.DecRefCount();
    }
    else
    {
        pair.pObject = pObject;
    }
    return pair.pObject;
}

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
    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }

    bool CanChangeTarget() const;
};

// src: PC_PDB_2019 0x14089e680
bool CombatController::CanChangeTarget() const
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    if (spattacker->IsStartingAttack(BGSEquipIndex_INVALID) || Actor_IsMidMeleeAttack(spattacker.get()))
    {
        if (CombatTargetSelector::IsValidTarget(spattacker.get(), GetTarget()))
            return false;
    }
    return true;
}
}   // namespace ns_CombatController_CanChangeTarget

// @f4 0x14089ea60  game/ai/combat/CombatController.cpp:359
namespace ns_CombatController_UpdateCurrentCombatStyle {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pData;
};

struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class TESCombatStyle
{
public:
    Block64 blk00;
    Block64 blk40;
    Block64 blk80;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
    unsigned long long unkd8;
    unsigned int uiFlags;

    bool IsDueling() const { return ((uiFlags >> 0) & 1) != 0; }
    bool IsFlanking() const { return ((uiFlags >> 1) & 1) != 0; }
    bool IsCharging() const { return ((uiFlags >> 3) & 1) != 0; }
};

class CombatInventory
{
public:
    Block64 blk00;
    Block64 blk40;
    Block64 blk80;
    Block64 blkc0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned short usFlags;
};


class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    BSHandleRefObject refObj;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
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


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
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

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* operator->() const { return m_pair.pObject; }
};


class CombatBehaviorTreeManager
{
public:
    const CombatBehaviorTree* FindTree(const BSFixedString& arName) const;
};


extern unsigned int S24_CombatController;
extern BSFixedString closeMovement;
extern BSFixedString flankingMovement;
extern BSFixedString chargingMovement;
extern "C" void atexit_CombatController_UpdateCurrentCombatStyle_closeMovement();
extern "C" void atexit_CombatController_UpdateCurrentCombatStyle_flankingMovement();
extern "C" void atexit_CombatController_UpdateCurrentCombatStyle_chargingMovement();

class CombatController
{
public:
    void SetBehaviorTree(const BSFixedString& arName, const CombatBehaviorTree* apTree);
    void ClearBehaviorTree(const BSFixedString& arName);
    void UpdateCurrentCombatStyle();

    Block64 blk00;
    unsigned long long unk40;
    unsigned long long unk48;
    CombatInventory* pCombatInventory;
    unsigned long long unk58;
    unsigned long long unk60;
    ActorHandle hAttacker;
    unsigned int hTarget_iBits;
    unsigned long long unk70;
    unsigned long long unk78;
    TESCombatStyle* pCurrentCombatStyle;
    unsigned long long unk88;
    Block64 blk90;
    Block64 blkd0;
    Block64 blk110;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

// src: PC_PDB_2019 0x14089ea60
void CombatController::UpdateCurrentCombatStyle()
{
    TESCombatStyle* pOldStyle = pCurrentCombatStyle;
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    pCurrentCombatStyle = spattacker->GetCombatStyle();
    if (pOldStyle != pCurrentCombatStyle)
    {
        pCombatInventory->usFlags |= 1;

        if ((S24_CombatController & 1) == 0)
        {
            S24_CombatController |= 1;
            new (&closeMovement) BSFixedString("CloseMovement");
            atexit(atexit_CombatController_UpdateCurrentCombatStyle_closeMovement);
        }
        if ((S24_CombatController & 2) == 0)
        {
            S24_CombatController |= 2;
            new (&flankingMovement) BSFixedString("FlankingMovement");
            atexit(atexit_CombatController_UpdateCurrentCombatStyle_flankingMovement);
        }
        if ((S24_CombatController & 4) == 0)
        {
            S24_CombatController |= 4;
            new (&chargingMovement) BSFixedString("ChargingMovement");
            atexit(atexit_CombatController_UpdateCurrentCombatStyle_chargingMovement);
        }

        if (pCurrentCombatStyle->IsFlanking() && (!pOldStyle || !pOldStyle->IsFlanking()))
        {
            SetBehaviorTree(closeMovement, BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindTree(flankingMovement));
        }
        else if (pCurrentCombatStyle->IsCharging() && (!pOldStyle || !pOldStyle->IsCharging()))
        {
            SetBehaviorTree(closeMovement, BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindTree(chargingMovement));
        }
        else if (pCurrentCombatStyle->IsDueling() && pOldStyle && !pOldStyle->IsDueling())
        {
            ClearBehaviorTree(closeMovement);
        }
    }
}
}   // namespace ns_CombatController_UpdateCurrentCombatStyle

// @f4 0x14089ec60  game/ai/combat/CombatController.cpp:910
namespace ns_CombatController_UpdatePackageData {
// CombatController::UpdatePackageData (attacker-handle prologue from verified 0x140891690)


class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class AIProcess;

class Actor : public TESForm, public BSHandleRefObject
{
public:
	uint8_t pad30[0x300 - 0x30];
	AIProcess* currentProcess;   // +300
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

class TESPackage;

// The process's running package (stand-in layout).
struct ActorPackage
{
	uint8_t pad00[0x8];
	TESPackage* pPackage;   // +08
	uint8_t pad10[0x24 - 0x10];
	uint32_t uiFlags;       // +24
	bool IsNotFlag27Set() const { return !((uiFlags >> 27) & 1); }
};

class AIProcess
{
public:
	uint8_t pad00[0x18];
	ActorPackage kCurrentPackage;   // +18
	ActorPackage* GetRunningPackage() { return kCurrentPackage.pPackage ? &kCurrentPackage : 0; }
};

class CombatController
{
public:
	void UpdatePackageData(TESPackage* apCurrentPackage);
	void UpdateCurrentCombatStyle();
	void SetInactive(bool abInactive);

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}

	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;
	uint8_t pad180[0x18c - 0x180];
	bool bInactive;   // 18c
};

// src: PC_PDB_2019 0x14089ec60
void CombatController::UpdatePackageData(TESPackage* apCurrentPackage)
{
	UpdateCurrentCombatStyle();
	if (bInactive)
	{
		ActorSmartPtr<Actor> spattacker(GetAttacker());
		ActorPackage* pPackage = static_cast<Actor*>(spattacker)->currentProcess->GetRunningPackage();
		if (!pPackage || pPackage->IsNotFlag27Set())
			SetInactive(false);
	}
}
}   // namespace ns_CombatController_UpdatePackageData

// @f4 0x14089ed70  game/ai/combat/CombatController.cpp:950
namespace ns_CombatController_UpdateStance {

class Actor;

template <int IndexBits, int GenerationBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: reasoned layout of the smart pointer passed to the handle lookup.
template <class T>
class NiPointer
{
public:
    T* pointer;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

typedef BSPointerHandle<Actor> ActorHandle;
extern "C" const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern "C" __declspec(thread) bool bUpdatingStance;

class TESBoundObject;
class TESFile;
class TESObjectCELL;
class LOADED_REF_DATA;
class ActionInput;
class bhkWorld;
class NiNode;


class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};




class ActorState
{
public:
    enum SitSleepState
    {
        kNormal = 0,
        kSitting = 1
    };

    virtual ~ActorState();

    SitSleepState GetSitSleepState() const
    {
        return static_cast<SitSleepState>((stateFlags2 & 0x3800) >> 11);
    }

    unsigned int stateFlags1;
    unsigned int stateFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019, event registration and controller fields.
class CombatDelegateBase;
class CombatGroup;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class CombatEventSource
{
public:
    BSTArray<CombatDelegateBase*> delegates;
    BSTArray<CombatPtr*> pendingRemovals;
    BSSpinLock lock;
    unsigned int dispatchDepth;
    unsigned int nextDelegateID;
};



template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    Entry* entries;
    Entry* freeList;
    const void* allocatorState;
};

enum COMBAT_STANCE
{
    kUnspecifiedStance = 0,
    kStandingStance = 1,
    kCrouchedStance = 2,
    kCoverStance = 3,
    kLeftLeanStance = 4,
    kRightLeanStance = 5,
    kAlternateCoverStance = 5
};

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea>> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;

    bool UpdateStance();
};

// src: PC_PDB_2019, animation execute signature.
class ActionInput
{
public:
    struct Data
    {
        Data() : floatValue(0.0f) {}

        union
        {
            unsigned int intValue;
            float floatValue;
        };
    };
};

class CombatAnimation
{
public:
    enum ANIM
    {
        kChangeSneak = 0xc,
        kStopLeaning = 0x28
    };

    static bool Execute(Actor* actor, ANIM animation, ActionInput::Data data = ActionInput::Data());
};

namespace CombatCoverActorUtilities
{
    void ExitCoverLocation(Actor* actor);
}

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

template <class T>
struct CombatHandlePair
{
    NiPointer<T> lookup;
    T* actor;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.lookup.pointer = nullptr;
        if (arProxy.hObject.handle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
                arProxy.hObject, pair.lookup);
            pair.actor = pair.lookup.pointer;
        }
        else
        {
            pair.actor = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.lookup.pointer)
            m_pair.lookup.pointer->DecRefCount();
    }

    T* get() const { return m_pair.actor; }
    T* operator->() const { return m_pair.actor; }
};

// src: PC_PDB_2019 0x14089ed70
bool CombatController::UpdateStance()
{
    bool updated = true;
    if (!bUpdatingStance)
    {
        ActorHandle attackerHandle = hAttacker;
        CombatHandlePtrProxy<Actor> proxy(spCachedAttacker.pointer, attackerHandle);
        bUpdatingStance = updated;
        CombatHandlePtr<Actor> spattacker(proxy);
        Actor* attacker = spattacker.get();

        eDesiredStance = eDesiredStance == kUnspecifiedStance ? kStandingStance : eDesiredStance;

        if (attacker && eCurrentStance != eDesiredStance)
        {
            if (eCurrentStance == kLeftLeanStance || eCurrentStance == kRightLeanStance)
            {
                const ActionInput::Data& d1 = ActionInput::Data(); // Q14: keep ActionInput::Data temporaries in separate stack slots
                updated = CombatAnimation::Execute(
                    attacker, CombatAnimation::kStopLeaning, d1);
            }

            if (eCurrentStance == kCoverStance || eCurrentStance == kAlternateCoverStance)
            {
                COMBAT_STANCE desiredStance = eDesiredStance;
                CombatCoverActorUtilities::ExitCoverLocation(attacker);
                eDesiredStance = desiredStance;
            }

            if ((eDesiredStance == kCrouchedStance && attacker->GetSitSleepState() != ActorState::kSitting) ||
                (eCurrentStance == kCrouchedStance && attacker->GetSitSleepState() == ActorState::kSitting))
            {
                const ActionInput::Data& d2 = ActionInput::Data(); // Q14: keep ActionInput::Data temporaries in separate stack slots
                updated = CombatAnimation::Execute(
                    attacker, CombatAnimation::kChangeSneak, d2);
            }

            if (updated)
                eCurrentStance = eDesiredStance;
        }

        bUpdatingStance = false;
    }

    return updated;
}
}   // namespace ns_CombatController_UpdateStance

// @f4 0x14089efb0  game/ai/combat/CombatController.cpp:1862
namespace ns_CombatController_SaveGame {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void ExpandBuffer(unsigned auiMinSize);
    void SaveFormID(const TESForm* apForm, unsigned flags);
    void SaveString(const char* apString, unsigned flags);
    void SaveVariableSizedValue(unsigned value);
    char* Buffer;
    unsigned iBufferSize, iBufferPosition;
    void SaveDataEndian(const void* source, unsigned bytes, unsigned elementSize, unsigned flags);
    template <class T>
    void SaveData(const T* source, unsigned bytes, unsigned flags = 0) {
        if (bytes == sizeof(T)) {
            T value = *source;
            unsigned end = iBufferPosition + sizeof(T);
            if (end > iBufferSize)
                ExpandBuffer(end);
            *reinterpret_cast<T*>(Buffer + iBufferPosition) = value;
            iBufferPosition = end;
        } else {
            SaveDataEndian(source, bytes, sizeof(T), flags);
        }
    }
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct ActorPtr {
    Actor* value;
    explicit ActorPtr(Actor* p) : value(p) {}
    ~ActorPtr() { release(); }
    void release() {
        Actor* old = value;
        if (old)
            old->BSHandleRefObject::DecRefCount();
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
// The resolver writes the actor to a single pointer slot, which the caller releases after saving.
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle&, Actor*&);

extern void AITimer_SaveGame(const AITimer*, BGSSaveGameBuffer*);

class TESCombatStyle;
class CombatObject {};
class CombatAimController : public CombatObject {};
class CombatViewController : public CombatObject {};
class CombatArea : public CombatObject {};
class CombatTargetSelector : public CombatObject {};

template <class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};
extern void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer*, CombatObject*);
extern void CombatState_SaveGame(const CombatState*, BGSSaveFormBuffer*);
extern void CombatInventory_SaveGame(const CombatInventory*, BGSSaveFormBuffer*);
extern void CombatBlackboard_SaveGame(const CombatBlackboard*, BGSSaveGameBuffer*);
extern void CombatBehaviorController_SaveGame(const CombatBehaviorController*, BGSSaveFormBuffer*);

struct CombatBehaviorTree {
    void* vtable;
    BSFixedString Name;
};

template <class T, class Allocator>
class CombatArray : public BSTArray<T, Allocator> {
public:
    unsigned QSize() const { return size; }
    const T& operator[](unsigned i) const { return begin()[i]; }
    const T* begin() const { return static_cast<const T*>(this->data); }
    __forceinline unsigned IndexOf(CombatObject* p) const {
        unsigned idx = (unsigned)-1;
        for (unsigned i = 0; i < size && idx == (unsigned)-1; ++i)
            if (begin()[i] == p)
                idx = i;
        return idx;
    }
};

struct MapEntry {
    BSFixedString key;
    CombatBehaviorTree* value;
    void* next;
};
static __forceinline bool IsEmpty(const MapEntry* cur, const MapEntry* end) {
    return cur < end && cur->next == 0;
}
struct BehaviorTreeMapType {
    char pad0[0xc];
    unsigned capacity;
    unsigned freeCount;
    char pad1[0x28 - 0x14];
    MapEntry* entries;
    template<class Visitor>
    __forceinline void ForEach(Visitor visit) const {
        MapEntry* cur = 0;
        MapEntry* end = 0;
        MapEntry* first = entries;
        if (first) {
            cur = first;
            end = first + capacity;
            while (IsEmpty(cur, end))
                ++cur;
        }
        MapEntry* last = 0;
        if (first)
            last = first + capacity;
        while (cur != last) {
            visit(cur);
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
};


class CombatController {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    char combatEventSource[0x40];
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
    unsigned eCurrentStance;
    unsigned eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    CombatArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    CombatArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    CombatViewController* pActiveViewController;
    CombatArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    CombatArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    CombatArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BehaviorTreeMapType BehaviorTreeMap;
    unsigned uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// src: PC_PDB_2019 0x14089efb0
void CombatController::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const {
    {
        ActorHandle handle = hAttacker;
        Actor* ref = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, ref);
        ActorPtr resolved(ref);
        apSaveGameBuffer->SaveFormID(resolved.value, 0);
    }
    {
        ActorHandle handle = hTarget;
        Actor* ref = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, ref);
        ActorPtr resolved(ref);
        apSaveGameBuffer->SaveFormID(resolved.value, 0);
    }
    int icombatGroupID = pCombatGroup->uiGroupID;
    apSaveGameBuffer->SaveData(&icombatGroupID, 4);
    apSaveGameBuffer->SaveDataEndian(&eCurrentStance, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eDesiredStance, 4, 4, 0);
    apSaveGameBuffer->SaveData(&bFirstUpdate, 1);
    apSaveGameBuffer->SaveData(&bStopCombat, 1);
    apSaveGameBuffer->SaveData(&bStoppingCombat, 1);
    apSaveGameBuffer->SaveData(&bPaused, 1);
    apSaveGameBuffer->SaveData(&bInactive, 1);
    apSaveGameBuffer->SaveData(&fLowMovementDelta, 4);
    AITimer_SaveGame(&UpdateTimer, apSaveGameBuffer);
    {
        unsigned count = &AimControllerArray ? AimControllerArray.QSize() : 0;
        const auto& items = AimControllerArray;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned i = 0; i < count; ++i)
            CombatObjectT_Save_CombatObject(apSaveGameBuffer, items[i]);
    }
    unsigned uiactiveAimControllerIndex = AimControllerArray.IndexOf(pActiveAimController);
    apSaveGameBuffer->SaveData(&uiactiveAimControllerIndex, 4);
    unsigned uicurrentAimControllerIndex = AimControllerArray.IndexOf(pCurrentAimController);
    apSaveGameBuffer->SaveData(&uicurrentAimControllerIndex, 4);
    {
        unsigned count = &ViewControllerArray ? ViewControllerArray.QSize() : 0;
        const auto& items = ViewControllerArray;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned i = 0; i < count; ++i) {
            const auto& item = items[i];
            CombatObjectT_Save_CombatObject(apSaveGameBuffer, item);
        }
    }
    const auto& views = ViewControllerArray;
    const auto& activeView = pActiveViewController;
    unsigned uiactiveViewControllerIndex = views.IndexOf(activeView);
    apSaveGameBuffer->SaveData(&uiactiveViewControllerIndex, 4);
    {
        unsigned count = &CombatAreaArray ? CombatAreaArray.QSize() : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        unsigned i = 0;
        const auto& items = CombatAreaArray;
        for (; i < count; ++i) {
            const auto& item = items[i];
            CombatObjectT_Save_CombatObject(apSaveGameBuffer, item);
        }
    }
    const auto& areas = CombatAreaArray;
    const auto& activeArea = pActiveCombatArea;
    unsigned uiactiveCombatAreaIndex = areas.IndexOf(activeArea);
    apSaveGameBuffer->SaveData(&uiactiveCombatAreaIndex, 4);
    {
        unsigned count = &TargetSelectorArray ? TargetSelectorArray.QSize() : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned i = 0; i < count; ++i) {
            const auto& item = TargetSelectorArray[i];
            CombatObjectT_Save_CombatObject(apSaveGameBuffer, item);
        }
    }
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spDefaultTargetSelector);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, pActiveTargetSelector);
    {
        unsigned count = &CombatObjectArray ? CombatObjectArray.QSize() : 0;
        const auto& items = CombatObjectArray;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (unsigned i = 0; i < count; ++i)
            CombatObjectT_Save_CombatObject(apSaveGameBuffer, items[i]);
    }
    apSaveGameBuffer->SaveVariableSizedValue(BehaviorTreeMap.capacity - BehaviorTreeMap.freeCount);
    BehaviorTreeMap.ForEach([&](MapEntry* cur) {
        apSaveGameBuffer->SaveString(cur->key.QString(), 0);
        apSaveGameBuffer->SaveString(cur->value->Name.QString(), 0);
    });
    CombatState_SaveGame(pCombatState, apSaveGameBuffer);
    CombatInventory_SaveGame(pCombatInventory, apSaveGameBuffer);
    CombatBlackboard_SaveGame(pCombatBlackboard, apSaveGameBuffer);
    CombatBehaviorController_SaveGame(pBehaviorController, apSaveGameBuffer);
}
}   // namespace ns_CombatController_SaveGame

// @f4 0x14089f5c0  game/ai/combat/CombatController.cpp:1915
namespace ns_CombatController_LoadGame {
class Actor;
class BGSLoadFormBuffer;
class CombatController;
enum COMBAT_STANCE { COMBAT_STANCE_NONE };

class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};
class BSFixedStringCS : public BSFixedString {};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

class Actor {
public:
  ActorHandle GetActorHandle();
};
class BGSLoadFormData {
public:
  Actor *GetActor();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
public:
  BGSLoadFormData formData;
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer() : object(0) {}
  NiPointer(T *p) : object(Acquire(p)) {}
  NiPointer(const NiPointer &o) : object(Acquire(o.object)) {}
  static T *Acquire(T *p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
    return p;
  }
  ~NiPointer() {
    if (object) {
      unsigned count = _InterlockedDecrement(&object->refCount);
      if (count == 0)
        object->DeleteThis();
    }
  }
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned count = _InterlockedDecrement(&old->refCount);
        if (count == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
  T *operator->() const { return object; }
  T *get() const { return object; }
  operator T *() const { return object; }
};

class CombatObject : public NiRefObject {};
class CombatAimController : public CombatObject {
public:
  CombatController *pController;
};
class CombatViewController : public CombatObject {
public:
  char pad[0x10];
  CombatController *pController;
};
class CombatArea : public CombatObject {
public:
  CombatController *pController;
};
class CombatTargetSelector : public CombatObject {
public:
  CombatController *pController;
};

extern bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer *self, ActorHandle &arhHandle);
extern CombatGroup *CombatManager_GetCombatGroup(CombatManager *self, unsigned auiGroupID);
extern bool BSTArray_CombatAimController_BSTArrayHeapAllocator_SetSize(void *self, unsigned aiNewSize);
extern CombatObject *CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer *apLoadGameBuffer);
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *self, unsigned aiMinNewSize, unsigned aiElemSize);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *self, unsigned aiMinNewSizeInItems, unsigned aiFrontCopyCount, unsigned aiShiftCount, unsigned aiBackCopyCount, unsigned aiElemSize);
extern bool BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_SetSize(void *self, unsigned aiNewSize);
extern bool BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_SetSize(void *self, unsigned aiNewSize);
extern void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer *self, BSFixedStringCS &arFixedString);
extern CombatBehaviorTreeManager &BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
extern const CombatBehaviorTree *CombatBehaviorTreeManager_FindTree(const CombatBehaviorTreeManager *self, const BSFixedString &arTreeName);
extern void BSTScatterTableBase_Rehash_CombatController(void *self);
extern void AITimer_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void CombatState_LoadGame(CombatState *self, BGSLoadFormBuffer *apLoadGameBuffer);
extern void CombatInventory_LoadGame(CombatInventory *self, BGSLoadFormBuffer *apLoadGameBuffer);
extern void CombatBlackboard_LoadGame(CombatBlackboard *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void CombatBehaviorController_LoadGame(CombatBehaviorController *self, BGSLoadFormBuffer *apLoadGameBuffer);

extern CombatManager *BSTSingletonSDMBase_pinstanceS_CombatManager;

template <class T> struct PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T *Items() { return data; }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  void SetSize(unsigned newSize) {
    if (!newSize) {
      if (data)
        size = 0;
    } else if (newSize != size && newSize > capacity) {
      bool ok = !capacity ? BSTArrayHeapAllocator_Allocate(this, newSize, 8)
                          : BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 8);
      if (!ok)
        return;
    }
    size = newSize;
  }
};

__forceinline unsigned HashKey(const BSFixedString &key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
  return crc;
}

struct TreeTable {
  struct Entry {
    BSFixedString key;
    const CombatBehaviorTree *value;
    Entry *next;
    Entry(const BSFixedString &k, const CombatBehaviorTree *v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  __forceinline bool Insert(Entry *cells, unsigned h, const BSFixedString &key, const CombatBehaviorTree *const &value) {
    if (!cells)
      return false;
    unsigned mask = capacity - 1;
    Entry *home = bucket(h);
    if (!home->next) {
      new (home) Entry(key, value, sentinel);
      --freeCount;
      return true;
    }
    Entry *p = home;
    do {
      if (p->key.data == key.data) {
        p->value = value;
        return true;
      }
      p = p->next;
    } while (p != sentinel);
    Entry *slot = 0;
    unsigned freeEntries = freeCount;
    if (!freeEntries)
      return false;
    do {
      freeIndex = (freeIndex - 1) & mask;
      Entry *entry = cells + freeIndex;
      if (!entry->next)
        slot = entry;
    } while (!slot);
    freeCount = freeEntries - 1;
    Entry *prev = cells + (size_t(HashKey(home->key)) & (capacity - 1));
    if (home == prev) {
      new (slot) Entry(key, value, home->next);
      home->next = slot;
    } else {
      while (prev->next != home)
        prev = prev->next;
      memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
      prev->next = slot;
      new (home) Entry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void SetAt(const BSFixedString &key, const CombatBehaviorTree *const &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      BSTScatterTableBase_Rehash_CombatController(this);
  }
};



class CombatController : public CombatEventSource {
public:
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);

  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard *pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker;
  ActorHandle hTarget;
  ActorHandle hLastTarget;
  COMBAT_STANCE eCurrentStance;
  COMBAT_STANCE eDesiredStance;
  TESCombatStyle *pCurrentCombatStyle;
  AITimer UpdateTimer;
  float fLowMovementDelta;
  PtrArray<CombatAimController *> AimControllerArray;
  CombatAimController *pActiveAimController;
  CombatAimController *pCurrentAimController;
  PtrArray<CombatViewController *> ViewControllerArray;
  CombatViewController *pActiveViewController;
  PtrArray<NiPointer<CombatArea> > CombatAreaArray;
  CombatArea *pActiveCombatArea;
  PtrArray<CombatTargetSelector *> TargetSelectorArray;
  NiPointer<CombatTargetSelector> spDefaultTargetSelector;
  CombatTargetSelector *pActiveTargetSelector;
  PtrArray<NiPointer<CombatObject> > CombatObjectArray;
  char padMap[8];
  TreeTable BehaviorTreeMap;
  unsigned uiCacheCount;
  unsigned padCache;
  NiPointer<Actor> spCachedAttacker;
  NiPointer<Actor> spCachedTarget;
  bool bFirstUpdate;
  bool bStopCombat;
  bool bStoppingCombat;
  bool bPaused;
  bool bInactive;
};

// src: PC_PDB_2019 0x14089f5c0
void CombatController::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  int icombatGroupID;
  BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, hAttacker);
  hAttacker = apLoadGameBuffer->formData.GetActor()->GetActorHandle();
  BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, hTarget);
  hLastTarget = hTarget;
  icombatGroupID = 0;
  apLoadGameBuffer->LoadDataEndian(&icombatGroupID, 4, 4);
  pCombatGroup = CombatManager_GetCombatGroup(BSTSingletonSDMBase_pinstanceS_CombatManager, icombatGroupID);
  apLoadGameBuffer->LoadDataEndian(&eCurrentStance, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&eDesiredStance, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&bFirstUpdate, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&bStopCombat, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&bStoppingCombat, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&bPaused, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&bInactive, 1, 1);
  apLoadGameBuffer->LoadDataEndian(&fLowMovementDelta, 4, 4);
  AITimer_LoadGame(&UpdateTimer, apLoadGameBuffer);

  unsigned uiaimCount = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_CombatAimController_BSTArrayHeapAllocator_SetSize(&AimControllerArray, uiaimCount);
  for (unsigned i = 0; i < uiaimCount; ++i) {
    CombatAimController *&slot = AimControllerArray[i];
    CombatAimController *p = static_cast<CombatAimController *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    slot = p;
    p->pController = this;
  }

  unsigned uiactiveAimControllerIndex = 0xFFFFFFFF;
  apLoadGameBuffer->LoadDataEndian(&uiactiveAimControllerIndex, 4, 4);
  pActiveAimController = uiactiveAimControllerIndex != 0xFFFFFFFF ? AimControllerArray[uiactiveAimControllerIndex] : 0;
  unsigned uicurrentAimControllerIndex = 0xFFFFFFFF;
  apLoadGameBuffer->LoadDataEndian(&uicurrentAimControllerIndex, 4, 4);
  pCurrentAimController = uicurrentAimControllerIndex != 0xFFFFFFFF ? AimControllerArray[uicurrentAimControllerIndex] : 0;

  unsigned uiviewCount = apLoadGameBuffer->LoadVariableSizedValue();
  ViewControllerArray.SetSize(uiviewCount);
  for (unsigned i = 0; i < uiviewCount; ++i) {
    CombatViewController *&slot = ViewControllerArray[i];
    CombatViewController *p = static_cast<CombatViewController *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    slot = p;
    p->pController = this;
  }
  unsigned uiactiveViewControllerIndex = 0xFFFFFFFF;
  apLoadGameBuffer->LoadDataEndian(&uiactiveViewControllerIndex, 4, 4);
  pActiveViewController = uiactiveViewControllerIndex != 0xFFFFFFFF ? ViewControllerArray[uiactiveViewControllerIndex] : 0;

  unsigned uiareaCount = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_SetSize(&CombatAreaArray, uiareaCount);
  for (unsigned i = 0; i < uiareaCount; ++i) {
    NiPointer<CombatArea> &slot = CombatAreaArray[i];
    slot = static_cast<CombatArea *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    slot->pController = this;
  }
  unsigned uiactiveCombatAreaIndex = 0xFFFFFFFF;
  apLoadGameBuffer->LoadDataEndian(&uiactiveCombatAreaIndex, 4, 4);
  pActiveCombatArea = (uiactiveCombatAreaIndex != 0xFFFFFFFF ? NiPointer<CombatArea>(CombatAreaArray[uiactiveCombatAreaIndex]) : NiPointer<CombatArea>()).get();

  unsigned uiselCount = apLoadGameBuffer->LoadVariableSizedValue();
  TargetSelectorArray.SetSize(uiselCount);
  for (unsigned i = 0; i < uiselCount; ++i) {
    CombatTargetSelector *&slot = TargetSelectorArray[i];
    CombatTargetSelector *p = static_cast<CombatTargetSelector *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    slot = p;
    p->pController = this;
  }
  spDefaultTargetSelector = static_cast<CombatTargetSelector *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  pActiveTargetSelector = static_cast<CombatTargetSelector *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));

  unsigned uiobjCount = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_SetSize(&CombatObjectArray, uiobjCount);
  for (unsigned i = 0; i < uiobjCount; ++i)
    CombatObjectArray[i] = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);

  unsigned uiTreeCount = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < uiTreeCount; ++i) {
    BSFixedStringCS treeName;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, treeName);
    BSFixedStringCS overrideTreeName;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, overrideTreeName);
    const CombatBehaviorTree *tree = CombatBehaviorTreeManager_FindTree(&BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance(), overrideTreeName);
    if (tree)
      BehaviorTreeMap.SetAt(treeName, tree);
  }

  CombatState_LoadGame(pCombatState, apLoadGameBuffer);
  CombatInventory_LoadGame(pCombatInventory, apLoadGameBuffer);
  CombatBlackboard_LoadGame(pCombatBlackboard, apLoadGameBuffer);
  CombatBehaviorController_LoadGame(pBehaviorController, apLoadGameBuffer);
}
}   // namespace ns_CombatController_LoadGame

// @f4 0x14089fd00  game/ai/combat/CombatController.cpp:1991
namespace ns_CombatController_InitLoadGame {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatController;
class CombatManager;
extern bool CombatManager_AddMemberToGroup(CombatManager *self, Actor &arActor, CombatGroup *apGroup);
extern CombatGroup *CombatManager_CreateCombatGroup(CombatManager *self);
extern bool CombatGroup_AddMember(CombatGroup *self, Actor *apActor);
extern bool CombatGroup_AddTarget(CombatGroup *self, Actor *apActor);
extern void CombatGroup_IncrementAttackerCount(CombatGroup *self, Actor *apTarget);
extern CombatManager *BSTSingletonSDMBase_pinstanceS_CombatManager;
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char controllerState2[0x20];
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  void InitLoadGame(BGSLoadFormBuffer *);
};

// src: PC_PDB_2019 0x14089fd00
void CombatController::InitLoadGame(BGSLoadFormBuffer *) {
  ActorRef spattacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  ActorRef sptarget(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  if (!CombatManager_AddMemberToGroup(BSTSingletonSDMBase_pinstanceS_CombatManager, *spattacker.actor, pCombatGroup)) {
    pCombatGroup = CombatManager_CreateCombatGroup(BSTSingletonSDMBase_pinstanceS_CombatManager);
    CombatGroup_AddMember(pCombatGroup, spattacker.actor);
    if (sptarget.actor) {
      CombatGroup_AddTarget(pCombatGroup, sptarget.actor);
      CombatGroup_IncrementAttackerCount(pCombatGroup, sptarget.actor);
    }
  }
}
}   // namespace ns_CombatController_InitLoadGame

// @f4 0x1408a0000  game/ai/combat/CombatController.cpp:2025
namespace ns_CombatController_SetInactive {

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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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

    operator T*() const;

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

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this);
}

// A BSTHashMap with the default scatter table; its members are not used here.  src: PC_PDB_2019 (BSTScatterTable layout, 48 bytes)
struct Unknown_HashMap {
    uint64_t uiTraits;
    uint32_t uiUnused08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorState;
    void* pEntries;
};

// A BSTArray<T> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};



class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

// Sends combat events to registered delegates.  src: PC_PDB_2019 CombatEventSource (layout)
class CombatEventSource {
public:
    Unknown_HashMap Map;
    uint32_t uiLockOwningThread;
    uint32_t uiLockCount;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;
};


// The combat state of one actor.  src: PC_PDB_2019 CombatController (layout)
class CombatController : public CombatEventSource {
public:
    void SetInactive(bool abValue);

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    int32_t eCurrentStance;
    int32_t eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    Unknown_Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown_Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown_Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown_Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown_Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown_HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// Marks the controller inactive or active and tells the attacker its combat state changed.
// src: PC_PDB_2019 0x1408a0000
void CombatController::SetInactive(bool abValue)
{
    if (bInactive != abValue) {
        bInactive = abValue;
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker));
        spattacker.pObject->CombatStateActiveChange(!bInactive);
    }
}
}   // namespace ns_CombatController_SetInactive

// @f4 0x1408a0420  game/ai/combat/CombatController.cpp:1166
namespace ns_CombatController_CheckAim {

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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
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

    operator T*() const;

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

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this);
}

// A BSTHashMap with the default scatter table; its members are not used here.  src: PC_PDB_2019 (BSTScatterTable layout, 48 bytes)
struct Unknown_HashMap {
    uint64_t uiTraits;
    uint32_t uiUnused08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorState;
    void* pEntries;
};

// A BSTArray<T> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};



class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

// Sends combat events to registered delegates.  src: PC_PDB_2019 CombatEventSource (layout)
class CombatEventSource {
public:
    Unknown_HashMap Map;
    uint32_t uiLockOwningThread;
    uint32_t uiLockCount;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;
};


// The combat state of one actor.  src: PC_PDB_2019 CombatController (layout)
class CombatController : public CombatEventSource {
public:
    bool CheckAim(const NiPoint3& arLocation) const;
    // src: f4decomp_symbols.json (CombatController::CheckAim)
    bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation) const;

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    int32_t eCurrentStance;
    int32_t eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    Unknown_Array<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    Unknown_Array<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    Unknown_Array<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    Unknown_Array<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    Unknown_Array<NiPointer<CombatObject> > CombatObjectArray;
    Unknown_HashMap BehaviorTreeMap;
    uint32_t uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// Whether the attacker, in its current stance, can aim at the location.
// src: PC_PDB_2019 0x1408a0420
bool CombatController::CheckAim(const NiPoint3& arLocation) const
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker));
    return CheckAim(spattacker.pObject->GetFullStance(), arLocation);
}
}   // namespace ns_CombatController_CheckAim

// @f4 0x1408a06f0  game/ai/combat/CombatController.cpp:1211
namespace ns_CombatController_CheckLOS {
// src: PC_PDB_2019 0x1408a06f0

extern uint32_t BSUntypedPointerHandle_21_5_hNull;


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint3 kLocation;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->handleRefObject.DecRefCount();
    }
};

class HandleManager
{
public:
    static bool Lookup(uint32_t handle, Actor** out);
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        T* pObj = 0;
        bool bRes = Manager::Lookup(arHandle.uiHandle, &pObj);
        if (arSmartPointer.pObject != pObj)
        {
            if (pObj)
                _InterlockedIncrement(&pObj->handleRefObject.m_uiRefCount);
            if (arSmartPointer.pObject)
                arSmartPointer.pObject->handleRefObject.DecRefCount();
            arSmartPointer.pObject = pObj;
        }
        return bRes;
    }
};

struct CachedActorDesc
{
    Actor* pCached;
    BSPointerHandle<Actor> hHandle;
};

struct CachedActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    CachedActorPtr(const CachedActorDesc& aDesc)
    {
        if (aDesc.hHandle.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aDesc.hHandle, spActor);
            pActor = spActor.pObject;
        }
        else
        {
            pActor = aDesc.pCached;
        }
    }
};

class CombatController
{
public:
    bool CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation) const;
    bool CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation) const;

    CachedActorDesc GetCachedTarget() const
    {
        uint32_t uiHandle = hTarget;
        Actor* pCached = pCachedTarget;
        const uint32_t& rHandle = pCached ? BSUntypedPointerHandle_21_5_hNull : uiHandle;
        CachedActorDesc kDesc;
        kDesc.pCached = pCached;
        kDesc.hHandle.uiHandle = rHandle;
        return kDesc;
    }

    uint64_t unk00[13];
    uint32_t hAttacker_iBits;
    uint32_t hTarget;
    uint64_t unk70[34];
    Actor* pCachedTarget;
};

bool CombatController::CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation) const
{
    CachedActorPtr sptarget(GetCachedTarget());
    return CheckLOS(arStance, arLocation, sptarget.pActor->kLocation);
}
}   // namespace ns_CombatController_CheckLOS

// @f4 0x1408a07c0  game/ai/combat/CombatController.cpp:1222
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatController_CheckLOS_2 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS


enum ACTOR_STANCE_LOCATION
{
	STANCE_LOCATION_HEAD = 0,
	STANCE_LOCATION_TORSO = 1,
	STANCE_LOCATION_DIRECT_AT = 2,
	STANCE_LOCATION_COUNT = 3
};

enum ACTOR_LOS_LOCATION
{
	ACTOR_LOS_LOCATION_NONE = 0,
	ACTOR_LOS_LOCATION_EYE = 1,
	ACTOR_LOS_LOCATION_HEAD = 2,
	ACTOR_LOS_LOCATION_TORSO = 3,
	ACTOR_LOS_LOCATION_FEET = 4,
	ACTOR_LOS_LOCATION_COUNT = 5
};


class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};


class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	NiPoint3& GetActorRotation(NiPoint3& arRotation) const;
	bool GetStanceLocation(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance& arStance, const NiPoint3& arActorLocation,
		const NiPoint3& arActorRotation, NiPoint3& arStanceLocation) const;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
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

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	// Inline in the engine header; the game keeps one out-of-line copy of it (0x140023870).
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
		: pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

	T* pObject;                 // 00
	BSPointerHandle<T> hObject; // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
			pObject = arProxy.pObject;
	}

	NiPointer<T> spObject;      // 00
	T* pObject;                 // 08
};

class CombatUtilities
{
public:
	static NiPoint3 GetTargetAttackOffset(TESObjectREFR* apObject, ACTOR_LOS_LOCATION aeLOSLocation);
	static bool CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLocation,
		const NiPoint3& arTargetLocation, int aiFlags);
};

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;

class CombatController
{
public:
	bool CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation) const;

	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
	}

	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;       // 68
	BSPointerHandle<Actor> hTarget;         // 6C
	BSPointerHandle<Actor> hLastTarget;     // 70
	uint8_t pad74[0x178 - 0x74];
	NiPointer<Actor> spCachedAttacker;      // 178
	NiPointer<Actor> spCachedTarget;        // 180
};

// src: PC_PDB_2019 0x1408a07c0
bool CombatController::CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation) const
{
	CombatHandlePtr<Actor> spattacker(GetAttacker());
	CombatHandlePtr<Actor> sptarget(GetTarget());
	// Both start as NiPoint3::ZERO, copied member by member (float loads and stores).
	NiPoint3 attackerLocation(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
	NiPoint3 attackerRotation(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
	if (!spattacker.pObject->GetStanceLocation(STANCE_LOCATION_HEAD, arStance, arLocation,
			spattacker.pObject->GetActorRotation(attackerRotation), attackerLocation))
		attackerLocation = CombatUtilities::GetTargetAttackOffset(spattacker.pObject, ACTOR_LOS_LOCATION_HEAD) + arLocation;
	return CombatUtilities::CalculateExactLOS(spattacker.pObject, sptarget.pObject, attackerLocation,
		CombatUtilities::GetTargetAttackOffset(sptarget.pObject, ACTOR_LOS_LOCATION_HEAD) + arTargetLocation, -1);
}
}   // namespace ns_CombatController_CheckLOS_2
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408a0c10  game/ai/combat/CombatController.cpp:1445
namespace ns_CombatController_StartHoldPosition {
// Starts holding position for a package: builds the three hold areas and, if any of them is set, adds a new
// CombatAreaHoldPosition to the controller's areas.

class CombatController;

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}



// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 (member template, e.g. 0x1403e5360)
    template <class A1>
    uint32_t Add(A1 item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
        return index;
    }
};


// src: RTTI
template <class T, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
};

// src: RTTI
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: RTTI
class CombatArea : public CombatObject {
public:
    uint64_t pCombatController;
    TESPackage* package;  // 18  src: reasoned name
};

// src: RTTI
class CombatAreaShape : public CombatArea {
};

// src: RTTI
class CombatAreaReference : public CombatAreaShape {
};

// src: RTTI
class CombatAreaHoldPosition : public CombatAreaReference {
public:
    // src: PC_PDB_2019 (class name)
    class Area {
    public:
        // src: PC_PDB_2019 0x140ffc6f0
        Area(const IAIWorldLocation* apLocation);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t pCombatController;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        void* location;  // A0  src: reasoned name
        uint64_t unkA8;
    };

    // src: PC_PDB_2019 0x140ffca60
    CombatAreaHoldPosition(CombatController* apController, Area aAreas[3]);

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t pSpace;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t HoldAreaArray_pBuffer;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
};

// src: PC_PDB_2019 (class name)
class CombatController {
public:
    // src: PC_PDB_2019 0x1408a0c10
    void StartHoldPosition(TESPackage* apPackage, const IAIWorldLocation* apHoldLocation,
                           const IAIWorldLocation* apHoldPreferredLocation,
                           const IAIWorldLocation* apHoldUntilEngagedLocation);

    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pCurrentCombatStyle;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t pActiveViewController;
    BSTArray<NiPointer<CombatAreaHoldPosition>, BSTArrayHeapAllocator> holdPositionAreas;  // E0  src: reasoned name
};

// src: PC_PDB_2019 0x1408a0c10
void CombatController::StartHoldPosition(TESPackage* apPackage, const IAIWorldLocation* apHoldLocation,
                                         const IAIWorldLocation* apHoldPreferredLocation,
                                         const IAIWorldLocation* apHoldUntilEngagedLocation)
{
    CombatAreaHoldPosition::Area holdAreaArray[3] = {
        CombatAreaHoldPosition::Area(apHoldLocation),
        CombatAreaHoldPosition::Area(apHoldPreferredLocation),
        CombatAreaHoldPosition::Area(apHoldUntilEngagedLocation),
    };
    if (holdAreaArray[0].location || holdAreaArray[1].location || holdAreaArray[2].location) {
        CombatAreaHoldPosition* area =
            new (MemoryManager::GetSingleton().Allocate(sizeof(CombatAreaHoldPosition), 0, false)) CombatAreaHoldPosition(this, holdAreaArray);
        area->package = apPackage;
        holdPositionAreas.Add(area);
    }
}
}   // namespace ns_CombatController_StartHoldPosition

// @f4 0x1408a1210  game/ai/combat/CombatController.cpp:1536
namespace ns_CombatController_CheckLocation {
// src: PC_PDB_2019 0x1408a1210 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, bases and layouts of the stand-in types; bytes no member names are gaps named by their offset)

class CombatInventory;
class CombatAimController;
class Projectile;
class Actor;

// src: PDB 1.10.155 (the handle declares a copy constructor and copy assignment, so a handle passed by value goes by address)
template<> class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
    const BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }
};


// src: PDB 1.10.155 (the handle object base: the reference count and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (the handle manager, with its nested Entry: IsValid, QAge, IsInUse, the entry bits and the pointer)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::HandleEntries (src: PDB 1.10.155), read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the manager interface: GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiAge) || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
                arSmartPointerOut = 0;
        }
        else
        {
            arSmartPointerOut = 0;
        }
        return arSmartPointerOut != 0;
    }
};

// the null handle the smart-pointer resolution falls back on when a proxy already carries its object (src: PDB 1.10.155, BSUntypedPointerHandle<21,5>::hNull): a .data global with no name in the shared map
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (the proxy: its object pointer and handle)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject) : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// src: PDB 1.10.155 (the combat handle pointer: its smart pointer and raw pointer members)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (the reference: its bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (the actor: its base, GetRadius)
class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (members, the size 0x1f8)
class CombatInventory
{
public:
    uint8_t unknown000[0x1b0];
    float fMaxRange;
    uint8_t unknown1b4[0x44];
};

// src: PDB 1.10.155 (members, the constructors, the size 0x3)
class ActorStance
{
public:
    ActorStance(unsigned int auiStanceKey) : ucStance(static_cast<unsigned char>(auiStanceKey)), ucStanceModifier(static_cast<unsigned char>(auiStanceKey >> 8)), bMirrored(false) {}
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PDB 1.10.155 (the position map: CheckLOF and CheckAllyLOF)
class CombatPositionMap
{
public:
    bool CheckLOF(Actor* apActor, const NiPoint3& arLocation) const;
    bool CheckAllyLOF(Actor* apActor, const NiPoint3& arLocation) const;
};

// src: PDB 1.10.155 (the threat map: CheckLocationForThreats)
class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const NiPoint3& arLocation, float afRadius,
                                 float afStartTime) const;
};

// the singleton instance pointers of the position and threat maps (src: PDB 1.10.155, the pinstanceS of their singleton bases): .data globals with no name in the shared map, read at their uses
extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

// src: PDB 1.10.155 (the flags: Check and Set over flag masks)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }
    void Set(T aFlags, bool abValue)
    {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }
    T Flags;
};

// src: PDB 1.10.155 (the aim controller: its members at their offsets, QFlag and SetFlag)
class CombatAimController
{
public:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

    uint8_t unknown000[0x18];
    NiPoint3 AimLocation;
    uint8_t unknown024[0xc];
    unsigned int uiOwnerID;
    CombatFlagsT<int> Flags;
    uint8_t unknown038[0x8];
};




// src: PDB 1.10.155 (the projectile fired event: its members)
class CombatProjectileFiredEvent : public CombatEventT<CombatProjectileFiredEvent>
{
public:
    CombatProjectileFiredEvent(Actor* apAttacker, Projectile* apProjectile) : pAttacker(apAttacker), pProjectile(apProjectile) {}
    Actor* pAttacker;
    Projectile* pProjectile;
};


// src: PDB 1.10.155 (the controller: GetAttacker, CheckAim, CheckLocation and its members at their offsets)
class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation) const;
    bool CheckLocation(const NiPoint3& arLocation, float afTime, CombatFlagsT<int> aFlags) const;

    uint8_t unknown040[0x8];
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    uint8_t unknown058[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    uint8_t unknown06c[0x2c];
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    uint8_t unknown0b8[0xc0];
    NiPointer<Actor> spCachedAttacker;
    uint8_t unknown180[0x10];
};



// src: PDB 1.10.155 (the magic item: its base)
class MagicItem : public TESForm
{
};

namespace MagicSystem
{
    enum CastingSource
    {
    };
}

// src: PDB 1.10.155 (the projectile: its base and members at their offsets)
class Projectile : public TESObjectREFR
{
public:
    uint8_t unknown110[0xb8];
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    uint8_t unknown1d4[0x64];
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    uint8_t unknown248[0x8];
    BGSEquipIndex EquipIndex;
    uint8_t unknown254[0x1c];
};

// src: PC_PDB_2019 0x1408a1210
bool CombatController::CheckLocation(const NiPoint3& arLocation, float afTime, CombatFlagsT<int> aFlags) const
{
    bool bResult = true;
    CombatHandlePtr<Actor> spattacker = GetAttacker();

    if (aFlags.Check(0x10) && pActiveAimController)
    {
        float fMaxRange = pCombatInventory->fMaxRange;
        NiPoint3 aimLocation = pActiveAimController->AimLocation;  // the aim point the location is tested against
        float fDeltaX = arLocation.x - aimLocation.x;
        float fDeltaY = arLocation.y - aimLocation.y;
        float fDeltaZ = arLocation.z - aimLocation.z;
        if (fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ > fMaxRange * fMaxRange)
            bResult = false;
    }

    if (bResult && aFlags.Check(0x2) && !BSTSingletonSDMBase_pinstanceS_CombatPositionMap->CheckLOF(spattacker, arLocation))
        bResult = false;

    if (bResult && aFlags.Check(0x4) && !BSTSingletonSDMBase_pinstanceS_CombatPositionMap->CheckAllyLOF(spattacker, arLocation))
        bResult = false;

    if (bResult && aFlags.Check(0x1))
    {
        CombatThreatMap* pThreatMap = BSTSingletonSDMBase_pinstanceS_CombatThreatMap;  // Q14: the threat-map singleton pointer for the threat call, kept for the bytes (the PDB lists no such local); 567 B with it (exact), 514 B without it with 491 bytes differing
        if (pThreatMap->CheckLocationForThreats(hAttacker, arLocation, spattacker->GetRadius(), afTime))
            bResult = false;
    }

    if (bResult && aFlags.Check(0x8) && !CheckAim(ActorStance(0), arLocation))
        bResult = false;

    return bResult;
}
}   // namespace ns_CombatController_CheckLocation

// @f4 0x1408a1a30  game/ai/combat/CombatController.cpp:1657
namespace ns_CombatController_IsTargetReachable {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};




// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};





extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A target given either directly or by its handle.
struct CombatTargetRef
{
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;                      // 0x00
    BSPointerHandle<Actor> hActor;      // 0x08
};

// The actor a target reference names, held while in use.
class CombatActorPtr
{
public:
    explicit CombatActorPtr(const CombatTargetRef& arTarget)
    {
        if (arTarget.hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arTarget.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arTarget.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;           // 0x00
    Actor* pActor;                      // 0x08
};

// src: PC_PDB_2019 (CombatState::GetUnreachableTargetDistance)
class CombatState
{
public:
    float GetUnreachableTargetDistance(Actor* apTarget) const throw();
};

// The area a combat is fought in (slot 6 checks whether a location is within reach; its name assumed).
class CombatArea
{
public:
    virtual ~CombatArea();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Unknown28();
    virtual bool CanReachLocation(const BGSWorldLocation& arLocation, float afRadius);   // slot 6
};

// src: PC_PDB_2019 (CombatController, 400 bytes: pCombatState at 0x48, hAttacker 0x68, hTarget 0x6c, pActiveCombatArea 0xf8,
// spCachedAttacker 0x178, spCachedTarget 0x180)
class CombatController
{
public:
    bool IsTargetReachable(float afRadius) const;

    // The target: the cached one when there is one, else the target handle.
    CombatTargetRef GetTargetRef() const { return CombatTargetRef(spCachedTarget, hTarget); }

    // Whether the location can be reached within the radius (true without an active combat area).
    bool CanReachLocation(const BGSWorldLocation& arLocation, float afRadius) const
    {
        if (pActiveCombatArea)
            return pActiveCombatArea->CanReachLocation(arLocation, afRadius);
        return true;
    }

    char cData00[0x48];
    CombatState* pCombatState;                  // 0x48
    char cData50[0x68 - 0x50];
    BSPointerHandle<Actor> hAttacker;           // 0x68
    BSPointerHandle<Actor> hTarget;             // 0x6c
    char cData70[0xf8 - 0x70];
    CombatArea* pActiveCombatArea;              // 0xf8
    char cData100[0x178 - 0x100];
    NiPointer<Actor> spCachedAttacker;          // 0x178
    NiPointer<Actor> spCachedTarget;            // 0x180
};

// Whether the target can be reached within the distance.
// src: PC_PDB_2019 0x1408a1a30
bool CombatController::IsTargetReachable(float afRadius) const
{
    bool bReachable = true;
    if (pCombatState->GetUnreachableTargetDistance(0) > afRadius)
    {
        bReachable = false;
    }
    else
    {
        CombatActorPtr sptarget(GetTargetRef());
        if (!CanReachLocation(sptarget->GetWorldLocation(), afRadius))
            bReachable = false;
    }
    return bReachable;
}
}   // namespace ns_CombatController_IsTargetReachable

// @f4 0x1408a2b00  game/ai/combat/CombatController.cpp:1295
namespace ns_CombatController_UpdateViewControllers {
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  struct iterator {
    iterator() : pItem(0) {}
    iterator(T *apItem) : pItem(apItem) {}
    // Q14: the user assignment with a self test (and begin()/end() assigning into a default iterator) keeps the loop iterator in memory as the game does.
    iterator &operator=(const iterator &aRhs) {
      if (this != &aRhs)
        pItem = aRhs.pItem;
      return *this;
    }
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &aRhs) const { return pItem != aRhs.pItem; }
    T *pItem;
  };
  T *QData() { return static_cast<T *>(data); }
  iterator begin() {
    iterator it;
    it = iterator(size == 0 ? 0 : QData());
    return it;
  }
  iterator end() {
    iterator it;
    it = iterator(size == 0 ? 0 : QData() + size);
    return it;
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char pad030[0x43c - 0x30];
  unsigned int uiFlags;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};


class CombatViewController : public NiRefObject {
public:
  virtual void FUN_vfunc2();
  virtual void FUN_vfunc3();
  virtual void FUN_vfunc4();
  virtual void Update();
  char pad010[0x28 - 0x10];
  int iPriority;
  unsigned uiFlags;
  bool IsEnabled() const { return (uiFlags & 1) != 0; }
  bool IsUnblocked() const { return (~(uiFlags >> 1) & 1) != 0; }
};

class CombatController {
public:
  void UpdateViewControllers();

  char pad000[0x68];
  ActorHandle hAttacker;
  char pad06c[0xc0 - 0x6c];
  BSTArray<CombatViewController *, BSTArrayHeapAllocator> ViewControllerArray;
  CombatViewController *pActiveViewController;
  char pad0e0[0x178 - 0xe0];
  Actor *spCachedAttacker;
};

// src: PC_PDB_2019 0x1408a2b00
void CombatController::UpdateViewControllers() {
  for (int i = ViewControllerArray.size - 1; i >= 0; --i) {
    CombatViewController *pController = ViewControllerArray[i];
    if (pController->IsUnblocked())
      pController->Update();
  }
  CombatViewController *pBest = 0;
  int iBestPriority = 0;
  BSTArray<CombatViewController *, BSTArrayHeapAllocator>::iterator it = ViewControllerArray.begin();
  const BSTArray<CombatViewController *, BSTArrayHeapAllocator>::iterator itEnd = ViewControllerArray.end();
  for (; it != itEnd; ++it) {
    CombatViewController *pController = *it;
    if (pController->IsUnblocked() && pController->IsEnabled() && pController->iPriority > iBestPriority) {
      iBestPriority = pController->iPriority;
      pBest = pController;
    }
  }
  pActiveViewController = pBest;
  if (pBest && pBest->iPriority >= 3) {
    Actor *pAttacker;
    {
      ActorRef spAttacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
      pAttacker = spAttacker.actor;
    }
    pAttacker->uiFlags |= 0x20000;
  }
}
}   // namespace ns_CombatController_UpdateViewControllers

// @f4 0x1408a4c60  game/ai/movement/StaticAvoidNodeManager.h:136
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e1...> >
// src: PC_PDB_2019 0x1408a4c60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda { void* pCapture; };

template <class F> struct MapVisitor
{
    BSContainer::ForEachResult* peResult;
    F* pFunctor;
};

class AvoidNodeMap
{
public:
    unsigned int size() const { return uiSize - uiFree; }
    void BSTScatterTableBase_ForEachImpl_lambda_882714d8(MapVisitor<Lambda>& arVisitor); // BSTScatterTableBase<...StaticAvoidNodeArray*...>::ForEach
    unsigned int pad00;
    unsigned int uiSize;   // +0x04
    unsigned int uiFree;   // +0x08
    char pad0c[0x1c];
};

class StaticAvoidNodeManager
{
public:
    char pad00[0x20];
    AvoidNodeMap kAvoidNodes; // +0x20
    BSSpinLock kLock;                   // +0x48
    template <class F> BSContainer::ForEachResult ForEachAvoidNode(F& aFunctor);
};

template <class F> BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode(F& aFunctor)
{
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    if (kAvoidNodes.size())
    {
        BSAutoLock<BSSpinLock> kLocker(kLock);
        MapVisitor<F> kVisitor = { &eresult, &aFunctor };
        kAvoidNodes.BSTScatterTableBase_ForEachImpl_lambda_882714d8(kVisitor);
    }
    return eresult;
}

template BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode<Lambda>(Lambda&);

// @f4 0x1408a52d0  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatActorHitEvent {
// CombatEventSource_IsRegistered_CombatActorHitEvent: under the object's spin lock, looks up the entry for the key in CombatEventT_CombatActorHitEvent_uiEventID and, when there is
// one, returns what IsInArray_CombatDelegateBase says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_CombatActorHitEvent_uiEventID;

bool IsInArray_CombatDelegateBase(Value* value, Argument* argument);

struct CombatEventSource
{
    bool CombatEventSource_IsRegistered_CombatActorHitEvent(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool CombatEventSource::CombatEventSource_IsRegistered_CombatActorHitEvent(Argument* arDelegate)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_CombatActorHitEvent_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatActorHitEvent

// @f4 0x1408a53c0  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatAreaChangedEvent {
// Takes the spin lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool IsInArray_CombatDelegateBase(void* object, void* argument);

extern uint32_t CombatEventT_CombatAreaChangedEvent_uiEventID;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock {
    ScopedSpinLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~ScopedSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct CombatEventSource {
    uint64_t header;
    uint32_t unk08;
    uint32_t Map_uiSize;
    uint32_t Map_uiFree;
    uint32_t Map_uiLastFree;
    HashEntry* Map_pTerminator;
    uint64_t unk20;
    HashEntry* Map_pTable;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        HashEntry* result = 0;
        if (Map_pTable) {
            HashEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
    bool IsRegistered(void* argument);
};

bool CombatEventSource::IsRegistered(void* arDelegate)
{
    ScopedSpinLock guard(&lock);
    uint32_t key = CombatEventT_CombatAreaChangedEvent_uiEventID;
    bool result = false;
    void* value;
    if (GetAt(key, value)) {
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    }
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatAreaChangedEvent

// @f4 0x1408a54b0  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatMeleeAttackEvent {
// CombatEventSource_IsRegistered_CombatMeleeAttackEvent: under the object's spin lock, looks up the entry for the key in CombatEventT_CombatMeleeAttackEvent_uiEventID and, when there is
// one, returns what IsInArray_CombatDelegateBase says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_CombatMeleeAttackEvent_uiEventID;

bool IsInArray_CombatDelegateBase(Value* value, Argument* argument);

struct CombatEventSource
{
    bool CombatEventSource_IsRegistered_CombatMeleeAttackEvent(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool CombatEventSource::CombatEventSource_IsRegistered_CombatMeleeAttackEvent(Argument* arDelegate)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_CombatMeleeAttackEvent_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatMeleeAttackEvent

// @f4 0x1408a55a0  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatProjectileFiredEvent {
// CombatEventSource_IsRegistered_CombatProjectileFiredEvent: under the object's spin lock, looks up the entry for the key in CombatEventT_CombatProjectileFiredEvent_uiEventID and, when there is
// one, returns what IsInArray_CombatDelegateBase says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_CombatProjectileFiredEvent_uiEventID;

bool IsInArray_CombatDelegateBase(Value* value, Argument* argument);

struct CombatEventSource
{
    bool CombatEventSource_IsRegistered_CombatProjectileFiredEvent(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool CombatEventSource::CombatEventSource_IsRegistered_CombatProjectileFiredEvent(Argument* arDelegate)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_CombatProjectileFiredEvent_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatProjectileFiredEvent

// @f4 0x142a71e50  game/ai/combat/CombatController.cpp:70
namespace ns_init_bDebugCombatAimLocations {
// src: PC_PDB_2019 0x142a71e50: bDebugCombatAimLocations. One definition, two functions: its dynamic initializer 0x142a71e50 and its atexit
// destructor 0x142bc5780.
SettingT<INISettingCollection> bDebugCombatAimLocations("bDebugCombatAimLocations:Combat", false);
}   // namespace ns_init_bDebugCombatAimLocations

// @f4 0x142a71eb0  game/ai/combat/CombatController.cpp:68
namespace ns_init_bDebugCombatArea {
// src: PC_PDB_2019 0x142a71eb0: bDebugCombatArea. One definition, two functions: its dynamic initializer 0x142a71eb0 and its atexit
// destructor 0x142bc57c0.
SettingT<INISettingCollection> bDebugCombatArea("bDebugCombatArea:Combat", false);
}   // namespace ns_init_bDebugCombatArea

// @f4 0x142a71f10  game/ai/combat/CombatController.cpp:73
namespace ns_init_bDebugCombatAttackRange {
// src: PC_PDB_2019 0x142a71f10: bDebugCombatAttackRange. One definition, two functions: its dynamic initializer 0x142a71f10 and its atexit
// destructor 0x142bc5800.
SettingT<INISettingCollection> bDebugCombatAttackRange("bDebugCombatAttackRange:Combat", false);
}   // namespace ns_init_bDebugCombatAttackRange

// @f4 0x142a71f70  game/ai/combat/CombatController.cpp:72
// src: PC_PDB_2019 0x142a71f70: bDebugCombatTargets. One definition, two functions: its dynamic initializer 0x142a71f70 and its atexit
// destructor 0x142bc5840.
SettingT<INISettingCollection> bDebugCombatTargets("bDebugCombatTargets:Combat", false);

// @f4 0x142a71fd0  game/ai/combat/CombatController.cpp:69
namespace ns_init_bDebugCombatUnreachableLocations {
// src: PC_PDB_2019 0x142a71fd0: bDebugCombatUnreachableLocations. One definition, two functions: its dynamic initializer 0x142a71fd0 and its atexit
// destructor 0x142bc5880.
SettingT<INISettingCollection> bDebugCombatUnreachableLocations("bDebugCombatUnreachableLocations:Combat", false);
}   // namespace ns_init_bDebugCombatUnreachableLocations

// @f4 0x142a72030  game/ai/combat/CombatController.cpp:71
namespace ns_init_bDebugCombatViewLocations {
// src: PC_PDB_2019 0x142a72030: bDebugCombatViewLocations. One definition, two functions: its dynamic initializer 0x142a72030 and its atexit
// destructor 0x142bc58c0.
SettingT<INISettingCollection> bDebugCombatViewLocations("bDebugCombatViewLocations:Combat", false);
}   // namespace ns_init_bDebugCombatViewLocations

// @f4 0x142bc5780
namespace ns_atexit_bDebugCombatAimLocations {
// src: PC_PDB_2019 0x142a71e50: bDebugCombatAimLocations. One definition, two functions: its dynamic initializer 0x142a71e50 and its atexit
// destructor 0x142bc5780.
SettingT<INISettingCollection> bDebugCombatAimLocations("bDebugCombatAimLocations:Combat", false);
}   // namespace ns_atexit_bDebugCombatAimLocations

// @f4 0x142bc57c0
// src: PC_PDB_2019 0x142a71eb0: bDebugCombatArea. One definition, two functions: its dynamic initializer 0x142a71eb0 and its atexit
// destructor 0x142bc57c0.
SettingT<INISettingCollection> bDebugCombatArea("bDebugCombatArea:Combat", false);

// @f4 0x142bc5800
namespace ns_atexit_bDebugCombatAttackRange {
// src: PC_PDB_2019 0x142a71f10: bDebugCombatAttackRange. One definition, two functions: its dynamic initializer 0x142a71f10 and its atexit
// destructor 0x142bc5800.
SettingT<INISettingCollection> bDebugCombatAttackRange("bDebugCombatAttackRange:Combat", false);
}   // namespace ns_atexit_bDebugCombatAttackRange

// @f4 0x142bc5840
namespace ns_atexit_bDebugCombatTargets {
// src: PC_PDB_2019 0x142a71f70: bDebugCombatTargets. One definition, two functions: its dynamic initializer 0x142a71f70 and its atexit
// destructor 0x142bc5840.
SettingT<INISettingCollection> bDebugCombatTargets("bDebugCombatTargets:Combat", false);
}   // namespace ns_atexit_bDebugCombatTargets

// @f4 0x142bc5880
namespace ns_atexit_bDebugCombatUnreachableLocations {
// src: PC_PDB_2019 0x142a71fd0: bDebugCombatUnreachableLocations. One definition, two functions: its dynamic initializer 0x142a71fd0 and its atexit
// destructor 0x142bc5880.
SettingT<INISettingCollection> bDebugCombatUnreachableLocations("bDebugCombatUnreachableLocations:Combat", false);
}   // namespace ns_atexit_bDebugCombatUnreachableLocations

// @f4 0x142bc58c0
// src: PC_PDB_2019 0x142a72030: bDebugCombatViewLocations. One definition, two functions: its dynamic initializer 0x142a72030 and its atexit
// destructor 0x142bc58c0.
SettingT<INISettingCollection> bDebugCombatViewLocations("bDebugCombatViewLocations:Combat", false);

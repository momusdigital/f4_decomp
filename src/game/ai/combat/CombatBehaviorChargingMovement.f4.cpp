// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "AITimeStamp.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <float.h>
#include <string.h>
#include "BSSpinLock.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorFunc1.h"
#include "shared/CombatBehaviorIdle.h"
#include "shared/CombatBehaviorNode.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/NodeData.h"
#include "shared/RefObj.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingGoalPolicyWithdraw.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "NiPointer.h"
#include "shared/CombatPathBuilder.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/AStarNode.h"
#include "shared/AStarSearchBase.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "BSScrapArray.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingSolution.h"
#include "BSPointerHandle.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatPathController.h"
#include "shared/CombatBehaviorEventSink.h"
#include "shared/CombatProblematicTargets.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/ActorHandle.h"
#include "types/CombatController.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatGroup.h"
#include "types/CombatState.h"
#include "types/CombatInventory.h"
#include "types/CombatBlackboard.h"
#include "types/TESCombatStyle.h"
#include "shared/CombatViewController.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextCloseMovement.h"
#include "types/CombatActorHitEvent.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatNonSupportContactEvent.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatBehaviorContext.h"
#include "types/CombatBehaviorContextChargingMovement.h"
#include "types/CombatBlackboardFlag.h"
#include "types/CombatBehaviorSequence.h"
#include "types/CombatBehaviorRepeat.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/ActionInput.h"
#include "shared/CombatTargetLocationSearch.h"
#include "types/ConditionalChildSelector.h"
#include "types/MeanderSettingsData.h"
#include "types/IMovementParameters.h"
#include "types/ScrapHeap.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "types/CombatMeleeAttackEvent.h"

// @f4 0x1408460d0  game/ai/combat/CombatBehaviorChargingMovement.cpp:328
namespace ns_CombatProblematicTargets_Update {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (CombatProblematicTargets: the targets at 0)
class CombatProblematicTargets
{
public:
    class Target
    {
    public:
        unsigned int hTarget;
        float fExpireTime;
    };

    void Update();

    BSTArray<Target> Targets;
};

extern float AITimer_fTimer;   // the current combat time

// Drops the targets whose time ran out.
// src: PC_PDB_2019 0x1408460d0
void CombatProblematicTargets::Update()
{
    Targets.ConditionalRemove([](const Target& arTarget, bool& rbRemove) -> BSContainer::ForEachResult
    {
        if (!(arTarget.fExpireTime - AITimer_fTimer > 0.0f))
            rbRemove = true;
        return BSContainer::Continue;
    }, false);
}
}   // namespace ns_CombatProblematicTargets_Update

// @f4 0x1408461d0  game/ai/combat/CombatBehaviorChargingMovement.cpp:339
namespace ns_CombatProblematicTargets_SaveGame {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BGSSaveGameBuffer; its members are not used here)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09c70
    void SaveVariableSizedValue(unsigned int auiValue);
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: its BGSSaveGameBuffer base is at 0; its own members are not used here)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes, as CombatProblematicTargets::Target is 8 bytes with the stamp at 04)
// src: reasoned layout (the time it was stamped at)
class AITimeStamp
{
public:
    // src: PC_PDB_2019 0x140e8f180
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTime;                // 00
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatProblematicTargets, 0x18 bytes: the targets array at 00)
class CombatProblematicTargets
{
public:
    // src: PC_PDB_2019 (CombatProblematicTargets::Target, 8 bytes)
    // src: reasoned names (the reference handle at 00, when it became problematic at 04)
    struct Target
    {
        BSPointerHandle<TESObjectREFR> hTarget;     // 00
        AITimeStamp Timestamp;                      // 04
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BSTArray<Target> Targets;                       // 00
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 0x1408461d0
void CombatProblematicTargets::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    // Save the number of problematic targets.
    // Q14: the count is read behind a test of the array's address; reading Targets.GetSize() directly compiles
    // to different code (no test, other saved registers).
    const BSTArray<Target>* pTargets = &Targets;
    uint32_t uiCount = pTargets ? Targets.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    // Save each target as the form ID of the reference its handle refers to, then the time it was stamped.
    for (uint32_t i = 0; i < uiCount; ++i) {
        // Q14: the element is bound to a reference first; handing Targets[i].hTarget straight to the lookup
        // compiles to different code (other saved registers and a longer loop body).
        const Target& rTarget = (*pTargets)[i];
        {
            // The reference is dropped before the time stamp is saved.
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(rTarget.hTarget));
            apSaveGameBuffer->SaveFormID(spref, 0);
        }
        rTarget.Timestamp.SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_CombatProblematicTargets_SaveGame

// @f4 0x140846dc0  game/ai/combat/CombatBehaviorChargingMovement.cpp:512
namespace ns_CombatBehaviorContextChargingMovement_CheckMustSprint {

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
    // Q14: the copy constructor is written out; with the implicit one the looked-up pointer is kept in rcx
    // instead of rdx up to the release.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t pSinksA_pBuffer;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pPendingRegistersA_pBuffer;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t pPendingUnregistersA_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t pParentCell;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t data_pObjectReference;                     // e0
    uint64_t unke8;                     // e8
    uint64_t pLoadedData;                     // f0
    uint64_t pInventoryList;                     // f8
    uint64_t spExtraList_pPtr;                    // 100
    uint64_t unk108;                    // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
// src: reasoned layout (the members up to 3f0 are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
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

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;                  // 00
    BSHandleRefObject* m_pObject;       // 08
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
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

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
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
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker and target handles at 68 and 6c, their cached pointers at 178 and 180)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    // src: reasoned name (the actor this controller fights against)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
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
    BSPointerHandle<Actor> hTarget;     // 6c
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
    Actor* pTarget;                     // 180
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t ResourceMap_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t ResourceMap_pTable;                     // 28
    uint64_t ThreadArray_pBuffer;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t CurrentThreadStack_pBuffer;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t pDefaultThread;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t ContextPtr_pThread;                    // 128
    uint64_t unk130;                    // 130
    uint64_t pCurrentNode;                    // 138
    uint64_t pPreviousNode;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6a90
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

// src: reasoned name (the distance beyond which a charging actor sprints)
extern float fCombatChargingSprintAlwaysRange_uValue_str;

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckMustSprint() const;
};

// src: PC_PDB_2019 0x140846dc0
bool CombatBehaviorContextChargingMovement::CheckMustSprint() const
{
    // The attacker sprints while it is at least the sprint distance away from its target.
    CombatHandlePtrProxy<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtrProxy<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    return CombatUtilities::CalculateDistanceSquared(spattacker.GetPointer(), sptarget.GetPointer()) >=
        fCombatChargingSprintAlwaysRange_uValue_str * fCombatChargingSprintAlwaysRange_uValue_str;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CheckMustSprint

// @f4 0x140847030  game/ai/combat/CombatBehaviorChargingMovement.cpp:862
namespace ns_CombatBehaviorContextChargingMovement_CalcSideswipeChance {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};








template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    CombatGroup* pUnknown040;
    CombatState* pUnknown048;
    CombatInventory* pUnknown050;
    CombatBlackboard* pUnknown058;
    CombatBehaviorController* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    TESCombatStyle* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    CombatAimController* pUnknown0B0;
    CombatAimController* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    CombatViewController* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    CombatArea* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    CombatTargetSelector* pUnknown118;
    CombatTargetSelector* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    CombatBehaviorThread* pUnknown60;
    CombatController* pCombatController;    // +0x68

    static CombatController* GetCurrentCombatController();
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    CombatBehaviorThread* pUnknown128;
    void* pUnknown130;
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158

    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimeStamp {
public:
    float GetTimeUntil() const { return fTime - AITimer_fTimer; }

    float fTime;
};

// CombatAIFormulas::CalcSprintChargeProbability (pack callee name); returns the attacker's combat style float at +0x90.
float CombatAIFormulas_CalcFlipThrowProbability(Actor* apActor);
// CombatAIFormulas::CalcSprintChargeProbability (pack callee name); returns the attacker's combat style float at +0x94.
float CombatAIFormulas_CalcSprintChargeProbability(Actor* apActor);
// CombatAIFormulas::CalcDisengageProbability (pack callee name); returns the attacker's combat style float at +0x98.
float CombatAIFormulas_CalcSideswipeProbability(Actor* apActor);

class CombatTrackTargetAimController;


class CombatTargetLocation;
class CombatTargetSelectorPreferred;


class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent> {
public:
    float CalcSideswipeChance() const;
    bool QCanSideswipe() const;

    NiPointer<CombatTargetLocation> spChargeTargetLocation;              // +0x18
    BSPointerHandle<Actor> hMoveTarget;                                  // +0x20
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;           // +0x28
    AITimeStamp AllowFlipDynamicObject;                                  // +0x30
    AITimeStamp AllowRecheckNearDynamicObject;                           // +0x34
    AITimeStamp AllowAOEAttack;                                          // +0x38
    AITimeStamp AllowSideswipe;                                          // +0x3c
    AITimeStamp AllowChargeRoar;                                         // +0x40
    AITimeStamp AllowDisengage;                                          // +0x44
    BSPointerHandle<TESObjectREFR> hDynamicObjectThatTargetIsNear;       // +0x48
    float fTimeInCloseProximityToTarget;                                 // +0x4c
    float fTimeNearTargetWithoutHitting;                                 // +0x50
    bool bKeepTryingToFlipThrow;                                         // +0x54
    CombatProblematicTargets ProblematicFlipThrowTargets;                // +0x58
};

// src: PC_PDB_2019 0x140847030
float CombatBehaviorContextChargingMovement::CalcSideswipeChance() const
{
    float fChance = 0.0f;
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    if (spattacker && !(AllowSideswipe.GetTimeUntil() > 0.0f) && QCanSideswipe()) {
        const float fFirst = CombatAIFormulas_CalcFlipThrowProbability(spattacker);
        const float fRemaining = 1.0f - (CombatAIFormulas_CalcSprintChargeProbability(spattacker) + fFirst);
        fChance = CombatAIFormulas_CalcSideswipeProbability(spattacker) / fRemaining;
    }
    return fChance;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CalcSideswipeChance

// @f4 0x1408483a0  game/ai/combat/CombatBehaviorChargingMovement.cpp:946
namespace ns_CombatBehaviorContextChargingMovement_SaveGame {

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = uiBufferPosition + sizeof(T);
      if (end > uiBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = value;
      uiBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class CombatObject {
public:
  virtual ~CombatObject();
  void IncRefCount();
  void DecRefCount();
};
class CombatTargetLocation : public CombatObject {};
class CombatTargetSelectorPreferred : public CombatObject {};
template <class T, class Manager, class Save, class Load> class CombatObjectT {
public:
  static void Save(Save *apSaveGameBuffer, T *apCombatObject);
};
typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaver;

class AITimeStamp {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  float fTime;
};

class CombatProblematicTargets {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  void *pTargets[3];
};

class CombatBehaviorContextCloseMovement {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  char pad0[0x18];
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  NiPointer<CombatTargetLocation> spChargeTargetLocation;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMoveTarget;
  NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
  AITimeStamp AllowFlipDynamicObject;
  AITimeStamp AllowRecheckNearDynamicObject;
  AITimeStamp AllowAOEAttack;
  AITimeStamp AllowSideswipe;
  AITimeStamp AllowChargeRoar;
  AITimeStamp AllowDisengage;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
  float fTimeInCloseProximityToTarget;
  float fTimeNearTargetWithoutHitting;
  bool bKeepTryingToFlipThrow;
  CombatProblematicTargets ProblematicFlipThrowTargets;
};

// src: PC_PDB_2019 0x1408483a0
void CombatBehaviorContextChargingMovement::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
  CombatBehaviorContextCloseMovement::SaveGame(apSaveGameBuffer);
  CombatObjectSaver::Save(apSaveGameBuffer, spChargeTargetLocation);
  CombatObjectSaver::Save(apSaveGameBuffer, spPriorityTarget);
  AllowFlipDynamicObject.SaveGame(apSaveGameBuffer);
  AllowRecheckNearDynamicObject.SaveGame(apSaveGameBuffer);
  AllowAOEAttack.SaveGame(apSaveGameBuffer);
  AllowSideswipe.SaveGame(apSaveGameBuffer);
  AllowChargeRoar.SaveGame(apSaveGameBuffer);
  AllowDisengage.SaveGame(apSaveGameBuffer);
  {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef = hDynamicObjectThatTargetIsNear;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    apSaveGameBuffer->SaveFormID(spRef, 0);
  }
  apSaveGameBuffer->SaveData(&fTimeNearTargetWithoutHitting, sizeof(fTimeNearTargetWithoutHitting));
  apSaveGameBuffer->SaveData(&fTimeInCloseProximityToTarget, sizeof(fTimeInCloseProximityToTarget));
  apSaveGameBuffer->SaveData(&bKeepTryingToFlipThrow, sizeof(bKeepTryingToFlipThrow));
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hMoveTarget;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  ProblematicFlipThrowTargets.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorContextChargingMovement_SaveGame

// @f4 0x140849de0  game/ai/combat/CombatBehaviorChargingMovement.cpp:2078
namespace ns_CombatBehaviorWithdraw_ProcessEvent {
// src: PC_PDB_2019 0x140849de0
class Actor;
template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : handle(rhs.handle) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;

    bool IsValid() const { return handle.handle != 0; }
};

typedef BSPointerHandle<Actor> ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct BSHandleEntry {
    uint32_t handle;
    uint32_t pad04;
    BSHandleRefObject* object;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* ptr) {
        if (m_pObject != ptr) {
            if (ptr) {
                ptr->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = ptr;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    ActorHandle handle;

    CombatHandlePtrProxy(T* cached, const ActorHandle& fallback)
        : pObject(cached)
        , handle(cached ? BSUntypedPointerHandle_21_5_hNull : fallback) {}
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& out) {
        uint32_t bits = handle.handle.handle;
        if (bits != 0) {
            uint32_t index = bits & 0x1fffff;
            uint32_t gen = bits & 0x3e00000;
            BSHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            T* ptr = static_cast<T*>(entry.object);
            out = ptr;
            uint32_t entryBits = entry.handle;
            if ((entryBits & 0x4000000) == 0 || (entryBits & 0x3e00000) != gen ||
                (static_cast<uint32_t>(out.m_pObject->uiRefCount) >> 11) != index) {
                out = 0;
            }
        } else {
            out = 0;
        }
        return out.m_pObject != 0;
    }
};

class ActorForm { public: virtual ~ActorForm(); char state[24]; };
class Actor : public ActorForm, public BSHandleRefObject {};
template <class T>
class CombatHandlePtr {
public:
    NiPointer<T> spObject;
    T* pObject;

    CombatHandlePtr(const CombatHandlePtrProxy<T>& proxy) : spObject() {
        if (proxy.handle.IsValid()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(proxy.handle, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = proxy.pObject;
        }
    }
    ~CombatHandlePtr() {}

    T* const& GetPtr() const { return pObject; }
    operator T*() const { return GetPtr(); }
    T* operator->() const { return GetPtr(); }
};

class CombatController {
public:
    char state[0x68];
    ActorHandle attackerHandle;
    char targetState[0x178-0x6c];
    Actor* cachedAttacker;
    ActorHandle GetAttackerHandle() const { return attackerHandle; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(cachedAttacker,GetAttackerHandle()); }
};
class CombatBehaviorController { public: char state[0x68]; CombatController* controller; };
class CombatBehaviorThread { public: char state[0x148]; unsigned status; char threadState[12]; CombatBehaviorController* behavior; };
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
class CombatPath { public: void Stop(); };
class CombatBehaviorAccessors { public: static void Fail(); };
bool ShouldStopForContactEvent(Actor*);
class CombatBehaviorWithdraw {
    char behaviorState[16];
    CombatPath* path;
public:
    void ProcessEvent(const CombatNonSupportContactEvent&);
};
void CombatBehaviorWithdraw::ProcessEvent(const CombatNonSupportContactEvent&) {
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->behavior->controller->GetAttacker());
    if (spattacker && path && ShouldStopForContactEvent(spattacker)) {
        path->Stop();
        if (CombatBehaviorController_pCurrentThread->status != 1) CombatBehaviorAccessors::Fail();
    }
}
}   // namespace ns_CombatBehaviorWithdraw_ProcessEvent

// @f4 0x14084a090  game/ai/combat/CombatBehaviorChargingMovement.cpp:2136
namespace ns_CombatBehaviorChargePast_Enter {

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    // src: reasoned name (the number of references held)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    long m_uiRefCount;                  // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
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

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x1400229c0
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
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
        return arSmartPointer.m_pObject != 0;
    }
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (the handle of an actor; an actor nobody holds yet gets the null handle)
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && apActor->QRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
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
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the target's handle at 6c and its cached pointer at 180)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights against)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t Map_pTerminator;                 // 18
    uint64_t unk20;                 // 20
    uint64_t Map_pTable;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t pCombatGroup;                 // 40
    uint64_t pCombatState;                 // 48
    uint64_t pCombatInventory;                 // 50
    uint64_t pCombatBlackboard;                 // 58
    uint64_t pBehaviorController;                 // 60
    uint32_t hAttacker_iBits;                     // 68
    BSPointerHandle<Actor> hTarget;     // 6c
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t pCurrentCombatStyle;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t AimControllerArray_pBuffer;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t pActiveAimController;                 // b0
    uint64_t pCurrentAimController;                 // b8
    uint64_t ViewControllerArray_pBuffer;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t pActiveViewController;                 // d8
    uint64_t CombatAreaArray_pBuffer;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t pActiveCombatArea;                 // f8
    uint64_t TargetSelectorArray_pBuffer;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t spDefaultTargetSelector_m_pObject;                // 118
    uint64_t pActiveTargetSelector;                // 120
    uint64_t CombatObjectArray_pBuffer;                // 128
    uint64_t unk130;                // 130
    uint64_t unk138;                // 138
    uint64_t unk140;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    uint64_t BehaviorTreeMap_pTerminator;                // 158
    uint64_t unk160;                // 160
    uint64_t BehaviorTreeMap_pTable;                // 168
    uint64_t unk170;                // 170
    uint64_t spCachedAttacker_m_pObject;                // 178
    Actor* pTarget;                     // 180
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t ResourceMap_pTerminator;                 // 18
    uint64_t unk20;                 // 20
    uint64_t ResourceMap_pTable;                 // 28
    uint64_t ThreadArray_pBuffer;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t CurrentThreadStack_pBuffer;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t pDefaultThread;                 // 60
    CombatController* pCombatController;    // 68
};

// src: reasoned name (one entry of the behavior thread's context stack: where the node's data starts)
struct CombatBehaviorContextEntry
{
    uint64_t unk0;                      // 00
    uint32_t uiDataOffset;              // 08
    uint32_t unkc;                      // 0c
};

// src: reasoned name (the context memory of a behavior thread: a data buffer and a small array of entries)
struct CombatBehaviorContextMemory
{
    char* pData;                        // 00
    uint64_t unk8;                      // 08
    uint32_t uiCapacity;                // 10  the top bit is set while the entries are stored in place
    uint32_t unk14;                     // 14
    union
    {
        CombatBehaviorContextEntry* pEntries;
        CombatBehaviorContextEntry kLocalEntries[1];
    };                                  // 18

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiCapacity & 0x80000000) ? kLocalEntries : pEntries;
    }
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
// src: reasoned layout (the handle of the actor charged at, at 20)
struct CombatBehaviorContextChargingMovement
{
    uint64_t spAimController_m_pObject;                      // 00
    uint64_t spTargetLocation_m_pObject;                      // 08
    uint64_t unk10;                     // 10
    uint64_t spChargeTargetLocation_m_pObject;                     // 18
    BSPointerHandle<Actor> hTarget;     // 20
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its context memory at 128, the current node at 130, its behavior controller at 158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentData() const
    {
        return (T*)(pMemory->pData + pMemory->GetEntries()[uiCurrentNode].uiDataOffset);
    }

    // src: PC_PDB_2019 0x1410c7fd0
    void SetFailed(bool abFailed);
    // src: PC_PDB_2019 0x1410c7be0
    void Ascend();

    uint64_t Stack_pBuffer;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t unk118;                // 118
    uint64_t unk120;                // 120
    CombatBehaviorContextMemory* pMemory;   // 128
    uint32_t uiCurrentNode;             // 130
    uint32_t unk134;                    // 134
    uint64_t pCurrentNode;                // 138
    uint64_t pPreviousNode;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (BSRandom)
namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12cf0
    uint32_t UnsignedInt();
}

// src: PC_PDB_2019 (CombatBehaviorChargePast; 0x40 bytes)
class CombatBehaviorChargePast
{
public:
    void Enter();
    // src: PC_PDB_2019 0x14084a500
    bool BuildPath();

    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t spPath_m_pObject;                 // 20
    uint64_t spAimController_m_pObject;                 // 28
    bool bSide;                         // 30
    bool bFront;                        // 31
    bool Sprint;                        // 32
};

// src: PC_PDB_2019 0x14084a090
void CombatBehaviorChargePast::Enter()
{
    // Pick the side to pass the target on at random.
    bSide = BSRandom::UnsignedInt() < 0x7fffffff;
    if (BuildPath()) {
        // Remember the target in the charging context.
        CombatHandlePtrProxy<Actor> target(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
        BSScopedHandleRef<Actor> sptarget(target.spObject);
        CombatBehaviorContextChargingMovement* pContext =
            CombatBehaviorController_pCurrentThread->GetCurrentData<CombatBehaviorContextChargingMovement>();
        pContext->hTarget = GetActorHandle(target.GetPointer());
    } else {
        // No path: the behavior fails and hands control back to its parent.
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorChargePast_Enter

// @f4 0x14084a1f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:2227
namespace ns_CombatBehaviorChargePast_Update {
// src: PC_PDB_2019 0x14084a1f0
// CombatBehaviorChargePast::Update
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// One step of the charge-past behaviour: the path is updated, a failed path fails the behaviour
// thread and a path that is no longer running ends the step.  While the path runs and the move
// target still checks out, the step keeps going only while the attacker has been near the target
// without hitting it for less than the charging go-close time; once the target has moved further
// than the two actors' widths allow, a new path is built.


// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low ten bits of the count are the
// count, the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QHandleIndex() const { return m_uiRefCount >> 11; }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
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
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 Actor  (game/actors/actor.h)
class Actor : public TESObjectREFR
{
public:
    const NiPoint3& GetLocationOnActor() const;      // 0x140d704e0
};

// The actor's width, or the diameter of the reference when it is not an actor.
float Actor_GetWidth(Actor* apActor);

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


// src: reasoned layout (an entry of the handle table: the handle bits, then the object)
class BSPointerHandleManagerEntry
{
public:
    unsigned int uiHandle;
    BSHandleRefObject* pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut)
    {
        unsigned int uiHandle = arHandle.iBits;
        if (uiHandle) {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspOut = static_cast<T*>(static_cast<TESObjectREFR*>(entry.pObject));
            if (!(entry.uiHandle & 0x4000000) || (entry.uiHandle & 0x3e00000) != uiAge ||
                arspOut->QHandleIndex() != uiIndex) {
                arspOut = 0;
            }
        } else {
            arspOut = 0;
        }
        return arspOut != 0;
    }
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                                                     // 00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;     // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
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
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};




// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};


// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        kNotStarted = 0,
        kFirstActiveState = 1,
        kLastActiveState = 4,
        kFailed = 6
    };

    enum SPEED
    {
        kDefaultSpeed = 0
    };

    virtual void Start();

    ActorHandle hActor;                              // +0x010
    STATE eState;                                    // +0x014
    STATE eLastState;                                // +0x018
    SPEED eSpeed;                                    // +0x01c
    AITimer RetryTimer;                              // +0x020
    AITimer WaitTimer;                               // +0x028
    NiPointer<CombatPathController> spPathController; // +0x030
    CombatFlagsT<int> Flags;                         // +0x038
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatBehaviorController;

class CombatController
{
public:
    uint64_t unk000[12];
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;
    uint64_t unk078[31];
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188

    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    // src: reasoned name (the actor it fights)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }
};


// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};


// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

class CombatBehaviorAccessors
{
public:
    static void Fail();                 // 0x140870280

    template <class TContext>
    static TContext* GetContext()
    {
        return reinterpret_cast<TContext*>(GetCurrentThread()->ContextPtr.GetObject());
    }

    static CombatBehaviorThread* GetCurrentThread()
    {
        return CombatBehaviorThread::GetCurrentThread();
    }

    // src: reasoned name (the combat controller of the running behaviour thread)
    static CombatController* GetCombatController()
    {
        return GetCurrentThread()->pController->pCombatController;
    }
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x140872590
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};



class CombatTargetLocation;
class CombatTrackTargetAimController;
class CombatTargetSelectorPreferred;
class CombatAimController;



// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatMeleeAttackEvent>
{
public:
    bool CheckMoveTarget() const;                                   // 0x140848320

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;      // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
        hDynamicObjectThatTargetIsNear;                             // +0x048
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// How long the attacker may stay near the target without hitting it before it closes in, and the
// share of the two actors' widths the target may move before the path is rebuilt.
extern SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime;
extern SettingT<GameSettingCollection> fCombatChargingTargetMovedRepathScale;

// src: PC_PDB_2019 CombatBehaviorChargePast  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorChargePast
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorChargePast, const CombatNonSupportContactEvent>
{
public:
    void Update();
    bool BuildPath();                                // 0x14084a500

    NiPoint3A SavedTargetPos;                        // +0x010
    NiPointer<CombatPath> spPath;                    // +0x020
    NiPointer<CombatAimController> spAimController;  // +0x028
    bool bSide;                                      // +0x030
    bool bFront;                                     // +0x031
    bool Sprint;                                     // +0x032
};

// src: PC_PDB_2019 0x14084a1f0
void CombatBehaviorChargePast::Update()
{
    spPath->Update();

    if (spPath->eState == CombatPath::kFailed) {
        CombatBehaviorThread* pThread = CombatBehaviorAccessors::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    } else {
        const CombatPath* __restrict pPath = spPath.m_pObject;
        if (static_cast<unsigned int>(pPath->eState) - CombatPath::kFirstActiveState <=
                CombatPath::kLastActiveState - CombatPath::kFirstActiveState &&
            CombatBehaviorAccessors::GetContext<CombatBehaviorContextChargingMovement>()->CheckMoveTarget()) {
            if (!(fCombatChargingGoCloseIfNotHittingTime.uValue.f > GetContext()->fTimeNearTargetWithoutHitting)) {
                CombatBehaviorAccessors::Fail();
            } else {
                CombatHandlePtr<Actor> spattacker(CombatBehaviorAccessors::GetCombatController()->GetAttacker());
                CombatHandlePtr<Actor> sptarget(CombatBehaviorAccessors::GetCombatController()->GetTarget());
                float fAttackerWidth = Actor_GetWidth(spattacker);
                float fWidths = fAttackerWidth + Actor_GetWidth(sptarget);
                float fMovedLimit = fCombatChargingTargetMovedRepathScale.uValue.f * fWidths;
                float fSavedX = SavedTargetPos.x;
                float fSavedY = SavedTargetPos.y;
                const NiPoint3& rLocation = sptarget->GetLocationOnActor();
                float fDeltaX = fSavedX - rLocation.x;
                float fDeltaY = fSavedY - rLocation.y;
                if (fDeltaX * fDeltaX + fDeltaY * fDeltaY > fMovedLimit * fMovedLimit) {
                    if (!BuildPath())
                        CombatBehaviorAccessors::Fail();
                }
            }
        } else {
            CombatBehaviorAccessors::GetCurrentThread()->Ascend();
        }
    }
}
}   // namespace ns_CombatBehaviorChargePast_Update

// @f4 0x14084bcd0  game/ai/combat/CombatBehaviorChargingMovement.cpp:2602
namespace ns_CombatBehaviorAOEAttack_Enter {
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<Actor *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.ptr->m_uiRefCount >> 11) != index) {
      out.Set(0);
    }
  } else
    out.reset();
  return out.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatController {
public:
  char state[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
  CombatController *GetCombatController() const { return pCombatController; }
};

struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
  void Ascend();
  void SetFailed(bool);
  void Fail() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
class ActionInput {
public:
  struct Data {
    float value;
    Data() : value(0.0f) {}
  };
};
class CombatAnimation {
public:
  enum ANIM { AOE_ATTACK = 32 };
  CombatAnimation(Actor *, ANIM, ActionInput::Data);
  ~CombatAnimation();
  bool Check();
  bool GetEventData(const BSFixedString &, float &);
  unsigned __int64 ActionData[12];
  unsigned __int64 ClipData[4];
  unsigned eState;
};

struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  char controllerState[0x30];
  // The controller address is passed unchanged to the constructor.
  CombatDisableAimController(void *, unsigned, CommandOptions);
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct BSPathingGoal {
  char targetState[0x3b];
  unsigned char flags;
  char movementState[0x14];
  void SetPointToFace(const NiPoint3 &, float);
};
struct BSPathingRequest {
  char start[0x48];
  BSPathingGoal Goal;
  char restrictions[0x22];
  unsigned short searchFlags;
};
class CombatPath;
template <> class NiPointer<CombatPath> {
public:
  CombatPath *ptr;
};
class CombatPath {
public:
  virtual void UnresolvedSlot0();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void UnresolvedSlot4();
  virtual void UnresolvedSlot5();
  virtual void UnresolvedSlot6();
  virtual void Start();
  virtual void UnresolvedSlot8();
  virtual void UnresolvedSlot9();
  virtual void UnresolvedSlot10();
  virtual void UnresolvedSlot11();
  virtual void UnresolvedSlot12();
  virtual void UnresolvedSlot13();
  virtual void UnresolvedSlot14();
  virtual void UnresolvedSlot15();
  virtual void UnresolvedSlot16();
  virtual BSPathingRequest *GetRequest();
};
class CombatBehaviorAOEAttack;
// GetContext receives the action itself because its context base begins at
// offset zero.
extern CombatBehaviorContextChargingMovement *
CombatBehaviorContextChild_GetContext_CombatBehaviorContextChargingMovement(const CombatBehaviorAOEAttack *);
extern void CombatBehaviorContextChargingMovement_SetMoveTarget(CombatBehaviorContextChargingMovement *, Actor *);
template <class T> struct CombatFlagsT {
  T flags;
  CombatFlagsT(T f) : flags(f) {}
};
extern CombatPath *CombatPathUtilities_CreatePath(Actor *, Actor *, float,
                                 CombatFlagsT<__int64>);
// The shared assignment routine takes the path member and the path returned by
// CreatePath.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *,
                                            CombatPath *);
extern const BSFixedString FixedStrings_strAttackStopEvent;
extern const float fCombatChargingAOEAttackRange_uValue_str, fCombatAngleTolerance_uValue_str;
extern float DEG_1_CombatBehaviorChargingMovement;
class CombatBehaviorAOEAttack {
public:
  NiPointer<CombatDisableAimController> spAimController;
  NiPointer<CombatPath> spPath;
  AITimer fAOEAttackTimer;
  void Enter();
};
// src: PC_PDB_2019 0x14084bcd0
void CombatBehaviorAOEAttack::Enter() {
  spAimController.Set(new CombatDisableAimController(
      CombatBehaviorController_pCurrentThread->pController->GetCombatController(), 6, CommandFlag(0)));
  ActorRef spattacker(
      CombatBehaviorController_pCurrentThread->pController->GetCombatController()->Attacker());
  ActorRef sptarget(
      CombatBehaviorController_pCurrentThread->pController->GetCombatController()->Target());
  if (spattacker.actor && sptarget.actor) {
    CombatAnimation attackAnim(spattacker.actor, CombatAnimation::AOE_ATTACK,
                               ActionInput::Data());
    float ftime = 0;
    if (attackAnim.Check() && attackAnim.GetEventData(FixedStrings_strAttackStopEvent, ftime)) {
      NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities_CreatePath(spattacker.actor, sptarget.actor,
                                           fCombatChargingAOEAttackRange_uValue_str, 5));
      float tolerance = DEG_1_CombatBehaviorChargingMovement * fCombatAngleTolerance_uValue_str;
      const NiPoint3 &location = sptarget.actor->data.Location;
      BSPathingGoal &facing = spPath.ptr->GetRequest()->Goal;
      facing.SetPointToFace(location, tolerance);
      BSPathingGoal &goal = spPath.ptr->GetRequest()->Goal;
      goal.flags &= ~2;
      goal.flags |= 1;
      spPath.ptr->GetRequest()->searchFlags |= 1;
      spPath.ptr->Start();
      CombatBehaviorContextChargingMovement_SetMoveTarget(CombatBehaviorContextChild_GetContext_CombatBehaviorContextChargingMovement(this), sptarget.actor);
    } else {
      CombatBehaviorController_pCurrentThread->Ascend();
    }
  } else {
    CombatBehaviorController_pCurrentThread->Fail();
  }
}
}   // namespace ns_CombatBehaviorAOEAttack_Enter

// @f4 0x14084e000  game/ai/combat/CombatBehaviorChargingMovement.cpp:2773
namespace ns_CombatBehaviorFlipDynamicObject_CheckInProximityForFlip {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const throw() { return ptr; }
  void Set(T *value) throw() {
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  float GetDistanceSqFromPoint(const NiPoint3 &aPt) const;
  char referenceState[0xc0 - 0x30];
};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.object));
    if (!(rEntry.state & 0x4000000) || (rEntry.state & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      spSmartPointerOut.Set(0);
    }
  } else {
    spSmartPointerOut.Set(0);
  }
  return spSmartPointerOut.ptr != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut.Set(rEntry.object);
    if (!(rEntry.state & 0x4000000) || (rEntry.state & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut.Set(0);
    }
  } else {
    spSmartPointerOut.Set(0);
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatController {
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x14];
  unsigned eState;
  char nodeState2[0xc];
  CombatBehaviorController *pController;
  CombatBehaviorContextChargingMovement *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextChargingMovement *>(
        context->data + context->Entries()[index].offset);
  }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;


extern const float fCombatChargingFlipThrowRadiusPadding_uValue_str;
class CombatBehaviorFlipDynamicObject {
public:
  bool CheckInProximityForFlip() const;

  char base[0x24];
  ObjectHandle hRefToFlip;
  int ePhase;
  char pad[4];
  NiPoint3 FlipPoint;
};

// src: PC_PDB_2019 0x14084e000
bool CombatBehaviorFlipDynamicObject::CheckInProximityForFlip() const {
  bool bInProximity = false;
  ActorRef spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
  NiPointer<TESObjectREFR> sprefToFlip;
  ObjectManager::GetSmartPointer(hRefToFlip, sprefToFlip);
  if (spattacker.actor) {
    if (sprefToFlip) {
      float fRadius = fCombatChargingFlipThrowRadiusPadding_uValue_str;
      bInProximity = spattacker.actor->GetDistanceSqFromPoint(FlipPoint) <= fRadius * fRadius;
    }
  }
  return bInProximity;
}
}   // namespace ns_CombatBehaviorFlipDynamicObject_CheckInProximityForFlip

// @f4 0x14084e160  game/ai/combat/CombatBehaviorChargingMovement.cpp:3281
namespace ns_CombatBehaviorFlipDynamicObject_SaveGame {
// src: PC_PDB_2019 0x14084e160 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts, the save helpers'
// layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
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

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members; the size, 0x10)
class __declspec(align(16)) NiPoint3A
{
public:
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID and the SaveFormID
// template for a handle with its local spForm, with their parameters); the handle overload resolves the handle and
// saves the form it names, as the game's own copies of them do (SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5>
// > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const NiPoint3A* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (base)
class CombatPath : public CombatObject
{
};

// src: PDB 1.10.155 (base: CombatAimControllerBase, itself a combat object)
class CombatAimController : public CombatObject
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (members, the enumeration's name, SaveGame; the size, 0x40)
class CombatBehaviorFlipDynamicObject
{
public:
    enum FLIP_STATE
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    uint8_t unknown018[0x8];
    AITimeStamp AllowRecheckPath;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefToFlip;
    FLIP_STATE ePhase;
    NiPoint3A FlipPoint;
};

// Saves the behavior's path and aim controller, the reference it flips (none when the handle is stale), when it may
// check its path again, its phase and the point it flips at. The phase, an enumeration, goes through SaveDataEndian with
// its own size, as the game's code calls it. The metadata argument is unused by these writes and the game's code shows
// no value for it: written 0.
void CombatBehaviorFlipDynamicObject::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    apSaveGameBuffer->SaveFormID(hRefToFlip, 0);
    AllowRecheckPath.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&ePhase, sizeof(ePhase), sizeof(ePhase), 0);
    apSaveGameBuffer->SaveData(&FlipPoint, sizeof(FlipPoint), 0);
}
}   // namespace ns_CombatBehaviorFlipDynamicObject_SaveGame

// @f4 0x14084e490  game/ai/combat/CombatBehaviorChargingMovement.cpp:153
namespace ns_CombatBehaviorTreeChargingMovement_Initialize {
// CombatBehaviorTreeChargingMovement, virtual function slot 0: builds the charging movement behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

namespace CombatAnimation {
    enum ANIM {
        kAnimRoar = 0x19
    };
}
namespace CombatPath {
    enum SPEED {
        kSpeedRun = 5,
        kSpeedSprint = 7
    };
}
extern CombatBlackboardFlag InitialFlourishBlackboardFlag;

// Time between roars.
extern float fCombatChargingChargePastRoarDelay_uValue_str;


// A second base, so that pointers to members of the charging context carry an adjustment.
class CombatBehaviorContextChargingTimer {
public:
    virtual void Unk00();
    float timer;
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement, public CombatBehaviorContextChargingTimer {
public:
    float CalcInitialStompRoarChance() const;
    float CombatBehaviorContextChargingMovement_CalcTooLongWithoutHittingChance() const;
    float CalcFlipVeryNearDynamicObjectChance();
    float CalcFlipDynamicObjectChance();
    float CalcAOEAttackChance() const;
    float CalcAllowSprintChance() const;
    float CombatBehaviorContextChargingMovement_CalcChargePastRoarChance() const;
    float CalcSideswipeChance() const;
    void CombatBehaviorContextChargingMovement_ResetTooLongWithoutHittingTimer();
    void CombatBehaviorContextChargingMovement_SetTimeUntilChargeRoarAllowed(float time);
    bool CalcRelentChance(bool flag);
};

bool RandomBoolChance(float chance);

// Name of the node that goes back to close movement.
extern "C" const char str_Charging_Close_Movement_Too_Long_Without[];

class CombatBehaviorTreeNode_ctor_;
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode_ctor_* parent, CombatBehaviorTreeNode_ctor_* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_ctor_ {
public:
    CombatBehaviorTreeNode_ctor_() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_ctor_* parent;
    CombatBehaviorTreeNode_ctor_** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_ctor_ TreeNode;

class CombatBehaviorAnimate;
class CombatBehaviorWithdraw;
class CombatBehaviorSprintAway;
class CombatBehaviorSideswipe;
class CombatBehaviorChargePast;
class CombatBehaviorAOEAttack;
class CombatBehaviorFlipDynamicObject;
class CombatBehaviorSetBlackboardFlag;
class NextChildSelector;
template <class S> class CombatBehaviorFallbackSelector;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(F f, A a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(A a, B b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};
template <class T, class A, class B, class C>
class CombatBehaviorTreeNodeObject3 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject3(A a, B b, C c) : arg1(a), arg2(b), arg3(c) {}
    virtual void Unk00();
    A arg1;
    B arg2;
    C arg3;
};
template <class C>
class CombatBehaviorTreeCreateContextNode : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode() {}
    virtual void Unk00();
};
template <class E>
class CombatBehaviorTreeNodeExecuteFunction : public TreeNode {
public:
    CombatBehaviorTreeNodeExecuteFunction(const E& e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_CombatBehaviorTree_AddNode {
public:
    TreeBuilder_CombatBehaviorTree_AddNode(const char* name, TreeNode* node) throw();
    ~TreeBuilder_CombatBehaviorTree_AddNode() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_comma(const TreeBuilder_CombatBehaviorTree_AddNode& sibling) throw();
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_index(const TreeBuilder_CombatBehaviorTree_AddNode& children) throw();
    TreeNode* CombatBehaviorTree_TreeBuilder_GetNode() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_CombatBehaviorTree_AddNode TreeBuilder;
void CombatBehaviorTree_CreateTree(CombatBehaviorTree* tree, TreeNode* root) throw();

// Makes a node that links to the tree with the given name.
TreeNode* CombatBehaviorTree_CreateLink(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A, class B>
inline NodeHolder CreateObject2(A a, B b) {
    return NodeHolder(new CombatBehaviorTreeNodeObject2<T, A, B>(a, b));
}

template <class T, class A, class B, class C>
inline NodeHolder CreateObject3(A a, B b, C c) {
    return NodeHolder(new CombatBehaviorTreeNodeObject3<T, A, B, C>(a, b, c));
}

template <class C>
inline TreeNode* CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<C>;
}

template <class E>
inline TreeNode* CreateExecute(const E& e) {
    return new CombatBehaviorTreeNodeExecuteFunction<E>(e);
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateRandom(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "RandomNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorContextChargingMovement Context;
typedef CombatBehaviorMemberFunc<Context, float (Context::*)() const> ConstFloatFunc;
typedef CombatBehaviorExpression<ConstFloatFunc> ConstFloat;
typedef CombatBehaviorMemberFunc<Context, float (Context::*)()> FloatFunc;
typedef CombatBehaviorExpression<FloatFunc> Float;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), ConstFloat> > ConstChance;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), Float> > Chance;
typedef CombatBehaviorMemberFunc<Context, void (Context::*)()> ActionFunc;
typedef CombatBehaviorExpression<ActionFunc> Action;
typedef CombatBehaviorMemberFunc1<Context, void (Context::*)(float), float> TimedActionFunc;
typedef CombatBehaviorExpression<TimedActionFunc> TimedAction;
typedef CombatBehaviorMemberFunc1<Context, bool (Context::*)(bool), bool> FlagTestFunc;
typedef CombatBehaviorExpression<FlagTestFunc> FlagTest;
typedef CombatBehaviorFallbackSelector<NextChildSelector> NextFallback;
typedef CombatAnimation::ANIM Anim;
typedef CombatPath::SPEED Speed;

// Makes the sequence that runs while the flag test holds; the function at 0x140854910.
TreeBuilder CombatBehaviorTree_AddRandomNode_CombatBehaviorMemberFunc1(const char* name, const FlagTest& test, TreeNode* child) throw();

inline ConstFloat ConstValue(float (Context::*func)() const) {
    return ConstFloatFunc(func);
}

inline Float Value(float (Context::*func)()) {
    return FloatFunc(func);
}

inline FlagTest FlagCall(bool (Context::*func)(bool), bool flag) {
    return FlagTestFunc(func, flag);
}

inline TimedAction TimedCall(void (Context::*func)(float), float time) {
    return TimedActionFunc(func, time);
}

template <class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), A> > ChanceTest(bool (*func)(float), const A& arg) {
    return CombatBehaviorFunc1<bool (*)(float), A>(func, arg);
}

void CombatBehaviorTreeChargingMovement_Initialize(CombatBehaviorTree* tree) {
    float roarTime = fCombatChargingChargePastRoarDelay_uValue_str;
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Charging Movement Context", CreateContext<Context>()).CombatBehaviorTree_TreeBuilder_operator_index(
            TreeBuilder("Charging Movement Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
                TreeBuilder("Action Selector", CreateObject<NextFallback>()).CombatBehaviorTree_TreeBuilder_operator_index(
                    CreateRandom<CombatBehaviorSequence, ConstChance>("Initial Stomp-Roar", ChanceTest(RandomBoolChance, ConstValue(&Context::CalcInitialStompRoarChance)), true, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                        TreeBuilder("Stomp-Roar", CreateObject3<CombatBehaviorAnimate, Anim, int, bool>(CombatAnimation::kAnimRoar, 1, false)).CombatBehaviorTree_TreeBuilder_operator_comma(
                            TreeBuilder("Set Stomp Roar Flag", CreateObject2<CombatBehaviorSetBlackboardFlag, CombatBlackboardFlag*, bool>(&InitialFlourishBlackboardFlag, true))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateRandom<CombatBehaviorSequence, ConstChance>(str_Charging_Close_Movement_Too_Long_Without, ChanceTest(RandomBoolChance, ConstValue(&Context::CombatBehaviorContextChargingMovement_CalcTooLongWithoutHittingChance)), true, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Reset Timer", CreateExecute<Action>(ActionFunc(&Context::CombatBehaviorContextChargingMovement_ResetTooLongWithoutHittingTimer))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("ChargingCloseMovement", CombatBehaviorTree_CreateLink("ChargingCloseMovement")))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateRandom<CombatBehaviorFlipDynamicObject, Chance>("Flip-Throw Nearby Dynamic Object", ChanceTest(RandomBoolChance, Value(&Context::CalcFlipVeryNearDynamicObjectChance)), true, CreateObject<CombatBehaviorFlipDynamicObject>()))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateRandom<CombatBehaviorFlipDynamicObject, Chance>("Flip-Throw Dynamic Object", ChanceTest(RandomBoolChance, Value(&Context::CalcFlipDynamicObjectChance)), true, CreateObject<CombatBehaviorFlipDynamicObject>()))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateRandom<CombatBehaviorAOEAttack, ConstChance>("CombatBehaviorAOEAttack", ChanceTest(RandomBoolChance, ConstValue(&Context::CalcAOEAttackChance)), true, CreateObject<CombatBehaviorAOEAttack>()))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateRandom<CombatBehaviorSequence, ConstChance>("Charge Past Sequence", ChanceTest(RandomBoolChance, ConstValue(&Context::CalcAllowSprintChance)), true, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Withdraw (Before Charge)", CreateObject<CombatBehaviorWithdraw>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateRandom<CombatBehaviorSequence, ConstChance>("Potential Roar (Before Charge)", ChanceTest(RandomBoolChance, ConstValue(&Context::CombatBehaviorContextChargingMovement_CalcChargePastRoarChance)), false, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Reset Roar Timer", CreateExecute<TimedAction>(TimedCall(&Context::CombatBehaviorContextChargingMovement_SetTimeUntilChargeRoarAllowed, roarTime))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Roar (Before Charge)", CreateObject3<CombatBehaviorAnimate, Anim, int, bool>(CombatAnimation::kAnimRoar, 1, true)))))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Charge", CreateObject<CombatBehaviorChargePast>()))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Sprint Away (After Charge)", CreateObject<CombatBehaviorSprintAway>()))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Withdraw (After Charge)", CreateObject2<CombatBehaviorWithdraw, Speed, Speed>(CombatPath::kSpeedSprint, CombatPath::kSpeedRun)))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateRandom<CombatBehaviorSequence, ConstChance>("Sideswipe Sequence", ChanceTest(RandomBoolChance, ConstValue(&Context::CalcSideswipeChance)), true, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Withdraw (Before Sideswipe)", CreateObject<CombatBehaviorWithdraw>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Sideswipe", CreateObject<CombatBehaviorSideswipe>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Sprint Away (After Sideswipe)", CreateObject<CombatBehaviorSprintAway>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Withdraw (After Sideswipe)", CreateObject2<CombatBehaviorWithdraw, Speed, Speed>(CombatPath::kSpeedSprint, CombatPath::kSpeedRun)))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CombatBehaviorTree_AddRandomNode_CombatBehaviorMemberFunc1("Relent Sequence", FlagCall(&Context::CalcRelentChance, true), CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Relent", CreateObject3<CombatBehaviorWithdraw, Speed, Speed, bool>(CombatPath::kSpeedRun, CombatPath::kSpeedRun, true)).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Roar (After Relent)", CreateObject3<CombatBehaviorAnimate, Anim, int, bool>(CombatAnimation::kAnimRoar, 0, true)))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        CreateValueNode<TreeNode, unsigned int, int>("Charging Close Movement Link", 1, CombatBehaviorTree_CreateLink("ChargingCloseMovement"))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeChargingMovement_Initialize

// @f4 0x140854800  game/ai/combat/CombatBehaviorTree.inl:56
namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorFunc {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@Z
// V?$CombatBehaviorExpression@V?$CombatBehaviorFunc@P6AMXZ@@@@@@@@@@6B@ at CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc;

// The chance: an expression that calls a float function of no arguments.
struct ChanceExpression
{
	float (*m_function)();  // 00
};

// The condition: a bool function of one float, called with the chance.
struct RandomCondition
{
	bool (*m_function)(float);   // 00
	ChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct RandomConditionalNode : CombatBehaviorTreeNode
{
	RandomCondition m_condition;  // 28
	bool m_flag38;                // 38
};

struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomNode_CombatBehaviorFunc(const char* apName, const ChanceExpression* arChance, TreeBuilder* apNode)
{
	RandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	RandomConditionalNode* node = static_cast<RandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(RandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc;
		node->m_condition = condition;
		node->m_flag38 = true;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorFunc

// @f4 0x140854910  game/ai/combat/CombatBehaviorTree.inl:56
namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorMemberFunc1 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorContextChargingMovement@@P81@EBAM_N@Z_N@@@@@@@@@@6B@
// at CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};


// The chance: an expression that calls a float const member function of the context with one bool argument, and
// that argument.
struct ChargingMovementBoolConstChanceExpression
{
	float (CombatBehaviorContextChargingMovement::*m_function)(bool) const;  // 00
	bool m_argument;                                                       // 10
};

// The condition: a bool function of one float, called with the chance.
struct ChargingMovementBoolConstRandomCondition
{
	bool (*m_function)(float);                 // 00
	ChargingMovementBoolConstChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct ChargingMovementBoolConstRandomConditionalNode : CombatBehaviorTreeNode
{
	ChargingMovementBoolConstRandomCondition m_condition;  // 28
	bool m_flag48;                             // 48
};


struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomNode_CombatBehaviorMemberFunc1(const char* apName, const ChargingMovementBoolConstChanceExpression* arChance, TreeBuilder* apNode)
{
	ChargingMovementBoolConstRandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ChargingMovementBoolConstRandomConditionalNode* node =
		static_cast<ChargingMovementBoolConstRandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(ChargingMovementBoolConstRandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1;
		node->m_condition = condition;
		node->m_flag48 = true;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorMemberFunc1

// @f4 0x140854a30  game/ai/combat/CombatBehaviorTree.inl:56
namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorChargingMovement {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@Z
// V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextChargingMovement@@P81@EAAMXZ@@@@@@@@@@6B@ at CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_2,
// the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_2;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};


// The chance: an expression that calls a float member function of the context.
struct ChargingMovementChanceExpression
{
	float (CombatBehaviorContextChargingMovement::*m_function)();  // 00
};

// The condition: a bool function of one float, called with the chance.
struct ChargingMovementRandomCondition
{
	bool (*m_function)(float);                 // 00
	ChargingMovementChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct ChargingMovementRandomConditionalNode : CombatBehaviorTreeNode
{
	ChargingMovementRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
};


struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the chance the context gives, named
// "RandomNode - <name>", hands it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomNode_CombatBehaviorChargingMovement(const char* apName, const ChargingMovementChanceExpression* arChance, TreeBuilder* apNode)
{
	ChargingMovementRandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ChargingMovementRandomConditionalNode* node =
		static_cast<ChargingMovementRandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(ChargingMovementRandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_2;
		node->m_condition = condition;
		node->m_flag40 = true;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorChargingMovement

// @f4 0x140854b40  game/ai/combat/CombatBehaviorTree.inl:56
namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorChargingMovement_2 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextChargingMovement@@P81@EBAMXZ@@@@@@@@@@6B@
// at CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};


// The chance: an expression that calls a float const member function of the context.
struct ChargingMovementConstChanceExpression
{
	float (CombatBehaviorContextChargingMovement::*m_function)() const;  // 00
};

// The condition: a bool function of one float, called with the chance.
struct ChargingMovementConstRandomCondition
{
	bool (*m_function)(float);                 // 00
	ChargingMovementConstChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct ChargingMovementConstRandomConditionalNode : CombatBehaviorTreeNode
{
	ChargingMovementConstRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
};


struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomNode_CombatBehaviorChargingMovement_2(const char* apName, const ChargingMovementConstChanceExpression* arChance, TreeBuilder* apNode)
{
	ChargingMovementConstRandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ChargingMovementConstRandomConditionalNode* node =
		static_cast<ChargingMovementConstRandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(ChargingMovementConstRandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float;
		node->m_condition = condition;
		node->m_flag40 = true;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorChargingMovement_2

// @f4 0x140854c50  game/ai/combat/CombatBehaviorTree.inl:71
namespace ns_CombatBehaviorTree_AddRandomSequenceNode_CombatBehaviorMemberFunc {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextChargingMovement@@P81@EBAMXZ@@@@@@@@@@6B@
// at CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};


// The chance: an expression that calls a float const member function of the context.
struct ChargingMovementConstChanceExpression
{
	float (CombatBehaviorContextChargingMovement::*m_function)() const;  // 00
};

// The condition: a bool function of one float, called with the chance.
struct ChargingMovementConstRandomCondition
{
	bool (*m_function)(float);                 // 00
	ChargingMovementConstChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag left clear on creation.
struct ChargingMovementConstRandomConditionalNode : CombatBehaviorTreeNode
{
	ChargingMovementConstRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
};


struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomSequenceNode_CombatBehaviorMemberFunc(const char* apName, const ChargingMovementConstChanceExpression* arChance, TreeBuilder* apNode)
{
	ChargingMovementConstRandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ChargingMovementConstRandomConditionalNode* node =
		static_cast<ChargingMovementConstRandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(ChargingMovementConstRandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float;
		node->m_condition = condition;
		node->m_flag40 = false;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomSequenceNode_CombatBehaviorMemberFunc

// @f4 0x140854e00  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_int {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IH@@6B@
// at CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable, the vtable installed here).
extern const void* const CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;

// The value expression: a constant int.
typedef int ConstantIntExpression;

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);

// The value node built here: the base node, the child it decides for and its expression. The constructor runs the
// base part's constructor (CombatBehaviorTreeNode_ctor) first.
struct ConstantIntValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	ConstantIntExpression m_expression;     // 30

	ConstantIntValueNode(CombatBehaviorTreeNode* a_child, const ConstantIntExpression& a_expression)
	{
		CombatBehaviorTreeNode_ctor(this);
		m_child = a_child;
		m_vtable = &CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;
		m_expression = a_expression;
	}
};

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult CombatBehaviorTree_AddValueNodeT_unsigned_int_int(const char* apName, const ConstantIntExpression* arValue, CombatBehaviorTreeNode* apNode)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ConstantIntValueNode* node = new (MemoryManager_Instance_cbuffer.Allocate(sizeof(ConstantIntValueNode), 0, false)) ConstantIntValueNode(apNode, *arValue);

	apNode->m_name.BSFixedString_operator_assign_2(BSFixedString(apName));
	char pname[260];
	FormatTextBuffer(pname, 260, "ValueNode - %s", apName);
	return CombatBehaviorTree_AddNode(pname, node);
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_int

// @f4 0x140854ef0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorCo
// ntextChargingMovement@@P81@EAA_N_N@Z_N@@@@@@6B@
// at CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement, the vtable installed here).
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement;

// The behaviour context the chance is read from. It is declared with two empty bases (multiple inheritance), which
// is what makes its member function pointers a pointer and an adjustment, 16 bytes.
class CombatBehaviorContextChargingMovementFirstBase
{
};

class CombatBehaviorContextChargingMovementSecondBase
{
};


// The value expression: context.Function(argument), a bool member function of the context taking one bool, and
// that argument.
struct ChargingMovementBoolFunctionExpression
{
	bool (CombatBehaviorContextChargingMovement::*m_function)(bool);  // 00
	bool m_argument;                                                // 10
};

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);

// The value node built here: the base node, the child it decides for and its expression. The constructor runs the
// base part's constructor (CombatBehaviorTreeNode_ctor) first.
struct ChargingMovementBoolFunctionValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	ChargingMovementBoolFunctionExpression m_expression;     // 30

	ChargingMovementBoolFunctionValueNode(CombatBehaviorTreeNode* a_child, const ChargingMovementBoolFunctionExpression& a_expression)
	{
		CombatBehaviorTreeNode_ctor(this);
		m_child = a_child;
		m_vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement;
		m_expression = a_expression;
	}
};

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult CombatBehaviorTree_AddValueNodeT_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement(const char* apName, const ChargingMovementBoolFunctionExpression* arValue, CombatBehaviorTreeNode* apNode)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ChargingMovementBoolFunctionValueNode* node = new (MemoryManager_Instance_cbuffer.Allocate(sizeof(ChargingMovementBoolFunctionValueNode), 0, false)) ChargingMovementBoolFunctionValueNode(apNode, *arValue);

	apNode->m_name.BSFixedString_operator_assign_2(BSFixedString(apName));
	char pname[260];
	FormatTextBuffer(pname, 260, "ValueNode - %s", apName);
	return CombatBehaviorTree_AddNode(pname, node);
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement

// @f4 0x140854ff0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextChargingMovement_bool {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextChargingMovement_bool;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextChargingMovement_bool(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextChargingMovement_bool;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextChargingMovement_bool

// @f4 0x1408556c0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChargePast {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorChargePast(); }

    // CombatBehaviorEventSink<CombatBehaviorChargePast,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorChargePast();
};

// A behavior that charges past a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorChargePast : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorChargePast, CombatNonSupportContactEvent> {
public:
    CombatBehaviorChargePast() : passed(false), charging(true) {}

    // CombatBehaviorChargePast::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChargePast_Enter();
    void Enter() { CombatBehaviorChargePast_Enter(); }

    uint8_t unset02[30];  // src: reasoned (not set by the constructor)
    CombatPointer first;
    CombatPointer second;
    uint8_t unset30[1];  // src: reasoned (not set by the constructor)
    bool passed;
    bool charging;
    uint8_t unset33[0xD];  // src: reasoned (not set by the constructor)
};

// Makes room for a CombatBehaviorChargePast on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChargePast>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorChargePast) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorChargePast;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChargePast

// @f4 0x140855810  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextChargingMovement {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? (stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = (buffer + size);
        size = newSize;
        *slot = value;
    }

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
// src: RTTI (class key)

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextCloseMovement...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement(); }
};

// The context CombatBehaviorContextChargingMovement behaviors run in.  src: RTTI (name); layout src: reasoned (112 bytes)
class CombatBehaviorContextChargingMovement {
public:
    CombatBehaviorContextChargingMovement() { CombatBehaviorContextChargingMovement_ctor(); }

    // CombatBehaviorContextChargingMovement::CombatBehaviorContextChargingMovement(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextChargingMovement* CombatBehaviorContextChargingMovement_ctor();

    // CombatBehaviorContextChargingMovement::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextChargingMovement_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorContextChargingMovement_LoadGame(buffer); }

    uint8_t data[112];
};

// Makes room for a CombatBehaviorContextChargingMovement and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextChargingMovement>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextChargingMovement) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextChargingMovement();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextChargingMovement

// @f4 0x1408558f0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFlipDynamicObject {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject(); }

    // CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject();
};

// A behavior that flips a dynamic object.  src: RTTI (name); layout src: reasoned
class CombatBehaviorFlipDynamicObject : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, CombatNonSupportContactEvent> {
public:
    CombatBehaviorFlipDynamicObject() : count(0) {}

    // CombatBehaviorFlipDynamicObject::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFlipDynamicObject_Enter();
    void Enter() { CombatBehaviorFlipDynamicObject_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatTime time1;
    CombatTime time2;
    CombatTime time3;
    uint32_t count;
    uint8_t unset28[24];  // src: reasoned (not set by the constructor)
};

// Makes room for a CombatBehaviorFlipDynamicObject on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFlipDynamicObject>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFlipDynamicObject) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorFlipDynamicObject;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFlipDynamicObject

// @f4 0x1408559c0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorIdle {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Makes room for a CombatBehaviorIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorIdle) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorIdle();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorIdle

// @f4 0x140855a20  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorIdle_float {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Makes room for a CombatBehaviorIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorIdle) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorIdle(a1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorIdle_float

// @f4 0x140855bf0  game/ai/combat/CombatBehaviorStack.inl:99
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardFlag_CombatBlackboardFlag {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1, class A2>
    ObjectPtr Allocate(A1& a1, A2& a2);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: modding community (Buffout 4 PDB)
class CombatBlackboardFlag;

// A behavior that sets a blackboard flag.  src: RTTI (name); layout src: reasoned (4 bytes)
class CombatBehaviorSetBlackboardFlag {
public:
    CombatBehaviorSetBlackboardFlag(CombatBlackboardFlag* flag, bool value) { CombatBehaviorSetBlackboardFlag_ctor(flag, value); }

    // CombatBehaviorSetBlackboardFlag::CombatBehaviorSetBlackboardFlag(CombatBlackboardFlag*,bool)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorSetBlackboardFlag* CombatBehaviorSetBlackboardFlag_ctor(CombatBlackboardFlag* flag, bool value);

    uint8_t data[4];
};

// Makes room for a CombatBehaviorSetBlackboardFlag on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSetBlackboardFlag, CombatBlackboardFlag*, bool>(CombatBlackboardFlag*& a1, bool& a2)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSetBlackboardFlag) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSetBlackboardFlag(a1, a2);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardFlag_CombatBlackboardFlag

// @f4 0x140856720  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_CombatProblematicTargets {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

// src: PC_PDB_2019 (CombatProblematicTargets::Target, 8 bytes: the target's handle, then the time it stays problematic)
class CombatProblematicTargets
{
public:
    class Target
    {
    public:
        unsigned int hTarget;
        float fExpireTime;
    };
};

extern float AITimer_fTimer;   // the current combat time

// The lambda of CombatProblematicTargets::Update that marks targets whose time ran out.
class lambda_d091133fb807b55d699b411de508aae8
{
public:
    BSContainer::ForEachResult operator()(const CombatProblematicTargets::Target& arTarget, bool& rbRemove) const
    {
        if (!(arTarget.fExpireTime - AITimer_fTimer > 0.0f))
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140856720
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<CombatProblematicTargets::Target>::ConditionalRemove<lambda_d091133fb807b55d699b411de508aae8>(
    const lambda_d091133fb807b55d699b411de508aae8& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_CombatProblematicTargets

// @f4 0x1408570e0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyCharge {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyCharge(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyCharge

// @f4 0x1408571e0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyWithdraw {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyWithdraw(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyWithdraw

// @f4 0x140857880  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorChargingMovement_2 {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// src: RTTI; its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeNode_ctor_
{
public:
    CombatBehaviorTreeNode_ctor_();
    virtual ~CombatBehaviorTreeNode_ctor_();

    char pad08[0x28 - 0x8];
};

class ContextBaseA
{
public:
    void* a;
};

class ContextBaseB
{
public:
    void* b;
};


template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};


template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode_ctor_
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate)
        : expression(expression), negate(negate)
    {
    }
    virtual ~CombatBehaviorTreeConditionalNode();

    static void* operator new(size_t size) { return Allocate(size); }

    Expression expression;   // 0x28
    bool negate;             // 0x40
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float),
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, float (CombatBehaviorContextChargingMovement::*)() const> > > >
    ChargingExpression;

class CombatBehaviorTree
{
public:
    template <class Expression>
    static CombatBehaviorTreeNode* CreateConditionalNode(const Expression& arCondition, bool abFail);
};

// src: PC_PDB_2019 0x140857880
template <>
CombatBehaviorTreeNode* CombatBehaviorTree::CreateConditionalNode<ChargingExpression>(const ChargingExpression& arCondition, bool abFail)
{
    return (CombatBehaviorTreeNode*)new CombatBehaviorTreeConditionalNode<ChargingExpression>(arCondition, abFail);
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorChargingMovement_2

// @f4 0x140858a00  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAnimate {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}



class CombatBehaviorAnimate
{
public:
    ~CombatBehaviorAnimate() {}

    NiPointer<NiRefObject> spFirst;     // 0x00
    NiPointer<NiRefObject> spSecond;    // 0x08
    char pad10[0x28 - 0x10];
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Deallocate()
    {
        const uint32_t size = sizeof(T);
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= size;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// src: PC_PDB_2019 0x140858a00
template void CombatBehaviorStack::Deallocate<CombatBehaviorAnimate>();
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAnimate

// @f4 0x14085b270  bscore/BSTScatterTable.h:438
typedef uint32_t ScatterKey;

struct ScatterVal {
    uint8_t a;
    bool b;

    __forceinline ScatterVal(const ScatterVal& o) : a(o.a), b(o.b) {}
    __forceinline ScatterVal& operator=(const ScatterVal& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
        }
        return *this;
    }
};

struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple_uchar(void* table, ScatterEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, ScatterKey key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

// src: PC_PDB_2019 0x14085b270
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == key) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_BSTTuple_uchar(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                } else {
                    inserted = false;
                }
            }
        }
    }
    return inserted;
}

// @f4 0x14085eb20  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
class CombatNavmeshSearch;
template<class T> struct RequestPointer { T* pObject; };
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class RequestArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    RequestArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class BSPathingAvoidNodeArray;
struct BSPathingRestrictions { RequestPointer<BSPathingAvoidNodeArray> spAvoidNodeArray; BSPathingSearchAreaRestrictions AreaRestrictions; };
struct RequestSmallArrayAllocator {
    union { void* pHeap; unsigned int inlineActor; } data;
    unsigned int capacity;
};
struct RequestSmallArray { RequestSmallArrayAllocator allocator; BSTArrayBase base; };
struct MovementActorAvoidanceParameters { RequestSmallArray Actors; unsigned int uiFlags; };
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    RequestPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    RequestArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};

class CombatPathingRequest : public BSPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; T& operator*() const { return *pObject; } T* operator->() const { return pObject; } };

extern NiPoint3 NiPoint3_ZERO;

template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class AStarSearch : public AStarSearchBase {
public:
 virtual ~AStarSearch();
 AStarNodeHeap<T,E,512> NodeHeap;
 SearchTree AStarNodeMap;
 AStarQueue<T,E> SearchQueue;
 AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
 BSPrecisionTimer SearchTimer;
 SearchSmallArray ConnectedNodes;
 bool bIsRunningInTasklet;
};
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; };
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
 enum STATE { STATE_DEFAULT=0 };
 CombatPathBuilder* pBuilder;
 BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
 SearchArray<CombatNavmeshSearchNode> NodeArray;
 SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
 SearchArray<CombatNavmeshSearchNode> WaypointArray;
 const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
 STATE eState;
 CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;CombatPathingGoalPolicyRetreat():Location(NiPoint3_ZERO),fMinDistance(0) {}
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
 CombatPathingRequest* pRequest;
 bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
 CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
 void Setup(CombatNavmeshSearch*);
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy { public: BSFastNavmeshTriLocation Goal; };
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class CombatObject : public NiRefObject {};
class CombatTargetLocationSearch : public CombatObject {};
template<class T> class NiPointer {
public:
 T* pObject;
 NiPointer():pObject(0) {}
 ~NiPointer() { T* object=pObject;if(object) object->DecRefCount(); }
};
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
 NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
 void Setup(CombatNavmeshSearch*);
};
class CombatTunnelPathController { public: static float CalculateTunnelCost(const CombatPathingRequest&); };
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
 float fTunnelCost;bool bTunneled;
 CombatPathingSearchPolicyTunnel():fTunnelCost(0),bTunneled(false) {}
 void Setup(CombatNavmeshSearch* search) { Base::Setup(search);CombatNavmeshSearch* owner=this->pSearch;
  fTunnelCost=CombatTunnelPathController::CalculateTunnelCost(*owner->spRequest);bTunneled=false; }
};class CombatChargingSearchData : public CombatObject {};
class CombatPath {
public: enum SPEED { SPEED_CHARGE=5 };static float GetNormalizedSpeed(SPEED);
};
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
 NiPointer<CombatChargingSearchData> spSearchData;
 void Setup(CombatNavmeshSearch* search) {
  CombatPathingGoalPolicyFindTargetLocation::Setup(search);
  pSearch->spRequest->Goal.Location.uiClientData &= 0xf3;
  pSearch->spRequest->Goal.fNormalizedSpeedAtGoal=CombatPath::GetNormalizedSpeed(CombatPath::SPEED_CHARGE);
 }
};
struct ChargeMapTraits {};struct ChargeHashPolicy {};
class ChargeMapKernel : public ChargeMapTraits,public ChargeHashPolicy {
public:
 unsigned int uiSize,uiFree,uiLastFree;void* pTerminator;
 ChargeMapKernel(void* terminator):pTerminator(terminator) { uiSize=0;uiFree=0;uiLastFree=0; }
};
struct ChargeMapAllocator {};
class ChargeScatterTable : public ChargeMapKernel,public ChargeMapAllocator {
public: void* pTable;ChargeScatterTable(void* terminator):ChargeMapKernel(terminator),pTable(0) {}
};
struct ChargeHashMapTraits {};
class ChargeNodeMap : public ChargeHashMapTraits,public ChargeScatterTable {
public: ChargeNodeMap(void* terminator):ChargeScatterTable(terminator) {}
};
extern unsigned int BSTScatterTableKernel_deadbeef_BSTTuple_uchar;
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
 NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
 NiPointer<CombatChargingSearchData> spSearchData;
 ChargeNodeMap NodeMap;
 CombatPathingSearchPolicyCharge():NodeMap(&BSTScatterTableKernel_deadbeef_BSTTuple_uchar) {}
 void Setup(CombatNavmeshSearch*);
};template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
static_assert(sizeof(CombatPathingGoalPolicyCharge)==56,"charge goal layout");
static_assert(sizeof(CombatPathingSearchPolicyCharge)==88,"charge policy layout");
// src: PC_PDB_2019 0x14085eb20
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicyCharge::Setup(this);
 CombatPathingSearchPolicyCharge::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x14085ecf0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual bool CanSearch(CombatNavmeshSearch* apSearch) const = 0;

    uint64_t unk08;
    NiPoint3 kStartLocation;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t Start_Tangent;
    uint32_t unk44;
    uint32_t Goal_TargetPoint_x;
    uint32_t Goal_TargetPoint_y;
    uint32_t Goal_TargetPoint_z;
    uint32_t Goal_fTargetAngleTolerance;
    NiPoint3 kGoalLocation;
};

struct BSPathingSolution
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0A;
    uint8_t unk0B;
    uint8_t unk0C;
    uint8_t unk0D;
    uint8_t unk0E;
    uint8_t unk0F;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1A;
    uint8_t unk1B;
    uint8_t unk1C;
    uint8_t unk1D;
    uint8_t unk1E;
    uint8_t unk1F;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
    uint8_t unk24;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2A;
    uint8_t unk2B;
    uint8_t unk2C;
    uint8_t unk2D;
    uint8_t unk2E;
    uint8_t unk2F;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t unk37;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3A;
    uint8_t unk3B;
    uint8_t unk3C;
    uint8_t unk3D;
    uint8_t unk3E;
    uint8_t unk3F;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
    uint8_t unk48;
    uint8_t unk49;
    uint8_t unk4A;
    uint8_t unk4B;
    uint8_t unk4C;
    uint8_t unk4D;
    uint8_t unk4E;
    uint8_t unk4F;
    uint8_t unk50;
    uint8_t unk51;
    uint8_t unk52;
    uint8_t unk53;
    uint8_t unk54;
    uint8_t unk55;
    uint8_t unk56;
    uint8_t unk57;
    uint8_t unk58;
    uint8_t unk59;
    uint8_t unk5A;
    uint8_t unk5B;
    uint8_t unk5C;
    uint8_t unk5D;
    uint8_t unk5E;
    uint8_t unk5F;
    uint8_t unk60;
    uint8_t unk61;
    uint8_t unk62;
    uint8_t unk63;
    uint8_t unk64;
    uint8_t unk65;
    uint8_t unk66;
    uint8_t unk67;
    uint8_t unk68;
    uint8_t unk69;
    uint8_t unk6A;
    uint8_t unk6B;
    uint8_t unk6C;
    uint8_t unk6D;
    uint8_t unk6E;
    uint8_t unk6F;
    uint8_t unk70;
    uint8_t unk71;
    uint8_t unk72;
    uint8_t unk73;
    uint8_t unk74;
    uint8_t unk75;
    uint8_t unk76;
    uint8_t unk77;
    uint8_t unk78;
    uint8_t unk79;
    uint8_t unk7A;
    uint8_t unk7B;
    uint8_t unk7C;
    uint8_t unk7D;
    uint8_t unk7E;
    uint8_t unk7F;
    uint8_t unk80;
    uint8_t unk81;
    uint8_t unk82;
    uint8_t unk83;
    uint8_t unk84;
    uint8_t unk85;
    uint8_t unk86;
    uint8_t unk87;
    uint8_t unk88;
    uint8_t unk89;
    uint8_t unk8A;
    uint8_t unk8B;
    uint8_t unk8C;
    uint8_t unk8D;
    uint8_t unk8E;
    uint8_t unk8F;
    uint8_t unk90;
    uint8_t unk91;
    uint8_t unk92;
    uint8_t unk93;
    uint8_t unk94;
    uint8_t unk95;
    uint8_t unk96;
    uint8_t unk97;
    uint8_t unk98;
    uint8_t unk99;
    uint8_t unk9A;
    uint8_t unk9B;
    uint8_t unk9C;
    uint8_t unk9D;
    uint8_t unk9E;
    uint8_t unk9F;
    uint8_t unkA0;
    uint8_t unkA1;
    uint8_t unkA2;
    uint8_t unkA3;
    uint8_t unkA4;
    uint8_t unkA5;
    uint8_t unkA6;
    uint8_t unkA7;
    uint8_t unkA8;
    uint8_t unkA9;
    uint8_t unkAA;
    uint8_t unkAB;
    uint8_t bIncompletePath;
    bool bRequestGoalUnused;
};

struct CombatPathBuilder
{
    uint64_t unk00;
    uint64_t spRequest;
    BSPathingSolution* spSolution;
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    uint64_t unk008;
    uint64_t NodeHeap_Arena_pHead;
    uint64_t NodeHeap_Arena_ppTail;
    uint64_t NodeHeap_Arena_pCurr;
    uint64_t NodeHeap_Arena_pAvail;
    uint64_t NodeHeap_Arena_pCurrAddPos;
    uint64_t NodeHeap_Arena_pCurrHeadPos;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t AStarNodeMap_pRoot;
    uint64_t AStarNodeMap_pAvailNodes;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t pBestNodeSoFar;
    uint64_t pLastSearchedNode;
    uint64_t pStartAStarNode;
    uint64_t SearchTimer_iStartTime;
    uint64_t SearchTimer_iTargetTime;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    CombatPathBuilder* pContext;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t NodeArray_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t LinkArray_pBuffer;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t WaypointArray_pBuffer;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t pAlternateGoalNode;
    int32_t eSearchState;
    uint32_t unk1CC;
};

class CombatPathingGoalPolicyWithdraw
{
public:
    CombatPathingGoalPolicyWithdraw() : pSearch(0) {}

    // Takes the withdraw locations from the search's request.
    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        const CombatPathingRequest* pRequest = apSearch->spRequest.pPtr;
        kWithdrawFrom = pRequest->kStartLocation;
        kWithdrawTo = pRequest->kGoalLocation;
    }

    CombatNavmeshSearch* pSearch;
    NiPoint3 kWithdrawFrom;
    NiPoint3 kWithdrawTo;
    uint64_t unk20;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pSearch(0), pPath(0), bUnk10(false), bUnk11(false), bAllowPartial(true), bUnk13(false), bUnk14(false), iUnk18(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pPath;
    bool bUnk10;
    bool bUnk11;
    bool bAllowPartial;
    bool bUnk13;
    bool bUnk14;
    int32_t iUnk18;
};

class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearchT();
};

// src: PC_PDB_2019 0x14085ecf0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->CanSearch(this))
        eSearchState = 2;
    CombatPathingGoalPolicyWithdraw::Setup(this);
    pContext->spSolution->bRequestGoalUnused = true;
    CombatPathingSearchPolicyWithdraw::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140863280
namespace ns_CombatAnimation_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};



template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        T* pData = static_cast<T*>(allocator.data);
        if (pData)
        {
            unsigned int uiCount = base.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                pData[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};


class BGSActionData : public ActionInput
{
public:
    virtual ~BGSActionData() {}

    BSFixedString AnimationEvent;
    BSFixedString TargetAnimationEvent;
    char actionState[0x28];
};

class __declspec(novtable) TESActionData : public BGSActionData
{
public:
    virtual ~TESActionData() {}
};

namespace AnimationSystemUtils {

struct UtilsClipData
{
    ~UtilsClipData();

    char clipState[0x20];
};

}

class CombatAnimation
{
public:
    enum STATE
    {
        STATE_NONE
    };

    ~CombatAnimation();

    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
};

// src: PC_PDB_2019 0x140863280
CombatAnimation::~CombatAnimation()
{
}
}   // namespace ns_CombatAnimation_dtor

// @f4 0x14086ac60  game/ai/combat/CombatSharedPath.inl:161
namespace ns_CombatSharedPathT_CombatPath_BeginPath {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void destroy() throw();
  volatile long count;
  __forceinline void DestroyReference() throw() { destroy(); }
  __forceinline void release() throw() {
    unsigned refs = _InterlockedDecrement(&count);
    if (!(refs & 0x3ff))
      DestroyReference();
  }
};
struct CombatState {
  char state[0x48];
  unsigned flags;
};
struct CombatController {
  char controller[0x58];
  CombatState *current;
};
struct Actor {
  char objectData[0x20];
  NiRefObject handle;
  char referenceAndActorState[0x328 - 0x30];
  CombatController *pCombatController;
};

struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &, Actor *&) throw();
struct ActorRef {
  Actor *held;
  Actor *actor;
  __forceinline void clear() throw() {
    actor = 0;
    if (held) {
      Actor *old = held;
      held = 0;
      old->handle.release();
    }
  }
  __forceinline ActorRef(ActorHandle h) : held(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(h.value, held);
    actor = held;
  }
};
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  ActorRef spActor, spPartner;
  bool Lock() throw();
  __forceinline AcquirePartnerLock(ActorHandle attacker,
                                   ActorHandle partner) throw()
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  void Restore() {
    partnerLock->Unlock();
    actorLock->Lock();
    actorLock = 0;
    partnerLock = 0;
  }
  ~AcquirePartnerLock() throw();
};

class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  long refCount;
  unsigned flags;
  ActorHandle hActor;
  enum STATE { RUNNING = 2, FAILED = 6, STOPPING = 7, STOPPED = 8 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
};
class CombatMovementRequest {
public:
  char header[16];
  int flags;
};
extern bool CombatSharedPath_SendMovementRequest(Actor &, CombatMovementRequest *);
extern unsigned CombatBlackboardDisableMovementRequestFlag_uiFlag;
template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList {
    ActorHandle *data;
    unsigned capacity, allocatorState, count;
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.count ? PartnerArray.data[0] : BSUntypedPointerHandle_21_5_hNull;
  }

protected:
  bool StartQueuedPath();
  void ClearCurrentPartner();
  void BeginPath();
};
template <>
// src: PC_PDB_2019 0x14086ac60
void CombatSharedPathT<CombatPath>::BeginPath() {
  if (!spMovementRequest && eInternalState != RUNNING && testFlag(2)) {
    SetState(FAILED);
    eInternalState = FAILED;
    return;
  }
  if (eState == STOPPING) {
    SetState(STOPPED);
    eInternalState = STOPPED;
    return;
  }
  if (spMovementRequest && eInternalState != RUNNING) {
    SetState(RUNNING);
    eInternalState = STOPPED;
    AcquirePartnerLock partnerLock(hActor, partner());
    bool valid = partnerLock.spActor.actor && partnerLock.spPartner.actor &&
                 partnerLock.spActor.actor->pCombatController &&
                 partnerLock.spPartner.actor->pCombatController;
    if (valid) {
      partnerLock.Lock();
      Actor *actor = partnerLock.spActor.actor;
      if (actor && partnerLock.spPartner.actor &&
          CombatSharedPath_SendMovementRequest(*partnerLock.spPartner.actor, spMovementRequest)) {
        if (partnerLock.actorLock && partnerLock.partnerLock) {
          partnerLock.Restore();
          actor = partnerLock.spActor.actor;
        }
        actor->pCombatController->current->flags |= CombatBlackboardDisableMovementRequestFlag_uiFlag;
        CombatPath *old = spPartnerFollowPath;
        if (old) {
          spPartnerFollowPath = 0;
          if (!_InterlockedDecrement(&old->refCount))
            old->DeleteThis();
        }
        if (((spMovementRequest->flags >> 29) & 7) == 4 && !StartQueuedPath())
          ClearCurrentPartner();
      } else
        ClearCurrentPartner();
    } else {
      partnerLock.spPartner.clear();
      partnerLock.spActor.clear();
      ClearCurrentPartner();
    }
  } else if (!StartQueuedPath() && eState != FAILED)
    Repath();
}
}   // namespace ns_CombatSharedPathT_CombatPath_BeginPath

// @f4 0x14086af10  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyCharge {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class CombatPathingRequest {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            Unk00(1);
    }

    uint32_t uiRefCount;                 // 0x08  reference count
};

// Owning reference to a Shared.
struct SharedRef {
    SharedRef(CombatPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    CombatPathingRequest* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request {
    uint32_t unk00;                 // 0x00  reference count
};

Request* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(Request* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef()
    {
        Request* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request* request;
};

// The object whose first field the request is made for.
struct Source {
    CombatPathingRequest* target;       // 0x00
};

struct Queue;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyCharge(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyCharge

// @f4 0x14086b080  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct BSPathingRequest {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct RefPtr {
    BSPathingRequest* ptr;
    RefPtr(BSPathingRequest* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~RefPtr() {
        BSPathingRequest* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode(BSPathingRequest** self, void* apPath) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *self, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, *self, &node) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw

// @f4 0x14086b870  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyCharge {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyWithdraw(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyCharge

// @f4 0x14086b970  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyWithdraw(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyWithdraw

// @f4 0x14086bd30  game/ai/combat/CombatSharedPath.inl:83
namespace ns_CombatSharedPathT_CombatCoveredPath_BuildRequest {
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
    Handle kHandle;
};




// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// An actor looked up from its handle, held while the holder lives.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    Actor& operator*() const { return *pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatFlagsT<__int64>)
template <class T>
class CombatFlagsT
{
public:
    bool IsSet(unsigned int auiFlag) const { return ((unsigned __int64)Flags >> auiFlag) & 1; }

    T Flags;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace CombatSharedPath
{
    bool FindPartner(Actor& arActor, CombatFlagsT<__int64> akFlags, BSTArray<BSPointerHandle<Actor> >& arPartners) throw();
}

// src: PC_PDB_2019 (CombatPath, 64 bytes: hActor at 0x10, eState at 0x14)
class CombatPath
{
public:
    enum STATE
    {
        STATE_SHARED = 6,
    };

    virtual ~CombatPath();

    ActorPtr GetActor() const { return ActorPtr(hActor); }

protected:
    virtual void BuildRequest(CombatFlagsT<__int64> akFlags);
    void SetState(STATE aeState) throw();

public:
    unsigned int uiRefCount;          // 0x08
    char cPad0C[4];
    BSPointerHandle<Actor> hActor;    // 0x10
    STATE eState;                     // 0x14
    char cPathData[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatCoveredPath, 120 bytes)
class CombatCoveredPath : public CombatPath
{
public:
    char cCoveredData[0x78 - 0x40];
};

class CombatMovementRequest;

// src: PC_PDB_2019 (CombatSharedPathT<CombatCoveredPath>, 208 bytes; the smart pointers are shown as their raw pointers)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);

    BSPathingSolution* spPath;                      // 0x78
    CombatPath* spMeetPartnerPath;                  // 0x80
    CombatPath* spPartnerPath;                      // 0x88
    CombatPath* spPartnerFollowPath;                // 0x90
    CombatMovementRequest* spMovementRequest;       // 0x98
    BSTArray<BSPointerHandle<Actor> > PartnerArray; // 0xa0
    CombatPath::STATE eInternalState;               // 0xb8
    int InternalFlags;                              // 0xbc CombatFlagsT<int>
    char UpdateTimer[8];                            // 0xc0 AITimer
    float fPathLength;                              // 0xc8
};

// Builds the path request; a path that finds no partner to share with (and is allowed to) waits as a shared path.
// src: PC_PDB_2019 0x14086bd30
template <class T>
void CombatSharedPathT<T>::BuildRequest(CombatFlagsT<__int64> aParameters)
{
    CombatPath::BuildRequest(aParameters);
    if (this->eState != CombatPath::STATE_SHARED && !CombatSharedPath::FindPartner(*this->GetActor(), aParameters, PartnerArray) && aParameters.IsSet(34))
    {
        this->SetState(CombatPath::STATE_SHARED);
        eInternalState = CombatPath::STATE_SHARED;
    }
}

template class CombatSharedPathT<CombatCoveredPath>;
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_BuildRequest

// @f4 0x14086be20  game/ai/combat/CombatSharedPath.inl:83
namespace ns_CombatSharedPathT_CombatPath_BuildRequest {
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
    Handle kHandle;
};




// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// An actor looked up from its handle, held while the holder lives.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    Actor& operator*() const { return *pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatFlagsT<__int64>)
template <class T>
class CombatFlagsT
{
public:
    bool IsSet(unsigned int auiFlag) const { return ((unsigned __int64)Flags >> auiFlag) & 1; }

    T Flags;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace CombatSharedPath
{
    bool FindPartner(Actor& arActor, CombatFlagsT<__int64> akFlags, BSTArray<BSPointerHandle<Actor> >& arPartners) throw();
}

// src: PC_PDB_2019 (CombatPath, 64 bytes: hActor at 0x10, eState at 0x14)
class CombatPath
{
public:
    enum STATE
    {
        STATE_SHARED = 6,
    };

    virtual ~CombatPath();

    ActorPtr GetActor() const { return ActorPtr(hActor); }

protected:
    virtual void BuildRequest(CombatFlagsT<__int64> akFlags);
    void SetState(STATE aeState) throw();

public:
    unsigned int uiRefCount;          // 0x08
    char cPad0C[4];
    BSPointerHandle<Actor> hActor;    // 0x10
    STATE eState;                     // 0x14
    char cPathData[0x40 - 0x18];
};

class CombatMovementRequest;

// src: PC_PDB_2019 (CombatSharedPathT<CombatPath>; the smart pointers are shown as their raw pointers)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);

    BSPathingSolution* spPath;                      // 0x40
    CombatPath* spMeetPartnerPath;                  // 0x48
    CombatPath* spPartnerPath;                      // 0x50
    CombatPath* spPartnerFollowPath;                // 0x58
    CombatMovementRequest* spMovementRequest;       // 0x60
    BSTArray<BSPointerHandle<Actor> > PartnerArray; // 0x68
    CombatPath::STATE eInternalState;               // 0x80
    int InternalFlags;                              // 0x84 CombatFlagsT<int>
    char UpdateTimer[8];                            // 0x88 AITimer
    float fPathLength;                              // 0x90
};

// Builds the path request; a path that finds no partner to share with (and is allowed to) waits as a shared path.
// src: PC_PDB_2019 0x14086be20
template <class T>
void CombatSharedPathT<T>::BuildRequest(CombatFlagsT<__int64> aParameters)
{
    CombatPath::BuildRequest(aParameters);
    if (this->eState != CombatPath::STATE_SHARED && !CombatSharedPath::FindPartner(*this->GetActor(), aParameters, PartnerArray) && aParameters.IsSet(34))
    {
        this->SetState(CombatPath::STATE_SHARED);
        eInternalState = CombatPath::STATE_SHARED;
    }
}

template class CombatSharedPathT<CombatPath>;
}   // namespace ns_CombatSharedPathT_CombatPath_BuildRequest

// @f4 0x14086f090  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_Enter {
struct NodeName {
    __forceinline NodeName() {
        CombatBehaviorEventSink_ctor_CombatBehaviorChargePast();
    }

    void CombatBehaviorEventSink_ctor_CombatBehaviorChargePast();

    uint8_t data[0x1f];
};

struct NodeLinks {
    __forceinline NodeLinks() : first(0), second(0) {}

    void* first;
    void* second;
};

struct CommandNode {
    __forceinline explicit CommandNode(uint8_t flags) : flags(flags), active(true) {}

    uint8_t type;
    NodeName name;
    NodeLinks links;
    uint8_t unk30;
    uint8_t flags;
    bool active;
};

struct CombatBehaviorThread {
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorChargePast_Enter(uint8_t* command);

struct CommandWriter {
    void CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_Enter(CombatBehaviorThread* buffer);

    uint8_t unk00[0x28];
    uint8_t flags;
};

// Appends a command node and processes the current command.
void CommandWriter::CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_Enter(CombatBehaviorThread* apThread) {
    uint32_t newUsed = apThread->Stack_uiSize + 0x40;
    apThread->CombatBehaviorStack_CheckBuffer(newUsed);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newUsed;
    void* memory = apThread->Stack_pBuffer + offset;
    if (memory) {
        new (memory) CommandNode(flags);
    }
    CombatBehaviorChargePast_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_Enter

// @f4 0x14086f2c0  game/ai/combat/CombatBehaviorTreeNode.inl:131
namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorWithdraw {
// src: PC_PDB_2019 0x14086f2c0 (declaration types; members are read and written at byte offsets)

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void CheckBuffer(uint32_t n);
    void* Allocate(uint32_t n)
    {
        uint32_t newSize = uiSize + n;
        CheckBuffer(newSize);
        uint32_t off = uiSize;
        uiSize = newSize;
        return pBuffer + off;
    }
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, uint32_t);
inline void CombatBehaviorStack::CheckBuffer(uint32_t n) { CombatBehaviorStack_CheckBuffer(this, n); }

struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    uint8_t pad10[0x120 - 0x10];
    uint32_t uiStackPosition;
};

struct Withdraw14086f2c0;
void CombatBehaviorWithdraw_Enter(Withdraw14086f2c0*);
void CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(void*);

struct Sink14086f2c0
{
    Sink14086f2c0() { CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(this); }
};

struct Ptr14086f2c0
{
    void* p;
    Ptr14086f2c0() : p(0) {}
};

struct Base14086f2c0
{
};

struct Withdraw14086f2c0 : Base14086f2c0, Sink14086f2c0
{
    uint32_t speed;
    uint32_t speed2;
    Ptr14086f2c0 p10;
    Ptr14086f2c0 p18;
    Ptr14086f2c0 p20;
    bool flag;
    Withdraw14086f2c0(uint32_t a, uint32_t b, bool c) : speed(a), speed2(b), flag(c) {}
};

struct Node14086f2c0
{
    uint8_t pad0[0x28];
    uint32_t arg1;
    uint32_t arg2;
    bool arg3;
};


void CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorWithdraw(Node14086f2c0* self, CombatBehaviorThread* apThread)
{
    new (apThread->Stack.Allocate(sizeof(Withdraw14086f2c0))) Withdraw14086f2c0(self->arg1, self->arg2, self->arg3);
    CombatBehaviorWithdraw_Enter((Withdraw14086f2c0*)(apThread->Stack.pBuffer + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorWithdraw

// @f4 0x14086f560  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChargePast_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorChargePast(); }

    // CombatBehaviorEventSink<CombatBehaviorChargePast,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorChargePast();
};

// A behavior that charges past a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorChargePast : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorChargePast, CombatNonSupportContactEvent> {
public:
    CombatBehaviorChargePast() : passed(false), charging(true) {}

    // CombatBehaviorChargePast::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChargePast_Enter();
    void Enter() { CombatBehaviorChargePast_Enter(); }

    uint8_t unset02[30];  // src: reasoned (not set by the constructor)
    CombatPointer first;
    CombatPointer second;
    uint8_t unset30[1];  // src: reasoned (not set by the constructor)
    bool passed;
    bool charging;
    uint8_t unset33[0xD];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChargePast>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChargePast))) CombatBehaviorChargePast;
    thread->GetObject<CombatBehaviorChargePast>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChargePast_Enter

// @f4 0x14086f690  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlipDynamicObject_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject(); }

    // CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject();
};

// A behavior that flips a dynamic object.  src: RTTI (name); layout src: reasoned
class CombatBehaviorFlipDynamicObject : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, CombatNonSupportContactEvent> {
public:
    CombatBehaviorFlipDynamicObject() : count(0) {}

    // CombatBehaviorFlipDynamicObject::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFlipDynamicObject_Enter();
    void Enter() { CombatBehaviorFlipDynamicObject_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatTime time1;
    CombatTime time2;
    CombatTime time3;
    uint32_t count;
    uint8_t unset28[24];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFlipDynamicObject>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFlipDynamicObject))) CombatBehaviorFlipDynamicObject;
    thread->GetObject<CombatBehaviorFlipDynamicObject>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlipDynamicObject_Enter

// @f4 0x14086f890  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSideswipe_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe(); }

    // CombatBehaviorEventSink<CombatBehaviorSideswipe,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe();
};

// A behavior that sideswipes a target.  src: RTTI (name); layout src: reasoned
class CombatPath;
class CombatDisableAimController;
class CombatTargetLocationSearchResult;
class CombatChargingSearchData;
class CombatBehaviorSideswipe : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorSideswipe, CombatNonSupportContactEvent> {
public:
    CombatBehaviorSideswipe() : first(0), second(0), third(0), fourth(0), fifth(0), count(0) {}

    // CombatBehaviorSideswipe::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSideswipe_Enter();
    void Enter() { CombatBehaviorSideswipe_Enter(); }

    CombatPath* first;
    CombatDisableAimController* second;
    CombatTargetLocationSearch* third;
    CombatTargetLocationSearchResult* fourth;
    CombatChargingSearchData* fifth;
    uint32_t count;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSideswipe>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorSideswipe))) CombatBehaviorSideswipe;
    thread->GetObject<CombatBehaviorSideswipe>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSideswipe_Enter

// @f4 0x14086f900  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSprintAway_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway(); }

    // CombatBehaviorEventSink<CombatBehaviorSprintAway,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway();
};

// A behavior that sprints away.  src: RTTI (name); layout src: reasoned
class CombatPath;
class CombatAimController;
class CombatBehaviorSprintAway : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorSprintAway, CombatNonSupportContactEvent> {
public:
    CombatBehaviorSprintAway() : first(0), second(0) {}

    // CombatBehaviorSprintAway::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSprintAway_Enter();
    void Enter() { CombatBehaviorSprintAway_Enter(); }

    CombatPath* first;
    CombatAimController* second;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSprintAway>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorSprintAway))) CombatBehaviorSprintAway;
    thread->GetObject<CombatBehaviorSprintAway>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSprintAway_Enter

// @f4 0x14086f9b0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(); }

    // CombatBehaviorEventSink<CombatBehaviorWithdraw,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw();
};

// A behavior that withdraws.  src: RTTI (name); layout src: reasoned
class CombatBehaviorWithdraw : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorWithdraw, CombatNonSupportContactEvent> {
public:
    CombatBehaviorWithdraw() : attempts(5), maxAttempts(5), done(false) {}

    // CombatBehaviorWithdraw::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorWithdraw_Enter();
    void Enter() { CombatBehaviorWithdraw_Enter(); }

    uint32_t attempts;
    uint32_t maxAttempts;
    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    bool done;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorWithdraw>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorWithdraw))) CombatBehaviorWithdraw;
    thread->GetObject<CombatBehaviorWithdraw>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_Enter

// @f4 0x14086fea0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Exit {


// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorAOEAttack {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        NiPointer<NiRefObject> object08;
        uint8_t pad10[0x8];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAOEAttack>::Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorAOEAttack::Context) + 3) & ~3u;
    CombatBehaviorAOEAttack::Context* context = reinterpret_cast<CombatBehaviorAOEAttack::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Exit

// @f4 0x140871540  game/ai/combat/CombatBehaviorTreeNode.inl:244
namespace ns_CombatBehaviorTreeValueNode_unsigned_int_GetClassType {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;

private:
    const char* pData;
};

struct __type_info_node;

class type_info
{
public:
    __declspec(dllimport) const char* _name_internal_method(__type_info_node* apRoot) const;
};

template <class T>
class CombatBehaviorTreeValueNode
{
public:
    static const BSFixedString& GetClassType();
};

extern BSFixedString CombatBehaviorTreeValueNode_unsigned_int_GetClassType_type;
extern unsigned int CombatBehaviorTreeValueNode_unsigned_int_GetClassType_local_static_guard;
void atexit_CombatBehaviorTreeValueNode_type_uint_CombatBehaviorChargingMovement();
extern "C" int atexit(void (*apFunc)());

extern type_info unsigned_int_RTTI_Type_Descriptor;
extern __type_info_node type_info_root_node;

// src: PC_PDB_2019 0x140871540
template <>
const BSFixedString& CombatBehaviorTreeValueNode<unsigned int>::GetClassType()
{
    BSFixedString& type = CombatBehaviorTreeValueNode_unsigned_int_GetClassType_type;
    if (!(CombatBehaviorTreeValueNode_unsigned_int_GetClassType_local_static_guard & 1)) {
        CombatBehaviorTreeValueNode_unsigned_int_GetClassType_local_static_guard |= 1;
        new (&type) BSFixedString;
        atexit(atexit_CombatBehaviorTreeValueNode_type_uint_CombatBehaviorChargingMovement);
    }

    const char* ptype = type.QString();
    if (!ptype || !*ptype) {
        char name[260] = "CombatBehaviorTreeValueNode - ";
        strcat_s(name, sizeof(name), unsigned_int_RTTI_Type_Descriptor._name_internal_method(&type_info_root_node));
        type = BSFixedString(name);
    }
    return type;
}
}   // namespace ns_CombatBehaviorTreeValueNode_unsigned_int_GetClassType

// @f4 0x140871640  game/ai/combat/CombatBehaviorTreeNode.inl:244
namespace ns_CombatBehaviorTreeValueNode_float_GetClassType {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;

private:
    const char* pData;
};

struct __type_info_node;

class type_info
{
public:
    __declspec(dllimport) const char* _name_internal_method(__type_info_node* apRoot) const;
};

template <class T>
class CombatBehaviorTreeValueNode
{
public:
    static const BSFixedString& GetClassType();
};

extern BSFixedString CombatBehaviorTreeValueNode_float_GetClassType_type;
extern unsigned int CombatBehaviorTreeValueNode_float_GetClassType_local_static_guard;
void atexit_CombatBehaviorTreeValueNode_type_float_CombatBehaviorChargingMovement();
extern "C" int atexit(void (*apFunc)());

extern type_info float_RTTI_Type_Descriptor;
extern __type_info_node type_info_root_node;

// src: PC_PDB_2019 0x140871640
template <>
const BSFixedString& CombatBehaviorTreeValueNode<float>::GetClassType()
{
    BSFixedString& type = CombatBehaviorTreeValueNode_float_GetClassType_type;
    if (!(CombatBehaviorTreeValueNode_float_GetClassType_local_static_guard & 1)) {
        CombatBehaviorTreeValueNode_float_GetClassType_local_static_guard |= 1;
        new (&type) BSFixedString;
        atexit(atexit_CombatBehaviorTreeValueNode_type_float_CombatBehaviorChargingMovement);
    }

    const char* ptype = type.QString();
    if (!ptype || !*ptype) {
        char name[260] = "CombatBehaviorTreeValueNode - ";
        strcat_s(name, sizeof(name), float_RTTI_Type_Descriptor._name_internal_method(&type_info_root_node));
        type = BSFixedString(name);
    }
    return type;
}
}   // namespace ns_CombatBehaviorTreeValueNode_float_GetClassType

// @f4 0x140876fd0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextChargingMovement {






class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

class CombatBehaviorContextChargingMovement {
public:
    uint32_t aBody[0x6c / 4];
    uint8_t bTail;
    CombatBehaviorContextChargingMovement();
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};


class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x140876fd0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    uint32_t uiBBSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase> > >::QInstance().uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x6d) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextChargingMovement();
    reinterpret_cast<CombatBehaviorContextChargingMovement*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apLoadGameBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextChargingMovement

// @f4 0x1408770f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorDynamicSelector {





// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown1408770f0FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown1408770f0FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown1408770f0FrameTuple* heap;
        Unknown1408770f0FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown1408770f0FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// The current combat AI time.  src: PC_PDB_2019 (AITimer static members)
extern float AITimer_fTimer;

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afDuration;
    }

    float fStartTime;
    float fTargetTime;
};


// A selector that re-picks its child on an interval.  src: PC_PDB_2019 CombatBehaviorDynamicSelector
template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector {
public:
    CombatBehaviorDynamicSelector(float afInterval = 1.0f) : pChildThread(0), uiCurrentChild(0xffffffff), fInterval(afInterval)
    {
        UpdateTimer.Start(afInterval);
    }

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    CombatBehaviorThread* pChildThread;
    uint32_t uiCurrentChild;
    float fInterval;
    AITimer UpdateTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x1408770f0
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorDynamicSelector<ConditionalChildSelector> >();
    apThread->GetCurrentObject<CombatBehaviorDynamicSelector<ConditionalChildSelector> >()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorDynamicSelector

// @f4 0x1408773c0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_LoadGame {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorChargePast(); }

    // CombatBehaviorEventSink<CombatBehaviorChargePast,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorChargePast();
};

// A behavior that charges past a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorChargePast : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorChargePast, CombatNonSupportContactEvent> {
public:
    CombatBehaviorChargePast() : passed(false), charging(true) {}

    // CombatBehaviorChargePast::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChargePast_Enter();
    void Enter() { CombatBehaviorChargePast_Enter(); }
    // CombatBehaviorChargePast::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChargePast_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorChargePast_LoadGame(buffer); }

    uint8_t unset02[30];  // src: reasoned (not set by the constructor)
    CombatPointer first;
    CombatPointer second;
    uint8_t unset30[1];  // src: reasoned (not set by the constructor)
    bool passed;
    bool charging;
    uint8_t unset33[0xD];  // src: reasoned (not set by the constructor)
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChargePast>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChargePast))) CombatBehaviorChargePast;
    thread->GetObject<CombatBehaviorChargePast>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_LoadGame

// @f4 0x140877520  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFlipDynamicObject {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject(); }

    // CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject();
};

// A behavior that flips a dynamic object.  src: RTTI (name); layout src: reasoned
class CombatBehaviorFlipDynamicObject : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, CombatNonSupportContactEvent> {
public:
    CombatBehaviorFlipDynamicObject() : count(0) {}

    // CombatBehaviorFlipDynamicObject::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFlipDynamicObject_Enter();
    void Enter() { CombatBehaviorFlipDynamicObject_Enter(); }
    // CombatBehaviorFlipDynamicObject::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFlipDynamicObject_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorFlipDynamicObject_LoadGame(buffer); }

    CombatPointer first;
    CombatPointer second;
    CombatTime time1;
    CombatTime time2;
    CombatTime time3;
    uint32_t count;
    uint8_t unset28[24];  // src: reasoned (not set by the constructor)
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlipDynamicObject>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFlipDynamicObject))) CombatBehaviorFlipDynamicObject;
    thread->GetObject<CombatBehaviorFlipDynamicObject>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFlipDynamicObject

// @f4 0x1408777a0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_LoadGame {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe(); }

    // CombatBehaviorEventSink<CombatBehaviorSideswipe,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe();
};

// A behavior that sideswipes a target.  src: RTTI (name); layout src: reasoned
class CombatPath;
class CombatDisableAimController;
class CombatTargetLocationSearchResult;
class CombatChargingSearchData;
class CombatBehaviorSideswipe : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorSideswipe, CombatNonSupportContactEvent> {
public:
    CombatBehaviorSideswipe() : first(0), second(0), third(0), fourth(0), fifth(0), count(0) {}

    // CombatBehaviorSideswipe::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSideswipe_Enter();
    void Enter() { CombatBehaviorSideswipe_Enter(); }
    // CombatBehaviorSideswipe::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSideswipe_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorSideswipe_LoadGame(buffer); }

    CombatPath* first;
    CombatDisableAimController* second;
    CombatTargetLocationSearch* third;
    CombatTargetLocationSearchResult* fourth;
    CombatChargingSearchData* fifth;
    uint32_t count;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSideswipe>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorSideswipe))) CombatBehaviorSideswipe;
    thread->GetObject<CombatBehaviorSideswipe>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_LoadGame

// @f4 0x1408778f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_LoadGame {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(); }

    // CombatBehaviorEventSink<CombatBehaviorWithdraw,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw();
};

// A behavior that withdraws.  src: RTTI (name); layout src: reasoned
class CombatBehaviorWithdraw : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorWithdraw, CombatNonSupportContactEvent> {
public:
    CombatBehaviorWithdraw() : attempts(5), maxAttempts(5), done(false) {}

    // CombatBehaviorWithdraw::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorWithdraw_Enter();
    void Enter() { CombatBehaviorWithdraw_Enter(); }
    // CombatBehaviorWithdraw::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorWithdraw_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorWithdraw_LoadGame(buffer); }

    uint32_t attempts;
    uint32_t maxAttempts;
    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    bool done;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWithdraw>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorWithdraw))) CombatBehaviorWithdraw;
    thread->GetObject<CombatBehaviorWithdraw>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_LoadGame

// @f4 0x140877970  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyCharge {
struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyCharge(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyCharge

// @f4 0x140877a10  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyWithdraw {
struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyWithdraw(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyWithdraw

// @f4 0x140878840  game/ai/combat/CombatSharedPath.inl:612
namespace ns_CombatSharedPathT_CombatCoveredPath_LoadGame {
class CombatSharedObject;

class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {};
class CombatMovementRequest : public CombatObject {};


template <class T> class BSTSmartPointer {
public:
  T *pObject;
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

template <class T> class CombatFlagsT {
public:
  T iFlags;
};

extern void CombatCoveredPath_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatObject *CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatSharedObject *CombatObjectT_LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *self) throw();
extern bool BSTArray_SetSize_Actor(void *self, unsigned int aiNewSize) throw();
extern bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer *self, void *arhHandle) throw();
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void *apData, unsigned int auiSize, unsigned int auiElementSize) throw();
extern void CombatFlagsT_int_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void AITimer_LoadGame(AITimer *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();

class CombatCoveredPath {
public:
  virtual ~CombatCoveredPath();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pad[0x78 - 8];
};

template <class T> struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

  BSTSmartPointer<BSPathingSolution> spPath;
  NiPointer<CombatPath> spMeetPartnerPath;
  NiPointer<CombatPath> spPartnerPath;
  NiPointer<CombatPath> spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle> PartnerArray;
  int eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength;
  float fFollowPathLength;
};

// src: PC_PDB_2019 0x140878840
template <>
void CombatSharedPathT<CombatCoveredPath>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
  PathingStreamLoadGame stream(apLoadGameBuffer);
  BSPathingStreamRead &rStream = stream;
  rStream.ReadPathingSolution(spPath);
  spMeetPartnerPath = static_cast<CombatPath *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  spPartnerPath = static_cast<CombatPath *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  spPartnerFollowPath = static_cast<CombatPath *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  spMovementRequest = reinterpret_cast<CombatMovementRequest *>(CombatObjectT_LoadPointer(apLoadGameBuffer));
  unsigned int uiCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  BSTArray_SetSize_Actor(&PartnerArray, uiCount);
  for (unsigned int i = 0; i < uiCount; ++i)
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &PartnerArray[i]);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eInternalState, 4, 4);
  CombatFlagsT_int_LoadGame(&InternalFlags, apLoadGameBuffer);
  AITimer_LoadGame(&UpdateTimer, apLoadGameBuffer);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fPathLength, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fFollowPathLength, 4, 4);
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_LoadGame

// @f4 0x140878a10  game/ai/combat/CombatSharedPath.inl:612
namespace ns_CombatSharedPathT_CombatPath_LoadGame {
class CombatSharedObject;

class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pathData[0x40 - 0x10];
};
class CombatMovementRequest : public CombatObject {};


template <class T> class BSTSmartPointer {
public:
  T *pObject;
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void DoReadPathingRequest();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

template <class T> class CombatFlagsT {
public:
  T iFlags;
};

extern void CombatPath_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatObject *CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatSharedObject *CombatObjectT_LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *self) throw();
extern bool BSTArray_SetSize_Actor(void *self, unsigned int aiNewSize) throw();
extern bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer *self, void *arhHandle) throw();
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void *apData, unsigned int auiSize, unsigned int auiElementSize) throw();
extern void CombatFlagsT_int_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void AITimer_LoadGame(AITimer *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();


template <class T> struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

  BSTSmartPointer<BSPathingSolution> spPath;
  NiPointer<CombatPath> spMeetPartnerPath;
  NiPointer<CombatPath> spPartnerPath;
  NiPointer<CombatPath> spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle> PartnerArray;
  int eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength;
  float fFollowPathLength;
};

// src: PC_PDB_2019 0x140878a10
template <>
void CombatSharedPathT<CombatPath>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatPath_LoadGame(this, apLoadGameBuffer);
  PathingStreamLoadGame stream(apLoadGameBuffer);
  BSPathingStreamRead &rStream = stream;
  rStream.ReadPathingSolution(spPath);
  spMeetPartnerPath = static_cast<CombatPath *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  spPartnerPath = static_cast<CombatPath *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  spPartnerFollowPath = static_cast<CombatPath *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  spMovementRequest = reinterpret_cast<CombatMovementRequest *>(CombatObjectT_LoadPointer(apLoadGameBuffer));
  unsigned int uiCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  BSTArray_SetSize_Actor(&PartnerArray, uiCount);
  for (unsigned int i = 0; i < uiCount; ++i)
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &PartnerArray[i]);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eInternalState, 4, 4);
  CombatFlagsT_int_LoadGame(&InternalFlags, apLoadGameBuffer);
  AITimer_LoadGame(&UpdateTimer, apLoadGameBuffer);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fPathLength, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fFollowPathLength, 4, 4);
}
}   // namespace ns_CombatSharedPathT_CombatPath_LoadGame

// @f4 0x14087b670  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge {
// src: PDB 1.10.155


struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
};

struct BSPathingRequest : public BSIntrusiveRefCounted {};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    __forceinline ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

extern "C" void PathingStreamSaveGame_ctor(void* w, BGSSaveGameBuffer* b);
extern "C" void PathingStreamSaveGame_dtor(void* w);
extern "C" void CombatPathingGoalPolicyFindTargetLocation_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buf, void* ptr);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

struct SaveWrapper {
    struct Vtbl {
        void* f[12];
        void (*SaveRequest)(SaveWrapper*, const BSTSmartPointer<BSPathingRequest>&);
    };
    Vtbl* vtbl;
    BGSSaveGameBuffer* buf;
    __forceinline SaveWrapper(BGSSaveGameBuffer* b) { PathingStreamSaveGame_ctor(this, b); }
    __forceinline ~SaveWrapper() { PathingStreamSaveGame_dtor(this); }
};

class CombatChargingSearchData;
class CombatPathingGoalPolicyCharge {
public:
    uint8_t base[0x30];
    CombatChargingSearchData* obj;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindTargetLocation_SaveGame(base, buf);
        CombatObjectT_Save_CombatObject(buf, obj);
    }
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t base[0x18];
    CombatTargetLocationSearch* obj1;
    CombatChargingSearchData* obj2;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
        CombatObjectT_Save_CombatObject(buf, obj1);
        CombatObjectT_Save_CombatObject(buf, obj2);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void LocalSaveGame(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::LocalSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    {
        SaveWrapper w(apSaveGameBuffer);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(apSaveGameBuffer);
    searchPolicy.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge

// @f4 0x14087b730  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buf, uint32_t req);

class BGSSaveGameBuffer {
public:
    uint8_t unk00[0x08];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
    __forceinline void WriteFloat(float v) {
        uint32_t nextPos = pos + sizeof(float);
        if (nextPos > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(this, nextPos);
        }
        *reinterpret_cast<float*>(data + pos) = v;
        pos = nextPos;
    }
};

struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
};

struct BSPathingRequest : public BSIntrusiveRefCounted {};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    __forceinline ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

extern "C" void PathingStreamSaveGame_ctor(void* w, BGSSaveGameBuffer* b);
extern "C" void PathingStreamSaveGame_dtor(void* w);
extern "C" void CombatPathingGoalPolicyWithdraw_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

struct SaveWrapper {
    struct Vtbl {
        void* f[12];
        void (*SaveRequest)(SaveWrapper*, const BSTSmartPointer<BSPathingRequest>&);
    };
    Vtbl* vtbl;
    BGSSaveGameBuffer* buf;
    __forceinline SaveWrapper(BGSSaveGameBuffer* b) { PathingStreamSaveGame_ctor(this, b); }
    __forceinline ~SaveWrapper() { PathingStreamSaveGame_dtor(this); }
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t base[0x28];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyWithdraw_SaveGame(base, buf);
    }
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t base[0x18];
    float dist;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
        buf->WriteFloat(dist);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void LocalSaveGame(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::LocalSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    {
        SaveWrapper w(apSaveGameBuffer);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(apSaveGameBuffer);
    searchPolicy.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw

// @f4 0x14087b7f0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct PathingStreamSaveGame {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatSharedPathT_CombatCoveredPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge(void* sub, void* s);
    void CombatPathDestinationActor_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame* buf, void* s);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0xb8];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub2[1];
    uint8_t pad2[0x3f];
    uint8_t sub1[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge(sub1, apSaveGameBuffer);
    CombatPathDestinationActor_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087b8d0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct PathingStreamSaveGame {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatSharedPathT_CombatCoveredPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(void* sub, void* s);
    void CombatPathDestinationLocation_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame* buf, void* s);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0xb8];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub1[1];
    uint8_t pad2[0x4f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(sub1, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087b9b0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct PathingStreamSaveGame {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatSharedPathT_CombatPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge(void* sub, void* s);
    void CombatPathDestinationActor_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame* buf, void* s);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0x80];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub2[1];
    uint8_t pad2[0x3f];
    uint8_t sub1[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge(sub1, apSaveGameBuffer);
    CombatPathDestinationActor_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087ba90  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct PathingStreamSaveGame {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatSharedPathT_CombatPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(void* sub, void* s);
    void CombatPathDestinationLocation_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame* buf, void* s);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0x80];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub1[1];
    uint8_t pad2[0x4f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatSharedPathT_CombatPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(sub1, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087bb70  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct PathingStreamSaveGame {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatCoveredPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge(void* sub, void* s);
    void CombatPathDestinationActor_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame* buf, void* s);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0x40];
    uint32_t version;
    uint8_t pad1[0x34];
    uint8_t sub2[1];
    uint8_t pad2[0x3f];
    uint8_t sub1[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge(sub1, apSaveGameBuffer);
    CombatPathDestinationActor_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087bc40  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct PathingStreamSaveGame {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatCoveredPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(void* sub, void* s);
    void CombatPathDestinationLocation_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame* buf, void* s);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0x40];
    uint32_t version;
    uint8_t pad1[0x34];
    uint8_t sub1[1];
    uint8_t pad2[0x4f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(sub1, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087bd10  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct PathingStreamSaveGame {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge(void* sub, void* s);
    void CombatPathDestinationActor_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame* buf, void* s);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0x14];
    uint32_t version;
    uint8_t pad1[0x28];
    uint8_t sub2[1];
    uint8_t pad2[0x3f];
    uint8_t sub1[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyCharge(sub1, apSaveGameBuffer);
    CombatPathDestinationActor_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087bde0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct PathingStreamSaveGame {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void CombatPath_SaveGame(void* self, void* s);
    void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(void* sub, void* s);
    void CombatPathDestinationLocation_SaveGame(void* sub, void* s);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame* buf, void* s);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame* buf);
    void CombatPathManager_GetPath(void* glob, void* self, RefObj** out);
    void BSPathingSolution_dtor(RefObj* obj);
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* st);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Ptr {
    RefObj* p;
    Ptr() : p(0) {}
    ~Ptr() {
        RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            BSPathingSolution_dtor(r);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, r, false);
        }
    }
};

struct Owner {
    uint8_t pad0[0x14];
    uint32_t version;
    uint8_t pad1[0x28];
    uint8_t sub1[1];
    uint8_t pad2[0x4f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream(void* s);
};

void Owner::LoadVersionedStream(void* apSaveGameBuffer) {
    CombatPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyWithdraw(sub1, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(sub2, apSaveGameBuffer);
    if (version == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        {
            Ptr sppath;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath.p);
            stream.CallVfn(&sppath.p);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087e220  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyCharge {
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
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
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
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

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
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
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


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x14087e220
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyCharge

// @f4 0x14087e300  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw {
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
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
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
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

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
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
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


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x14087e300
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyWithdraw

// @f4 0x140881840  game/ai/combat/CombatSharedPath.inl:489
namespace ns_CombatSharedPathT_CombatCoveredPath_UpdatePath {

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle();
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  CombatHandlePtr(ActorHandle ahObject) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
        ahObject, spObject);
    pObject = spObject.m_pObject;
  }
  void clear() {
    pObject = 0;
    spObject = 0;
  }
};
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  CombatHandlePtr<Actor> spActor, spPartner;
  bool Lock();
  AcquirePartnerLock(ActorHandle attacker, ActorHandle partner)
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  ~AcquirePartnerLock();
};

class CombatPath : public NiRefObject {
public:
  virtual ~CombatPath();
  virtual void pathSlot2();
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &length) const;
  float pathLength() {
    float length = 0;
    return GetPathDistance(length) ? length : -1.0f;
  }
  ActorHandle hActor;
  enum STATE { FAILED = 6 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
  CombatPathController *GetPathController(unsigned) const;
  void RemovePathController(CombatPathController *);
};
// The covered-path variant: its own Update and Repath, plus 0x38 bytes of cover state.
class CombatCoveredPath : public CombatPath {
public:
  virtual void Update();
  char coverData[0x38];

protected:
  void Repath();
};
class CombatMovementRequest : public NiRefObject {
public:
  virtual ~CombatMovementRequest();
  virtual void requestSlot2();
  virtual void requestSlot3();
  virtual void requestSlot4();
  virtual void Update();
  int flags;
  int requestType() const { return (flags >> 29) & 7; }
  void cancel() {
    flags &= 0x1fffffff;
    flags |= 3u << 29;
  }
};

template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size
               ? static_cast<const ActorHandle *>(PartnerArray.data)[0]
               : BSUntypedPointerHandle_21_5_hNull;
  }

protected:
  void UpdatePath();
};

extern SettingT<GameSettingCollection>
    fCombatSharedPathMeetPartnerStartPathDistance;
extern unsigned CombatFollowTargetPathController_GetClassType_local_static_guard, CombatFollowTargetPathController_GetClassType_uiclassType;
class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *);
};

// src: PC_PDB_2019 0x140881840
template <> void CombatSharedPathT<CombatCoveredPath>::UpdatePath() {
  if (spMeetPartnerPath) {
    spMeetPartnerPath->Update();

    if (unsigned(spMeetPartnerPath->eState) - 5u <= 1 ||
        !(spMeetPartnerPath->pathLength() >=
          fCombatSharedPathMeetPartnerStartPathDistance.uValue.f) ||
        !spMovementRequest) {
      CombatPath *previous = spMeetPartnerPath;
      if (previous) {
        spMeetPartnerPath = 0;
        previous->DecRefCount();
      }
      Repath();
      if (spMovementRequest) {
        AcquirePartnerLock partnerLock(hActor, partner());
        bool valid = partnerLock.spActor.pObject &&
                     partnerLock.spPartner.pObject &&
                     partnerLock.spActor.pObject->pCombatController &&
                     partnerLock.spPartner.pObject->pCombatController;
        if (valid) {
          partnerLock.Lock();
          if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
              spMovementRequest->GetRefCount() >= 2 &&
              spMovementRequest->requestType() - 2u > 1) {
            spMovementRequest->Update();
          } else {
            spMovementRequest->cancel();
          }
        } else {
          partnerLock.spPartner.clear();
          partnerLock.spActor.clear();
          spMovementRequest->cancel();
        }
      }
    }
  } else
    CombatCoveredPath::Update();
  if (spMovementRequest && (spMovementRequest->requestType() == 3 ||
                            spMovementRequest->GetRefCount() < 2)) {
    CombatMovementRequest *old = spMovementRequest;
    spMovementRequest = 0;
    if (old)
      old->DecRefCount();
    if (testFlag(2) && !testFlag(3)) {
      SetState(FAILED);
      eInternalState = FAILED;
    } else {
      if (!(CombatFollowTargetPathController_GetClassType_local_static_guard & 1)) {
        CombatFollowTargetPathController_GetClassType_local_static_guard |= 1;
        CombatFollowTargetPathController_GetClassType_uiclassType = CombatObjectBase::GenerateClassType(
            "CombatFollowTargetPathController");
      }
      RemovePathController(GetPathController(CombatFollowTargetPathController_GetClassType_uiclassType));
    }
  }
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_UpdatePath

// @f4 0x140881b10  game/ai/combat/CombatSharedPath.inl:489
namespace ns_CombatSharedPathT_CombatPath_UpdatePath {
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle();
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  CombatHandlePtr(ActorHandle ahObject) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
        ahObject, spObject);
    pObject = spObject.m_pObject;
  }
  void clear() {
    pObject = 0;
    spObject = 0;
  }
};
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  CombatHandlePtr<Actor> spActor, spPartner;
  bool Lock();
  AcquirePartnerLock(ActorHandle attacker, ActorHandle partner)
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  ~AcquirePartnerLock();
};

class CombatPath : public NiRefObject {
public:
  virtual ~CombatPath();
  virtual void pathSlot2();
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &length) const;
  float pathLength() {
    float length = 0;
    return GetPathDistance(length) ? length : -1.0f;
  }
  ActorHandle hActor;
  enum STATE { FAILED = 6 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
  CombatPathController *GetPathController(unsigned) const;
  void RemovePathController(CombatPathController *);
};
class CombatMovementRequest : public NiRefObject {
public:
  virtual ~CombatMovementRequest();
  virtual void requestSlot2();
  virtual void requestSlot3();
  virtual void requestSlot4();
  virtual void Update();
  int flags;
  int requestType() const { return (flags >> 29) & 7; }
  void cancel() {
    flags &= 0x1fffffff;
    flags |= 3u << 29;
  }
};

template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size
               ? static_cast<const ActorHandle *>(PartnerArray.data)[0]
               : BSUntypedPointerHandle_21_5_hNull;
  }

protected:
  void UpdatePath();
};

extern SettingT<GameSettingCollection>
    fCombatSharedPathMeetPartnerStartPathDistance;
extern unsigned CombatFollowTargetPathController_GetClassType_local_static_guard, CombatFollowTargetPathController_GetClassType_uiclassType;
class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *);
};

// src: PC_PDB_2019 0x140881b10
template <> void CombatSharedPathT<CombatPath>::UpdatePath() {
  if (spMeetPartnerPath) {
    spMeetPartnerPath->Update();

    if (unsigned(spMeetPartnerPath->eState) - 5u <= 1 ||
        !(spMeetPartnerPath->pathLength() >=
          fCombatSharedPathMeetPartnerStartPathDistance.uValue.f) ||
        !spMovementRequest) {
      CombatPath *previous = spMeetPartnerPath;
      if (previous) {
        spMeetPartnerPath = 0;
        previous->DecRefCount();
      }
      Repath();
      if (spMovementRequest) {
        AcquirePartnerLock partnerLock(hActor, partner());
        bool valid = partnerLock.spActor.pObject &&
                     partnerLock.spPartner.pObject &&
                     partnerLock.spActor.pObject->pCombatController &&
                     partnerLock.spPartner.pObject->pCombatController;
        if (valid) {
          partnerLock.Lock();
          if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
              spMovementRequest->GetRefCount() >= 2 &&
              spMovementRequest->requestType() - 2u > 1) {
            spMovementRequest->Update();
          } else {
            spMovementRequest->cancel();
          }
        } else {
          partnerLock.spPartner.clear();
          partnerLock.spActor.clear();
          spMovementRequest->cancel();
        }
      }
    }
  } else
    CombatPath::Update();
  if (spMovementRequest && (spMovementRequest->requestType() == 3 ||
                            spMovementRequest->GetRefCount() < 2)) {
    CombatMovementRequest *old = spMovementRequest;
    spMovementRequest = 0;
    if (old)
      old->DecRefCount();
    if (testFlag(2) && !testFlag(3)) {
      SetState(FAILED);
      eInternalState = FAILED;
    } else {
      if (!(CombatFollowTargetPathController_GetClassType_local_static_guard & 1)) {
        CombatFollowTargetPathController_GetClassType_local_static_guard |= 1;
        CombatFollowTargetPathController_GetClassType_uiclassType = CombatObjectBase::GenerateClassType(
            "CombatFollowTargetPathController");
      }
      RemovePathController(GetPathController(CombatFollowTargetPathController_GetClassType_uiclassType));
    }
  }
}
}   // namespace ns_CombatSharedPathT_CombatPath_UpdatePath

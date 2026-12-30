// Functions of game/magic/GuideEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "OBJ_REFR.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "shared/ReferenceEffectController.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "MagicTarget.h"
#include "BSSimpleList.h"
#include "shared/Hazard.h"
#include "NiPointer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/NiNode.h"
#include "types/EffectItem.h"
#include "types/ReferenceEffect.h"
#include "types/TESQuestTarget.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/ClosestQuestTarget.h"
#include "types/ActiveEffect.h"

// @f4 0x140c5daf0  game/magic/GuideEffect.cpp:117
namespace ns_FindNearestObjective {
// src: PC_PDB_2019 0x140c5daf0 (`anonymous namespace'::FindNearestObjective, Game/Magic/GuideEffect.cpp)

class TESQuest;
class TESQuestTarget;
class QuestTargetArray;

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class ObjectRefHandle
{
public:
    ObjectRefHandle& operator=(const ObjectRefHandle& arRHS)
    {
        uiHandle = arRHS.uiHandle;
        return *this;
    }

    unsigned int uiHandle;
};

// src: PC_PDB_2019 (ClosestQuestTarget)
struct ClosestQuestTarget
{
    TESQuest* pQuest;                 // 00
    TESQuestTarget* pTarget;          // 08
    ObjectRefHandle hTrackingRef;     // 10
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct QuestTargetEntry
{
    TESQuest* pKey;                   // 00
    QuestTargetArray* pValue;         // 08
    QuestTargetEntry* pNext;          // 10
};

struct QuestTargetMap
{
    unsigned int uiPad;               // 00
    unsigned int uiSize;              // 04
    unsigned int uiFree;              // 08
    unsigned int uiLastFree;          // 0c
    QuestTargetEntry* pTerminator;    // 10
    void* pAllocator;                 // 18
    QuestTargetEntry* pTable;         // 20
};

class PlayerCharacter
{
public:
    char pad[0x630];
    BSSpinLock QuestTargetLock;       // 630
    char pad2[0x7f8 - 0x638];
    QuestTargetMap QuestTargets;      // 7f8
};

extern PlayerCharacter* pPlayer_2;     // PlayerCharacter singleton
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;        // invalid reference handle

struct FindNearestObjectiveFunctor;
BSContainer::ForEachResult FindNearestObjectiveFunctor_operator_call(FindNearestObjectiveFunctor* apFunctor, TESQuest* const& apQuest, QuestTargetArray* apTargets);

// `anonymous namespace'::FindNearestObjectiveFunctor
struct FindNearestObjectiveFunctor
{
    TESQuest* pQuest;                 // 00
    TESQuestTarget* pTarget;          // 08
    ObjectRefHandle hTrackingRef;     // 10
    float fBestDistance;              // 14

    BSContainer::ForEachResult operator()(TESQuest* const& apQuest, QuestTargetArray* apTargets)
    {
        return FindNearestObjectiveFunctor_operator_call(this, apQuest, apTargets);
    }
};

namespace
{
bool FindNearestObjective(ClosestQuestTarget& arResult)
{
    arResult.pQuest = 0;
    arResult.pTarget = 0;
    arResult.hTrackingRef = BSUntypedPointerHandle_21_5_hNull;
    FindNearestObjectiveFunctor functor;
    functor.pQuest = 0;
    functor.pTarget = 0;
    functor.hTrackingRef.uiHandle = 0;
    functor.fBestDistance = FLT_MAX;
    {
        PlayerCharacter* pPlayer = pPlayer_2;
        BSAutoLock<BSSpinLock> kLock(pPlayer->QuestTargetLock);
        const QuestTargetMap* pMap = &pPlayer->QuestTargets;
        QuestTargetEntry* pEntry = 0;
        QuestTargetEntry* pTableEnd = 0;
        if (pMap->pTable)
        {
            pEntry = pMap->pTable;
            pTableEnd = pMap->pTable + pMap->uiSize;
            bool bFound = false;
            while (!bFound && pEntry < pTableEnd)
            {
                if (pEntry->pNext)
                    bFound = true;
                else
                    ++pEntry;
            }
        }
        QuestTargetEntry* pEnd = pMap->pTable ? pMap->pTable + pMap->uiSize : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pEntry != pEnd && eResult == BSContainer::kContinue)
        {
            eResult = functor(pEntry->pKey, pEntry->pValue);
            do
                ++pEntry;
            while (pEntry < pTableEnd && !pEntry->pNext);
        }
    }
    arResult.pQuest = functor.pQuest;
    arResult.pTarget = functor.pTarget;
    arResult.hTrackingRef = functor.hTrackingRef;
    return arResult.pTarget != 0;
}
}
}   // namespace ns_FindNearestObjective

// @f4 0x140c5efc0  game/magic/GuideEffect.cpp:258
namespace ns_GuideEffect_Finish {

// A hazard placed in the world.  src: RTTI (Hazard)
class Hazard : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Hazard::Kill)
    void Kill();
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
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
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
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
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class ActiveEffect;

// The hit effects of an active effect.  src: PC_PDB_2019 ActiveEffectReferenceEffectController
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffect* pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};


class MagicItem;

// src: PC_PDB_2019 MagicSystem
namespace MagicSystem {
    // src: PC_PDB_2019 MagicSystem::CastingSource
    enum CastingSource {
    };
}

// A magic effect active on a target.  src: PC_PDB_2019 ActiveEffect
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019 ActiveEffect::ConditionStatus
    enum ConditionStatus {
    };

    virtual ~ActiveEffect();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    BSSimpleList<ReferenceEffect*>* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    ConditionStatus eConditionStatus;
    uint16_t usUniqueID;
    MagicSystem::CastingSource eCastingSource;
};

class TESQuest;

// The quest target closest to the player.  src: PC_PDB_2019 ClosestQuestTarget
class ClosestQuestTarget {
public:
    TESQuest* pQuest;
    TESQuestTarget* pTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrackingRef;
};

// A BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown_HazardArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >& operator[](uint32_t auiIndex)
    {
        return static_cast<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >*>(data)[auiIndex];
    }
};

// An effect that guides the player toward a quest target past hazards.  src: PC_PDB_2019 GuideEffect
class GuideEffect : public ActiveEffect {
protected:
    virtual void Finish();

public:
    ClosestQuestTarget closestTarget;
    Unknown_HazardArray hazardsA;
};

// Removes the hazards the effect placed.
// src: PC_PDB_2019 0x140c5efc0
void GuideEffect::Finish()
{
    for (uint32_t i = 0; i < hazardsA.size; ++i) {
        NiPointer<Hazard> sphazard;
        BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(hazardsA[i], sphazard);
        if (sphazard) {
            sphazard->Kill();
        }
    }
}
}   // namespace ns_GuideEffect_Finish

// @f4 0x140c5f210  game/magic/GuideEffect.cpp:164
namespace ns_GuideEffect_Instantiate {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t uiSize, uint32_t uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class MagicItem;
class EffectItem;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;

class ActiveEffect
{
public:
    ActiveEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~ActiveEffect();

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
};

// The pdb names this member ClosestQuestTarget (layout unknown beyond its size).
struct ClosestQuestTarget
{
    ClosestQuestTarget() : uiUnknown00(0), uiUnknown08(0), uiUnknown10(0) {}

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
};

// BSTArray<T, BSTArrayHeapAllocator>: the pdb names its element type BSPointerHandle<Hazard,...>.
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
extern void BSTArrayBase_ctor(BSTArrayBase* apBase);

struct HazardHandleArray
{
    HazardHandleArray()
    {
        BSTArrayHeapAllocator_ctor(&kAllocator);
        BSTArrayBase_ctor(&kBase);
    }

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
    uint32_t uiUnknown14;   // meaning unknown
};

class GuideEffect : public ActiveEffect
{
public:
    GuideEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
        : ActiveEffect(apCaster, apSpell, apEffect) {}
    virtual ~GuideEffect();

    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    ClosestQuestTarget closestTarget;
    HazardHandleArray hazardsA;
};

// src: PC_PDB_2019 0x140c5f210
ActiveEffect* GuideEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    MemoryContextScope kContext(0x5c);
    return new GuideEffect(apCaster, apSpell, apEffect);
}
}   // namespace ns_GuideEffect_Instantiate

// @f4 0x140c5f3f0  game/magic/GuideEffect.cpp:172
namespace ns_GuideEffect_SaveGame {
class MagicItem;
class TESBoundObject;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Hazard: its TESObjectREFR base is at 0; its own members are not used here)
class Hazard : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Hazard>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Hazard,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140c5f0e0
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


// src: RTTI (ActiveEffect; the count of its BSIntrusiveRefCounted base sits behind the virtual table pointer)
// src: modding-community layout (the members)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    // src: PC_PDB_2019 0x140c4f3d0
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;                // 08
    // src: modding-community layout (the hit effect controller sub-object, 10 to 30)
    uint64_t unk10;                     // 10
    uint64_t HitEffectController_pEffect;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t persistentSound;           // 30  sound handle
    BSPointerHandle<Actor> caster;      // 38
    NiNode* sourceNode;                   // 40
    MagicItem* spell;                   // 48
    EffectItem* effect;                 // 50
    MagicTarget* target;                // 58
    TESBoundObject* source;             // 60
    void* hitEffects;                   // 68
    MagicItem* displacementSpell;       // 70
    float elapsedSeconds;               // 78
    float duration;                     // 7c
    float magnitude;                    // 80
    uint32_t flags;                     // 84
    uint32_t conditionStatus;           // 88
    uint16_t uniqueID;                  // 8c
    uint32_t castingSource;             // 90
};

// src: PC_PDB_2019 (ClosestQuestTarget; 0x18 bytes, as GuideEffect's next member starts 0x18 after it)
// src: reasoned layout (the target and where it was found; not used here)
class TESQuest;
class TESQuestTarget;

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (GuideEffect: its ActiveEffect base is at 0; the closest quest target at 98, the hazards at b0)
class GuideEffect : public ActiveEffect
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    ClosestQuestTarget closestTarget;               // 98
    BSTArray<BSPointerHandle<Hazard> > hazardsA;    // b0
};

// src: reasoned name (looks a hazard up by its handle; the pointer comes back holding one reference)
inline NiPointer<Hazard> LookupHazardByHandle(BSPointerHandle<Hazard> handle)
{
    NiPointer<Hazard> spref;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 0x140c5f3f0
void GuideEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    // Save the number of hazards.
    // Q14: the count is read behind a test of the array's address; reading hazardsA.GetSize() directly compiles
    // to different code (no test, a shorter function).
    const BSTArray<BSPointerHandle<Hazard> >* pHazards = &hazardsA;
    uint32_t uiCount = pHazards ? hazardsA.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    // Save each hazard as the form ID of the reference its handle refers to; the reference is dropped after each one.
    for (uint32_t i = 0; i < uiCount; ++i) {
        // Q14: the element is bound to a reference first; handing the indexed element straight to the lookup
        // compiles to different code (the handle is read before the pointer is cleared, not after).
        const BSPointerHandle<Hazard>& rHazard = (*pHazards)[i];
        BSScopedHandleRef<Hazard> spref(LookupHazardByHandle(rHazard));
        apSaveGameBuffer->SaveFormID(spref, 0);
    }
    // Then save what every active effect saves.
    ActiveEffect::SaveGame(apSaveGameBuffer);
}
}   // namespace ns_GuideEffect_SaveGame

// @f4 0x140c5f5b0  game/magic/GuideEffect.cpp:199
namespace ns_GuideEffect_Start {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};





// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> QPlayerMarkerTrackingRef() const;
};

extern PlayerCharacter* pPlayer_2;   // the player

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// The reference a handle refers to, or null.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spRefr);
    return spRefr;
}

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// src: reasoned from the code (the quest target nearest the player, and its reference)
class TESQuest;
struct ClosestQuestTarget
{
    TESQuest* pQuest;                          // 0x00
    TESQuestTarget* pTarget;               // 0x08
    BSPointerHandle<TESObjectREFR> hRef;   // 0x10
};

namespace
{
    bool FindNearestObjective(ClosestQuestTarget& arTarget) throw();
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning) throw();
}

extern const char* sMagicGuideNoMarker_uValue_str;   // the message when there is nothing to guide to
extern const char* sMagicGuideNoPath_uValue_str;   // the message when no guide could be made

// The squared distance between two points.
inline float GetSquaredDistance(const NiPoint3A& arA, const NiPoint3A& arB)
{
    __declspec(align(16)) NiPoint3A kDelta;
    _mm_store_ps(&kDelta.x, _mm_sub_ps(_mm_load_ps(&arA.x), _mm_load_ps(&arB.x)));
    return kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z;
}


// src: PC_PDB_2019 (GuideEffect, 200 bytes: the closest quest target at 0x98)
class GuideEffect : public ActiveEffect
{
protected:
    virtual void Start();

private:
    bool CreateGuide(TESObjectREFR* apTarget) throw();

    ClosestQuestTarget closestTarget;   // 0x98
};

// Guides the player to the nearer of the closest quest target and the map marker; dispels with a message when there is
// neither or the guide cannot be made.
// src: PC_PDB_2019 0x140c5f5b0
void GuideEffect::Start()
{
    NiPointer<TESObjectREFR> spplayerMarker = GetSmartPointer(pPlayer_2->QPlayerMarkerTrackingRef());
    if (!FindNearestObjective(closestTarget) && !spplayerMarker)
    {
        Dispel(false);
        SendHUDMessage::ShowHUDMessage(sMagicGuideNoMarker_uValue_str, 0, true, true);
        return;
    }
    bool bCreated = false;
    if (!closestTarget.pTarget)
        bCreated = CreateGuide(spplayerMarker);
    else
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(closestTarget.hRef, sptarget);
        if (sptarget)
        {
            if (!spplayerMarker || GetSquaredDistance(pPlayer_2->data.Location, spplayerMarker->data.Location) > GetSquaredDistance(pPlayer_2->data.Location, sptarget->data.Location))
                bCreated = CreateGuide(sptarget);
            else
                bCreated = CreateGuide(spplayerMarker);
        }
    }
    if (!bCreated)
    {
        Dispel(false);
        SendHUDMessage::ShowHUDMessage(sMagicGuideNoPath_uValue_str, 0, true, true);
    }
}
}   // namespace ns_GuideEffect_Start

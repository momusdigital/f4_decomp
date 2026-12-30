// Functions of game/magic/AbsorbEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "shared/ReferenceEffectController.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "MagicTarget.h"
#include "types/EffectItem.h"

// @f4 0x140c4ca20  game/magic/AbsorbEffect.cpp:74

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

// src: RTTI (Actor)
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

// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};


class ActiveEffect;

// The hit effects of an active effect.  src: PC_PDB_2019 ActiveEffectReferenceEffectController
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffect* pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};


class NiNode;
class MagicItem;
class TESBoundObject;
class ReferenceEffect;
class ActorValueInfo;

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
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void CanFinish();
    virtual void CheckCustomSkillUseConditions();
    virtual void GetCustomSkillUseMagnitudeMultiplier();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();

    // src: PC_PDB_2019 0x140c4eb90
    float GetMagnitude() const;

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

// An effect that changes an actor value.  src: PC_PDB_2019 ValueModifierEffect
class ValueModifierEffect : public ActiveEffect {
protected:
    // src: PC_PDB_2019 0x140c8ae70
    virtual void ModifyOnUpdate(float afSecondsElapsed);
    virtual void ShouldModifyOnFinish();
    // src: PC_PDB_2019 0x140c8af50
    virtual void ModifyOnFinish(Actor* apTarget, Actor* apCaster, float afValue);
    // src: PC_PDB_2019 0x140c8b180
    virtual void ModifyActorValue(Actor* apActor, float afValue, const ActorValueInfo* apActorValue);

public:
    const ActorValueInfo* pWhichActorValue;
    float fLastAVDelta;
};

// An effect that moves an actor value from the target to the caster.  src: PC_PDB_2019 AbsorbEffect
class AbsorbEffect : public ValueModifierEffect {
protected:
    virtual void ModifyOnUpdate(float afSecondsElapsed);
};

// Updates the value, then takes the same amount from the caster.
// src: PC_PDB_2019 0x140c4ca20
void AbsorbEffect::ModifyOnUpdate(float afSecondsElapsed)
{
    ValueModifierEffect::ModifyOnUpdate(afSecondsElapsed);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcaster(hCaster);
    ModifyActorValue(spcaster, -(GetMagnitude() * afSecondsElapsed), nullptr);
}

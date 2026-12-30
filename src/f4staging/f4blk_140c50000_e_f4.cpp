// src/f4staging/f4blk_140c50000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c5efc0
namespace f4m_140c5efc0 {
// An actor.  src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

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

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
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
class BGSLoadFormBuffer;
// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class ActiveEffect;

// src: PC_PDB_2019 ReferenceEffectController
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
};

// The hit effects of an active effect.  src: PC_PDB_2019 ActiveEffectReferenceEffectController
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffect* pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

class NiNode;
class MagicItem;
class EffectItem;
class MagicTarget;
class ReferenceEffect;
template <class T>
class BSSimpleList;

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
class TESQuestTarget;

// The quest target closest to the player.  src: PC_PDB_2019 ClosestQuestTarget
class ClosestQuestTarget {
public:
    TESQuest* pQuest;
    TESQuestTarget* pTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrackingRef;
};

// A BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown140c5efc0HazardArray : public BSTArrayHeapAllocator, public BSTArrayBase {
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
    Unknown140c5efc0HazardArray hazardsA;
};

// Removes the hazards the effect placed.
// src: PC_PDB_2019 0x140c5efc0
void GuideEffect::Finish()
{
    for (uint32_t i = 0; i < hazardsA.size; ++i) {
        NiPointer<Hazard> spHazard;
        BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(hazardsA[i], spHazard);
        if (spHazard) {
            spHazard->Kill();
        }
    }
}
}   // namespace f4m_140c5efc0

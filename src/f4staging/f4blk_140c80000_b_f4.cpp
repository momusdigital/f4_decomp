// src/f4staging/f4blk_140c80000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140c8b0d0
namespace f4m_140c8b0d0 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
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


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown140c8b0d0SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown140c8b0d0SinkArray sinks;
    Unknown140c8b0d0SinkArray pendingRegisters;
    Unknown140c8b0d0SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class Actor;

// src: PC_PDB_2019 MagicTarget
class MagicTarget {
public:
    struct SpellDispelData;

    virtual ~MagicTarget();

    // src: f4decomp_symbols.json (MagicTarget::GetTargetAsActor)
    Actor* GetTargetAsActor();

    MagicTarget::SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
};

// src: PC_PDB_2019 IMovementState
class IMovementState {
public:
    virtual ~IMovementState();
};

// The state flags of an actor.  src: PC_PDB_2019 ActorState
class ActorState : public IMovementState {
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: RTTI (Actor), PC_PDB_2019 (bases)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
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

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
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

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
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


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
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
class BGSLoadFormBuffer;

// src: PC_PDB_2019 BSIntrusiveRefCounted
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
class ReferenceEffect;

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
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();

protected:
    virtual void Finish();

public:
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();

    // src: f4decomp_symbols.json (ActiveEffect::GetMagnitude)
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

class ActorValueInfo;

// An effect that changes an actor value.  src: PC_PDB_2019 ValueModifierEffect
class ValueModifierEffect : public ActiveEffect {
protected:
    virtual void Finish();
    virtual bool ShouldModifyOnFinish();
    virtual void ModifyOnFinish(Actor* apCaster, Actor* apTarget, float afMagnitude);

public:
    const ActorValueInfo* pWhichActorValue;
    float fLastAVDelta;
};

// Applies the effect's finishing change to the target.
// src: PC_PDB_2019 0x140c8b0d0
void ValueModifierEffect::Finish()
{
    if (ShouldModifyOnFinish()) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcaster(hCaster);
        ModifyOnFinish(spcaster, pTarget ? pTarget->GetTargetAsActor() : nullptr, GetMagnitude());
    }
}
}   // namespace f4m_140c8b0d0

// @f4 0x140c8be90
namespace f4m_140c8be90 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned n):old(DAT_146a8c9c0){DAT_146a8c9c0=n;}~Tag(){DAT_146a8c9c0=old;}};
struct Events{void FUN_140c2ed60(void*);};extern Events* DAT_145a6b098;extern char DAT_143787f78[];
struct Audio{void FUN_141aca390(unsigned);};Audio* FUN_141ac9a70();extern unsigned DAT_143787e48;
struct Singleton{void** vtable;unsigned long long unk08;unsigned capacity,unk14;unsigned long long local18,local20;BSTArrayBase base;};extern Singleton DAT_145a6bb00;extern Singleton* DAT_1459da110;extern void* DAT_142d33eb8[];void FUN_141b10d00(BSTArrayBase*);
void FUN_1404bf030();void FUN_140d3e560(void*);void FUN_1404bd910(void*,bool);extern char DAT_143787f90[],DAT_143787f88[];
void FUN_141c91bd0(const char*,void(*)());
extern char DAT_143787d68[];void FUN_140c8f400();
extern char DAT_143787d80[];void FUN_140c8f420();
extern char DAT_143788070[];void FUN_140c91960();
extern char DAT_143788088[];void FUN_140c91980();
extern char DAT_1437880a0[];void FUN_140c919c0();
extern char DAT_1437880b8[];void FUN_140c919f0();
extern char DAT_143788130[];void FUN_140c91fe0();
extern char DAT_143788148[];void FUN_140c92000();
struct Settings{void FUN_140c9c530();};extern Settings DAT_145a6b420,DAT_145a6b5c0,DAT_145a6b900,DAT_145a6b760;
// src: PC_PDB_2019 0x140c8be90
void FUN_140c8be90(Events* events){DAT_145a6b098=events;Tag tag(0x2f);events->FUN_140c2ed60(DAT_143787f78);FUN_141ac9a70()->FUN_141aca390(DAT_143787e48);if(!DAT_1459da110){DAT_1459da110=&DAT_145a6bb00;DAT_145a6bb00.capacity=0x80000000;DAT_145a6bb00.vtable=DAT_142d33eb8;FUN_141b10d00(&DAT_145a6bb00.base);DAT_1459da110=&DAT_145a6bb00;}FUN_1404bf030();FUN_140d3e560(DAT_143787f90);FUN_1404bd910(DAT_143787f88,true);
FUN_141c91bd0(DAT_143787d68,FUN_140c8f400);
FUN_141c91bd0(DAT_143787d80,FUN_140c8f420);
FUN_141c91bd0(DAT_143788070,FUN_140c91960);
FUN_141c91bd0(DAT_143788088,FUN_140c91980);
FUN_141c91bd0(DAT_1437880a0,FUN_140c919c0);
FUN_141c91bd0(DAT_1437880b8,FUN_140c919f0);
FUN_141c91bd0(DAT_143788130,FUN_140c91fe0);
FUN_141c91bd0(DAT_143788148,FUN_140c92000);
DAT_145a6b420.FUN_140c9c530();DAT_145a6b5c0.FUN_140c9c530();DAT_145a6b900.FUN_140c9c530();DAT_145a6b760.FUN_140c9c530();}
}   // namespace f4m_140c8be90

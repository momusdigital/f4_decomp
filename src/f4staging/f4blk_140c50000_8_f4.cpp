// src/f4staging/f4blk_140c50000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140c58050
namespace f4m_140c58050 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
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

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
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
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
};

class ActiveEffect;

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void InvalidateCommandedActorEffect(ActiveEffect* apEffect);   // name: public modding-community fact (slot 5)
};

class Actor : public TESObjectREFR, public MagicTarget
{
};

class BGSDynamicPersistenceManager
{
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apForm, bool abFlag);   // parameter names are guesses
};

extern BGSDynamicPersistenceManager* DAT_1458d0888;   // BGSDynamicPersistenceManager* pInstanceS

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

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
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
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

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void ClearTargetImpl();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    BSPointerHandle<Actor> hCaster;   // +0x38 (name is a guess: the caster handle)
    uint32_t uiUnknown3C;   // meaning unknown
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

class CommandEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();

    BSPointerHandle<Actor> hCommandedActor;   // +0x98
};

// src: PC_PDB_2019 0x140c58050
void CommandEffect::ClearTargetImpl()
{
    NiPointer<Actor> spcommanded;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCommandedActor, spcommanded);
    NiPointer<Actor> spcaster;
    // The game passes a copy of the caster handle.
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hCaster), spcaster);
    if (spcaster)
        spcaster->InvalidateCommandedActorEffect(this);
    if (spcommanded && spcommanded != spcaster)
    {
        BGSDynamicPersistenceManager* pManager = DAT_1458d0888;
        pManager->DemoteReference(spcommanded, TESForm::GetFormByNumericID(0x294), false);
    }
    ActiveEffect::ClearTargetImpl();
}
}   // namespace f4m_140c58050

// @f4 0x140c58200
namespace f4m_140c58200 {
class HandleManager;
class ExtraDataList;
class TESObjectCELL;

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

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t pSinksData;                         // 60
    uint64_t uiSinksCapacity;                         // 68
    uint64_t uiSinksSize;                         // 70
    uint64_t pPendingRegisterData;                         // 78
    uint64_t uiPendingRegisterCapacity;                         // 80
    uint64_t uiPendingRegisterSize;                         // 88
    uint64_t pPendingUnregisterData;                         // 90
    uint64_t uiPendingUnregisterCapacity;                         // 98
    uint64_t uiPendingUnregisterSize;                         // a0
    uint64_t uiEventSourceLock;                         // a8
    uint64_t uiNotifying;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t uiRotationXY;                         // c0
    uint64_t uiRotationZW;                         // c8
    uint64_t uiPositionXY;                         // d0
    uint64_t uiPositionZW;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t pBaseObject;                         // e0
    uint64_t pInventoryList;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pLayer;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    ExtraDataList* spExtraList;             // 100
    uint64_t uiReferenceFlags;                        // 108

};

// src: PC_PDB_2019 (ACTOR_LIFE_STATE)
// src: modding-community layout (the values; only the ones named here are used)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7
};

// src: RTTI (MagicTarget: Actor base sub-object at 110, 0x18 bytes)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t pPostUpdateDispelList;                         // 08
    uint64_t uiMagicTargetFlags;                         // 10
};

// src: RTTI (ActorState: Actor base sub-object at 128, 0x10 bytes)
// src: modding-community layout (move mode in bits 0 to 13, fly state in 14 to 16, life state in 17 to 20)
class ActorState
{
public:
    virtual ~ActorState();

    // src: reasoned name (the life state bits read as the enumeration)
    ACTOR_LIFE_STATE GetLifeState() const { return (ACTOR_LIFE_STATE)uiLifeState; }

    uint32_t uiMoveMode : 14;               // 08
    uint32_t uiFlyState : 3;
    uint32_t uiLifeState : 4;
    uint32_t uiKnockState : 4;
    uint32_t uiMeleeAttackState : 3;
    uint32_t uiMoreStateBits : 4;
    uint32_t uiStateFlags2;                 // 0c
};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class ActiveEffect;

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140e14fa0
    void UpdateCommandedActor(Actor* apCommander, ActiveEffect* apEffect);
};
// src: PC_PDB_2019 (NiPointer<Hazard>)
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

    // Takes a reference on the new object before the old one is let go.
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

// src: reasoned name (one entry of the handle table of BSPointerHandleManager<BSUntypedPointerHandle<21,5> >)
// src: modding-community layout (the handle bits at 0, the object at 8)
class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;              // 00  index in bits 0 to 20, age in bits 21 to 25, bit 26 set while in use
    BSHandleRefObject* m_pObject;   // 08
};

// The handle table: one entry per handle index.
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Hazard,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140c5f0e0
    // Looks the object up by handle; a stale handle is cleared. The pointer comes back holding one reference.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The entry must be in use, of the same age, and its object must still carry this index.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }

    // src: PC_PDB_2019 0x14000ac90 (the TESObjectREFR instance)
    // Looks the object up by handle; the handle is left alone. The pointer comes back holding one reference.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The entry must be in use, of the same age, and its object must still carry this index.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};
class MagicItem;
class EffectItem;
class MagicTarget;
class TESBoundObject;

// src: RTTI (ActiveEffect; the count of its BSIntrusiveRefCounted base sits behind the virtual table pointer)
// src: modding-community layout (the members)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    // src: reasoned name (the handle of the caster, by value)
    BSPointerHandle<Actor> GetCasterHandle() const { return caster; }

    // src: PC_PDB_2019 0x140c4ede0
    void Dispel(bool abForce);

    uint32_t uiRefCount;                // 08
    // src: modding-community layout (the hit effect controller sub-object, 10 to 30)
    void* pHitEffectControllerVtable;   // 10
    void* pHitEffectTarget;             // 18
    void* pHitEffectNode;               // 20
    uint64_t uiHitEffectFlags;          // 28
    uint64_t persistentSound;           // 30  sound handle
    BSPointerHandle<Actor> caster;      // 38
    void* sourceNode;                   // 40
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

// src: PC_PDB_2019 (CommandEffect: ActiveEffect at 0, the commanded actor's handle at 98, 0xa0 bytes)
class CommandEffect : public ActiveEffect
{
public:
    virtual void Update(float);

    BSPointerHandle<Actor> hCommandedActor; // 98
};

// src: PC_PDB_2019 0x140c58200
void CommandEffect::Update(float)
{
    NiPointer<Actor> spcommanded;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCommandedActor, spcommanded);
    NiPointer<Actor> spcaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(GetCasterHandle(), spcaster);
    if (spcommanded && spcaster) {
        if (spcommanded->IsDead(false) || spcommanded->GetLifeState() == ACTOR_LIFE_STATE_DYING)
            Dispel(false);
        else if (spcommanded != spcaster)
            spcommanded->UpdateCommandedActor(spcaster, this);
    } else if (!spcaster) {
        Dispel(false);
    }
}
}   // namespace f4m_140c58200

// @f4 0x140c584b0
namespace f4m_140c584b0 {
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

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;
class TESForm;
class TESObjectREFR;
class ActiveEffect;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer, both overloads)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor::InitCommandedActor)
class Actor : public TESObjectREFR
{
public:
    void InitCommandedActor(Actor* apCommander, ActiveEffect* apEffect) throw();
};

// src: PC_PDB_2019 (TESForm::GetFormByNumericID)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID) throw();
};

// src: PC_PDB_2019 (BGSDynamicPersistenceManager::PromoteReference)
class BGSDynamicPersistenceManager
{
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner) throw();
};

extern BGSDynamicPersistenceManager* DAT_1458d0888;   // BGSDynamicPersistenceManager::pInstanceS

// src: PC_PDB_2019 (ActiveEffect: the caster's handle at 0x38)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    BSPointerHandle<Actor> GetCasterHandle() const { return hCaster; }

    char cEffectData[0x38 - 8];
    BSPointerHandle<Actor> hCaster;          // 0x38
};

// src: PC_PDB_2019 (CommandEffect, 160 bytes: hCommandedActor at 0x98)
class CommandEffect : public ActiveEffect
{
protected:
    virtual void Start();

public:
    char cCommandData[0x98 - 0x40];
    BSPointerHandle<Actor> hCommandedActor;  // 0x98
};

// Puts the commanded actor under the caster's command and keeps it persistent.
// src: PC_PDB_2019 0x140c584b0
void CommandEffect::Start()
{
    NiPointer<Actor> spcommanded;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCommandedActor, spcommanded);
    NiPointer<Actor> spcaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(GetCasterHandle(), spcaster);
    if (spcommanded && spcaster && spcommanded != spcaster)
    {
        spcommanded->InitCommandedActor(spcaster, this);
        BGSDynamicPersistenceManager* pManager = DAT_1458d0888;
        pManager->PromoteReference(spcommanded, TESForm::GetFormByNumericID(0x294));
    }
}
}   // namespace f4m_140c584b0

// @f4 0x140c58590
namespace f4m_140c58590 {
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

class ActiveEffect;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::CleanupCommandedActor)
    void CleanupCommandedActor(ActiveEffect* apEffect);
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
class TESBoundObject;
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


// An effect that makes the target follow the caster's commands.  src: PC_PDB_2019 CommandEffect
class CommandEffect : public ActiveEffect {
protected:
    virtual void Finish();

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCommandedActor;
};

// Releases the commanded actor unless it is the caster itself.
// src: PC_PDB_2019 0x140c58590
void CommandEffect::Finish()
{
    NiPointer<Actor> spcommanded;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCommandedActor, spcommanded);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcaster(hCaster);
    if (spcommanded && spcommanded != spcaster) {
        spcommanded->CleanupCommandedActor(this);
    }
}
}   // namespace f4m_140c58590

// @f4 0x140c58b80
namespace f4m_140c58b80 {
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

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

class Actor;

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::GetLevel)
    unsigned short GetLevel() const;
    // src: f4decomp_symbols.json (Actor::GetCommandingActor)
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
};


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// Something spells can be cast at.  src: PC_PDB_2019 MagicTarget
class MagicTarget {
public:
    // src: f4decomp_symbols.json (MagicTarget::GetTargetAsActor)
    Actor* GetTargetAsActor();
};

class EffectSetting;
class MagicItem;

// src: PC_PDB_2019 ActiveEffectFactory
namespace ActiveEffectFactory {

// src: PC_PDB_2019 ActiveEffectFactory::CheckTargetArgs
struct CheckTargetArgs {
    // src: PC_PDB_2019 ActiveEffectFactory::CheckTargetArgs::FailReason
    enum FailReason {
    };

    MagicTarget* pTarget;
    Actor* pCaster;
    float fMagnitude;
    EffectSetting* pEffectSetting;
    MagicItem* pSpell;
    bool bDualCast;
    FailReason eFailReason;
};

// src: f4decomp_symbols.json (ActiveEffectFactory::CheckTargetLevelMagnitude)
bool CheckTargetLevelMagnitude(int aiLevel, CheckTargetArgs& arArgs);

}

namespace {

// A command-summoned effect only takes a target that someone other than the caster commands.
// src: PC_PDB_2019 0x140c58b80
bool CheckCommandSummonedTarget(ActiveEffectFactory::CheckTargetArgs& arArgs)
{
    if (arArgs.pTarget) {
        Actor* pActor = arArgs.pTarget->GetTargetAsActor();
        if (pActor && ActiveEffectFactory::CheckTargetLevelMagnitude(pActor->GetLevel(), arArgs)) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcommander(pActor->GetCommandingActor());
            return spcommander && spcommander != arArgs.pCaster;
        }
    }
    return false;
}

}
}   // namespace f4m_140c58b80

// Functions of game/magic/MagicUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "types/TESObjectCELL.h"

// @f4 0x140c73b00  game/magic/MagicUtilities.cpp:241
namespace ns_MagicUtilities_CanBeReanimated {

namespace BGSBodyPartDefs
{
    // src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
    // src: modding-community layout (the order of the limbs; only the ones tested here are listed)
    enum LIMB_ENUM
    {
        LIMB_TORSO = 0,
        LIMB_HEAD1 = 1,
        LIMB_LEFTLEG1 = 10,
        LIMB_RIGHTLEG1 = 13
    };
}

class ExtraDataList;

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
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    ExtraDataList* spExtraList;             // 100
    uint64_t unk108;                        // 108

    // src: PC_PDB_2019 0x1404099d0
    bool GetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008db30
    BSPointerHandle<TESObjectREFR> GetAshPileRef();
};

// src: PC_PDB_2019 (ACTOR_LIFE_STATE)
// src: modding-community layout (the values; only the ones named here are used)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7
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
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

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

// src: PC_PDB_2019 (MagicUtilities)
namespace MagicUtilities
{
    bool CanBeReanimated(Actor& arActor);
}

// src: PC_PDB_2019 0x140c73b00
bool MagicUtilities::CanBeReanimated(Actor& arActor)
{
    // The ash pile the actor left behind, if any.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor handed straight to the lookup compiles to different code.
    BSScopedHandleRef<TESObjectREFR> spashpileref(LookupRefByHandle(arActor.spExtraList->GetAshPileRef()));

    // Only a dead body that is not merely downed and still has its head and both legs can be raised again,
    // and only when it has not been turned to ash.
    if (arActor.IsDead(false) && arActor.GetLifeState() != ACTOR_LIFE_STATE_ESSENTIAL_DOWN
        && !arActor.GetDismembered(BGSBodyPartDefs::LIMB_HEAD1)
        && !arActor.GetDismembered(BGSBodyPartDefs::LIMB_LEFTLEG1)
        && !arActor.GetDismembered(BGSBodyPartDefs::LIMB_RIGHTLEG1)) {
        // Q14: the ash pile test returns true on its own path; return !spashpileref; compiles to a set on the
        // comparison instead of the separate true block.
        if (!spashpileref)
            return true;
    }
    return false;
}
}   // namespace ns_MagicUtilities_CanBeReanimated

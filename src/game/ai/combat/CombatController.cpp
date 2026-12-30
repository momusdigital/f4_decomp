// Functions of game/ai/combat/CombatController in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSTSmallArrayHeapAllocator_48.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ChainTarget.h"
#include "shared/CombatPathController.h"
#include "shared/CountedList.h"
#include "shared/CountedRefHolder.h"
#include "shared/CountedRefObject.h"
#include "shared/EntryManager.h"
#include "shared/FactoryMapEntry.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/IBSTCreator.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PointerList.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefBase.h"
#include "shared/ReferenceHandle.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/IAIWorldLocation.h"
#include "NiPointer.h"
#include "shared/CombatViewController.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "shared/HandleManager.h"
#include "shared/RefCounted.h"
#include "shared/FixedString.h"
#include "shared/BSTArrayConstIterator.h"
#include "BSScrapArray.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/ActorStance.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSTSingletonImplicit.h"
#include "fields/CombatArea.h"
#include "types/CombatDelegateBase.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/TESCombatStyle.h"
#include "types/CombatEventSource.h"
#include "types/BSNavmeshInfo.h"
#include "types/StaticAvoidNode.h"
#include "AIProcess.h"
#include "types/LOADED_REF_DATA.h"
#include "types/CombatManager.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/MovementMessage.h"
#include "types/TESObjectCELL.h"
#include "types/BGSWorldLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatController.h"
#include "types/BSPathingNode.h"
#include "types/CombatPathStateChangeEvent.h"
#include "enums/BSContainer.h"
#include "types/CombatObjectBase.h"

// @f4 0x14089c520  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatController_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14089c540  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatController_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatController_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14089c580  bsmain/BSQueuedResourceCollection.h:216
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatController_lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatController_lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x14089c590  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatController_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatController_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatController_lambda_3917b636_operator_call

// @f4 0x14089c5e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatController_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatController_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatController_lambda_4b841932_operator_call

// @f4 0x14089d230  game/ai/combat/CombatController.cpp:221
namespace ns_CombatController_CheckShouldUpdate {

enum PROCESS_TYPE { PROCESS_HIGH };

struct EquippedObject {
    char equippedData[0x28];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual const EquippedObject* unresolved_vfunc_92() const;
    char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void Release() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
    BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xf0 - 0x30];
    LOADED_REF_DATA *pLoadedData;
    char referenceTail[0x110 - 0xf8];
};


class ActorState {
public:
    virtual ~ActorState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual int unresolved_vfunc_36() const;
    char actorStateData[0x8];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    char actorPad0[0x2d0 - 0x138];
    unsigned uFlags;
    char actorPad1[0x300 - 0x2d4];
    AIProcess *pCurrentProcess;
    char actorPad2[0x440 - 0x308];
    unsigned uiMoreFlags;
    bool HasFlag(unsigned bit) const { return (uFlags >> bit) & 1; }
    bool HasMoreFlag(unsigned bit) const { return (uiMoreFlags >> bit) & 1; }
    bool IsKnockedOut() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    ~ActorRef() {}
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
    char combatEventSource[0x68];
    unsigned hAttacker, hTarget;
    char controllerState[0x178 - 0x70];
    Actor *spCachedAttacker, *spCachedTarget;
    bool bFirstUpdate, bStopCombat, bStoppingCombat, bPaused, bInactive;
    bool CheckShouldUpdate();
    ActorSource Attacker() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
};

extern bool CombatController_bProcessCombat;
extern PROCESS_TYPE Actor_GetProcessLevel(const Actor *self);

// src: PC_PDB_2019 0x14089d230
bool CombatController::CheckShouldUpdate() {
    bool result = true;
    ActorRef spattacker(Attacker());
    Actor *attacker = spattacker.actor;
    Actor *pheld = spattacker.held.ptr;
    if (CombatController_bProcessCombat && !bStoppingCombat && !bInactive && attacker->HasFlag(1) &&
        (attacker->pLoadedData || Actor_GetProcessLevel(attacker)) &&
        (!static_cast<ActorState *>(attacker)->unresolved_vfunc_36() || attacker->pCurrentProcess->IsInCombatFurniture()) &&
        !attacker->IsKnockedOut() && !attacker->HasFlag(31) &&
        !attacker->pCurrentProcess->DoesFadeProhibitAction()) {
        if (attacker->HasMoreFlag(3)) {
            if (attacker->unresolved_vfunc_92() && !attacker->unresolved_vfunc_92()->HasFlag(2))
                result = false;
        }
    } else {
        result = false;
    }
    if (pheld)
        pheld->Release();
    return result;
}
}   // namespace ns_CombatController_CheckShouldUpdate

// @f4 0x14089db20  game/ai/combat/CombatController.cpp:410
namespace ns_CombatController_Disarmed {
class ForwardTarget;

void* CombatState_Disarmed(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x48.
struct CombatController {
    char unk00[0x48];
    ForwardTarget* pCombatState;  // 48
    void* Disarmed();
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* CombatController::Disarmed()
{
    return CombatState_Disarmed(pCombatState);
}
}   // namespace ns_CombatController_Disarmed

// @f4 0x14089db30  game/ai/combat/CombatController.cpp:420
namespace ns_CombatController_FiredProjectile {
class Projectile;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;

template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    void release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const ActorHandle&, NiPointer<T>&);
};

struct AttackerRef
{
    Actor* cached;
    ActorHandle handle;

    __forceinline Actor* get() const
    {
        // Q14: Keep the borrowed result beside the smart pointer across the release.
        struct Lookup
        {
            NiPointer<Actor> actor;
            Actor* result;
        } lookup;
        if (!handle.iBits)
            return cached;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, lookup.actor);
        Actor* actor = lookup.actor.m_pObject;
        lookup.result = actor;
        if (actor)
        {
            lookup.actor.release();
            actor = lookup.result;
        }
        return actor;
    }
};

class CombatState
{
public:
    void FiredProjectile(class Projectile*);
};

class CombatAimController
{
public:
    uint8_t unknown00[0x30];
    unsigned int uiOwnerID;
    unsigned int Flags_Flags;

    static unsigned MakeID(const TESForm* form, unsigned source)
    {
        // Q14: Merge the low 24 form ID bits without masking the incoming source.
        union SourceID
        {
            unsigned bits;
            struct
            {
                unsigned slot : 8;
                unsigned formID : 24;
            } parts;
        } id = {source};
        id.parts.formID |= form->GetFormID();
        return id.bits;
    }

    bool HasFlag(unsigned bit) const { return (Flags_Flags >> bit) & 1; }
    bool MissingFlag(unsigned bit) const { return (~(Flags_Flags >> bit)) & 1; }
};

// src: PC_PDB_2019 0x14089db30 (Projectile layout)
class MagicItem : public TESForm {};
class TESObjectWEAP : public TESForm {};
template<class T> class BGSObjectInstanceT
{
public:
    T* pForm;
    uint8_t unknown08[8];
};

class Projectile
{
public:
    uint8_t unknown000[0x1c8];
    MagicItem* pSpell;
    unsigned int eCastingSource;
    uint8_t unknown1d4[0x64];
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    uint8_t unknown248[8];
    unsigned int EquipIndex;
    uint8_t unknown254[0x1c];
};

class CombatProjectileFiredEvent
{
public:
    CombatProjectileFiredEvent(Actor* actor, Projectile* projectile)
        : pAttacker(actor), pProjectile(projectile) {}

    Actor* pAttacker;
    Projectile* pProjectile;
};

class CombatEventSource
{
protected:
    uint8_t unknown00[0x40];
    template<class T> bool NotifyInternal(const T& event);
};

// src: PC_PDB_2019 0x14089db30 (CombatController layout)
class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    uint8_t unknown050[0x18];
    ActorHandle hAttacker;
    uint8_t unknown06c[0x2c];
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    uint8_t unknown0b0[0xc8];
    NiPointer<Actor> spCachedAttacker;
    uint8_t unknown180[0x10];

    AttackerRef GetAttacker() const
    {
        ActorHandle handle = hAttacker;
        Actor* cached = spCachedAttacker.m_pObject;
        AttackerRef ref;
        ref.cached = cached;
        const ActorHandle& chosen = cached ? BSUntypedPointerHandle_21_5_hNull : handle;
        ref.handle.iBits = chosen.iBits;
        return ref;
    }

    CombatAimController* ControllerAt(size_t index) const
    {
        return static_cast<CombatAimController**>(AimControllerArray.data)[index];
    }

    __forceinline unsigned FindController(unsigned id) const
    {
        unsigned found = ~0u;
        // Q14: Signed indexing with the array's unsigned bound.
        for (int i = 0; static_cast<unsigned>(i) < AimControllerArray.size && found == ~0u; ++i)
        {
            CombatAimController* controller = ControllerAt(i);
            if (controller->uiOwnerID == id && controller->MissingFlag(1) && controller->HasFlag(0)
                && !controller->HasFlag(14) && !controller->HasFlag(4))
                found = i;
        }
        return found;
    }

    void FiredProjectile(Projectile* apProjectile);
};

// src: PC_PDB_2019 0x14089db30
void CombatController::FiredProjectile(Projectile* apProjectile)
{
    pCombatState->FiredProjectile(apProjectile);
    NotifyInternal<const CombatProjectileFiredEvent>(CombatProjectileFiredEvent(GetAttacker().get(), apProjectile));

    unsigned id = ~0u;
    if (apProjectile->WeaponSource.pForm)
        id = CombatAimController::MakeID(apProjectile->WeaponSource.pForm, apProjectile->EquipIndex);
    else if (apProjectile->pSpell)
        id = CombatAimController::MakeID(apProjectile->pSpell, apProjectile->eCastingSource);

    unsigned index = id < ~0u ? FindController(id) : ~0u;
    if (index < AimControllerArray.size)
    {
        // Q14: Query the flag through the array before updating the selected controller.
        CombatAimController* controller = ControllerAt(index);
        if (!ControllerAt(index)->HasFlag(10))
            controller->Flags_Flags &= ~0x40u;
    }
}
}   // namespace ns_CombatController_FiredProjectile

// @f4 0x14089dcd0  game/ai/combat/CombatController.cpp:445
namespace ns_CombatController_PerformedMeleeAttack {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};


class Actor
{
public:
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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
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
        , hObject(arHandle)
    {}

    operator T*() const
    {
        struct Holder
        {
            NiPointer<T> spObject;
            T* pObject;
        } h;
        if (hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, h.spObject);
            T* p = h.spObject.m_pObject;
            h.pObject = p;
            if (p)
            {
                p->refObj.DecRefCount();
                p = h.pObject;
            }
            return p;
        }
        return pObject;
    }
};

class CombatMeleeAttackEvent
{
public:
    CombatMeleeAttackEvent(Actor* apAttacker, Actor* apTarget)
        : pAttacker(apAttacker)
        , pTarget(apTarget)
    {}

    Actor* pAttacker;
    Actor* pTarget;
};

class CombatEventSource
{
protected:
    template <class T>
    bool NotifyInternal(T& arEvent);

    Block64 blk00;
};

void CombatState_PerformedMeleeAttack(CombatState* apState);

class CombatController : public CombatEventSource
{
public:
    void PerformedMeleeAttack(Actor* apTarget);

    unsigned long long unk40;
    CombatState* pCombatState;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    ActorHandle hAttacker;
    unsigned int hTarget_iBits;
    Block64 blk70;
    Block64 blkb0;
    Block64 blkf0;
    Block64 blk130;
    unsigned long long unk170;
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        ActorHandle h = GetAttackerHandle(); return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, spCachedAttacker.m_pObject ? BSUntypedPointerHandle_21_5_hNull : h);
    }
};

// src: PC_PDB_2019 0x14089dcd0
void CombatController::PerformedMeleeAttack(Actor* apTarget)
{
    CombatState_PerformedMeleeAttack(pCombatState);
    const CombatMeleeAttackEvent event(GetAttacker(), apTarget);
    NotifyInternal<const CombatMeleeAttackEvent>(event);
}
}   // namespace ns_CombatController_PerformedMeleeAttack

// @f4 0x14089dd90  game/ai/combat/CombatController.cpp:456
namespace ns_CombatController_DamagedByAttacker {
class ForwardTarget;

void* CombatState_DamagedByAttacker(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x48.
struct CombatController {
    char unk00[0x48];
    ForwardTarget* pCombatState;  // 48
    void* DamagedByAttacker();
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* CombatController::DamagedByAttacker()
{
    return CombatState_DamagedByAttacker(pCombatState);
}
}   // namespace ns_CombatController_DamagedByAttacker

// @f4 0x14089dda0  game/ai/combat/CombatController.cpp:466
class ForwardedTarget;

// src: reasoned name. An object forwarding to the target it holds at +0x48.
struct ForwardingOwner48 {
    char unk00[0x48];
    ForwardedTarget* target;  // 48
};

void CombatState_ActivatedReference(ForwardedTarget* target, void* a, void* b, void* c, bool flag);  // the target's handler

// src: reasoned name (a forwarder). Hands all arguments to the held target's handler.
void CombatController_ActivatedReference(ForwardingOwner48* owner, void* a, void* b, void* c, bool flag)
{
    CombatState_ActivatedReference(owner->target, a, b, c, flag);
}

// @f4 0x14089ddc0  game/ai/combat/CombatController.cpp:472
namespace ns_CombatController_TargetChanged {
class RefreshedChild;
class CombatState;

// src: reasoned name. A child object refreshed in turn.
class RefreshedChild {
public:
    void CombatAimController_TargetChanged();
};

// src: reasoned name. The part at +0x48 that is reset first.
class CombatState {
public:
    void CombatState_TargetChanged();
};

// src: reasoned name. A state block whose float at +0x1ac is cleared to -1.
struct CombatInventory {
    char unk000[0x1ac];
    float value;  // 1ac
};

// A BSTArray of child pointers.
struct ChildArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An owner with a linked part at +0x48, a state block at +0x50 and children at +0x98.
class CombatController {
public:
    void CombatController_UpdateAimLocation();  // finishes the refresh
    void CombatController_TargetChanged();

    char unk00[0x48];
    CombatState* part;   // 48
    CombatInventory* pCombatInventory;   // 50
    char unk58[0x98 - 0x58];
    ChildArray children;  // 98
};

// Resets the part and the state value, refreshes every child, then finishes.
void CombatController::CombatController_TargetChanged()
{
    part->CombatState_TargetChanged();
    pCombatInventory->value = -1.0f;
    RefreshedChild** it = children.size == 0 ? 0 : static_cast<RefreshedChild**>(children.data);
    RefreshedChild** end = children.size == 0 ? 0 : static_cast<RefreshedChild**>(children.data) + children.size;
    for (; it != end; ++it) {
        (*it)->CombatAimController_TargetChanged();
    }
    CombatController_UpdateAimLocation();
}
}   // namespace ns_CombatController_TargetChanged

// @f4 0x14089de40  game/ai/combat/CombatController.cpp:491
namespace ns_CombatController_AddTarget {
// src: PC_PDB_2019 0x14089de40


class Actor {
public:
    virtual void vf000() = 0; virtual void GetFormComponentType() = 0; virtual void InitializeDataComponent() = 0; virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0; virtual void vf005() = 0; virtual void vf006() = 0; virtual void InitializeData() = 0;
    virtual void ClearData() = 0; virtual void Load() = 0; virtual void LoadPartial() = 0; virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0; virtual void AddChange() = 0; virtual void RemoveChange() = 0; virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0; virtual void SaveGame() = 0; virtual void LoadGame() = 0; virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0; virtual void Revert() = 0; virtual void InitItemImpl() = 0; virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0; virtual void GetSavedFormType() = 0; virtual void GetFormDetailedString() = 0; virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0; virtual void GetPlayable() = 0; virtual void IsHeadingMarker() = 0; virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0; virtual void QHasCurrents() = 0; virtual void GetObstacle() = 0; virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0; virtual void GetMustUpdate() = 0; virtual void SetOnLocalMap() = 0; virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0; virtual void SetAltered() = 0; virtual void SaveObjectBound() = 0; virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0; virtual void LoadPreviewTransform() = 0; virtual void IsBoundObject() = 0; virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0; virtual void IsWater() = 0; virtual void vf050() = 0; virtual void vf051() = 0;
    virtual void GetRefCount() = 0; virtual void GetTextForParsedSubTag() = 0; virtual void Copy() = 0; virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0; virtual void GetFormEditorIDLength() = 0; virtual void GetFormEditorID() = 0; virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0; virtual void IsParentFormTree() = 0; virtual void IsFormTypeChild() = 0; virtual void LoopingActivate() = 0;
    virtual void Activate() = 0; virtual void SetFormID() = 0; virtual void GetObjectTypeName() = 0; virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0; virtual void GetPreviewTransform() = 0; virtual void GetSoundTagComponent() = 0; virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0; virtual void GetDesirability() = 0; virtual void Predestroy() = 0; virtual void PreModelLoaderQueueing() = 0;
    virtual void vf076() = 0; virtual void vf077() = 0; virtual void IsTalking() = 0; virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0; virtual void UpdateSoundCallBack() = 0; virtual void SetDialoguewithPlayer() = 0; virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0; virtual void GetFullLODRef() = 0; virtual void SetFullLODRef() = 0; virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0; virtual void GetAllowPromoteToPersistent() = 0; virtual void DoesFloat() = 0; virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0; virtual void SetCurrentScene() = 0; virtual void UpdateInDialogue() = 0; virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0; virtual void StopCurrentDialogue() = 0; virtual void FadeCurrentDialogue() = 0; virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0; virtual void SetActorCause() = 0; virtual void GetActorCause() = 0; virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0; virtual void GetStartingAngle() = 0; virtual void GetStartingLocation() = 0; virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0; virtual void RemoveItem() = 0; virtual void AddWornOutfitImpl() = 0; virtual void AddWornItem() = 0;
    virtual void vf112() = 0; virtual void vf113() = 0; virtual void SetEquipStateLocked() = 0; virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0; virtual void RemoveAllObjectsWorn() = 0; virtual void PostRemoveWornObject() = 0; virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0; virtual void AdjustItemWeight() = 0; virtual void AddObjecttoContainer() = 0; virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0; virtual void GetMagicTarget() = 0; virtual void IsChild() = 0; virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0; virtual void GetFaceNodeSkinned() = 0; virtual void GetFaceNode() = 0; virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0; virtual void InitHavok() = 0; virtual void Load3D() = 0; virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0; virtual void ShouldBackgroundClone() = 0; virtual void IsReadyForAttach() = 0; virtual void vf139() = 0;
    virtual void vf140() = 0; virtual void GetFullyLoaded3D() = 0; virtual void Is3rdPersonVisible() = 0; virtual void PopulateGraphProjectsToLoad() = 0;
    virtual void GetTESModel() = 0; virtual void GetVisualsRace() = 0; virtual void GetPhysicsTransform() = 0; virtual void GetBoundMin() = 0;
    virtual void GetBoundMax() = 0; virtual void GetBehaviorRootNameOverrides() = 0; virtual void GetBehaviorRootNameReplacement() = 0; virtual void GetBehaviorRootData() = 0;
    virtual void OnHeadInitialized() = 0; virtual void InitNonNPCAnimation() = 0; virtual void CheckAndFixSkinAndBoneOrder() = 0; virtual void ModifyAnimationUpdateData() = 0;
    virtual void ShouldSaveAnimationOnUnloading() = 0; virtual void ShouldSaveAnimationOnSaving() = 0; virtual void ShouldPerformRevert() = 0; virtual void UpdateAnimation() = 0;
    virtual void CollectPickNodes() = 0; virtual void vf161() = 0; virtual void vf162() = 0; virtual void GetCurrentBiped() = 0;
    virtual void SetBiped() = 0; virtual void AttachWeapon() = 0; virtual void RemoveWeapon() = 0; virtual void CreateInventoryList() = 0;
    virtual void DestroyInventoryList() = 0; virtual void SetRunsInLow() = 0; virtual void SetObjectReference() = 0; virtual void MoveHavok() = 0;
    virtual void GetLinearVelocity() = 0; virtual void ApplyMovementDelta() = 0; virtual void SetActionComplete() = 0; virtual void SetMovementComplete() = 0;
    virtual void Disable() = 0; virtual void ResetInventory() = 0; virtual void GetCurrent3D() = 0; virtual void vf179() = 0;
    virtual void vf180() = 0; virtual void vf181() = 0; virtual void vf182() = 0; virtual void OnAddCellPerformQueueReference() = 0;
    virtual void DoMoveToHigh() = 0; virtual void TryMoveToMiddleLow() = 0; virtual void TryChangeSkyCellActorsProcessLevel() = 0; virtual void SetDisplayGeometry() = 0;
    virtual void TryUpdateActorLastSeenTime() = 0; virtual void SaveGameTest() = 0; virtual void GetSaveParentCell() = 0; virtual void SetParentCell() = 0;
    virtual void IsDead() = 0; virtual void ProcessInWater() = 0; virtual void ApplyCurrent() = 0; virtual void GetDecalGroup() = 0;
    virtual void InitDefaultWornImpl() = 0; virtual void HasKeywordHelper() = 0; virtual void PlayPickUpSound() = 0; virtual void GetHeading() = 0;
    virtual void SetAvoidanceDisabled() = 0; virtual void DrawWeaponMagicHands() = 0; virtual void SetPosition() = 0; virtual void KillDying() = 0;
    virtual void Resurrect() = 0; virtual void PutActorInChairBedQuick() = 0; virtual void PutActorOnMountQuick() = 0; virtual void Update() = 0;
    virtual void UpdateNoAI() = 0; virtual void UpdateMotionDrivenState() = 0; virtual void UpdateCharacterControllerSimulationSettings() = 0; virtual void PotentiallyFixRagdollState() = 0;
    virtual void UpdateNonRenderSafe() = 0; virtual void ShouldHandleEquipNow() = 0; virtual void SetCrimeGoldValue() = 0; virtual void ModCrimeGoldValue() = 0;
    virtual void RemoveCrimeGoldValue() = 0; virtual void GetCrimeGoldValue() = 0; virtual void GoToPrison() = 0; virtual void ServePrisonTime() = 0;
    virtual void PayFine() = 0; virtual void GetCurrentEyeLevel() = 0; virtual void SetInDialoguewithPlayer() = 0; virtual void GetCannibal() = 0;
    virtual void SetCannibal() = 0; virtual void GetVampireFeed() = 0; virtual void SetVampireFeed() = 0; virtual void InitiateVampireFeedPackage() = 0;
    virtual void InitiateCannibalPackage() = 0; virtual void GetEyeHeading() = 0; virtual void GetEyeAngles() = 0; virtual void GetEyeVector() = 0;
    virtual void SetRefraction() = 0; virtual void GetAcrobatics() = 0; virtual void Get3DUpdateFlag() = 0; virtual void DropObject() = 0;
    virtual void PickUpObject() = 0; virtual void AttachArrow() = 0; virtual void DetachArrow() = 0; virtual void ReloadWeapon() = 0;
    virtual void UseAmmo() = 0; virtual void CalculateCachedOwnerIsInCombatantFaction() = 0;
    virtual CombatGroup* GetCombatGroup() throw() = 0;

    uint8_t pad08[0x18];
    BSHandleRefObject kRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->kRefCount.DecRefCount();
        }
    }
    T* m_pObject;
};

struct ActorHandle {
    uint32_t uiHandle;
};

struct RawActorPtr {
    Actor* m_pObject;
};

struct AttackerPair {
    RawActorPtr kTemp;
    Actor* pActor;
};

struct CachedHandlePair {
    Actor* pCached;
    ActorHandle hHandle;
};

extern "C" {
extern Actor* pPlayer_2;
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, RawActorPtr& arPtr);
CombatGroup* CombatManager_SplitPlayerCombatGroup(CombatManager* apMgr, Actor* apAttacker);
bool CombatGroup_AddTarget(CombatGroup* apGroup, Actor* apTarget);
}

class CombatController {
public:
    void AddTarget(Actor* apTarget);

    uint8_t pad00[0x40];
    CombatGroup* pCombatGroup;
    uint8_t pad48[0x20];
    ActorHandle hAttacker;
    uint8_t pad6C[0x10C];
    NiPointer<Actor> spCachedAttacker;
};

// src: PC_PDB_2019 0x14089de40
void CombatController::AddTarget(Actor* apTarget) {
    if (!apTarget) {
        return;
    }

    Actor* pPlayer = pPlayer_2;
    if (apTarget == pPlayer) {
        if (pCombatGroup == pPlayer->GetCombatGroup()) {
            Actor* pCached = spCachedAttacker.m_pObject;
            ActorHandle hLocal = hAttacker;
            const ActorHandle& rHandle = pCached ? BSUntypedPointerHandle_21_5_hNull : hLocal;
            CachedHandlePair kIn;
            kIn.pCached = pCached;
            kIn.hHandle = rHandle;
            AttackerPair spattacker;
            Actor* pOwned = nullptr;
            spattacker.kTemp.m_pObject = nullptr;
            Actor* pAttacker = kIn.pCached;
            if (rHandle.uiHandle != 0) {
                BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kIn.hHandle, spattacker.kTemp);
                pOwned = spattacker.kTemp.m_pObject;
                pAttacker = pOwned;
            }
            spattacker.pActor = pAttacker;
            pCombatGroup = CombatManager_SplitPlayerCombatGroup(BSTSingletonSDMBase_pinstanceS_CombatManager, spattacker.pActor);
            if (pOwned) {
                pOwned->kRefCount.DecRefCount();
            }
        }
    }

    CombatGroup_AddTarget(pCombatGroup, apTarget);
}
}   // namespace ns_CombatController_AddTarget

// @f4 0x14089df30  game/ai/combat/CombatController.cpp:510
namespace ns_CombatController_RemoveTarget {
struct Part;
void CombatGroup_RemoveTarget_Actor(Part* part);

// An object with an optional part at +0x40.  src: reasoned name
struct CombatController {
    char unknown000[0x40];
    Part* pCombatGroup;

    void CombatController_RemoveTarget();
};

// Hands the part on when there is one.
void CombatController::CombatController_RemoveTarget()
{
    if (pCombatGroup)
        CombatGroup_RemoveTarget_Actor(pCombatGroup);
}
}   // namespace ns_CombatController_RemoveTarget

// @f4 0x14089df50  game/ai/combat/CombatController.cpp:520
namespace ns_CombatController_IsActoraCombatTarget {
struct Part;
bool CombatGroup_IsTarget(Part* part);

// An object with an optional part at +0x40.  src: reasoned name
struct CombatController {
    char unknown000[0x40];
    Part* pCombatGroup;

    bool CombatController_IsActoraCombatTarget();
};

// Hands the part on when there is one.
bool CombatController::CombatController_IsActoraCombatTarget()
{
    if (pCombatGroup)
        return CombatGroup_IsTarget(pCombatGroup);
    return false;
}
}   // namespace ns_CombatController_IsActoraCombatTarget

// @f4 0x14089e230  game/ai/combat/CombatController.cpp:1840
// src: reasoned name. The object tested: a flag at +0x6d.
struct TestedState230 {
    char unk00[0x6d];
    bool blocked;  // 6D
};

bool CombatState_IsHiding(TestedState230* state);  // the further test

// src: reasoned name. An object holding the state at +0x48.
struct StateOwner230 {
    char unk00[0x48];
    TestedState230* state;  // 48
};

// src: reasoned name. True when the state is not blocked and fails 0x14108e4b0.
bool CombatController_IsFighting(StateOwner230* owner)
{
    TestedState230* state = owner->state;
    if (!state->blocked && !CombatState_IsHiding(state)) {
        return true;
    }
    return false;
}

// @f4 0x14089e260  game/ai/combat/CombatController.cpp:1847
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x6d];
    bool flag;  // 6d
};

// src: reasoned name. Returns the flag at +0x6d of the object at +0x48.
bool CombatController_IsFleeing(void* const* holder)
{
    return reinterpret_cast<const Record*>(holder[9])->flag;
}

// @f4 0x14089e270  game/ai/combat/CombatController.cpp:1015
struct Counter {
    uint64_t unk00;
};

struct CounterOwner;

inline Counter* GetCounter(CounterOwner* owner) {
    return *reinterpret_cast<Counter**>(reinterpret_cast<char*>(owner) + 0x40);
}

inline uint32_t GetCount(Counter* counter) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(counter) + 0x98);
}

// True when the owner has a counter that is above zero.
bool CombatController_IsSearching(CounterOwner* owner) {
    Counter* counter = GetCounter(owner);
    bool result = false;
    if (counter) {
        result = GetCount(counter) > 0;
    }
    return result;
}

// @f4 0x14089e7d0  game/ai/combat/CombatController.cpp:851
namespace ns_CombatController_UpdateTarget {
class CombatController;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};


template <class T> class NiPointer {
public:
  T *object;
  void *pReserved;
  NiPointer() : object(0) {}
  operator T *() const { return object; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(ActorHandle &arHandle, NiPointer<T> &arOut);
};

class CombatTargetSelector : public NiRefObject {
public:
  virtual void FUN_vfunc2();
  virtual void FUN_vfunc3();
  virtual void FUN_vfunc4();
  virtual void Update();
  virtual ActorHandle &SelectTarget(ActorHandle &arHandle);
  CombatController *pController;
  ActorHandle hTarget;
  float fScore;
  unsigned uiFlags;
  bool IsEnabled() const { return (uiFlags & 1) != 0; }
  bool IsUnblocked() const { return (~(uiFlags >> 1) & 1) != 0; }
};

extern int SortTargetSelectors(const CombatTargetSelector *, const CombatTargetSelector *);

template <class T, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<T, Allocator> &, const Order &, unsigned, unsigned) throw();
template <class T, class Order, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator> &, const Order &, unsigned, unsigned) throw();


class CombatController : public CombatEventSource {
public:
  void UpdateTarget();
  bool CanChangeTarget() const;
  void SetTarget(Actor *apTarget);

  char padFields[0x2c];
  ActorHandle hTarget;
  char padMore[0x90];
  BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> TargetSelectorArray;
  char padSel[8];
  CombatTargetSelector *pActiveTargetSelector;
};

typedef int (*SelectorCompare)(const CombatTargetSelector *, const CombatTargetSelector *);

typedef BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> SelectorArray;

static inline void SortSelectors(SelectorArray &arArray, const SelectorCompare &arCompare) {
  if (arArray.size > 1) {
    unsigned uiHigh = arArray.size - 1;
    if (uiHigh) {
      unsigned uiPivot = ArrayPartitionRecursive(arArray, arCompare, 0, uiHigh);
      if (uiPivot)
        ArrayQuickSortRecursive(arArray, arCompare, 0, uiPivot - 1);
      if (uiPivot < arArray.size - 1)
        ArrayQuickSortRecursive(arArray, arCompare, uiPivot + 1, uiHigh);
    }
  }
}

// src: PC_PDB_2019 0x14089e7d0
void CombatController::UpdateTarget() {
  for (unsigned i = 0; i < TargetSelectorArray.size; ++i) {
    CombatTargetSelector *pSelector = TargetSelectorArray[i];
    if (pSelector->IsUnblocked())
      pSelector->Update();
  }
  SortSelectors(TargetSelectorArray, SortTargetSelectors);
  ActorHandle hNewTarget = BSUntypedPointerHandle_21_5_hNull;
  pActiveTargetSelector = 0;
  for (unsigned i = 0; i < TargetSelectorArray.size; ++i) {
    CombatTargetSelector *pSelector = TargetSelectorArray[i];
    if (pSelector->IsEnabled() && pSelector->IsUnblocked()) {
      ActorHandle hSelected;
      hNewTarget = pSelector->SelectTarget(hSelected);
      if (hNewTarget.value) {
        pActiveTargetSelector = TargetSelectorArray[i];
        break;
      }
    }
  }
  if (hNewTarget.value != hTarget.value && CanChangeTarget()) {
    ActorHandle hSmartTarget = hNewTarget;
    NiPointer<Actor> spTarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hSmartTarget, spTarget);
    Actor *pTarget = spTarget.object;
    SetTarget(pTarget);
    if (pTarget)
      pTarget->DecRefCount();
  }
}
}   // namespace ns_CombatController_UpdateTarget

// @f4 0x14089e960  game/ai/combat/CombatController.cpp:887
namespace ns_CombatController_AddTargetSelector {
class CombatTargetSelector;

struct SelectorArray
{
    BSTArrayHeapAllocator kAlloc;
    BSTArrayBase kBase;

    void push_back(CombatTargetSelector* apItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kAlloc);
        uint32_t uiIndex = kBase.AddUninitialized(kFunctor, kAlloc.capacity, sizeof(CombatTargetSelector*));
        if (uiIndex != 0xFFFFFFFF)
            new (&((CombatTargetSelector**)kAlloc.data)[uiIndex]) CombatTargetSelector*(apItem);
    }
};

class CombatController
{
public:
    void AddTargetSelector(CombatTargetSelector* apTargetSelector);

    char pad0[0x100];
    SelectorArray kTargetSelectors;
};

// src: PC_PDB_2019 0x14089e960
void CombatController::AddTargetSelector(CombatTargetSelector* apTargetSelector)
{
    kTargetSelectors.push_back(apTargetSelector);
}
}   // namespace ns_CombatController_AddTargetSelector

// @f4 0x14089e9d0  game/ai/combat/CombatController.cpp:894
namespace ns_CombatController_RemoveTargetSelector {
class CombatTargetSelector;
struct CombatController
{
    uint8_t unknown000[0x100];
    uint8_t unknown100[0x20];
    CombatTargetSelector* pActiveTargetSelector;
    void RemoveTargetSelector(void* element);
};

void RemoveFirstEqual_CombatTargetSelector(void* object, void** element);

void CombatController::RemoveTargetSelector(void* apTargetSelector)
{
    void* original = apTargetSelector;
    RemoveFirstEqual_CombatTargetSelector(&unknown100, &apTargetSelector);
    if (original == pActiveTargetSelector)
        pActiveTargetSelector = 0;
}
}   // namespace ns_CombatController_RemoveTargetSelector

// @f4 0x14089ea20  game/ai/combat/CombatController.cpp:903
namespace ns_CombatController_SetDefaultTargetSelector {
// A reference-counted object that frees itself.  src: reasoned name
struct CombatTargetSelector {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x118.  src: reasoned name
struct CombatController {
    char unknown000[0x118];
    CombatTargetSelector* spDefaultTargetSelector;

    void CombatController_SetDefaultTargetSelector(CombatTargetSelector* other);
};

// Takes a reference to the new object and releases the old one.
void CombatController::CombatController_SetDefaultTargetSelector(CombatTargetSelector* apTargetSelector)
{
    CombatTargetSelector* old = spDefaultTargetSelector;
    if (old != apTargetSelector) {
        if (apTargetSelector)
            _InterlockedIncrement(&apTargetSelector->refCount);
        spDefaultTargetSelector = apTargetSelector;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_CombatController_SetDefaultTargetSelector

// @f4 0x14089ed40  game/ai/combat/CombatController.cpp:928
// Stand-in for the class this setter belongs to; only the field this
// function touches is known. Fields are named at their offsets.
class CombatState;
class CombatInventory;
static_assert(offsetof(CombatController, eDesiredStance) == 0x78, "unk78 offset");

bool CombatController_UpdateStance(CombatController* obj);

// CombatController_ChangeStance: store the value, then hand off to the update routine.
bool CombatController::ChangeStance(int value) {
    eDesiredStance = value;
    return CombatController_UpdateStance(this);
}

// @f4 0x14089ed50  game/ai/combat/CombatController.cpp:936
// Stand-in for the object that keeps two copies of the same value.
struct TwoField
{
    uint8_t unk00[0x74];
    uint32_t unk74;                 // 0x74
    uint32_t unk78;                 // 0x78
};

// Stores the value in both slots.
void CombatController_ForceStance(TwoField* self, uint32_t value)
{
    self->unk78 = value;
    self->unk74 = value;
}

// @f4 0x14089ed60  game/ai/combat/CombatController.cpp:943
namespace ns_CombatController_ClearStance {
struct CombatController {
    char m_pad_0x0[0x78];
    int eDesiredStance;
    void ClearStance();
};

void CombatController::ClearStance() { eDesiredStance = 0; }
}   // namespace ns_CombatController_ClearStance

// @f4 0x14089ef30  game/ai/combat/CombatController.cpp:996
namespace ns_CombatController_ProcessEvent {
extern "C" void CombatPathUtilities_StartFollowingPath(void* a, void* b);
extern "C" void CombatController_UpdateStance(void* self);

class CombatPath;

extern "C" void CombatController_ProcessEvent(CombatController* self, const CombatPathStateChangeEvent& arEvent)
{
    if (arEvent.uiNewState == 2 && arEvent.uiOldState != 4) {
        CombatPathUtilities_StartFollowingPath(arEvent.pAttacker, arEvent.pPath);
        CombatController_UpdateStance(self);
    }
}
}   // namespace ns_CombatController_ProcessEvent

// @f4 0x14089ef90  game/ai/combat/CombatController.cpp:1854
struct RuntimeObject
{
    int16_t& StateFlags()
    {
        const size_t stateFlagsOffset = 0x1e8;
        return *reinterpret_cast<int16_t*>(reinterpret_cast<char*>(this) + stateFlagsOffset);
    }
};

struct ObjectController
{
    RuntimeObject* Object() const
    {
        const size_t objectOffset = 0x50;
        return *reinterpret_cast<RuntimeObject* const*>(reinterpret_cast<const char*>(this) + objectOffset);
    }

    void CombatController_SetInventoryDirty(bool enabled);
};

void ObjectController::CombatController_SetInventoryDirty(bool enabled)
{
    RuntimeObject* object = Object();
    const uint16_t enabledFlag = 1;
    if (enabled)
    {
        object->StateFlags() |= enabledFlag;
    }
    else
    {
        object->StateFlags() &= ~enabledFlag;
    }
}

// @f4 0x14089fe70  game/ai/combat/CombatController.cpp:2012
// Element type of the four listener arrays; only the slots called here are named.
class Listener {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07(void* arg);
    virtual void Slot08(void* arg);
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14(void* arg);
    virtual void Slot15();
    virtual void Slot16(void* arg);
};

// Pointer array laid out as data, capacity, size.
struct ListenerArray {
    Listener** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

class ListenerOwner {
public:
    void CombatController_UpdateCurrentCombatStyle(void* arg);
    void CombatController_FinishLoadGame(void* arg);

    uint8_t pad00[0x98];
    ListenerArray first;   // 98
    uint8_t padb0[0x10];
    ListenerArray second;  // c0
    uint8_t padd8[0x8];
    ListenerArray third;   // e0
    uint8_t padf8[0x8];
    ListenerArray fourth;  // 100
};

// Runs the base step, then passes arg to every entry of the four arrays in turn.
void ListenerOwner::CombatController_FinishLoadGame(void* arg)
{
    CombatController_UpdateCurrentCombatStyle(arg);
    uint32_t count = first.size;
    for (uint32_t i = 0; i < count; ++i) {
        first.data[i]->Slot16(arg);
    }
    count = second.size;
    for (uint32_t i = 0; i < count; ++i) {
        second.data[i]->Slot07(arg);
    }
    count = third.size;
    for (uint32_t i = 0; i < count; ++i) {
        third.data[i]->Slot14(arg);
    }
    count = fourth.size;
    for (uint32_t i = 0; i < count; ++i) {
        fourth.data[i]->Slot08(arg);
    }
}

// @f4 0x14089ff80  game/ai/combat/CombatController.cpp:2038
namespace ns_CombatController_PauseCombat {
// src: reasoned name. The fields this function touches.
class CombatBehaviorController;
struct CombatController {
    char unk0[0x60];
    CombatBehaviorController* pBehaviorController;  // 60
    char unk68[0x123];
    bool bPaused;  // 18b
    void PauseCombat();
};

void CombatBehaviorController_Abort(void* part);  // tears the part down
void CombatController_UpdateStance(CombatController* record);  // the follow-up

// src: reasoned name. Sets the flag at +0x18b, tears the object at +0x60 down and runs 0x14089ed70.
void CombatController::PauseCombat()
{
    bPaused = true;
    CombatBehaviorController_Abort(pBehaviorController);
    CombatController_UpdateStance(this);
}
}   // namespace ns_CombatController_PauseCombat

// @f4 0x14089ffb0  game/ai/combat/CombatController.cpp:2049

void CombatController_StartBehaviorController(CombatController* record);  // the follow-up

// src: reasoned name. Clears the flag at +0x18b, then runs 0x1408a2680.
void CombatController::UnPauseCombat()
{
    bPaused = false;
    CombatController_StartBehaviorController(this);
}

// @f4 0x14089ffd0  game/ai/combat/CombatController.cpp:2057
namespace ns_CombatController_ShutdownCombat {
// src: reasoned name. The fields this function touches.
class CombatBehaviorController;
struct CombatController {
    char unk0[0x60];
    CombatBehaviorController* pBehaviorController;  // 60
    void ShutdownCombat();
};

void CombatBehaviorController_Abort(void* part);  // tears the part down
void CombatController_StartBehaviorController(CombatController* record);  // the follow-up

// src: reasoned name. Tears the object at +0x60 down, then runs 0x1408a2680.
void CombatController::ShutdownCombat()
{
    CombatBehaviorController_Abort(pBehaviorController);
    CombatController_StartBehaviorController(this);
}
}   // namespace ns_CombatController_ShutdownCombat

// @f4 0x1408a0170  game/ai/combat/CombatController.cpp:1064
namespace ns_CombatController_RemoveAimController {
struct Entry;
struct EntryStore {
    void* unk00;
    void* unk08;
    void* unk10;
};
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
struct CombatController {
    void* unk00;
    void* unk08;
    void* unk10;
    void* Map_pTerminator;
    void* unk20;
    void* Map_pTable;
    BSSpinLock lock;
    void* unk38;
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    void* unk68;
    void* unk70;
    void* unk78;
    TESCombatStyle* pCurrentCombatStyle;
    void* UpdateTimer;
    void* unk90;
    EntryStore AimControllerArray;
    Entry* pActiveAimController;
    Entry* pCurrentAimController;
    void RemoveAimController(Entry* entry);
};

void BSSpinLock_Lock(BSSpinLock*, unsigned int);
void RemoveFirstEqual_CombatAimController(EntryStore*, Entry* const*);
void CombatController_UpdateAimLocation(CombatController*);

void CombatController::RemoveAimController(Entry* apAimController)
{
    BSSpinLock* lock = &this->lock;
    Entry* removed = apAimController;
    BSSpinLock_Lock(lock, 0);
    RemoveFirstEqual_CombatAimController(&AimControllerArray, &apAimController);
    if (removed == pActiveAimController || removed == pCurrentAimController)
        CombatController_UpdateAimLocation(this);
    if (lock) {
        const long count = lock->lockCount;
        const long remaining = count - 1;
        if (remaining == 0) {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_CombatController_RemoveAimController

// @f4 0x1408a0240  game/ai/combat/CombatController.cpp:1241
namespace ns_CombatController_GetAimLocation {
extern float AITimer_fTimer;

class CombatAimController
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void CheckExactAim();
    virtual void GetTargetLocation();
    virtual void UpdateAimLocation();   // slot 13

    char pad08[0x10];
    NiPoint3 aimLocation;               // 0x18
    char pad24[0xc];
    uint32_t ownerID;                   // 0x30
    uint32_t flags;                     // 0x34
    float lastUpdateTime;               // 0x38

    bool Bit(uint32_t n) const { return ((flags >> n) & 1) != 0; }
};

// src: PC_PDB_2019 0x1408a0240
class CombatController
{
public:
    bool GetAimLocation(unsigned int auiOwnerID, NiPoint3& arAimLocation) const;

    char pad00[0x98];
    CombatAimController** aimControllers;   // 0x98
    uint32_t aimCapacity;                   // 0xa0
    uint32_t pad0a4;
    uint32_t aimCount;                      // 0xa8
};

bool CombatController::GetAimLocation(unsigned int auiOwnerID, NiPoint3& arAimLocation) const
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < aimCount; i++)
    {
        if (found != 0xffffffff)
            break;
        CombatAimController* controller = aimControllers[i];
        if (controller->ownerID == auiOwnerID && (uint8_t)(~(uint8_t)(controller->flags >> 1) & 1) && controller->Bit(0) && !controller->Bit(14))
        {
            if (!controller->Bit(4))
                found = i;
        }
    }
    if (found == 0xffffffff)
        return false;
    CombatAimController* controller = aimControllers[found];
    if (controller->lastUpdateTime < AITimer_fTimer)
        controller->UpdateAimLocation();
    arAimLocation = controller->aimLocation;
    return true;
}
}   // namespace ns_CombatController_GetAimLocation

// @f4 0x1408a0320  game/ai/combat/CombatController.cpp:1262
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_CombatController_GetAimTarget {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class CombatController;
class CombatInventory;
class CombatState;
enum COMBAT_STANCE { COMBAT_STANCE_NONE = 0 };

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

static inline ActorHandle MakeActorHandle(unsigned int auiBits)
{
    ActorHandle hResult;
    hResult.iBits = auiBits;
    return hResult;
}

// src: PC_PDB_2019 (CombatAimController, size 0x40; derives from NiRefObject through empty CombatObject/CombatAimControllerBase bases)
class CombatAimController : public NiRefObject
{
public:
    enum PRIORITY { PRIORITY_NONE = 0 };

    bool QFlag(int aFlag) const { return ((static_cast<unsigned int>(iFlags) >> aFlag) & 1u) != 0; }
    bool IsInitialized() const { return QFlag(0); }
    bool IsEnabled() const { return !QFlag(1); }
    bool IsFinished() const { return QFlag(4); }
    bool IsPaused() const { return QFlag(14); }
    bool IsActive() const
    {
        return IsEnabled() && IsInitialized() && !IsPaused() && !IsFinished();
    }

    ActorHandle GetControllerTarget() const;
    ActorHandle GetAimTarget() const;

    CombatController* pCombatController;   // 0x10
    NiPoint3 AimLocation;                  // 0x18
    ObjectRefHandle hTarget;               // 0x24
    PRIORITY ePriority;                    // 0x28
    PRIORITY eCurrentPriority;             // 0x2C
    unsigned int uiOwnerID;                // 0x30
    int iFlags;                            // 0x34
    AITimer UpdateTimer;                   // 0x38
};


// src: PC_PDB_2019 (CombatController; fields up through AimControllerArray at their PDB offsets)
class CombatController : public CombatEventSource
{
public:
    CombatAimController* GetAimControllerAt(unsigned int auiIndex) const
    {
        return static_cast<CombatAimController* const*>(AimControllerArray.QBuffer())[auiIndex];
    }

    // src: PC_PDB_2019 0x1408a0320
    ActorHandle GetAimTarget(unsigned int auiOwnerID) const;

    CombatGroup* pCombatGroup;                                                  // 0x40
    CombatState* pCombatState;                                                  // 0x48
    CombatInventory* pCombatInventory;                                          // 0x50
    CombatBlackboard* pCombatBlackboard;                                        // 0x58
    CombatBehaviorController* pBehaviorController;                              // 0x60
    ActorHandle hAttacker;                                                      // 0x68
    ActorHandle hTarget;                                                        // 0x6C
    ActorHandle hLastTarget;                                                    // 0x70
    COMBAT_STANCE eCurrentStance;                                               // 0x74
    COMBAT_STANCE eDesiredStance;                                               // 0x78
    TESCombatStyle* pCurrentCombatStyle;                                        // 0x80
    AITimer UpdateTimer;                                                        // 0x88
    float fLowMovementDelta;                                                    // 0x90
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;   // 0x98
};

inline ActorHandle CombatAimController::GetControllerTarget() const
{
    return pCombatController ? ActorHandle(pCombatController->hTarget) : ActorHandle(BSUntypedPointerHandle_21_5_hNull);
}

inline ActorHandle CombatAimController::GetAimTarget() const
{
    return hTarget.iBits != 0 ? MakeActorHandle(hTarget.iBits) : GetControllerTarget();
}

// Q14: static inline helper taking const BSTArray& keeps `this` in rbx and array size in edi
static inline unsigned int FindActiveAimController(
    const BSTArray<CombatAimController*, BSTArrayHeapAllocator>& arAimControllers,
    unsigned int auiOwnerID)
{
    unsigned int uiIndex = 0xFFFFFFFFu;
    for (unsigned int uiAimController = 0;
         uiAimController < arAimControllers.size && uiIndex == 0xFFFFFFFFu;
         ++uiAimController)
    {
        CombatAimController* pAimController =
            static_cast<CombatAimController* const*>(arAimControllers.QBuffer())[uiAimController];
        if (pAimController->uiOwnerID == auiOwnerID && pAimController->IsActive())
        {
            uiIndex = uiAimController;
        }
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x1408a0320
ActorHandle CombatController::GetAimTarget(unsigned int auiOwnerID) const
{
    unsigned int uiIndex = FindActiveAimController(AimControllerArray, auiOwnerID);
    return (uiIndex < AimControllerArray.size && GetAimControllerAt(uiIndex)->IsEnabled())
        ? GetAimControllerAt(uiIndex)->GetAimTarget()
        : ActorHandle(BSUntypedPointerHandle_21_5_hNull);
}
}   // namespace ns_CombatController_GetAimTarget
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x1408a04e0  game/ai/combat/CombatController.cpp:1175
namespace ns_CombatController_CheckAim_ActorStance {
class CombatController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class TESObjectREFR;


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}


// src: RTTI (base types) and reasoned name (target position)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
    // Reference members before the transform are unresolved here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    NiPoint3 angle;
    NiPoint3 position;
};

class Actor : public TESObjectREFR
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int bits;
};


template <class T>
class NiPointer
{
public:
    T* get() const { return pointer; }

    T* pointer;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
        NiPointer<T>& result);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern "C" const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x14088bb10
template <class T>
class CombatHandlePtrProxy
{
public:
    NiPointer<T> smartPointer;
    T* pointer;
    T* cachedObject;
    ActorHandle targetHandle;

    T* Resolve(unsigned int handleBits, T*& ownedObject)
    {
        if (handleBits != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
                targetHandle, smartPointer);
            ownedObject = smartPointer.get();
            pointer = ownedObject;
        }
        else
        {
            pointer = cachedObject;
        }
        return pointer;
    }
};

// src: reasoned name (the flag enables the controller's aim check)
class CombatAimController
{
public:
    virtual ~CombatAimController();
    virtual void Update();
    virtual bool CheckAim(float);
    virtual bool CheckAim(const NiPoint3&);
    virtual bool CheckAim(const NiPoint3&, const NiPoint3&);
    virtual bool CheckAim(const ActorStance&, const NiPoint3&, TESObjectREFR&);
    virtual bool CheckExactAim(const ActorStance&, const NiPoint3&, const NiPoint3&);

    // Members before the flags are outside this partial declaration.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;
    unsigned int flags;

    bool HasExactAim() const { return ((flags >> 11) & 1u) != 0; }
};


// src: PC_PDB_2019 0x14087a350 (event delegate map)
template <class Key, class Value>
class BSTHashMap
{
    // This unit only needs the storage size of the scatter table.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

template <class T, unsigned int N>
class BSTSmallArray;

class CombatEventSource
{
    BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase, 2>*> registeredDelegates;
    BSSpinLock eventLock;
    uint64_t : 64;
};

enum COMBAT_STANCE : int;


// src: PC_PDB_2019 0x1408a04e0
class CombatController : public CombatEventSource
{
public:
    bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation) const;
    bool CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation,
        const NiPoint3& arTargetLocation) const;

private:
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
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// src: PC_PDB_2019 0x1408a04e0
bool CombatController::CheckAim(const ActorStance& arStance, const NiPoint3& arLocation) const
{
    ActorHandle handle = hTarget;
    Actor* cachedTarget = spCachedTarget.get();
    const ActorHandle* selectedHandle = &BSUntypedPointerHandle_21_5_hNull;
    if (!cachedTarget)
        selectedHandle = &handle;
    const unsigned int handleBits = selectedHandle->bits;

    // Q14: Keep the cached pointer, handle, and owned reference as separate values.
    CombatHandlePtrProxy<Actor> sptarget;
    sptarget.cachedObject = cachedTarget;
    sptarget.smartPointer.pointer = nullptr;
    sptarget.targetHandle.bits = handleBits;

    Actor* ownedTarget = nullptr;
    Actor* target = sptarget.Resolve(handleBits, ownedTarget);

    CombatAimController* aimController = pActiveAimController;
    const NiPoint3& targetLocation = target->position;
    const bool result = aimController && aimController->HasExactAim()
        ? aimController->CheckExactAim(arStance, arLocation, targetLocation)
        : CheckLOS(arStance, arLocation, targetLocation);
    if (ownedTarget)
        ownedTarget->DecRefCount();
    return result;
}
}   // namespace ns_CombatController_CheckAim_ActorStance

// @f4 0x1408a05d0  game/ai/combat/CombatController.cpp:1186
namespace ns_CombatController_CheckAim_2 {
struct CombatController;
struct Object2;
struct CombatAimController;
struct Object4;
struct NiRefObject;

class Actor;
struct CombatController
{
    uint8_t pad0[0x68];
    int hAttacker_iBits; // +0x68
    uint8_t pad6c[0x44];
    CombatAimController* pActiveAimController; // +0xb0
    uint8_t padb8[0xc0];
    Actor* spCachedAttacker_m_pObject; // +0x178
    int CheckAim(void* arLocation, void* arTargetLocation);
};

struct Object2
{
    int m0; // +0x0
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void vf5();
    virtual unsigned char vf6(void*, void*, void*);
    uint8_t pad8[0x2c];
    unsigned int Flags; // +0x34
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


extern unsigned char BSUntypedPointerHandle_21_5_hNull[];
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*, void*, int);
unsigned char CombatController_CheckLOS_2(CombatController*, void*, void*, void*);
void* Actor_GetFullStance(void*, void*);

struct StackPair3
{
    StackObj20 tmp2;
    int tmp3;
};

int CombatController::CheckAim(void* arLocation, void* arTargetLocation)
{
    int tmp;
    StackPair3 spattacker;
    char tmp4;
    void* value;
    Object2* sub;
    int value3;
    Object4* value5;
    void* value6;
    void* result;
    void* result2;
    unsigned char result3;
    unsigned char result4;
    NiRefObject* sub2;
    long result5;
    void* result6;
    tmp = hAttacker_iBits;
    value = spCachedAttacker_m_pObject;
    spattacker.tmp2.m10 = value;
    sub = (Object2*)(value != 0 ? (void*)(BSUntypedPointerHandle_21_5_hNull) : (void*)(&tmp));
    value3 = sub->m0;
    spattacker.tmp2.m0 = 0;
    spattacker.tmp3 = value3;
    value5 = 0;
    value6 = value;
    if (value3 != 0)
    {
        result = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&spattacker.tmp3, &spattacker.tmp2, arTargetLocation, value3);
        value5 = (Object4*)spattacker.tmp2.m0;
        value6 = spattacker.tmp2.m0;
    }
    spattacker.tmp2.m8 = value6;
    result2 = Actor_GetFullStance(value6, &tmp4);
    unsigned char value10;
    if ((&pActiveAimController)[0] != 0)
    {
        if ((((uint8_t)(pActiveAimController->Flags >> 11) & 1)) == 0)
        {
            goto L_9a;
        }
        result3 = (&pActiveAimController)[0]->vf6(result2, arLocation, arTargetLocation);
        value10 = result3;
    }
    else
    {
        L_9a: ;
        result4 = CombatController_CheckLOS_2(this, result2, arLocation, arTargetLocation);
        value10 = result4;
    }
    if (value5 != 0)
    {
        sub2 = (NiRefObject*)&value5->m20;
        result5 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            result6 = sub2->DeleteThis();
        }
    }
    return value10;
}
}   // namespace ns_CombatController_CheckAim_2

// @f4 0x1408a06c0  game/ai/combat/CombatController.cpp:1197
namespace ns_CombatController_CheckAim_ActorStance_2 {
// The optional object consulted first; its report method is vtable slot 6.
// src: reasoned name
class CombatAimController {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Slot5();
    virtual void Report(void* a, void* b, void* c);

    uint8_t m_pad08[0x2c];
    uint32_t Flags;  // +0x34
};

// The owning request.  src: reasoned name
struct CoveredOwner {
    uint8_t m_pad00[0xb0];
    CombatAimController* m_target;  // +0xb0
};

// Fallback used when the target is missing or not flagged.
// src: reasoned name
extern "C" void CombatController_CheckLOS_2(void* owner);

// Reports through the optional target when it is present and flagged,
// otherwise forwards to the fallback.  src: reasoned name
void ReportCovered(CoveredOwner* self, void* arStance, void* arLocation, void* arTargetLocation)
{
    CombatAimController* target = self->m_target;
    if (target != NULL) {
        bool flagged = ((target->Flags >> 11) & 1) != 0;
        if (flagged) {
            target->Report(arStance, arLocation, arTargetLocation);
            return;
        }
    }
    CombatController_CheckLOS_2(self);
}
}   // namespace ns_CombatController_CheckAim_ActorStance_2

// @f4 0x1408a0a00  game/ai/combat/CombatController.cpp:1271
namespace ns_CombatController_AddViewController {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern uint32_t BSTArrayBase_AddUninitialized(void* array, void* functor, uint32_t capacity, uint32_t elemSize);


class CombatController {
public:
    char pad00[0xC0];
    BSTArrayBase ViewControllerArray;
    char padD8[0x90];

    void AddViewController(CombatViewController* apViewController);
};

// src: PC_PDB_2019 0x1408a0a00
void CombatController::AddViewController(CombatViewController* apViewController)
{
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(this) + 0xC0);
    void* functor[2];
    functor[0] = const_cast<void*>(static_cast<const void*>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable));
    functor[1] = array;
    uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<uint8_t*>(array) + 0x10, functor, *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(array) + 8), 8);
    if (index != 0xFFFFFFFF) {
        void** slot = reinterpret_cast<void**>(*reinterpret_cast<void**>(array)) + index;
        if (slot)
            *slot = apViewController;
    }
}
}   // namespace ns_CombatController_AddViewController

// @f4 0x1408a0a70  game/ai/combat/CombatController.cpp:1278
namespace ns_CombatController_RemoveViewController {
// The sub-object callback.  src: traced callee
extern "C" void RemoveFirstEqual_CombatViewController(void* a1, void* a2);

// The owner's reset.  src: traced callee
extern "C" void CombatController_UpdateActiveViewController(void* self);

// The owner.  src: reasoned name
class CombatViewController;
struct CombatController {
    uint8_t m_pad000[0xc0];
    uint8_t m_subField0c0[0x18];
    CombatViewController* pActiveViewController;   // +0xd8
    void RemoveViewController(CombatViewController* arg);
};

// Passes the argument by address and resets when it matches.  src: reasoned name
void CombatController::RemoveViewController(CombatViewController* apViewController)
{
    void* saved = apViewController;
    RemoveFirstEqual_CombatViewController((char*)this + 0xc0, &apViewController);

    if (saved == pActiveViewController)
        CombatController_UpdateActiveViewController(this);
}
}   // namespace ns_CombatController_RemoveViewController

// @f4 0x1408a0ac0  game/ai/combat/CombatController.cpp:1288
struct Vec3
{
    float x;
    float y;
    float z;
};

struct Source
{
    uint8_t unk00[0xd8];
    void* data;
};

bool CombatController_GetViewLocation(Source* source, Vec3* out)
{
    Vec3* src;
    if (source->data != 0)
        src = (Vec3*)((char*)source->data + 0x10);
    else
        src = out;

    out->x = src->x;
    out->y = src->y;
    out->z = src->z;

    return source->data != 0;
}

// @f4 0x1408a0b00  game/ai/combat/CombatController.cpp:1427
namespace ns_CombatController_CheckCombatArea {
struct Local
{
    uint8_t unk00[0x20];
};

struct Vtable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    bool (*unk30)(void* component, void* data, float value);
};

struct CombatArea
{
    Vtable* vtable;
};

struct CombatController
{
    uint8_t unk000[0xf8];
    CombatArea* pActiveCombatArea;
    bool CheckCombatArea(Actor* arg);
};

float Actor_GetRadius(void* arg);
void* TESObjectREFR_GetWorldLocation(void* arg, Local* local);

bool CombatController::CheckCombatArea(Actor* apActor)
{
    CombatArea* component = pActiveCombatArea;
    bool result = true;
    if (component)
    {
        Vtable* vtable = component->vtable;
        float value = Actor_GetRadius(apActor);
        Local local;
        void* data = TESObjectREFR_GetWorldLocation(apActor, &local);
        if (!vtable->unk30(pActiveCombatArea, data, value))
            result = false;
    }
    return result;
}
}   // namespace ns_CombatController_CheckCombatArea

// @f4 0x1408a0b90  game/ai/combat/CombatController.cpp:1382
namespace ns_CombatController_ForceUpdateCombatArea {
struct Entry {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Update();
    uint64_t unk08;
    uint64_t pCombatController;
    uint64_t pOwner;
    float elapsed;
    float mark;
    uint32_t ePriority;
    uint8_t active;
};

struct CombatController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t Lock;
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
    uint64_t UpdateTimer;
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
    Entry** CombatAreaArray_pBuffer;
    uint64_t unkE8;
    uint32_t CombatAreaArray_iSize;
    void ForceUpdateCombatArea();
};

extern float AITimer_fTimer;
void CombatController_UpdateActiveCombatArea(CombatController* group);

void CombatController::ForceUpdateCombatArea()
{
    for (uint32_t i = 0; i < CombatAreaArray_iSize; ++i) {
        CombatAreaArray_pBuffer[i]->mark = -1.0f;
        Entry* e = CombatAreaArray_pBuffer[i];
        if (AITimer_fTimer - e->elapsed >= e->mark && e->active)
            e->Update();
    }
    CombatController_UpdateActiveCombatArea(this);
}
}   // namespace ns_CombatController_ForceUpdateCombatArea

// @f4 0x1408a0d40  game/ai/combat/CombatController.cpp:1462


class TESPackage;
extern uint32_t CombatAreaHoldPosition_GetClassType_uiclassType;
extern uint32_t CombatAreaHoldPosition_GetClassType_local_static_guard;

void CombatController_RemoveCombatArea_TESForm(void*, void*, uint32_t);
uint32_t CombatObjectBase_GenerateClassType(const char*);

void CombatController::StopHoldPosition(TESPackage* object2)
{
    if ((CombatAreaHoldPosition_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaHoldPosition_GetClassType_local_static_guard |= 1;
        CombatAreaHoldPosition_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAreaHoldPosition");
    }
    CombatController_RemoveCombatArea_TESForm(this, object2, CombatAreaHoldPosition_GetClassType_uiclassType);
}


// @f4 0x1408a0da0  game/ai/combat/CombatController.cpp:1471
namespace ns_CombatController_AddDebugCombatArea {
struct NiPoint3 {
    float x, y, z;
};
class TESForm;
class BGSWorldLocation {
  public:
    NiPoint3 position;
    TESForm* world;
};
struct DebugSphere {
    unsigned short flags;
    unsigned char type, reserved;
    NiPoint3 center;
    float radius;
};
namespace CombatMathUtilities {
class GenericShape {
public:
    unsigned short flags;
    unsigned char group, mode;
    unsigned char shapeData[156];
    GenericShape(const DebugSphere &sphere) { memcpy_s(this, sizeof(*this), &sphere, sizeof(sphere)); }
};
}
using CombatMathUtilities::GenericShape;
struct CombatArea {
    void *vtable;
    long referenceCount;
    char state[12];
    TESForm* owner;
    char typeData[8];
    unsigned type;
};
struct CombatAreas {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class CombatController {
  public:
    char controllerState[224];
    CombatAreas CombatAreaArray;
    void AddDebugCombatArea(TESObjectREFR *apRef, const BGSWorldLocation &arWorldLocation, float afRadius);
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void CombatController_RemoveCombatArea(CombatController *, unsigned);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, unsigned __int64, unsigned, bool);
extern CombatArea *CombatAreaReference_ctor(void *, CombatController *, TESObjectREFR *, const GenericShape &);
extern CombatArea *CombatAreaShape_ctor(void *, CombatController *, void *, const GenericShape &);

// src: PC_PDB_2019 0x1408a0da0
void CombatController::AddDebugCombatArea(TESObjectREFR *apRef, const BGSWorldLocation &arWorldLocation,
                                          float afRadius) {
    CombatAreas &areas = CombatAreaArray;
    unsigned found = ~0u;
    for (unsigned i = 0; i < areas.base.size && found == ~0u; ++i) {
        CombatArea *area = static_cast<CombatArea **>(areas.allocator.data)[i];
        if (!area->owner && area->type == 5)
            found = i;
    }
    CombatController_RemoveCombatArea(this, found);
    DebugSphere sphere = {0, CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, 0, arWorldLocation.position, afRadius};
    CombatArea *area = 0;
    if (apRef) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void *storage = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), 232, 0, false);
        if (storage) {
            area = CombatAreaReference_ctor(storage, this, apRef, sphere);
        }
    } else {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void *storage = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), 216, 0, false);
        if (storage) {
            area = CombatAreaShape_ctor(storage, this, arWorldLocation.world, sphere);
        }
    }
    area->type = 5;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&areas.allocator);
    unsigned index =
        areas.base.AddUninitialized(functor, areas.allocator.capacity, sizeof(area));
    if (index != ~0u) {
        CombatArea **slot = static_cast<CombatArea **>(areas.allocator.data) + index;
        if (slot) {
            *slot = area;
            _InterlockedIncrement(&area->referenceCount);
        }
    }
}
}   // namespace ns_CombatController_AddDebugCombatArea

// @f4 0x1408a1020  game/ai/combat/CombatController.cpp:1492
namespace ns_CombatController_AddCombatObject {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* arrayBase, void* functor, uint32_t capacity, uint32_t elementSize);

class CombatObject
{
public:
    char pad00[8];
    volatile long uiRefCount;
};

class CombatController
{
public:
    char pad00[0x128];
    void* data;
    uint32_t capacity;
    char pad134[4];
    char base[8];

    void AddCombatObject(CombatObject* apObject);
};

// src: PC_PDB_2019 0x1408a1020
void CombatController::AddCombatObject(CombatObject* apObject)
{
    char* array = reinterpret_cast<char*>(this) + 0x128;
    CombatObject* object = apObject;
    void* functor[2];
    functor[0] = const_cast<void*>(static_cast<const void*>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable));
    functor[1] = array;
    uint32_t index = BSTArrayBase_AddUninitialized(array + 0x10, functor, *reinterpret_cast<uint32_t*>(array + 8), 8);
    if (index == 0xFFFFFFFF)
        return;
    CombatObject** slot = reinterpret_cast<CombatObject**>(*reinterpret_cast<char**>(array) + static_cast<uint64_t>(index) * 8);
    if (!slot)
        return;
    *slot = object;
    if (!object)
        return;
    _InterlockedIncrement(&object->uiRefCount);
}
}   // namespace ns_CombatController_AddCombatObject

// @f4 0x1408a1090  game/ai/combat/CombatController.cpp:1500
namespace ns_CombatController_RemoveCombatObject {
class CombatObject;
struct EntryArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct CombatController
{
    uint8_t unknown000[0x128];
    EntryArray CombatObjectArray;
    void RemoveCombatObject(CombatObject* value);
};

void BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Remove(EntryArray* list, uint32_t index, int flag);

void CombatController::RemoveCombatObject(CombatObject* apObject)
{
    EntryArray* list = &CombatObjectArray;
    uint32_t index = 0;
    uint32_t count = list->count;
    uint32_t found = -1;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            void** entry = list->entries;
            if (entry[index] == apObject)
                found = index;
            ++index;
        } while (index < count);
        if (found != -1)
            BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Remove(list, found, 1);
    }
}
}   // namespace ns_CombatController_RemoveCombatObject

// @f4 0x1408a10f0  game/ai/combat/CombatController.cpp:1509
// src: reasoned name. The helper asked (virtual slot 7).
class AskedHelperSlot7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool Ask();  // 07 (reasoned name)
};

// src: reasoned name. An object with an optional helper at +0xf8.
struct HelperAtf8_7 {
    char unk00[0xf8];
    AskedHelperSlot7* helper;  // f8
};

// src: reasoned name (one instance of a test template). True when there is no helper or the helper says yes.
bool CombatController_CheckMovement_NiPoint3(HelperAtf8_7* object)
{
    AskedHelperSlot7* helper = object->helper;
    if (helper && !helper->Ask()) {
        return false;
    }
    return true;
}

// @f4 0x1408a1120  game/ai/combat/CombatController.cpp:1518
// src: reasoned name. The helper asked (virtual slot 6).
class AskedHelperSlot6 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual bool Ask();  // 06 (reasoned name)
};

// src: reasoned name. An object with an optional helper at +0xf8.
struct HelperAtf8_6 {
    char unk00[0xf8];
    AskedHelperSlot6* helper;  // f8
};

// src: reasoned name (one instance of a test template). True when there is no helper or the helper says yes.
bool CombatController_CheckMovement_BGSWorldLocation(HelperAtf8_6* object)
{
    AskedHelperSlot6* helper = object->helper;
    if (helper && !helper->Ask()) {
        return false;
    }
    return true;
}

// @f4 0x1408a1150  game/ai/combat/CombatController.cpp:1526
namespace ns_CombatController_CheckMovement_BSPathingSolution {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSPathingNode : BSPathingLocation, 0x48; only the location is read here)
class BSPathingNode : public BSPathingLocation
{
public:
    MovementMessage* spActionAtNode_pPtr;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
};


class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    unsigned __int64 VirtualPathingNodes[16];   // 0x08 BSTSmallArray<BSVirtualPathingNode,2> (0x80 bytes), not read here
    int iFirstLoadedVirtualNodeIndex;   // 0x88
    int iLastLoadedVirtualNodeIndex;    // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;   // 0x90
    float fGoalRadius;                  // 0xa8
    bool bIncompletePath;               // 0xac
    bool bRequestGoalUnused;            // 0xad
};


class CombatArea : public NiRefObject
{
public:
    virtual void GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* aBuffer) const;
    virtual void LoadGame() = 0;
    // the compiler places same-name virtual overloads in reverse declaration order
    virtual bool CheckLocation(const NiPoint3& aLocation, float aRadius) const = 0;
    virtual void unk06() const = 0;
    virtual bool CheckLocation(const BSPathingLocation& aLocation, float aRadius) const = 0;
};


class CombatBlackboard;
class CombatAimController;
enum COMBAT_STANCE : int;

// src: PC_PDB_2019 (CombatController, fields up to the active combat area)
class CombatController : public CombatEventSource
{
public:
    bool CheckMovement(const BSPathingSolution& arPath) const;

    CombatGroup* pCombatGroup;                                    // 0x40
    CombatState* pCombatState;                                    // 0x48
    CombatInventory* pCombatInventory;                            // 0x50
    CombatBlackboard* pCombatBlackboard;                          // 0x58
    CombatBehaviorController* pBehaviorController;                // 0x60
    unsigned int hAttacker;                                       // 0x68 BSPointerHandle<Actor>
    unsigned int hTarget;                                         // 0x6c BSPointerHandle<Actor>
    unsigned int hLastTarget;                                     // 0x70 BSPointerHandle<Actor>
    COMBAT_STANCE eCurrentStance;                                 // 0x74
    COMBAT_STANCE eDesiredStance;                                 // 0x78
    TESCombatStyle* pCurrentCombatStyle;                          // 0x80
    AITimer UpdateTimer;                                          // 0x88
    float fLowMovementDelta;                                      // 0x90
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;     // 0x98
    CombatAimController* pActiveAimController;                    // 0xb0
    CombatAimController* pCurrentAimController;                   // 0xb8
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;   // 0xc0
    CombatViewController* pActiveViewController;                  // 0xd8
    BSTArray<CombatArea*, BSTArrayHeapAllocator> CombatAreaArray; // 0xe0 BSTArray<NiPointer<CombatArea>>, not read here
    CombatArea* pActiveCombatArea;                                // 0xf8
};

// src: reasoned name (the path check's lambda, capturing this: stops at the first node outside the active combat area)
struct CheckMovementLambda
{
    explicit CheckMovementLambda(const CombatController* apThis) : pThis(apThis) {}

    const CombatController* pThis;   // 0x00

    BSContainer::ForEachResult operator()(const BSPathingNode& arNode) const
    {
        return pThis->pActiveCombatArea->CheckLocation(arNode, 0.0f) ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 0x1408a1150
bool CombatController::CheckMovement(const BSPathingSolution& arPath) const
{
    return pActiveCombatArea ? arPath.CurrentPathingNodes.ForEach(CheckMovementLambda(this)) == BSContainer::kContinue : true;
}
}   // namespace ns_CombatController_CheckMovement_BSPathingSolution

// @f4 0x1408a1930  game/ai/combat/CombatController.cpp:1639
namespace ns_CombatController_CheckTargetReachable {


class TESFile;

class TESWorldSpace;


// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;

    bool HasValue() const { return handle.value != 0; }
};

template <class T>
class NiPointer {
public:
    void Clear() { ptr = 0; }
    T* get() const { return ptr; }

private:
    T* ptr;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x140896060
template <class T>
class CombatHandlePtrProxy {
public:
    struct Lookup {
        Lookup(T* cached, const BSPointerHandle<T>& selected) : cachedTarget(cached), handle(selected) {}
        T* cachedTarget;
        BSPointerHandle<T> handle;
    };

    T* Resolve(const Lookup& lookup)
    {
        T* owned = 0;
        resolved.Clear();
        T* object = lookup.cachedTarget;
        if (lookup.handle.HasValue()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(lookup.handle, resolved);
            owned = resolved.get();
            object = owned;
        }
        target = object;
        return owned;
    }

    T* operator->() const { return target; }

private:
    NiPointer<T> resolved;
    T* target;
};


// src: PC_PDB_2019 0x140ffb3d0 and 0x140ffb630 (area virtual methods)
class CombatArea {
public:
    virtual ~CombatArea();
    virtual void DeleteThis();
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Update();
    virtual bool CheckLocation(const BGSWorldLocation&, float) const;
};

// src: PC_PDB_2019 0x14108e9c0
class CombatState {
public:
    void ModifyUnreachableTargetDistance(Actor*, const BGSWorldLocation&, float, bool);
};

class CombatAimController;
class CombatTargetSelector;
class CombatObject;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// src: modding community (scatter table storage)
template <class K, class V>
class BSTHashMap {
    struct Entry;
    void* allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;
    Entry* entries;
    size_t allocationSize;
};

// src: reasoned name (event delegate table and dispatch state)
class CombatEventSource {
    BSTHashMap<unsigned, CombatDelegateBase*> delegates;
    BSSpinLock delegateLock;
    unsigned dispatchDepth;
    unsigned pendingChanges;
};


enum COMBAT_STANCE : uint32_t;

// src: PC_PDB_2019 0x1408a1930
class CombatController : public CombatEventSource {
public:
    bool CheckTargetReachable(float afRadius) const;

private:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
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
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

// src: PC_PDB_2019 0x1408a1930
bool CombatController::CheckTargetReachable(float afRadius) const
{
    bool reachable = true;
    BSPointerHandle<Actor> targetHandle = hTarget;
    Actor* cachedTarget = spCachedTarget.get();
    CombatHandlePtrProxy<Actor>::Lookup targetSource(cachedTarget, cachedTarget ? BSUntypedPointerHandle_21_5_hNull : targetHandle);
    CombatHandlePtrProxy<Actor> sptarget;
    Actor* ownedTarget = sptarget.Resolve(targetSource);
    BGSWorldLocation targetWorldLoc = sptarget->GetWorldLocation();
    if (pActiveCombatArea && !pActiveCombatArea->CheckLocation(targetWorldLoc, afRadius)) {
        pCombatState->ModifyUnreachableTargetDistance(0, targetWorldLoc, afRadius, true);
        reachable = false;
    }
    if (ownedTarget)
        ownedTarget->DecRefCount();
    return reachable;
}
}   // namespace ns_CombatController_CheckTargetReachable

// @f4 0x1408a1b60  game/ai/combat/CombatController.cpp:1679
namespace ns_CombatController_SetupPath {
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
    unsigned char GetMobilityCrippled() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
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

class CombatBlackboard {
public:
    char boardState[0x48];
    unsigned uiFlags;
};
class CombatState {
public:
    char stateData[0x6d];
    bool bFleeing;
};
class CombatTunnelPathController : public CombatPathController {
public:
    char pathState[0x48];
    CombatTunnelPathController(Actor*);
};
class CombatPath {
public:
    void AddPathController(CombatPathController*);
};
class CombatInventory;
class CombatController {
public:
    char controllerState[0x48];
    CombatState *pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard *pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    char cacheState[0x178-0x6c];
    Actor *spCachedAttacker;
    __forceinline Actor *GetAttacker() const {
        return ActorRef(ActorSource(spCachedAttacker, ActorHandle(hAttacker))).actor;
    }
    bool SetupPath(CombatPath *apPath) const throw();
};
extern unsigned CombatCanTunnelBlackboardFlag_uiFlag;
extern bool TESObjectREFR_IsCellAttached(TESObjectREFR const*);

// src: PC_PDB_2019 0x1408a1b60
bool CombatController::SetupPath(CombatPath *apPath) const throw() {
    if ((pCombatBlackboard->uiFlags & CombatCanTunnelBlackboardFlag_uiFlag) > 0 && !pCombatState->bFleeing &&
        !GetAttacker()->GetMobilityCrippled() && TESObjectREFR_IsCellAttached(GetAttacker())) {
        apPath->AddPathController(new CombatTunnelPathController(GetAttacker()));
    }
    return true;
}
}   // namespace ns_CombatController_SetupPath

// @f4 0x1408a2120  game/ai/combat/CombatController.cpp:1742
namespace ns_CombatController_ChooseBestMovementDirection {
// src: modding community
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: modding community
struct TESObjectREFR
{
    uintptr_t formVtable;
    uintptr_t formData;
    uintptr_t formFlagsAndID;
    uintptr_t formType;
    BSHandleRefObject handleRef;
    uintptr_t unknownReference30;
    uintptr_t unknownReference38;
    uintptr_t unknownReference40;
    uintptr_t unknownReference48;
    uintptr_t unknownReference50;
    uintptr_t unknownReference58;
    uintptr_t unknownReference60;
    uintptr_t unknownReference68;
    uintptr_t unknownReference70;
    uintptr_t unknownReference78;
    uintptr_t unknownReference80;
    uintptr_t unknownReference88;
    uintptr_t unknownReference90;
    uintptr_t unknownReference98;
    uintptr_t unknownReferenceA0;
    uintptr_t unknownReferenceA8;
    uintptr_t unknownReferenceB0;
    uintptr_t unknownReferenceB8;
    uintptr_t unknownReferenceC0;
    uintptr_t unknownReferenceC8;

    __m128 position;
};

// src: reasoned name
struct ReferenceCandidate
{
    TESObjectREFR* reference;
    ReferenceHandle handle;

    ReferenceCandidate(TESObjectREFR* ref, const ReferenceHandle& refHandle)
        : reference(ref), handle(refHandle)
    {}
};

// src: reasoned name
struct ReferencePointer
{
    TESObjectREFR* reference;
};

// src: reasoned name
struct ResolvedTarget
{
    ReferencePointer owned;
    ReferencePointer selected;
};

// src: reasoned name
struct CombatCluster
{
    uintptr_t unknownPosition0;
    uintptr_t unknownPosition8;
    uintptr_t unknownPosition10;
    uintptr_t unknownPosition18;
    uintptr_t unknownPosition20;
    uintptr_t unknownPosition28;
    uintptr_t unknownPosition30;
    uintptr_t unknownPosition38;
    uintptr_t unknownPosition40;
    uintptr_t unknownPosition48;
    uintptr_t unknownPosition50;
    uintptr_t unknownPosition58;
    uintptr_t unknownPosition60;
    uintptr_t unknownPosition68;

    NiPoint3 position;
};

// src: reasoned name
struct DirectionQuery
{
    uintptr_t unknownQuery0;
    uintptr_t unknownQuery8;
    uintptr_t unknownQuery10;
    uintptr_t unknownQuery18;
    uintptr_t unknownQuery20;
    uintptr_t unknownQuery28;
    uintptr_t unknownQuery30;
    uintptr_t unknownQuery38;

    void* context;
    uintptr_t unknownQuery48;
    uintptr_t unknownQuery50;
    uintptr_t unknownQuery58;
    uintptr_t unknownQuery60;

    ReferenceHandle handle;
    uint32_t unknownQuery6C;
    uintptr_t unknownQuery70;
    uintptr_t unknownQuery78;
    uintptr_t unknownQuery80;
    uintptr_t unknownQuery88;
    uintptr_t unknownQuery90;
    uintptr_t unknownQuery98;
    uintptr_t unknownQueryA0;
    uintptr_t unknownQueryA8;
    uintptr_t unknownQueryB0;
    uintptr_t unknownQueryB8;
    uintptr_t unknownQueryC0;
    uintptr_t unknownQueryC8;
    uintptr_t unknownQueryD0;
    uintptr_t unknownQueryD8;
    uintptr_t unknownQueryE0;
    uintptr_t unknownQueryE8;
    uintptr_t unknownQueryF0;
    uintptr_t unknownQueryF8;
    uintptr_t unknownQuery100;
    uintptr_t unknownQuery108;
    uintptr_t unknownQuery110;
    uintptr_t unknownQuery118;
    uintptr_t unknownQuery120;
    uintptr_t unknownQuery128;
    uintptr_t unknownQuery130;
    uintptr_t unknownQuery138;
    uintptr_t unknownQuery140;
    uintptr_t unknownQuery148;
    uintptr_t unknownQuery150;
    uintptr_t unknownQuery158;
    uintptr_t unknownQuery160;
    uintptr_t unknownQuery168;
    uintptr_t unknownQuery170;

    TESObjectREFR* reference;

    bool PreferSecondDirection(const NiPoint3& firstDirection, const NiPoint3& secondDirection, float threshold);
};

extern const ReferenceHandle BSUntypedPointerHandle_21_5_hNull;
extern const float fCombatClusterChooseDirectionThreshold_uValue_str;
extern const __m128 xmm_7fffffff7fffffff7fffffff7fffffff;
float BSRandom_Float0To1(DirectionQuery* query);
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ReferenceHandle& handle, ReferencePointer& reference);
CombatCluster* CombatGroup_GetMemberCluster(void* context, ReferencePointer reference);
void CombatCluster_GetPosition(const CombatCluster* origin, NiPoint3& offset, const __m128& position);

// src: reasoned name
bool DirectionQuery::PreferSecondDirection(const NiPoint3& arDirection1,
                           const NiPoint3& arDirection2, float threshold)
{
    const float fallbackThreshold = BSRandom_Float0To1(this);
    ReferenceHandle handle = this->handle;
    TESObjectREFR* reference = this->reference;
    bool preferSecond = threshold >= fallbackThreshold;
    ReferenceCandidate target(reference, reference ? BSUntypedPointerHandle_21_5_hNull : handle);

    ResolvedTarget spattacker;
    spattacker.owned.reference = nullptr;
    TESObjectREFR* owned = nullptr;
    if (target.handle.value != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(target.handle, spattacker.owned);
        reference = spattacker.owned.reference;
    }
    owned = spattacker.owned.reference;

    spattacker.selected.reference = reference;
    const CombatCluster* origin = CombatGroup_GetMemberCluster(this->context, spattacker.selected);
    if (origin)
    {
        NiPoint3 attackerPosition;
        CombatCluster_GetPosition(origin, attackerPosition, reference->position);
        const float absY = _mm_cvtss_f32(_mm_and_ps(_mm_load_ss(&attackerPosition.y), xmm_7fffffff7fffffff7fffffff7fffffff));
        const float absX = _mm_cvtss_f32(_mm_and_ps(_mm_load_ss(&attackerPosition.x), xmm_7fffffff7fffffff7fffffff7fffffff));
        if ((absX > absY ? absX : absY) > fCombatClusterChooseDirectionThreshold_uValue_str)
        {
            __m128 originPosition;
            originPosition.m128_f32[0] = origin->position.x;
            originPosition.m128_f32[1] = origin->position.y;
            originPosition.m128_f32[2] = origin->position.z;
            const __m128 displacement = _mm_sub_ps(reference->position, originPosition);

            const float firstProjection = arDirection1.x * displacement.m128_f32[0] +
                                          arDirection1.y * displacement.m128_f32[1] +
                                          arDirection1.z * displacement.m128_f32[2];
            const float secondProjection = arDirection2.x * displacement.m128_f32[0] +
                                           arDirection2.y * displacement.m128_f32[1] +
                                           arDirection2.z * displacement.m128_f32[2];
            preferSecond = firstProjection < secondProjection;
        }
    }

    if (owned)
    {
        BSHandleRefObject& handleRef = owned->handleRef;
        if (((_InterlockedExchangeAdd(&handleRef.refCount, -1) - 1) & 0x3FF) == 0)
            handleRef.DeleteThis();
    }
    return preferSecond;
}
}   // namespace ns_CombatController_ChooseBestMovementDirection

// @f4 0x1408a22e0  game/ai/combat/CombatController.cpp:2081
uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint64_t, uint64_t);

void CombatController_CacheActorHandles(uint64_t self)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x170);
    if (!(value61 != 0)) {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((self + 0x68), self + 0x178);
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(self + 0x6c, self + 0x180);
    }
    *reinterpret_cast<uint32_t*>(self + 0x170) = (*reinterpret_cast<const uint32_t*>(self + 0x170) + 1);
}

// @f4 0x1408a2330  game/ai/combat/CombatController.cpp:2094


// src: PC_PDB_2019 0x1408a2330
void CombatController::UnCacheActorHandles()
{
    if (--uiCacheCount == 0)
    {
        spCachedAttacker = 0;
        spCachedTarget = 0;
    }
}

// @f4 0x1408a2410  game/ai/combat/CombatController.cpp:2118
namespace ns_CombatController_GetBehaviorTree {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, uint64_t aullData, unsigned int auiSize);
}

class BSFixedString {
public:
    const void* pData;

    bool operator==(const BSFixedString& arOther) const {
        return pData == arOther.pData;
    }
};


class CombatBehaviorTreeManager {
public:
    const CombatBehaviorTree* FindTree(const BSFixedString& arTreeName) const;
};

template <class TKey, class TValue>
class BSTScatterTable {
public:
    struct Entry { TKey key; TValue value; Entry* pNext; };
    const Entry* GetEntry(uint32_t i) const { return pEntries ? &pEntries[i] : 0; }
    bool GetAt(const TKey& arKey, TValue& arValue) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        const Entry* pFound = 0;
        if (pEntries) {
            const Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) { pFound = pEntry; break; }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound) arValue = pFound->value;
        return bFound;
    }
    uint64_t unk00; uint32_t unk08; uint32_t uiSize; uint64_t unk10; const Entry* pSentinel; uint64_t unk20; const Entry* pEntries;
};
class CombatController {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    BSTScatterTable<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;

    const CombatBehaviorTree* GetBehaviorTree(const BSFixedString& arTreeName) const;
};
// src: PC_PDB_2019 0x1408a2410
const CombatBehaviorTree* CombatController::GetBehaviorTree(const BSFixedString& arTreeName) const {
    const CombatBehaviorTree* pTree;
    if (BehaviorTreeMap.GetAt(arTreeName, pTree)) return pTree;
    return BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindTree(arTreeName);
}
}   // namespace ns_CombatController_GetBehaviorTree

// @f4 0x1408a24c0  game/ai/combat/CombatController.cpp:2130
namespace ns_CombatController_SetBehaviorTree {
// The table walked by the lookup and the insert: the bucket count, the end of
// every chain and the bucket array.  src: reasoned name
struct CombatBehaviorTreeManager {
    uint32_t unknown00;   // 0x00
    uint32_t bucketCount; // 0x04
    uint64_t unknown08;   // 0x08
    HashEntry* chainEnd;  // 0x10
    uint64_t BehaviorTreeMap_pTerminator;   // 0x18
    HashEntry* buckets;   // 0x20
};

// The object that owns the table; only the field the function touches is
// modelled.  src: reasoned name
struct TableOwner {
    unsigned char unknown00[0x60];  // 0x00
    void* list;                     // 0x60
    unsigned char unknown68[0xe0];  // 0x68
    CombatBehaviorTreeManager table;                // 0x148
};

// The value stored under the key; only the pointer the function hands to the
// owner is modelled.  src: reasoned name
struct TableItem {
    unsigned char unknown00[0x10];  // 0x00
    void* linked;                   // 0x10
};

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern "C" void* BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
extern "C" uint64_t CombatBehaviorTreeManager_FindTree(CombatBehaviorTreeManager* table, const uint64_t* key);
extern "C" void CombatBehaviorController_AbortThreads(void* list, void* linked);
extern "C" bool BSTScatterTableKernel_SetAt_CombatController(CombatBehaviorTreeManager* table, HashEntry* buckets, uint32_t hash, const uint64_t* key,
                              uint64_t* value, uint32_t* foundHash);
extern "C" void BSTScatterTableBase_Rehash_CombatController(CombatBehaviorTreeManager* table);

// Reads the value stored under the key from the bucket the hash selects.
// src: reasoned name
static inline bool HashTable_FindValue(CombatBehaviorTreeManager* table, HashEntry* data, uint32_t hash, const uint64_t* lookupKey,
                                uint64_t* value)
{
    HashEntry* result = 0;
    if (data != 0) {
        HashEntry* entry = &data[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint64_t key = *lookupKey;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->chainEnd);
        }
    }
    bool found = result != 0;
    if (found)
        *value = result->value;
    return found;
}

// Adds the value under the key, growing the table until the insert succeeds.
// src: reasoned name
static inline void HashTable_Insert(CombatBehaviorTreeManager* table, uint32_t hash, const uint64_t* key, uint64_t* value, uint32_t* outHash)
{
    while (!BSTScatterTableKernel_SetAt_CombatController(table, table->buckets, hash, key, value, outHash))
        BSTScatterTableBase_Rehash_CombatController(table);
}

// Registers the item under the key, notifying the owner first when the key was
// already taken by another item.  src: reasoned name
void HashTable_SetValue(TableOwner* owner, const uint64_t* arTreeName, uint64_t apTree)
{
    uint64_t item = apTree;
    CombatBehaviorTreeManager* table = &owner->table;

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *arTreeName, 0);

    uint64_t existing;
    if (!HashTable_FindValue(table, table->buckets, hash, arTreeName, &existing))
        existing = CombatBehaviorTreeManager_FindTree((CombatBehaviorTreeManager*)BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance(), arTreeName);

    if (existing != item) {
        if (existing != 0)
            CombatBehaviorController_AbortThreads(owner->list, ((TableItem*)existing)->linked);

        uint32_t insertHash;
        BSCRC32_GenerateCRC_uint64(&insertHash, *arTreeName, 0);
        HashTable_Insert(table, insertHash, arTreeName, &apTree, &hash);
    }
}
}   // namespace ns_CombatController_SetBehaviorTree

// @f4 0x1408a2600  game/ai/combat/CombatController.cpp:2150
namespace ns_CombatController_ClearBehaviorTree {
// src: PC_PDB_2019 0x1408a2600
// Game/AI/Combat/CombatController.cpp

class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}


// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    // takes the value of every matching entry and keeps the last one
    struct AlwaysMatchExtractValueFunctor
    {
        typedef typename Traits::value_type value_type;
        AlwaysMatchExtractValueFunctor(value_type& arValue) : m_arValue(arValue) {}

        value_type& m_arValue;
    };

    using BSTScatterTableBase<Traits>::Rehash;

    template <class ExtractValueFunctor>
    bool ConditionalRemoveAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
                             ExtractValueFunctor& arFunctor);

    // removes every entry that matches, handing its value to the functor
    bool Remove(const typename Traits::key_type& arKey, typename Traits::value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)arKey, 0);
        AlwaysMatchExtractValueFunctor extractValue(arValue);
        return ConditionalRemoveAt(pEntries, uiHash, arKey, extractValue);
    }
};

struct BSTDefaultScatterTable;

// the table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                 BSTScatterTableDefaultHashPolicy<Key>,
                                                 BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                 8> > mTable;
};

class CombatBehaviorTree
{
public:
    virtual ~CombatBehaviorTree();

    BSFixedString Name;                    // 0x08
    CombatBehaviorTreeNode* pRoot;         // 0x10
};


class CombatController : public CombatEventSource
{
public:
    void ClearBehaviorTree(const BSFixedString& arTreeName);

    CombatGroup* pCombatGroup;                                       // 0x40
    CombatState* pCombatState;                                       // 0x48
    CombatInventory* pCombatInventory;                               // 0x50
    CombatBlackboard* pCombatBlackboard;                             // 0x58
    CombatBehaviorController* pBehaviorController;                   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;     // 0x6c
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;   // 0x70
    int eCurrentStance;   // 0x74, COMBAT_STANCE
    int eDesiredStance;   // 0x78, COMBAT_STANCE
    TESCombatStyle* pCurrentCombatStyle;                             // 0x80
    AITimer UpdateTimer;                                             // 0x88
    float fLowMovementDelta;                                         // 0x90
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;   // 0x98
    CombatAimController* pActiveAimController;                       // 0xb0
    CombatAimController* pCurrentAimController;                      // 0xb8
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;   // 0xc0
    CombatViewController* pActiveViewController;                     // 0xd8
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;   // 0xe0
    CombatArea* pActiveCombatArea;                                   // 0xf8
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;   // 0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;         // 0x118
    CombatTargetSelector* pActiveTargetSelector;                     // 0x120
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;   // 0x128
    BSTHashMap<BSFixedString, const CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;   // 0x140
    unsigned int uiCacheCount;                                       // 0x170
    NiPointer<Actor> spCachedAttacker;                               // 0x178
    NiPointer<Actor> spCachedTarget;                                 // 0x180
    bool bFirstUpdate;                                               // 0x188
    bool bStopCombat;                                                // 0x189
    bool bStoppingCombat;                                            // 0x18a
    bool bPaused;                                                    // 0x18b
    bool bInactive;                                                  // 0x18c
};

void CombatController::ClearBehaviorTree(const BSFixedString& arTreeName)
{
    const CombatBehaviorTree* ppreviousTree = 0;
    if (BehaviorTreeMap.mTable.Remove(arTreeName, ppreviousTree))
    {
        pBehaviorController->AbortThreads(ppreviousTree->pRoot);
    }
}
}   // namespace ns_CombatController_ClearBehaviorTree

// @f4 0x1408a2680  game/ai/combat/CombatController.cpp:2064
namespace ns_CombatController_StartBehaviorController {

struct CombatBehaviorTree
{
    uint8_t pad0[0x10];
    const CombatBehaviorTreeNode* root;
};

struct NiRefObject
{
    virtual void Reserved();
    virtual void Release();
    long m_uiRefCount;
};

struct AttackerScratch
{
    Actor* resolved;
    Actor* attacker;
    Actor* cached;
    uint32_t handle;
    AttackerScratch(const AttackerScratch& rhs_) : resolved((&rhs_.resolved)[0]), attacker((&rhs_.attacker)[0]), cached(rhs_.cached), handle(rhs_.handle) {  }
    AttackerScratch() {}
};

struct CombatController
{
    uint8_t pad0[0x60];
    CombatBehaviorController* pBehaviorController;
    uint32_t hAttacker;
    uint8_t pad6c[0x10c];
    Actor* spCachedAttacker;
    uint8_t pad180[0xb];
    bool bPaused;

    void StartBehaviorController();
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

extern "C" void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
extern "C" int Actor_GetProcessLevel(Actor*);
extern "C" void* BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
extern "C" CombatBehaviorTree* CombatBehaviorTreeManager_FindTree(void*, void*);
extern "C" void CombatBehaviorController_Start(CombatBehaviorController*, const CombatBehaviorTreeNode*) throw();
extern "C" void* BSFixedString_ctor_char(void*, const char*);
extern "C" void BSFixedString_dtor(void*) throw();

void CombatController::StartBehaviorController()
{
    Actor* __restrict spattacker;
    {
        uint32_t handle;
        AttackerScratch scratch;
        BSFixedString combat;
        BSFixedString lowCombat;

        handle = hAttacker;
        scratch.cached = spCachedAttacker;
        const uint32_t* selected = spCachedAttacker != 0 ? &BSUntypedPointerHandle_21_5_hNull : &handle;
        uint32_t value = *selected;
        Actor* cached = spCachedAttacker;
        (&scratch.resolved)[0] = 0;
        (&scratch.handle)[0] = value;
        spattacker = 0;
        Actor* attacker = cached;
        if (value != 0)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&scratch.handle, &scratch);
            auto t1 = scratch.resolved;
            spattacker = t1;
            attacker = t1;
        }

        (&scratch.attacker)[0] = attacker;
        if (!bPaused && attacker != 0)
        {
            int level = Actor_GetProcessLevel(attacker);
            CombatBehaviorTree* tree;
            BSFixedString* name;
            if (level == 0)
            {
                void* key = BSFixedString_ctor_char(&combat, "Combat");
                void* manager = BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
                tree = CombatBehaviorTreeManager_FindTree(manager, key);
                name = &combat;
            }
            else
            {
                void* key = BSFixedString_ctor_char(&lowCombat, "LowCombat");
                void* manager = BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
                tree = CombatBehaviorTreeManager_FindTree(manager, key);
                name = &lowCombat;
            }
            BSFixedString_dtor(name);
            if (tree != 0)
                CombatBehaviorController_Start(pBehaviorController, tree->root);
        }
    }

    if (spattacker != 0)
    {
        NiRefObject* ref = (NiRefObject*)((uint8_t*)spattacker + 0x20);
        long previous = _InterlockedExchangeAdd(&ref->m_uiRefCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
            return ref->Release();
    }
}
}   // namespace ns_CombatController_StartBehaviorController

// @f4 0x1408a27b0  game/ai/combat/CombatController.cpp:1109
namespace ns_CombatController_UpdateAimControllers {
extern float AITimer_fTimer;

class CombatAimController {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void CheckExactAim();
    virtual void GetTargetLocation();
    virtual void Expire();

    uint8_t unk08[0x2c];
    uint32_t Flags;
    float UpdateTimer_fStartTime;
    float UpdateTimer_fTargetTime;
};

__forceinline bool IsBitClear(uint32_t value, uint32_t bit) {
    return ((~(value >> bit)) & 1) != 0;
}

struct CombatController {
    void CombatController_UpdateAimLocation();
    void CombatController_UpdateAimControllers();

    uint8_t unk00[0x98];
    CombatAimController** AimControllerArray_pBuffer;
    uint64_t unka0;
    uint32_t AimControllerArray_iSize;
};

// Expires every effect whose time is up, then compacts the list.
void CombatController::CombatController_UpdateAimControllers() {
    for (uint32_t i = 0; i < AimControllerArray_iSize; ++i) {
        CombatAimController* effect = AimControllerArray_pBuffer[i];
        if (AITimer_fTimer - effect->UpdateTimer_fStartTime >= effect->UpdateTimer_fTargetTime && IsBitClear(effect->Flags, 1)) {
            effect->Expire();
        }
    }
    CombatController_UpdateAimLocation();
}
}   // namespace ns_CombatController_UpdateAimControllers

// @f4 0x1408a2830  game/ai/combat/CombatController.cpp:1074
namespace ns_CombatController_UpdateActiveAimController {
class CombatAimController
{
public:
    enum PRIORITY { PRIORITY_0, PRIORITY_1 };

    uint32_t CalculatePriority(PRIORITY aePriority) const;

    char pad00[0x28];
    PRIORITY eCurrentPriority;      // 0x28
    PRIORITY eDesiredPriority;      // 0x2c
    uint32_t uiFlags;               // 0x30
    uint32_t uiFlags2;              // 0x34

    bool IsActive() const { return (uiFlags2 & 1) != 0; }
    bool IsEnabled() const { return (~(uiFlags2 >> 1)) & 1; }
    bool IsLocked() const { return (uiFlags2 >> 14) & 1; }
};

class CombatController
{
public:
    void UpdateActiveAimController();

    char pad00[0x98];
    CombatAimController** aimData;      // 0x98
    uint32_t aimCapacity;               // 0xa0
    uint32_t pad;
    uint32_t aimSize;                   // 0xa8
    CombatAimController* pActiveAimController;      // 0xb0
    CombatAimController* pCurrentAimController;     // 0xb8
};

// src: PC_PDB_2019 0x1408a2830
void CombatController::UpdateActiveAimController()
{
    CombatAimController* pActive = 0;
    uint32_t uiActivePriority = 0;
    CombatAimController* pCurrent = 0;
    uint32_t uiCurrentPriority = 0;
    for (uint32_t i = 0; i < aimSize; i++)
    {
        CombatAimController* pController = aimData[i];
        if (pController->IsEnabled() && pController->IsActive() && !pController->IsLocked())
        {
            uint32_t uiPriority = pController->CalculatePriority(pController->eDesiredPriority);
            if (uiPriority > uiCurrentPriority)
            {
                uiCurrentPriority = uiPriority;
                pCurrent = pController;
            }
            uiPriority = pController->CalculatePriority(pController->eCurrentPriority);
            if (uiPriority > uiActivePriority)
            {
                uiActivePriority = uiPriority;
                pActive = pController;
            }
        }
    }
    pActiveAimController = pActive;
    pCurrentAimController = pCurrent;
}
}   // namespace ns_CombatController_UpdateActiveAimController

// @f4 0x1408a2c60  game/ai/combat/CombatController.cpp:1314
namespace ns_CombatController_UpdateActiveViewController {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: reasoned (a view controller of a combat controller: its priority at 0x28, its flags at 0x2c)
class CombatViewController
{
public:
    virtual ~CombatViewController();

    char cData[0x20];
    int iPriority;                 // 0x28
    unsigned int bEnabled : 1;     // 0x2c
    unsigned int bFinished : 1;

    bool IsRunning() const { return !bFinished; }
    bool IsEnabled() const { return bEnabled != 0; }
};

class CombatController
{
public:
    void UpdateActiveViewController();

    char cData[0xc0];
    BSTArray<CombatViewController*> ViewControllers;    // 0xc0
    CombatViewController* pActiveViewController;        // 0xd8
};

// Makes the enabled, unfinished view controller with the highest priority (above zero) the active one.
// src: PC_PDB_2019 0x1408a2c60
void CombatController::UpdateActiveViewController()
{
    CombatViewController* pBest = 0;
    int iBestPriority = 0;
    for (BSTArray<CombatViewController*>::const_iterator it = ViewControllers.begin(), itEnd = ViewControllers.end(); it != itEnd; ++it)
    {
        CombatViewController* pController = *it;
        if (pController->IsRunning() && pController->IsEnabled() && pController->iPriority > iBestPriority)
        {
            iBestPriority = pController->iPriority;
            pBest = pController;
        }
    }
    pActiveViewController = pBest;
}
}   // namespace ns_CombatController_UpdateActiveViewController

// @f4 0x1408a2cd0  game/ai/combat/CombatController.cpp:1370
namespace ns_CombatController_UpdateCombatArea {
class CombatArea {
public:
    virtual ~CombatArea();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void CheckStraightLine();
    virtual void GetWorldLocation();
    virtual void SetupPathingRequest();
    virtual void CalculateDistance();
    virtual void Update();

    uint8_t pad08[0x18];
    float fTimer;
    float fInterval;
    uint8_t pad28[0x4];
    bool bActive;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t idx) { return ((T*)this->data)[idx]; }
    const T& operator[](uint32_t idx) const { return ((const T*)this->data)[idx]; }
};

extern float AITimer_fTimer;

class CombatController {
protected:
    void UpdateCombatArea(); // src: PC_PDB_2019 0x1408a2cd0
    void UpdateActiveCombatArea();

    uint8_t pad00[0xe0];
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
};

// src: PC_PDB_2019 0x1408a2cd0
void CombatController::UpdateCombatArea()
{
    for (uint32_t i = 0; i < CombatAreaArray.size; ++i) {
        CombatArea* area = CombatAreaArray[i];
        if (AITimer_fTimer - area->fTimer >= area->fInterval && area->bActive) {
            area->Update();
        }
    }
    UpdateActiveCombatArea();
}
}   // namespace ns_CombatController_UpdateCombatArea

// @f4 0x1408a2d40  game/ai/combat/CombatController.cpp:1397
namespace ns_CombatController_UpdateActiveCombatArea {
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

// src: PC_PDB_2019 (CombatArea: its priority at 0x28 and two flags at 0x2c; names assumed)
class CombatArea
{
public:
    char cData00[0x28];
    int iPriority;      // 0x28
    bool bEnabled;      // 0x2c
    bool bActive;       // 0x2d
};

// src: PC_PDB_2019 (CombatAreaChangedEvent: the attacker whose combat area changed)
class CombatAreaChangedEvent
{
public:
    explicit CombatAreaChangedEvent(Actor* apAttacker) : pAttacker(apAttacker) {}

    Actor* pAttacker;
};

// src: PC_PDB_2019 (CombatEventSource)
class CombatEventSource
{
protected:
    template <class T>
    bool NotifyInternal(T& arEvent);
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
};

// src: PC_PDB_2019 (CombatController, 400 bytes: hAttacker 0x68, hTarget 0x6c, CombatAreaArray 0xe0,
// pActiveCombatArea 0xf8, spCachedAttacker 0x178, spCachedTarget 0x180)
class CombatController : public CombatEventSource
{
public:
    // The attacker: the cached one when there is one, else the attacker handle.
    CombatTargetRef GetAttackerRef() const { return CombatTargetRef(spCachedAttacker, hAttacker); }

    // The attacker, looked up only for the moment.
    Actor* GetAttacker() const
    {
        CombatActorPtr spAttacker(GetAttackerRef());
        return spAttacker;
    }

protected:
    void UpdateActiveCombatArea();

public:
    char cData00[0x68];
    BSPointerHandle<Actor> hAttacker;           // 0x68
    BSPointerHandle<Actor> hTarget;             // 0x6c
    char cData70[0xe0 - 0x70];
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;   // 0xe0
    CombatArea* pActiveCombatArea;              // 0xf8
    char cData100[0x178 - 0x100];
    NiPointer<Actor> spCachedAttacker;          // 0x178
    NiPointer<Actor> spCachedTarget;            // 0x180
};

// Makes the enabled, active area with the highest priority the active one, and tells the listeners when it changes.
// src: PC_PDB_2019 0x1408a2d40
void CombatController::UpdateActiveCombatArea()
{
    CombatArea* pBestArea = 0;
    int iBestPriority = 0;
    const uint32_t uiCount = CombatAreaArray.GetSize();
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        CombatArea* pArea = CombatAreaArray[i];
        if (pArea->bEnabled && pArea->bActive && pArea->iPriority > iBestPriority)
        {
            iBestPriority = pArea->iPriority;
            pBestArea = pArea;
        }
    }
    if (pActiveCombatArea != pBestArea)
    {
        pActiveCombatArea = pBestArea;
        CombatAreaChangedEvent kEvent(GetAttacker());
        NotifyInternal<const CombatAreaChangedEvent>(kEvent);
    }
}
}   // namespace ns_CombatController_UpdateActiveCombatArea

// @f4 0x1408a2e40  game/ai/combat/CombatController.cpp:1338
namespace ns_CombatController_AddCombatArea {

// The heap allocator and the shared array base holding the refcounted pointers.
// src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The object owning the array at +0xe0.  src: reasoned name
struct RefOwner {
    uint8_t pad00[0xe0];        // +0x00
    PointerArray array;         // +0xe0
};

// Appends the refcounted pointer to the owner's array, taking a reference.
// src: reasoned name
void RefOwner_AddRef(RefOwner* self, RefCounted* apCombatArea)
{
    PointerArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity,
                                                  sizeof(RefCounted*));
    if (index != 0xFFFFFFFF) {
        RefCounted** element = (RefCounted**)array->allocator.data + index;
        if (element != NULL) {
            *element = apCombatArea;
            if (apCombatArea != NULL)
                _InterlockedIncrement(&apCombatArea->refCount);
        }
    }
}
}   // namespace ns_CombatController_AddCombatArea

// @f4 0x1408a2eb0  game/ai/combat/CombatController.cpp:1346
namespace ns_CombatController_RemoveCombatArea_TESForm {
class TESForm;
struct Element {
    void** vtable;
    void* field08;
    void* field10;
    void* key;
};

class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
struct CombatController {
    void* field00;
    void* field08;
    void* field10;
    void* Map_pTerminator;
    void* field20;
    void* Map_pTable;
    void* Lock;
    void* field38;
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    void* field68;
    void* field70;
    void* field78;
    TESCombatStyle* pCurrentCombatStyle;
    void* UpdateTimer;
    void* field90;
    void* AimControllerArray_pBuffer;
    void* fielda0;
    void* fielda8;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    void* ViewControllerArray_pBuffer;
    void* fieldc8;
    void* fieldd0;
    CombatViewController* pActiveViewController;
    Element** CombatAreaArray_pBuffer;
    void* fielde8;
    uint32_t CombatAreaArray_iSize;
    void RemoveCombatArea(TESForm* key, unsigned int expected);
};

void CombatController_RemoveCombatArea(CombatController* group, int32_t index);

void CombatController::RemoveCombatArea(TESForm* apOwner, unsigned int auiCombatAreaType)
{
    int32_t found = -1;
    uint32_t i = 0;
    uint32_t count = CombatAreaArray_iSize;
    if (count) {
        do {
            if (found != -1)
                break;
            Element* element = CombatAreaArray_pBuffer[i];
            if (element->key == apOwner) {
                if (!auiCombatAreaType || reinterpret_cast<CombatObjectBase*>(element)->GetObjectType() == auiCombatAreaType)
                    found = i;
            }
            ++i;
        } while (i < count);
    }
    CombatController_RemoveCombatArea(this, found);
}
}   // namespace ns_CombatController_RemoveCombatArea_TESForm

// @f4 0x1408a2f50  game/ai/combat/CombatController.cpp:1354
namespace ns_CombatController_RemoveCombatArea {
// src: reasoned name. An entry told through its virtual at slot 0xd (+0x68) that it is being removed.
class CombatArea {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void CheckStraightLine();
    virtual void GetWorldLocation();
    virtual void SetupPathingRequest();
    virtual void CalculateDistance();
    virtual void Update();
    virtual void OnRemoved();  // slot 0xd
};

// src: reasoned name. The entry list at +0xe0 (block at +0, count at +0x10).
struct RemovedEntryList {
    CombatArea** entries;  // 00
    uint32_t capacity;       // 08
    uint32_t pad0c;          // 0c
    uint32_t count;          // 10

    void BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t removeCount);  // removes entries from the list
};

// src: reasoned name. An owner of the entry list with a current entry at +0xf8.
class CombatController {
public:
    void CombatController_UpdateActiveCombatArea();  // picks a new current entry
    void CombatController_RemoveCombatArea(uint32_t index);

    char unk00[0xe0];
    RemovedEntryList list;  // e0
    CombatArea* pActiveCombatArea;  // f8
};

// Removes the entry at index, telling it first; when it was the current entry, a new one is picked.
void CombatController::CombatController_RemoveCombatArea(uint32_t auiIndex)
{
    if (auiIndex < list.count) {
        CombatArea* entry = list.entries[auiIndex];
        entry->OnRemoved();
        list.BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Remove(auiIndex, 1);
        if (entry == pActiveCombatArea) {
            CombatController_UpdateActiveCombatArea();
        }
    }
}
}   // namespace ns_CombatController_RemoveCombatArea

// @f4 0x1408a3010  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatController_lambda_1fe96049_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatController_lambda_1fe96049_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatController_lambda_1fe96049_operator_call

// @f4 0x1408a3080  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatController_lambda_564fd037_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatController_lambda_564fd037_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatController_lambda_564fd037_operator_call

// @f4 0x1408a30f0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatController_lambda_91941412_operator_call {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t CombatController_lambda_91941412_operator_call(CollisionPairQuery* query, CollisionShapeHeader* arShape)
{
    if (arShape->flags & 0x80) {
        if (Handle(arShape, query->other) != (arShape->flags & 1)) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_91941412_operator_call

// @f4 0x1408a3160  game/ai/AIProcess.h:1380
namespace ns_CombatController_lambda_81c3ab0f_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t CombatController_lambda_81c3ab0f_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_81c3ab0f_operator_call

// @f4 0x1408a3190  game/ai/AIProcess.h:1395
namespace ns_CombatController_lambda_96fd68e5_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t CombatController_lambda_96fd68e5_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_96fd68e5_operator_call

// @f4 0x1408a3270  game/ai/combat/CombatController.cpp:838
namespace ns_SortTargetSelectors {
class CombatTargetSelector
{
public:
    virtual ~CombatTargetSelector();

    uint64_t unk08, unk10;
    uint32_t hTarget_iBits;
    unsigned int priority;   // 0x1c
};

// src: reasoned name (sorts the array of CombatTargetSelector pointers in CombatController::UpdateTarget)
// Puts the selector with the highest priority first.
int CompareTargetSelectors(const CombatTargetSelector* apSelector1, const CombatTargetSelector* apSelector2)
{
    if (apSelector1->priority < apSelector2->priority)
        return 1;
    return apSelector1->priority > apSelector2->priority ? -1 : 0;
}
}   // namespace ns_SortTargetSelectors

// @f4 0x1408a33b0  game/ai/combat/CombatController.cpp:1298
// src: reasoned name. The object visited (virtual slot 5) unless its flag bit 1 is set.
class VisitedUnlessBit1 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Call();  // 05 (reasoned name)

    char unk08[0x24];  // 08
    uint32_t flags;    // 2C
};

// src: reasoned name (one instance of a functor template; the first parameter is the unused functor). Calls the
// object's virtual slot 5 unless flag bit 1 is set; asks to continue.
uint32_t CombatController_lambda_4d0f87c4_operator_call(void* functor, VisitedUnlessBit1* object)
{
    if ((uint8_t)~(object->flags >> 1) & 1) {
        object->Call();
    }
    return 1;
}

// @f4 0x1408a33e0  game/ai/combat/CombatController.cpp:1302
// src: reasoned name. An object with a flags word at +0x2c; virtual slot 5 starts it.
class FlaggedStarter {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Start();  // 05 (reasoned name)

    char unk08[0x24];
    uint32_t flags;  // 2C
};

// Whether flag bit 1 (already started) is clear.
inline bool NeedsStart(FlaggedStarter* object)
{
    return !((object->flags >> 1) & 1);
}

// src: reasoned name. Starts the object unless flag bit 1 says it already has; returns 1.
uint32_t CombatController_lambda_4d0f87c4_helper_func_cdecl(FlaggedStarter* object)
{
    if (NeedsStart(object)) {
        object->Start();
    }
    return 1;
}

// @f4 0x1408a3430  game/ai/combat/CombatController.cpp:1347
// src: reasoned name. An object with a key at +0x18 and a kind (vtable slot 2).
class KeyedKindObject {
public:
    virtual void V00();
    virtual void V01();
    virtual uint32_t GetKind();  // 10

    char unk08[0x10];
    void* key;  // 18
};

// src: reasoned name. A matcher functor holding the wanted kind (zero for any).
struct KindMatcher {
    const uint32_t* wanted;  // 00
};

// src: reasoned name (one instance of a matcher template). Whether the object has the key and the wanted kind.
bool CombatController_lambda_97f61ca6_operator_call(KindMatcher* matcher, KeyedKindObject* const* object, void* key)
{
    KeyedKindObject* candidate = *object;
    if (candidate->key == key && (*matcher->wanted == 0 || candidate->GetKind() == *matcher->wanted)) {
        return true;
    }
    return false;
}

// @f4 0x1408a34d0  game/ai/combat/CombatController.cpp:1527
// src: reasoned name. The part asked (virtual slot 5).
class AskedPart {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool Test(void* argument, float threshold);  // 05 (reasoned name)
};

// src: reasoned name. The object holding the part at +0xf8.
struct PartOwnerF8 {
    char unk00[0xf8];
    AskedPart* part;  // F8
};

// src: reasoned name. A functor holding the owner.
struct PartTestFunctor {
    PartOwnerF8* owner;  // 00
};

// src: reasoned name (one instance of a functor template). 1 when the owner's part passes the test with a zero
// threshold, else 0.
uint32_t CombatController_lambda_7a02edfb_operator_call(PartTestFunctor* functor, void* argument)
{
    return functor->owner->part->Test(argument, 0.0f) ? 1 : 0;
}

// @f4 0x1408a3510  game/ai/combat/CombatController.cpp:1712
namespace ns_CombatController_lambda_7425715b_operator_call {
class VisitedItem;

void CombatPathingRequest_AddAlternatePathStart(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t CombatController_lambda_7425715b_operator_call(VisitedItem* const* const& holder)
{
    CombatPathingRequest_AddAlternatePathStart(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_7425715b_operator_call

// @f4 0x1408a3540  game/ai/combat/CombatController.cpp:1720
namespace ns_CombatController_lambda_af896bd3_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    float m0;
    float m4;
    float m8;
    float mc;
    unsigned char m10;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    void* m0;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    uint8_t padc[0xc];
    float m18;
    float m1c;
    int m20;
};

extern float fCombatPathingObstacleAvoidNodeCost_uValue_str;
void CombatPathingRequest_AddAvoidNode(void*, void*);

int CombatController_lambda_af896bd3_operator_call(Object2* apArg1, Object* arAvoidNode)
{
    StackObj20 tmp;
    if ((arAvoidNode->m10 & 1) != 0)
    {
        float value = arAvoidNode->m0;
        float value2 = arAvoidNode->m4;
        Object3* value3 = apArg1->m0;
        tmp.m20 = 5;
        tmp.m0 = value;
        float value4 = arAvoidNode->m8;
        tmp.m4 = value2;
        float value5 = arAvoidNode->mc;
        tmp.m8 = value4;
        float value6 = fCombatPathingObstacleAvoidNodeCost_uValue_str;
        tmp.m18 = value5;
        tmp.m1c = value6;
        CombatPathingRequest_AddAvoidNode(value3->m0, &tmp);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_af896bd3_operator_call

// @f4 0x1408a35c0  game/ai/combat/CombatController.cpp:1904
namespace ns_CombatController_lambda_9d2c03ea_operator_call {
struct TextSink;

struct TextDestination
{
    TextSink* sink;
};

struct Visitor
{
    TextDestination* destination;
};

struct NamedEntry
{
    uint64_t entryState;
    FixedString name;
};

struct EntryReference
{
    const NamedEntry* entry;
};

const char* BSFixedString_QString(const FixedString* text);
void BGSSaveGameBuffer_SaveString(TextSink* sink, const char* text, bool formatted);

uint32_t CombatController_lambda_9d2c03ea_operator_call(Visitor* visitor, const FixedString* treeName, const EntryReference* ptree)
{
    const char* text = BSFixedString_QString(treeName);
    BGSSaveGameBuffer_SaveString(visitor->destination->sink, text, false);

    const char* name = BSFixedString_QString(&ptree->entry->name);
    BGSSaveGameBuffer_SaveString(visitor->destination->sink, name, false);
    return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_9d2c03ea_operator_call

// @f4 0x1408a3630  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatController_lambda_62bece0d_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x1408a36b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatController_lambda_ff8103a3_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatController_lambda_ff8103a3_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatController_lambda_ff8103a3_operator_call

// @f4 0x1408a3730  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatController_lambda_42c75d95_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatController_lambda_42c75d95_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatController_lambda_42c75d95_operator_call

// @f4 0x1408a37c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatController_lambda_a5b6c6a4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatController_lambda_a5b6c6a4_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatController_lambda_a5b6c6a4_operator_call

// @f4 0x1408a37e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatController_lambda_a5b6c6a4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatController_lambda_a5b6c6a4_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatController_lambda_a5b6c6a4_helper_func_cdecl

// @f4 0x1408a3830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatController_lambda_43a17ecf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatController_lambda_43a17ecf_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatController_lambda_43a17ecf_operator_call

// @f4 0x1408a3880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatController_lambda_43a17ecf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatController_lambda_43a17ecf_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatController_lambda_43a17ecf_helper_func_cdecl

// @f4 0x1408a3900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatController_lambda_d7fcad8f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatController_lambda_d7fcad8f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatController_lambda_d7fcad8f_operator_call

// @f4 0x1408a3950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatController_lambda_d7fcad8f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatController_lambda_d7fcad8f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatController_lambda_d7fcad8f_helper_func_cdecl

// @f4 0x1408a3a10  game/ai/AIProcess.h:1441
namespace ns_CombatController_lambda_38d04cf3_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CombatController_lambda_38d04cf3_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_38d04cf3_operator_call

// @f4 0x1408a3a50  game/ai/AIProcess.h:1453
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t CombatController_lambda_e989368b_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}

// @f4 0x1408a3ae0  game/ai/movement/StaticAvoidNodeManager.h:143
namespace ns_CombatController_lambda_882714d8_operator_call {
struct Result {
    uint64_t unknown000;
};

struct Value {
    int unknown000;
};

struct Object {
    Value* unknown000;
    uint64_t unknown008;
};

extern "C" int BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_67d7e98f(void* context, Result* result);

int CombatController_lambda_882714d8_operator_call(Object* object, void* source, void* apAvoidNodeArray)
{
    Result result;
    result.unknown000 = object->unknown008;
    object->unknown000->unknown000 = BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_67d7e98f(apAvoidNodeArray, &result);
    return object->unknown000->unknown000;
}
}   // namespace ns_CombatController_lambda_882714d8_operator_call

// @f4 0x1408a3b30  game/ai/movement/StaticAvoidNodeManager.h:144
namespace ns_CombatController_lambda_67d7e98f_operator_call {
extern float fCombatPathingObstacleAvoidNodeCost_uValue_str;

struct Msg
{
	float pos[3];
	float pad0;
	char pad1[8];
	float w;
	float extra;
	int type;
};

struct Input
{
	float x, y, z, w;
	uint8_t flags;
};

struct Target
{
	Target* inner;
};

struct Holder
{
	Target* a;
};

struct Owner
{
	Holder* h;
};

void CombatPathingRequest_AddAvoidNode(Target* t, Msg* m);

int CombatController_lambda_67d7e98f_operator_call(Owner* self, Input* arAvoidNode)
{
	if (arAvoidNode->flags & 1) {
		Msg m;
		m.type = 5;
		Target* t = self->h->a;
		m.pos[0] = arAvoidNode->x;
		m.pos[1] = arAvoidNode->y;
		m.pos[2] = arAvoidNode->z;
		m.w = arAvoidNode->w;
		m.extra = fCombatPathingObstacleAvoidNodeCost_uValue_str;
		CombatPathingRequest_AddAvoidNode(t->inner, &m);
	}
	return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_67d7e98f_operator_call

// @f4 0x1408a3bc0  game/ai/AIProcess.h:1441
namespace ns_CombatController_lambda_8c019724_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CombatController_lambda_8c019724_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_CombatController_lambda_8c019724_operator_call

// @f4 0x1408a3c70  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_60 {
    char bytes[0xa0];

    BlockA0_60* CombatMathUtilities_GenericShape_ctor_Box(const void* source);
};

// Copies 0x60 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_60* BlockA0_60::CombatMathUtilities_GenericShape_ctor_Box(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x60);
    return this;
}

// @f4 0x1408a3ca0  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte record whose first 0x14 bytes are copied from a smaller source.
struct BlockA0_14 {
    char bytes[0xa0];

    BlockA0_14* CombatMathUtilities_GenericShape_ctor_Sphere(const void* source);
};

// Copies 0x14 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_14* BlockA0_14::CombatMathUtilities_GenericShape_ctor_Sphere(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x14);
    return this;
}

// @f4 0x1408a3ce0  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Add_CombatArea {
// A reference-counted object: the count at +8.
struct CombatArea
{
	void* m_vtable00;
	volatile long m_refCount;
};

// A counted pointer: taking the object adds a reference.
struct CountedPtr
{
	CountedPtr(CombatArea* a_object) : m_object(a_object)
	{
		if (m_object)
			_InterlockedIncrement(&m_object->m_refCount);
	}

	CombatArea* m_object;
};

// A BSTArray of counted pointers.
struct CountedPtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	uint32_t BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Add_CombatArea(CombatArea* a_object);
};

// Appends a counted pointer to the object; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t CountedPtrArray::BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Add_CombatArea(CombatArea* aP0)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPtr));
	if (index != 0xFFFFFFFF)
		new (static_cast<CountedPtr*>(allocator.data) + index) CountedPtr(aP0);
	return index;
}
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Add_CombatArea

// @f4 0x1408a3d50  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Add_CombatObject {
struct CombatObject {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(CombatObject* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    CombatObject* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Add_CombatObject(RefArray* array, CombatObject* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Add_CombatObject

// @f4 0x1408a3dc0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_CombatTargetSelector {
class CombatTargetSelector;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef CombatTargetSelector* ItemPtr;
typedef int (*ItemOrder)(const CombatTargetSelector*, const CombatTargetSelector*);

// src: PC_PDB_2019 0x1408a3dc0
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_CombatTargetSelector

// @f4 0x1408a3eb0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_CombatTargetSelector {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t ArrayPartitionRecursive_CombatTargetSelector(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_CombatTargetSelector(SortedArray10* arArray, SortCompare10* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        uint32_t pivot = ArrayPartitionRecursive_CombatTargetSelector(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot > 0) {
            ArrayQuickSortRecursive_CombatTargetSelector(arArray, arFunctor, aiLowIndex, pivot - 1);
        }
        if (pivot >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_CombatTargetSelector

// @f4 0x1408a3f40  game/ai/combat/CombatUtilities.h:212
namespace ns_CombatUtilities_CheckBoundDistance_TESObjectREFR_NiPoint3A {
extern "C" {
    float CombatUtilities_CalculateBoundDistanceSquared_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* CombatUtilities_CheckBoundDistance_TESObjectREFR_NiPoint3A(TargetObject* self, void* arArg1, void* arArg2) {
    float result_xmm0 = CombatUtilities_CalculateBoundDistanceSquared_NiPoint3(arArg1, arArg2);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace ns_CombatUtilities_CheckBoundDistance_TESObjectREFR_NiPoint3A

// @f4 0x1408a3fb0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorTree {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorTree

// @f4 0x1408a4200  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatDelegateBase {
template <>
class BSTSmallArrayHeapAllocator<384>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x188];
};


template <class T, class Allocator>
class BSTArray;

template <class T, int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(this->ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T**>(this->ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(this->ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(this->ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1408a4200
template <>
template <>
bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48> >::CopyTo<CombatDelegateBase, BSTSmallArrayHeapAllocator<384> >(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384> >(&arDestArray), uiCapacity, size, sizeof(CombatDelegateBase)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_CombatDelegateBase

// @f4 0x1408a43c0  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatController_CombatPathStartedEvent {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStartedEvent(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatController_CombatPathStartedEvent(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStartedEvent;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatController_CombatPathStartedEvent

// @f4 0x1408a43f0  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatController_CombatPathStateChangeEvent {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStateChangeEvent(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatController_CombatPathStateChangeEvent(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStateChangeEvent;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatController_CombatPathStateChangeEvent

// @f4 0x1408a4420  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStartedEvent {
extern float AITimer_fTimer;  // the current game time, in seconds

// src: reasoned name. The part that keeps a time stamp at +0x68 (stored as raw bits).
struct StampedPart {
    char unk00[0x68];
    uint32_t stampBits;  // 68
};

// src: reasoned name. The object found for the owner: its part at +0x48.
struct StampedObject {
    char unk00[0x48];
    StampedPart* part;  // 48
};

StampedObject* CombatPtr_GetObjectA(void* owner);  // the object for the owner

// src: reasoned name (the second parameter is unused). Stamps the owner's object's part with the current game time.
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStartedEvent(void* arObjectPtr, void* aArgument1)
{
    StampedObject* object = CombatPtr_GetObjectA(arObjectPtr);
    float now = AITimer_fTimer;
    object->part->stampBits = *(uint32_t*)&now;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStartedEvent

// @f4 0x1408a4450  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStateChangeEvent {
extern "C" void* CombatPtr_GetObjectA(void* self);
extern "C" void CombatPathUtilities_StartFollowingPath(void* a, void* b);
extern "C" void CombatController_UpdateStance(void* self);

class Actor;
class CombatPath;
struct CombatPathStateChangeEvent {
    Actor* pAttacker;
    CombatPath* pPath;
    uint32_t uiOldState;
    uint32_t uiNewState;
};

extern "C" void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStateChangeEvent(void* arObjectPtr, CombatPathStateChangeEvent* aArgument1)
{
    void* r = CombatPtr_GetObjectA(arObjectPtr);
    if (aArgument1->uiNewState == 2 && aArgument1->uiOldState != 4) {
        CombatPathUtilities_StartFollowingPath(aArgument1->pAttacker, aArgument1->pPath);
        CombatController_UpdateStance(r);
    }
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatController_CombatPathStateChangeEvent

// @f4 0x1408a4490  bscore/bstarrayalg.h:197
namespace ns_Find_CombatAimController_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_CombatAimController_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatAimController_ArrayEqualFunctor

// @f4 0x1408a44e0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_70ee5077 {
struct Entry {
    char pad[0x30];
    uint32_t id;        // 0x30
    uint32_t flags;     // 0x34

    bool IsBit0() const { return (flags >> 0) & 1; }
    bool IsBit1Clear() const { return (~(flags >> 1)) & 1; }
    bool IsBit4() const { return (flags >> 4) & 1; }
    bool IsBit14() const { return (flags >> 14) & 1; }
};

struct Array {
    Entry** data;     // 0x00
    char pad[0x8];
    uint32_t size;              // 0x10
};

int Find_lambda_70ee5077(Array* arArray, const uint32_t* arValue, uint32_t aiStartIndex) {
    int result = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && result == -1; ++i) {
        Entry* entry = arArray->data[i];
        if (entry->id == *arValue) {
            if (entry->IsBit1Clear() && entry->IsBit0() && !entry->IsBit14()) {
                if (!entry->IsBit4())
                    result = i;
            }
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_70ee5077

// @f4 0x1408a4560  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_7dfa64ad {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t id;
    uint32_t flags;

    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsLive() const { return !((flags >> 1) & 1); }
    bool IsHidden() const { return ((flags >> 4) & 1) != 0; }
    bool IsLocked() const { return ((flags >> 14) & 1) != 0; }
};

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t count;
};

// Returns the index of the first usable entry at or after start whose id matches, or -1.
uint32_t Find_lambda_7dfa64ad(EntryArray* arArray, const uint32_t& arValue, uint32_t aiStartIndex)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < arArray->count && found == 0xFFFFFFFF; ++i) {
        Entry* entry = arArray->entries[i];
        if (entry->id == arValue && entry->IsLive() && entry->IsEnabled() && !entry->IsLocked() && !entry->IsHidden()) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_lambda_7dfa64ad

// @f4 0x1408a45e0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_aa0d22fe {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t id;
    uint32_t flags;

    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsLive() const { return !((flags >> 1) & 1); }
    bool IsHidden() const { return ((flags >> 4) & 1) != 0; }
    bool IsLocked() const { return ((flags >> 14) & 1) != 0; }
};

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t count;
};

// Returns the index of the first usable entry at or after start whose id matches, or -1.
uint32_t Find_lambda_aa0d22fe(EntryArray* arArray, const uint32_t& arValue, uint32_t aiStartIndex)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < arArray->count && found == 0xFFFFFFFF; ++i) {
        Entry* entry = arArray->entries[i];
        if (entry->id == arValue && entry->IsLive() && entry->IsEnabled() && !entry->IsLocked() && !entry->IsHidden()) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_lambda_aa0d22fe

// @f4 0x1408a4660  bscore/bstarrayalg.h:220
namespace ns_Find_CombatAimController_BSTArrayHeapAllocator_CombatAimController {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_CombatAimController_BSTArrayHeapAllocator_CombatAimController(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatAimController_BSTArrayHeapAllocator_CombatAimController

// @f4 0x1408a46b0  bscore/bstarrayalg.h:197
namespace ns_Find_CombatTargetSelector {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_CombatTargetSelector(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatTargetSelector

// @f4 0x1408a4700  bscore/bstarrayalg.h:197
namespace ns_Find_CombatViewController {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_CombatViewController(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatViewController

// @f4 0x1408a4750  bscore/bstarrayalg.h:220
namespace ns_Find_CombatViewController_BSTArrayHeapAllocator_CombatViewController {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_CombatViewController_BSTArrayHeapAllocator_CombatViewController(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatViewController_BSTArrayHeapAllocator_CombatViewController

// @f4 0x1408a47a0  bscore/bstarrayalg.h:197
namespace ns_Find_CombatArea {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_CombatArea(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatArea

// @f4 0x1408a47f0  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_CombatArea_lambda_97f61ca6_BSTArrayHeapAllocator_TESForm {
class Object
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual uint32_t GetType();         // 0x10

    char pad08[0x18 - 0x8];
    uint64_t id;                        // 0x18
};

struct Array
{
    Object** data;            // 0x00
    char pad08[0x10 - 0x8];
    uint32_t size;                      // 0x10
};

// Finds the first object at or after the start index with the id (and, when the type filter is set, the type).
uint32_t Find_NiPointer_CombatArea_lambda_97f61ca6_BSTArrayHeapAllocator_TESForm(Array* arArray, const uint64_t* arValue, uint32_t aiStartIndex, const uint32_t* const* arFunctor)
{
    uint32_t result = 0xffffffff;
    uint32_t count = arArray->size;
    for (uint32_t i = aiStartIndex; i < count && result == 0xffffffff; ++i)
    {
        Object* object = arArray->data[i];
        if (object->id == *arValue)
        {
            if (**arFunctor == 0 || object->GetType() == **arFunctor)
                result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_NiPointer_CombatArea_lambda_97f61ca6_BSTArrayHeapAllocator_TESForm

// @f4 0x1408a48e0  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_CombatArea_BSTArrayHeapAllocator_CombatArea {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_NiPointer_CombatArea_BSTArrayHeapAllocator_CombatArea(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_CombatArea_BSTArrayHeapAllocator_CombatArea

// @f4 0x1408a4930  bscore/bstarrayalg.h:197
namespace ns_Find_CombatObject {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_CombatObject(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CombatObject

// @f4 0x1408a4980  bscore/bstarrayalg.h:197
namespace ns_Find_CombatDelegateBase {
// src: PDB 1.10.155 - Find<CombatDelegateBase, ArrayEqualFunctor, BSTSmallArrayHeapAllocator<48>, CombatDelegateBase>

// src: PDB 1.10.155
struct CombatDelegateBase {
    void* pObjectPtrPointer;
    uint32_t pObjectPtrOffset;
    void* pFunction;
};

// src: PDB 1.10.155
struct SmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    uint32_t padding;
    union {
        CombatDelegateBase Buffer[2];
        CombatDelegateBase* pExternal;
    };
};

// src: PDB 1.10.155
struct CombatDelegateArray {
    SmallArrayCore ExtendedBuffer;
    uint32_t iSize;
};

unsigned int Find_CombatDelegateBase(const CombatDelegateArray* arArray,
                           const CombatDelegateBase* arValue,
                           unsigned int aiStartIndex)
{
    unsigned int iSize = arArray->iSize;
    unsigned int foundIndex = 0xFFFFFFFFu;

    if (aiStartIndex < iSize)
    {
        do
        {
            if (foundIndex != 0xFFFFFFFFu)
                break;

            const SmallArrayCore& core = arArray->ExtendedBuffer;
            const CombatDelegateBase* p_Buffer;
            if ((core.uiUsingInternalBuffer & 0x80000000u) != 0)
                p_Buffer = core.Buffer;
            else
                p_Buffer = core.pExternal;

            const CombatDelegateBase& candidate = p_Buffer[aiStartIndex];
            if (candidate.pObjectPtrPointer == arValue->pObjectPtrPointer &&
                candidate.pObjectPtrOffset == arValue->pObjectPtrOffset &&
                candidate.pFunction == arValue->pFunction)
            {
                foundIndex = aiStartIndex;
            }

            ++aiStartIndex;
        } while (aiStartIndex < iSize);
    }

    return foundIndex;
}
}   // namespace ns_Find_CombatDelegateBase

// @f4 0x1408a4a00  bscore/BSTArray.h:700
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_67d7e98f {
// src: PC_PDB_2019 0x1408a4a00
// BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>::ForEach of the 1.10.155 symbol set
// (Game/AI/Combat/CombatController.cpp): hands every static obstacle node of the array to the
// combat pathing request as a sphere avoid node.

// The preferred area cost of an obstacle avoid node.  src: PDB 1.10.155
extern float fCombatPathingObstacleAvoidNodeCost_uValue_str;

// src: PDB 1.10.155 (20 bytes)
struct StaticAvoidNode
{
    enum FLAGS
    {
        OBSTACLE = 0x1
    };

    NiPoint3 Location;      // 0x00
    float fRadius;          // 0x0C
    uint32_t uiFlags;       // 0x10
};

// src: PDB 1.10.155 (36 bytes)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0x0,
        AVOID_NODE_CYLINDER = 0x1,
        AVOID_NODE_SPHERE_ACTOR = 0x2,
        AVOID_NODE_SPHERE_TARGET = 0x3,
        AVOID_NODE_SPHERE_THREAT = 0x4,
        AVOID_NODE_SPHERE_OBSTACLE = 0x5
    };

    NiPoint3 Point1;            // 0x00
    NiPoint3 Point2;            // 0x0C
    float fRadius;              // 0x18
    float fCost;                // 0x1C
    AVOID_NODE_TYPE eType;      // 0x20
};

// src: PDB 1.10.155 (0x1411edb70)
class CombatPathingRequest
{
public:
    void AddAvoidNode(const BSPathingAvoidNode& arNode);
};

typedef int BSContainer_ForEachResult;
struct SetupPathingRequestFunctor
{
    CombatPathingRequest** apRequest;
    __forceinline void operator()(const NiPoint3& kPoint, float fRadius) const
    {
        BSPathingAvoidNode kAvoidNode;
        kAvoidNode.eType = BSPathingAvoidNode::AVOID_NODE_SPHERE_OBSTACLE;
        kAvoidNode.Point1.x = kPoint.x; kAvoidNode.Point1.y = kPoint.y; kAvoidNode.Point1.z = kPoint.z;
        kAvoidNode.fRadius = fRadius;
        kAvoidNode.fCost = fCombatPathingObstacleAvoidNodeCost_uValue_str;
        (*apRequest)->AddAvoidNode(kAvoidNode);
    }
};
struct AvoidNodeFunctor
{
    const SetupPathingRequestFunctor* arFunctor;
    __forceinline BSContainer_ForEachResult operator()(const StaticAvoidNode& arNode) const
    {
        if ((arNode.uiFlags & StaticAvoidNode::OBSTACLE) != 0)
            (*arFunctor)(arNode.Location, arNode.fRadius);
        return 1;
    }
};

int BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_67d7e98f(BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* aArray, const AvoidNodeFunctor* functor)
{
    StaticAvoidNode* begin;
    if (aArray->size == 0) begin = nullptr; else begin = static_cast<StaticAvoidNode*>(aArray->data);
    StaticAvoidNode* end;
    if (aArray->size == 0) end = nullptr; else end = static_cast<StaticAvoidNode*>(aArray->data) + aArray->size;
    while (begin != end)
    {
        (*functor)(*begin);
        ++begin;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_67d7e98f

// @f4 0x1408a4ac0  bscore/BSTArray.h:700
namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_ForEach_lambda_7425715b {
struct Element
{
    uint8_t unknown000[0x38];
};

struct ElementArray
{
    uint8_t unknown000[0x8];
    Element* begin;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct Callback
{
    void* function;
};

struct Visitor
{
    Callback* callback;
};

void CombatPathingRequest_AddAlternatePathStart(void* function, Element* element);

uint32_t BSTArray_BSPathingStart_BSScrapArrayAllocator_ForEach_lambda_7425715b(ElementArray* array, Visitor* functor)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        CombatPathingRequest_AddAlternatePathStart(functor->callback->function, element);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_ForEach_lambda_7425715b

// @f4 0x1408a4b20  bscore/BSTArray.h:712
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_7a02edfb {

// Combat area: its sixth virtual checks a pathing location. // src: PDB 1.10.155
struct CombatArea
{
    virtual void Unused0() {}
    virtual void Unused1() {}
    virtual void Unused2() {}
    virtual void Unused3() {}
    virtual void Unused4() {}
    virtual unsigned char CheckLocation(const BSPathingNode* apLocation, float aRadius) { return 0; }
};

// CombatController, up to the active combat area pointer. // src: PDB 1.10.155
struct CombatController
{
    char reserved[0xf8];
    CombatArea* pActiveCombatArea;
};

// State captured by CheckMovement's lambda. // src: PDB 1.10.155
struct PathingNodeFunctor
{
    const CombatController* pController;
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>. // src: PDB 1.10.155
struct PathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>::ForEach<lambda> // src: PDB 1.10.155
int BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_7a02edfb(PathingNodeArray* aArray, const PathingNodeFunctor* functor)
{
    BSPathingNode* begin;
    if (aArray->size == 0)
        begin = nullptr;
    else
        begin = reinterpret_cast<BSPathingNode*>(aArray->data);

    BSPathingNode* end;
    if (aArray->size == 0)
        end = nullptr;
    else
        end = reinterpret_cast<BSPathingNode*>(aArray->data) + aArray->size;

    if (begin != end)
    {
        int accepted;
        do
        {
            CombatArea* area = functor->pController->pActiveCombatArea;
            accepted = area->CheckLocation(begin, 0.0f) != 0;
            if (accepted != 1)
                break;
            ++begin;
        } while (begin != end);
        return accepted;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_7a02edfb

// @f4 0x1408a4bd0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8cc20052 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_eef5db3b_lambda_64be11b9(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8cc20052(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_eef5db3b_lambda_64be11b9(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_8cc20052

// @f4 0x1408a4d10  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eef5db3b_lambda_64be11b9 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_eef5db3b_lambda_64be11b9(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_eef5db3b_lambda_64be11b9(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eef5db3b_lambda_64be11b9

// @f4 0x1408a4de0  bscore/BSTScatterTable.h:1505
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_882714d8 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1408a4de0 (the BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,
// BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllocator<
// BSTScatterTableEntry<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTScatterTableDefaultKVStorage> >,8> >::ForEachImpl<
// <lambda_882714d8ed59076d6e645379e08219d5> > instantiation, written under ForEachImpl; the aFunctor parameter name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, bases and layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class CombatPathingRequest;


// src: PDB 1.10.155 (enumerators)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,
        AVOID_NODE_CYLINDER = 1,
        AVOID_NODE_SPHERE_ACTOR = 2,
        AVOID_NODE_SPHERE_TARGET = 3,
        AVOID_NODE_SPHERE_THREAT = 4,
        AVOID_NODE_SPHERE_OBSTACLE = 5
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType)
    {
    }

    NiPoint3 Point1;       // 00
    NiPoint3 Point2;       // 0c
    float fRadius;         // 18
    float fCost;           // 1c
    AVOID_NODE_TYPE eType; // 20
};

// src: PDB 1.10.155 (the size, 0x168)
class CombatPathingRequest
{
public:
    void AddAvoidNode(const BSPathingAvoidNode& arAvoidNode);

    uint8_t unknown000[0x168];
};

extern SettingT<GameSettingCollection> fCombatPathingObstacleAvoidNodeCost;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// It is the lambda of CombatController::SetupPathingRequest, at namespace scope; its call operator runs inside the
// ForEachImpl instance below.
// src: PDB 1.10.155 (the captured member and its kind, the call operator and its parameter)
class lambda_af896bd3fc35f658b9035dded5107d10
{
public:
    lambda_af896bd3fc35f658b9035dded5107d10(CombatPathingRequest*& apRequestArg) : apRequest(apRequestArg) {}

    BSContainer::ForEachResult operator()(const StaticAvoidNode& arAvoidNode) const
    {
        if (arAvoidNode.uiFlags & 1)
        {
            BSPathingAvoidNode avoidNode(arAvoidNode.Location, arAvoidNode.fRadius,
                                         fCombatPathingObstacleAvoidNodeCost.uValue.f,
                                         BSPathingAvoidNode::AVOID_NODE_SPHERE_OBSTACLE);
            apRequest->AddAvoidNode(avoidNode);
        }
        return BSContainer::Continue;
    }

    CombatPathingRequest*& apRequest;
};


// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (members, the size, 0x20)
struct StaticAvoidNodeArray
{
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator> AvoidNodes;
    const BSNavmeshInfo& rNavmeshInfo;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// It is the lambda inside StaticAvoidNodeManager::ForEachAvoidNode's lambda, at namespace scope; its call operator
// runs inside the ForEachImpl instance below.
// src: PDB 1.10.155 (the captured member and its kind, the call operator and its parameter)
class lambda_67d7e98fb3348dfea6a72595baf21870
{
public:
    lambda_67d7e98fb3348dfea6a72595baf21870(const lambda_af896bd3fc35f658b9035dded5107d10& arFunctorArg)
        : arFunctor(arFunctorArg)
    {
    }

    BSContainer::ForEachResult operator()(const StaticAvoidNode& arAvoidNode) const { return arFunctor(arAvoidNode); }

    const lambda_af896bd3fc35f658b9035dded5107d10& arFunctor;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// It is the lambda of StaticAvoidNodeManager::ForEachAvoidNode, at namespace scope; its call operator runs inside
// the ForEachImpl instance below.
// src: PDB 1.10.155 (the captured members and their kinds, the call operator and its parameter)
class lambda_882714d8ed59076d6e645379e08219d5
{
public:
    lambda_882714d8ed59076d6e645379e08219d5(BSContainer::ForEachResult& eresultArg,
                                             const lambda_af896bd3fc35f658b9035dded5107d10& arFunctorArg)
        : eresult(eresultArg), arFunctor(arFunctorArg)
    {
    }

    BSContainer::ForEachResult operator()(const BSNavmeshInfo*, StaticAvoidNodeArray* apAvoidNodeArray) const
    {
        eresult = apAvoidNodeArray->AvoidNodes.ForEach(lambda_67d7e98fb3348dfea6a72595baf21870(arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_af896bd3fc35f658b9035dded5107d10& arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};


// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage> AvoidNodeEntry;
typedef BSTScatterTableTraits<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>,
                              BSTScatterTableHeapAllocator<AvoidNodeEntry>, 8>
    AvoidNodeTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arOther);
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over StaticAvoidNodeManager::ForEachAvoidNode's lambda (src: PDB 1.10.155):
    // the one instance this unit defines; it is written under its FUN_ name.
    void ForEachImpl(const lambda_882714d8ed59076d6e645379e08219d5& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::ForEachImpl(const lambda_882714d8ed59076d6e645379e08219d5& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<AvoidNodeTraits>::ForEachImpl(const lambda_882714d8ed59076d6e645379e08219d5& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_882714d8
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1408a4f50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_CombatBehaviorTree {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A combat behavior tree.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its name at +8)
class CombatBehaviorTree {
public:
    uint64_t pad00;
    BSFixedString name;
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveString  // src: modding community (Buffout 4 PDB)
    void SaveString(const char* string, uint32_t flags);
};

// A hash table: names to combat behavior trees.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TreeTable {
public:
    struct Entry {
        BSFixedString key;
        CombatBehaviorTree* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_9d2c03ea0a9d25c86e5aec29f846fd2d_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_CombatBehaviorTree(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_9d2c03ea0a9d25c86e5aec29f846fd2d_: saves each name with the name of its tree (its type has no name in C++).
struct SaveTreeNames {
    BSContainer::ForEachResult operator()(BSFixedString& name, CombatBehaviorTree*& tree)
    {
        buffer->SaveString(name.QString(), 0);
        buffer->SaveString(tree->name.QString(), 0);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TreeTable::BSTScatterTableBase_ForEachImpl_CombatBehaviorTree<SaveTreeNames>(SaveTreeNames& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CombatBehaviorTree

// @f4 0x1408a5030  bscore/BSTArray.h:740
namespace ns_BSTArray_ForEachReverse_CombatViewController {
struct Cls {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Elem {
    void* vtable;
    uint8_t unk08[0x24];
    uint32_t flags2c;
};

extern "C" int BSTArray_ForEachReverse_CombatViewController(Cls* self)
{
    int32_t i = static_cast<int32_t>(self->count) - 1;
    if (i >= 0) {
        do {
            Elem* elem = static_cast<Elem*>(self->data[i]);
            uint8_t v = static_cast<uint8_t>(elem->flags2c >> 1);
            v = static_cast<uint8_t>(~v);
            if ((v & 1) != 0) {
                void** vt = static_cast<void**>(elem->vtable);
                typedef void (*Fn)(Elem*);
                Fn fn = reinterpret_cast<Fn>(vt[5]);
                fn(elem);
            }
            --i;
        } while (i >= 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEachReverse_CombatViewController

// @f4 0x1408a5080  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CombatController {
struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* endOfChain;

    ScatterEntry* Find(ScatterEntry* entries, uint32_t hash, const uint64_t& key) const
    {
        ScatterEntry* result = 0;
        if (entries)
        {
            ScatterEntry* entry = entries + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != endOfChain);
            }
        }
        return result;
    }

    bool BSTScatterTableKernel_GetAt_CombatController(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint64_t& value) const;
};

bool ScatterTable::BSTScatterTableKernel_GetAt_CombatController(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, uint64_t& aValue) const
{
    const ScatterEntry* entry = Find(apTable, auiHashValue, aKey);
    const bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatController

// @f4 0x1408a51d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CombatDelegateBase_ArrayEqualFunctor_BSTSmallArrayHeapAllocator_48 {
// The key being looked up.  src: reasoned name
struct CombatDelegateBase
{
    uint64_t m_uField00;  // 0x00
    uint32_t m_uField08;  // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint64_t m_uField10;  // 0x10
};

// One element of the array.  src: reasoned name
struct Element
{
    uint64_t m_uField00;  // 0x00
    uint32_t m_uField08;  // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint64_t m_uField10;  // 0x10
};

// The object owning the array.  src: reasoned name
struct ElementOwner
{
    uint32_t m_uFlags;      // 0x00
    uint32_t m_uPad04;      // 0x04
    union
    {
        Element* m_pData;       // 0x08 when allocated
        Element m_aInline[2];   // 0x08 when inline
    };
    uint32_t m_uCount;      // 0x38
};

// src: reasoned name — looks the key up in the array.
bool IsInArray_CombatDelegateBase_ArrayEqualFunctor_BSTSmallArrayHeapAllocator_48(ElementOwner* arArray, CombatDelegateBase* arValue)
{
    uint32_t count = arArray->m_uCount;
    int32_t found = -1;

    for (uint32_t i = 0; i < count; ++i)
    {
        if (found != -1)
            break;

        Element* elements = (arArray->m_uFlags & 0x80000000)
                                ? arArray->m_aInline
                                : arArray->m_pData;
        Element* element = &elements[i];

        if (element->m_uField00 == arValue->m_uField00 &&
            element->m_uField08 == arValue->m_uField08 &&
            element->m_uField10 == arValue->m_uField10)
        {
            found = (int32_t)i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_CombatDelegateBase_ArrayEqualFunctor_BSTSmallArrayHeapAllocator_48

// @f4 0x1408a5250  bscore/bstarrayalg.h:310
struct ConditionKey {
    void* form;
    uint32_t index;
    uint32_t pad0c;
    void* target;
};

struct ConditionKeyArray {
    __forceinline const ConditionKey* Data() const {
        return (capacityFlags & 0x80000000) ? reinterpret_cast<const ConditionKey*>(&storage) : storage.heap;
    }

    bool IsInArray_CombatDelegateBase(const ConditionKey& key) const;

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        ConditionKey* heap;
        uint8_t local[0x30];
    } storage;
    uint32_t size;
};

// Returns whether the array contains key.
bool ConditionKeyArray::IsInArray_CombatDelegateBase(const ConditionKey& key) const {
    uint32_t count = size;
    int32_t index = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (index != -1) {
            break;
        }
        const ConditionKey& entry = Data()[i];
        if (entry.form == key.form && entry.index == key.index && entry.target == key.target) {
            index = i;
        }
    }
    return index != -1;
}

// @f4 0x1408a5690  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BSTSmallArray_CombatDelegateBase_2 {
struct TableKey { uint64_t value; };
struct TableValue { void* object; };

struct TableEntry
{
    TableKey key;
    TableValue value;
    TableEntry* next;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(TableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

struct ScatterTable
{
    uint32_t capacityLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    TableEntry* chainEnd;
    MemoryManager* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_KillTable_uint_BSTSmallArray_CombatDelegateBase_2(void (*dispose)(TableKey&, TableValue&), bool releaseStorage);
};

void ScatterTable::BSTScatterTableBase_KillTable_uint_BSTSmallArray_CombatDelegateBase_2(void (*aFunctor)(TableKey&, TableValue&), bool abFreeMemory)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            FreeEntries(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    nextFree = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTSmallArray_CombatDelegateBase_2

// @f4 0x1408a5750  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatController {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_CombatController(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatController

// @f4 0x1408a5810  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatController_2 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_CombatController_2(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatController_2

// @f4 0x1408a58d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTSmallArray_CombatDelegateBase_2_BSContainer {
struct ArrayStorageMode
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        uint64_t inlineData[6];
    };

    void* Data()
    {
        if (capacityAndFlags & 0x80000000u)
            return inlineData;
        return heapData;
    }
};

struct ArrayElementState
{
    uint32_t count;
};

struct BucketValue
{
    ArrayStorageMode storage;
    ArrayElementState elements;
};

struct Bucket
{
    uint64_t key;
    BucketValue* value;
    Bucket* next;
};

struct BucketTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* endOfChain;
    void* allocator;
    Bucket* buckets;

    void BSTScatterTableBase_KillTable_BSTSmallArray_CombatDelegateBase_2_BSContainer(void*, bool releaseBuckets);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ArrayStorageMode*);
void BSTArrayBase_dtor(ArrayElementState*);

inline void FreeTableMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

inline void DestroyBucketValue(BucketValue* value)
{
    if (value->storage.Data())
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&value->storage);
        value->elements.count = 0;
    }
    BSTArrayBase_dtor(&value->elements);
}

void BucketTable::BSTScatterTableBase_KillTable_BSTSmallArray_CombatDelegateBase_2_BSContainer(void*, bool abFreeMemory)
{
    Bucket* bucket = buckets;
    if (bucket)
    {
        for (uint32_t remaining = capacity; remaining; ++bucket)
        {
            --remaining;
            if (bucket->next)
            {
                BucketValue* value = bucket->value;
                if (value)
                {
                    DestroyBucketValue(value);
                    FreeTableMemory(value);
                }
                bucket->next = 0;
            }
        }
        if (abFreeMemory)
        {
            FreeTableMemory(buckets);
            capacity = 0;
            buckets = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeHint = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTSmallArray_CombatDelegateBase_2_BSContainer

// @f4 0x1408a59f0  game/ai/combat/CombatObject.h:46
namespace ns_CombatObjectT_Load_CombatObject_CombatAimController {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatObjectT_Load_CombatObject_CombatAimController(ResultSource* apLoadGameBuffer, ResultValue** arpCombatObject)
{
    *arpCombatObject = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatObjectT_Load_CombatObject_CombatAimController

// @f4 0x1408a5a10  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatArea {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatArea(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatArea

// @f4 0x1408a5a50  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatObject_NiPointer {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatObject_NiPointer(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatObject_NiPointer

// @f4 0x1408a5a90  game/ai/combat/CombatObject.h:46
namespace ns_CombatObjectT_Load_CombatObject_CombatTargetSelector {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatObjectT_Load_CombatObject_CombatTargetSelector(ResultSource* apLoadGameBuffer, ResultValue** arpCombatObject)
{
    *arpCombatObject = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatObjectT_Load_CombatObject_CombatTargetSelector

// @f4 0x1408a5ab0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatTargetSelector_NiPointer {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatTargetSelector_NiPointer(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatTargetSelector_NiPointer

// @f4 0x1408a5af0  game/ai/combat/CombatObject.h:46
namespace ns_CombatObjectT_Load_CombatViewController {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatObjectT_Load_CombatViewController(ResultSource* apLoadGameBuffer, ResultValue** arpCombatObject)
{
    *arpCombatObject = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatObjectT_Load_CombatViewController

// @f4 0x1408a6310  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_CombatTargetSelector(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_CombatTargetSelector(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_CombatTargetSelector(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_CombatTargetSelector(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_CombatTargetSelector(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_CombatTargetSelector(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x1408a63b0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_CombatAimController_ArrayEqualFunctor {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_CombatAimController_ArrayEqualFunctor(ListedItemArray* arArray, ListedItem* const* arValue)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(arArray->data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (arArray->data) {
                arArray->size = 0;
            }
        } else {
            arArray->MoveItems(arArray->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --arArray->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace ns_RemoveFirstEqual_CombatAimController_ArrayEqualFunctor

// @f4 0x1408a6450  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_CombatAimController {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_CombatAimController(ListedItemArray* arArray, ListedItem* const* arValue)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(arArray->data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (arArray->data) {
                arArray->size = 0;
            }
        } else {
            arArray->MoveItems(arArray->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --arArray->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace ns_RemoveFirstEqual_CombatAimController

// @f4 0x1408a64f0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_CombatTargetSelector_ArrayEqualFunctor {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_CombatTargetSelector_ArrayEqualFunctor(ListedItemArray* arArray, ListedItem* const* arValue)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(arArray->data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (arArray->data) {
                arArray->size = 0;
            }
        } else {
            arArray->MoveItems(arArray->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --arArray->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace ns_RemoveFirstEqual_CombatTargetSelector_ArrayEqualFunctor

// @f4 0x1408a6590  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_CombatTargetSelector {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_CombatTargetSelector(ListedItemArray* arArray, ListedItem* const* arValue)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(arArray->data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (arArray->data) {
                arArray->size = 0;
            }
        } else {
            arArray->MoveItems(arArray->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --arArray->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace ns_RemoveFirstEqual_CombatTargetSelector

// @f4 0x1408a6630  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_CombatViewController_ArrayEqualFunctor {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_CombatViewController_ArrayEqualFunctor(ListedItemArray* arArray, ListedItem* const* arValue)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = arArray->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(arArray->data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (arArray->data) {
                arArray->size = 0;
            }
        } else {
            arArray->MoveItems(arArray->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --arArray->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace ns_RemoveFirstEqual_CombatViewController_ArrayEqualFunctor

// @f4 0x1408a66d0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_CombatViewController {
struct PathNode;

struct NodeArray
{
    PathNode** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArrayBase_MoveItems(uint32_t* count, PathNode** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t stride);

bool RemoveFirstEqual_CombatViewController(NodeArray* arArray, PathNode* const& arValue)
{
    uint32_t& count = arArray->count;
    const uint32_t length = count;
    int32_t found = -1;
    uint32_t index = 0;
    if (length)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != -1)
                break;
            PathNode* const* entry = reinterpret_cast<PathNode* const*>(
                reinterpret_cast<const uint8_t*>(arArray->entries) + byteOffset);
            if (*entry == arValue)
                found = index;
            ++index;
            byteOffset += sizeof(PathNode*);
        } while (index < length);

        if (found != -1)
        {
            if (length == 1)
            {
                if (arArray->entries)
                    count = 0;
            }
            else
            {
                BSTArrayBase_MoveItems(&count, arArray->entries, found, found + 1,
                              length - found - 1, sizeof(PathNode*));
                --count;
            }
        }
    }
    return found != -1;
}
}   // namespace ns_RemoveFirstEqual_CombatViewController

// @f4 0x1408a6770  bscore/bstarrayalg.h:409
// RemoveFirstEqual_CombatObject: removes the first element equal to the given pointer from a pointer array;
// returns whether one was found.

struct PointerBSTArray
{
    bool RemoveFirstEqual_CombatObject(void* const* a_item);
    void BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Remove(uint32_t a_index, uint32_t a_count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PointerBSTArray::RemoveFirstEqual_CombatObject(void* const* a_item)
{
    int found = -1;
    for (uint32_t i = 0; i < base.size && found == -1; ++i) {
        if (static_cast<void**>(allocator.data)[i] == *a_item) {
            found = i;
        }
    }
    if (found != -1) {
        BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Remove(found, 1);
    }
    return found != -1;
}

// @f4 0x1408a67e0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_NiPointer_CombatObject {
class CombatObject;


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return (T*)this->data; }
    T& operator[](uint32_t aIndex) { return GetData()[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return GetData()[aIndex]; }

    void Remove(uint32_t aIndex, uint32_t aCount);
};

// src: PC_PDB_2019 0x1408a67e0
template <class T, class Allocator, class U>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const U& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arArray[i] == arValue) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        arArray.Remove(index, 1);
    }
    return index != (uint32_t)-1;
}

template bool RemoveFirstEqual<NiPointer<CombatObject>, BSTArrayHeapAllocator, CombatObject*>(
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>&, CombatObject* const&);
}   // namespace ns_RemoveFirstEqual_NiPointer_CombatObject

// @f4 0x1408a6850  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CombatController {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntrya6850
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntrya6850* m_next;     // 10

	ScatterEntrya6850(const BSFixedString& a_key, void* const& a_value, ScatterEntrya6850* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_CombatController(ScatterEntrya6850* a_entry, ScatterEntrya6850* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTablea6850
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntrya6850* m_eolPtr;   // 10

	ScatterEntrya6850* BSTScatterTableKernel_GetNewEntry_CombatController(ScatterEntrya6850* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntrya6850* Find(ScatterEntrya6850* a_start, const BSFixedString& a_key) const
	{
		ScatterEntrya6850* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_CombatController(ScatterEntrya6850* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTablea6850::BSTScatterTableKernel_SetAt_CombatController(ScatterEntrya6850* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntrya6850* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntrya6850(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntrya6850* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntrya6850* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatController(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntrya6850* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_CombatController(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntrya6850* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntrya6850), entry, sizeof(ScatterEntrya6850));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_CombatController(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatController

// @f4 0x1408a69c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_CombatController {
void BSTScatterTableBase_Rehash_CombatController(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_CombatController(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_CombatController(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatController(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CombatController(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatController

// @f4 0x1408a6a70  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSPathingStart_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSPathingStart_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSPathingStart_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSPathingStart_ctor

// @f4 0x1408a6aa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CombatAimController_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_ctor

// @f4 0x1408a6ac0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_ctor

// @f4 0x1408a6ae0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CombatViewController_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_ctor

// @f4 0x1408a6b00  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_ctor

// @f4 0x1408a6b20  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_ctor

// @f4 0x1408a6b40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSPathingStart_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSPathingStart_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_ctor

// @f4 0x1408a6b70  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray180* BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_ctor(SmallArray180* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_ctor

// @f4 0x1408a6e30  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_CombatBehaviorTree_ctor_CombatController {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_CombatBehaviorTree_ctor_CombatController(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_CombatBehaviorTree_ctor_CombatController

// @f4 0x1408a6e60  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_CombatController(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_CombatController(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x1408a6f40  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_CombatDelegateBase_16_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray180* BSTSmallArray_CombatDelegateBase_16_ctor(SmallArray180* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTSmallArray_CombatDelegateBase_16_ctor

// @f4 0x1408a6f80  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatPathStartedEvent_ctor {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void CombatPtr_ctor(Object* object, uint64_t value, uint64_t source);

Object* CombatDelegate_void_cdecl_CombatPathStartedEvent_ctor(Object* object, uint64_t apObject, uint64_t apFunction)
{
    CombatPtr_ctor(object, apObject, apFunction);
    object->unknown010 = apFunction;
    return object;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatPathStartedEvent_ctor

// @f4 0x1408a6fb0  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatPathStateChangeEvent_ctor {
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_void_cdecl_CombatPathStateChangeEvent_ctor(TargetObject* self, void* apObject, void* apFunction) {
    CombatPtr_ctor(self);
    (self)->unk_field_2 = apFunction;
    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatPathStateChangeEvent_ctor

// @f4 0x1408a70f0  game/ai/combat/CombatArea.h:102
namespace ns_CombatAreaShape_ctor {
extern long NiRefObject_ms_uiObjects;
struct NiRefObject
{
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    uint32_t refCount;
};
struct __declspec(align(16)) ShapeData { float values[40]; };
struct Extent2 { Extent2() : minX(-3.402823466e+38f), minY(-3.402823466e+38f) {} float minX; float minY; };

struct B1 : NiRefObject { B1(void* o) : unk18(0), owner(o) {} virtual ~B1(); void* owner; void* unk18; Extent2 ext; };
struct CombatAreaShape : B1
{
    CombatAreaShape(void* owner, void* extra, const ShapeData* shape);
    virtual ~CombatAreaShape();
    uint32_t type; uint8_t flagA; uint8_t flagB; ShapeData data; void* extra;
};
// src: CombatAreaShape, named by its vtable symbol
CombatAreaShape::CombatAreaShape(void* apCombatController, void* apSpace, const ShapeData* arShape)
    : B1(apCombatController), type(1), flagA(1), flagB(1), data(*arShape), extra(apSpace) {}
}   // namespace ns_CombatAreaShape_ctor

// @f4 0x1408a7220  game/ai/combat/combatdelegate.h:30
namespace ns_CombatDelegateBase_ctor_CombatController {
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegateBase_ctor_CombatController(TargetObject* self, void* apObject, void* apFunction) {
    CombatPtr_ctor(self);
    (self)->unk_field_2 = apFunction;
    return self;
}
}   // namespace ns_CombatDelegateBase_ctor_CombatController

// @f4 0x1408a7300
namespace ns_BSScrapArray_BSPathingStart_dtor {

// src: reasoned name. One 0x38-byte item of the array, destroyed through 0x1424891c0.
struct ScrapItem38 {
    char bytes[0x38];
};

void BSPathingLocation_dtor(ScrapItem38* item);                  // the item's destructor
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // BSScrapArrayAllocator::Deallocate
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor

// A BSTArray of 0x38-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapItemArray38 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (the destructor of a BSScrapArray<T> with 0x38-byte items, one instance of the template,
// written out as a free function). Destroys every item, frees the block, then runs the base destructor.
void BSScrapArray_BSPathingStart_dtor(ScrapItemArray38* array)
{
    ScrapItem38* items = static_cast<ScrapItem38*>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            BSPathingLocation_dtor(items);
        }
        BSScrapArrayAllocator_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSScrapArray_BSPathingStart_dtor

// @f4 0x1408a7360  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_dtor {
struct CombatAimController;  // CombatAimController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatAimController*, BSTArrayHeapAllocator>
struct CombatAimControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatAimController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatAimControllerPtrArray::BSTArray_CombatAimController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_dtor

// @f4 0x1408a73a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_dtor {
struct CombatTargetSelector;  // CombatTargetSelector
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator>
struct CombatTargetSelectorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetSelectorPtrArray::BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_dtor

// @f4 0x1408a73e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_dtor {
struct CombatViewController;  // CombatViewController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatViewController*, BSTArrayHeapAllocator>
struct CombatViewControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatViewController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatViewControllerPtrArray::BSTArray_CombatViewController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_dtor

// @f4 0x1408a7420  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_dtor

// @f4 0x1408a7490  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_dtor

// @f4 0x1408a7500  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_dtor {
struct NavigationLocation
{
    float x;
    float y;
    float z;
    const void* cell;
    const void* mesh;
    const void* triangle;
    void* meshReference;
    uint32_t triangleIndex;
};

struct ScrapHeap;

struct LocationAllocator
{
    ScrapHeap* heap;
    NavigationLocation* entries;
    uint32_t capacity;
};

struct LocationArray
{
    LocationAllocator allocator;
    BSTArrayBase count;

    void BSTArray_BSPathingStart_BSScrapArrayAllocator_dtor();
};

void BSPathingLocation_dtor(NavigationLocation* location);
void BSScrapArrayAllocator_Deallocate(LocationAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* count);

void LocationArray::BSTArray_BSPathingStart_BSScrapArrayAllocator_dtor()
{
    NavigationLocation* entry = allocator.entries;
    if (entry) {
        uint32_t entryCount = count.size;
        if (entryCount) {
            size_t remaining = entryCount;
            do {
                BSPathingLocation_dtor(entry);
                ++entry;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(&allocator);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_dtor

// @f4 0x1408a7560  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_dtor {
// BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray::BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_dtor

// @f4 0x1408a7700  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatDelegateBase {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_CombatDelegateBase(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CombatDelegateBase(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_CombatDelegateBase(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatDelegateBase

// @f4 0x1408a77c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatController {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_CombatController(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_CombatController(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_CombatController(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatController

// @f4 0x1408a7890  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatController_2 {
// Memory manager's instance storage and its initialization fence. // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// A key/value node in a scatter-table bucket chain. // src: PDB 1.10.155
struct BSTScatterTableEntry
{
    BSFixedString Key;
    CombatBehaviorTree const* Value;
    BSTScatterTableEntry* pNext;
};

// Header of the scatter table used by the combat behavior tree map. // src: PDB 1.10.155
struct BSTScatterTableBase
{
    char Reserved[4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    char Reserved2[0x10];
    BSTScatterTableEntry* pTable;
};

// Destroys one node's key and value without freeing the node. // src: PDB 1.10.155
extern void BSTScatterTableKernel_NoOpFunctor_CombatController_2(BSFixedString* aKey, CombatBehaviorTree const** aValue);

// Returns a block to the game's memory manager. // src: PDB 1.10.155
extern void MemoryManager_Deallocate(unsigned char* aPool, void* aBlock, bool aDiscard);

// Brings the memory manager's initialization state up to date. // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* aPool, unsigned int* aFence);

// Releases a fixed string's reference. // src: PDB 1.10.155
extern void BSFixedString_dtor(BSFixedString* aString);

// BSTScatterTableBase<BSFixedString, CombatBehaviorTree const*>::~BSTScatterTableBase() // src: PDB 1.10.155
void BSTScatterTableBase_dtor_CombatController_2(BSTScatterTableBase* thisTable)
{
    BSTScatterTableEntry* pTable = thisTable->pTable;
    if (pTable != nullptr)
    {
        for (unsigned int i = thisTable->uiSize; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_CombatController_2(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        BSTScatterTableEntry* pAllocated = thisTable->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pAllocated, false);
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->pTable = nullptr;
        thisTable->uiLastFree = 0;
    }
    else
    {
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatController_2

// @f4 0x1408a7a10
namespace ns_BSTSmallArray_CombatDelegateBase_16_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_CombatDelegateBase_16_dtor(SmallArray180* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTSmallArray_CombatDelegateBase_16_dtor

// @f4 0x1408a7ae0  game/ai/combat/CombatEvent.inl:41
namespace ns_CombatEventSource_dtor {
void BSTScatterTableBase_KillTable_BSTSmallArray_CombatDelegateBase_2_BSContainer(void*, void*, int);
void BSTScatterTableBase_dtor_CombatDelegateBase(void*);

void CombatEventSource_dtor(void* apArg1)
{
    {
        uint64_t value;
        BSTScatterTableBase_KillTable_BSTSmallArray_CombatDelegateBase_2_BSContainer((uint8_t*)apArg1 + 8, &value, 0);
    }
    BSTScatterTableBase_dtor_CombatDelegateBase((uint8_t*)apArg1 + 8);
}
}   // namespace ns_CombatEventSource_dtor

// @f4 0x1408a7b30  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatArea_operator_assign_CombatController {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatArea_operator_assign_CombatController(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatArea_operator_assign_CombatController

// @f4 0x1408a7b70  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatObject_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatObject_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatObject_operator_assign

// @f4 0x1408a7bb0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatTargetSelector_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatTargetSelector_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatTargetSelector_operator_assign

// @f4 0x1408a7fb0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BSTSmallArray {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ArrayBlock
{
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t size;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(ArrayBlock* block);
void BSTArrayBase_dtor(uint32_t* size);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

int BSContainer_HashMapDeleter_operator_call_BSTSmallArray(void* unused, void* unused2, ArrayBlock* apItem)
{
    if (apItem != nullptr)
    {
        void* data;
        if ((apItem->flags & 0x80000000) != 0)
            data = (uint8_t*)apItem + 8;
        else
            data = apItem->data;

        if (data != nullptr)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(apItem);
            apItem->size = 0;
        }

        BSTArrayBase_dtor(&apItem->size);

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BSTSmallArray

// @f4 0x1408a8040
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_384 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_384(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_384

// @f4 0x1408a8090
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatController {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatController(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatController

// @f4 0x1408a80f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatController_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatController_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatController_2

// @f4 0x1408a8150
namespace ns_NiPointer_CombatArea_scalar_deleting_dtor {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_CombatArea_scalar_deleting_dtor(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_NiPointer_CombatArea_scalar_deleting_dtor

// @f4 0x1408a81c0
namespace ns_NiPointer_CombatObject_scalar_deleting_dtor {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_CombatObject_scalar_deleting_dtor(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_NiPointer_CombatObject_scalar_deleting_dtor

// @f4 0x1408a8230
namespace ns_BSPathingStart_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* BSPathingStart_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPathingStart_scalar_deleting_dtor

// @f4 0x1408a8290
namespace ns_CombatArea_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct CombatArea;
void CombatArea_dtor(CombatArea* area);

struct CombatArea
{
    CombatArea* CombatArea_scalar_deleting_dtor(uint32_t deletionFlags);
};

CombatArea* CombatArea::CombatArea_scalar_deleting_dtor(uint32_t deletionFlags)
{
    CombatArea_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatArea_scalar_deleting_dtor

// @f4 0x1408a82f0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatArea_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatAreaShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatArea_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1408a8350
namespace ns_CombatBehaviorController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorController_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorController_scalar_deleting_dtor

// @f4 0x1408a83b0
namespace ns_CombatBlackboard_scalar_deleting_dtor {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct CombatBlackboard
{
    void CombatBlackboard_dtor();
    CombatBlackboard* CombatBlackboard_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: destroys the object and frees it when bit 0 of the flags is set.
CombatBlackboard* CombatBlackboard::CombatBlackboard_scalar_deleting_dtor(uint32_t flags)
{
    CombatBlackboard_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatBlackboard_scalar_deleting_dtor

// @f4 0x1408a8410
namespace ns_CombatInventory_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatInventory_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatInventory_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatInventory_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatInventory_scalar_deleting_dtor

// @f4 0x1408a8470
namespace ns_CombatState_scalar_deleting_dtor {
struct CombatState; // src: PDB 1.10.155

extern void CombatState_dtor(CombatState *thisPtr); // CombatState::~CombatState // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char *param1, unsigned int *param2); // MemoryManager::UpdateInitState // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *param1, CombatState *thisPtr, bool param3); // MemoryManager::Deallocate // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

CombatState *CombatState_scalar_deleting_dtor(CombatState *thisPtr, int isDeallocate) // src: PDB 1.10.155
{
    CombatState_dtor(thisPtr);
    if (isDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_CombatState_scalar_deleting_dtor

// @f4 0x1408a8500  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_CombatAimController_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_Add

// @f4 0x1408a8560  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_Add

// @f4 0x1408a85c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_CombatViewController_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_Add

// @f4 0x1408a8620  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Add {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};


class CombatDelegateArray : public BSTSmallArrayHeapAllocator<384>
{
public:
    BSTArrayBase base;

    uint32_t BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Add(const CombatDelegateBase& aValue);
};

// src: PC_PDB_2019 0x1408a8620
uint32_t CombatDelegateArray::BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Add(const CombatDelegateBase& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(CombatDelegateBase));
    if (index != 0xffffffff)
    {
        CombatDelegateBase* element = &((CombatDelegateBase*)GetData())[index];
        if (element)
            *element = aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Add

// @f4 0x1408a86b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_CombatAimController_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1408a86f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1408a8730  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_CombatViewController_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1408a8770  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1408a87b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1408a87f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatDelegateBase_384 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CombatDelegateBase_384(SmallArray180* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x180>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x18);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatDelegateBase_384

// @f4 0x1408a8830  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 384); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Allocate

// @f4 0x1408a8840  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatController {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatController(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatController

// @f4 0x1408a8950  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_Clear {
struct CombatAimController;  // CombatAimController

// BSTArray<CombatAimController*, BSTArrayHeapAllocator>
struct CombatAimControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatAimControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_Clear

// @f4 0x1408a8980  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_Clear {
struct CombatTargetSelector;  // CombatTargetSelector

// BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator>
struct CombatTargetSelectorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetSelectorPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_Clear

// @f4 0x1408a89b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_Clear {
struct CombatViewController;  // CombatViewController

// BSTArray<CombatViewController*, BSTArrayHeapAllocator>
struct CombatViewControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatViewControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_Clear

// @f4 0x1408a89e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Clear {
// Reference-counted combat area: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct CombatArea
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
struct CombatAreaArray;
void BSTArrayHeapAllocator_Deallocate(CombatAreaArray* apArray);

// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct CombatAreaArray
{
    CombatArea** pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Clear(CombatAreaArray* this_, bool abFreeMemory)
{
    CombatArea** pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                CombatArea* pObject = *pBuffer;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Clear

// @f4 0x1408a8a60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Clear {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    uint32_t m_uiRefCount;              // 0x08
};

template <class T>
class SmartPointer
{
public:
    ~SmartPointer()
    {
        T* object = pointer;
        if (object && AtomicDecrement((long*)&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    T* pointer;
};

typedef SmartPointer<NiRefObject> Pointer;

class PointerArray : public BSTArrayHeapAllocator
{
public:
    void BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Clear(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

// Releases every element, optionally frees the block, and empties the array.
void PointerArray::BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
    Pointer* element = (Pointer*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Pointer();
        if (abFreeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Clear

// @f4 0x1408a8ae0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_Clear {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSPathingStart_BSScrapArrayAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_Clear

// @f4 0x1408a8b50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Clear {
// BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

struct SmallArray {
    void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray::BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_Clear

// @f4 0x1408a8b90  game/ai/combat/CombatArea.h:76
void CombatArea_ClearCombatController(void* rcx)
{
    *(void* *)&((fields::CombatArea *)rcx)->pCombatController = nullptr;
}

// @f4 0x1408a8ba0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_CombatAimController_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}

// @f4 0x1408a8bb0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_CombatTargetSelector()
{
}

// @f4 0x1408a8bc0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_CombatViewController()
{
}

// @f4 0x1408a8bd0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_CombatArea {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*> construct range, one instance of the template). Value-initializes count items
// from index start (null pointers).
void BSTArray_ConstructDefaultItems_CombatArea(PointerArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** items = static_cast<void**>(array->data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (&items[i]) void*();
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatArea

// @f4 0x1408a8c00  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_CombatObject {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*> construct range, one instance of the template). Value-initializes count items
// from index start (null pointers).
void BSTArray_ConstructDefaultItems_CombatObject(PointerArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** items = static_cast<void**>(array->data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (&items[i]) void*();
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatObject

// @f4 0x1408a8c30  bscore/BSTArray.inl:1313
struct BSTArray_ConstructDefaultItems_CombatDelegateBase_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
};

struct BSTArray_ConstructDefaultItems_CombatDelegateBase_Element {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" void BSTArray_ConstructDefaultItems_CombatDelegateBase(BSTArray_ConstructDefaultItems_CombatDelegateBase_Array* self, uint32_t index, uint32_t count)
{
    BSTArray_ConstructDefaultItems_CombatDelegateBase_Element* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<BSTArray_ConstructDefaultItems_CombatDelegateBase_Element*>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        base = static_cast<BSTArray_ConstructDefaultItems_CombatDelegateBase_Element*>(self->data);
    }
    BSTArray_ConstructDefaultItems_CombatDelegateBase_Element* elem = reinterpret_cast<BSTArray_ConstructDefaultItems_CombatDelegateBase_Element*>(
        reinterpret_cast<uint8_t*>(base) + static_cast<uint64_t>(index) * 0x18);
    if (count != 0) {
        uint64_t n = count;
        do {
            if (elem != nullptr) {
                elem->unk00 = 0;
                elem->unk08 = 0xFFFFFFFFU;
                elem->unk10 = 0;
            }
            elem = reinterpret_cast<BSTArray_ConstructDefaultItems_CombatDelegateBase_Element*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            --n;
        } while (n != 0);
    }
}

// @f4 0x1408a8c80  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_CombatController {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_CombatController(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CombatController

// @f4 0x1408a8cd0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Deallocate {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Deallocate

// @f4 0x1408a8ce0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatController {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatController(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatController

// @f4 0x1408a8d20  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatController_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatController_2(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatController_2

// @f4 0x1408a8dc0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_DestructItems {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_DestructItems(CountedSlotArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    CountedSlot* slot = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_DestructItems

// @f4 0x1408a8e10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_DestructItems {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_DestructItems(CountedSlotArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    CountedSlot* slot = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_DestructItems

// @f4 0x1408a8e60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_DestructItems {
void BSPathingLocation_dtor(void* element);

struct Element56
{
    uint8_t unk00[0x38];
};

struct ElementOwner
{
    void* unk00;
    Element56* elements;
};

void BSTArray_BSPathingStart_BSScrapArrayAllocator_DestructItems(ElementOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element56* element = &owner->elements[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSPathingLocation_dtor(element);
        ++element;
    }
}
}   // namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_DestructItems

// @f4 0x1408a8fb0  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_CombatController_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_CombatController_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}

// @f4 0x1408a9010  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatController {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the CRC32 of an eight-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU64 {
    uint64_t key;            // 00
    void* value;             // 08
    ScatterEntryU64* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with eight-byte keys and pointer values).
struct ScatterTableU64 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU64* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU64* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl_CombatController(ScatterTableU64* table, const uint64_t* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    ScatterEntryU64* found = 0;
    if (table->entries) {
        ScatterEntryU64* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatController

// @f4 0x1408a90b0  game/ai/combat/CombatArea.h:221
namespace ns_CombatAreaHoldPosition_GetClassType {
extern uint32_t CombatAreaHoldPosition_GetClassType_local_static_guard;
extern const char str_CombatAreaHoldPosition[];
extern uint32_t CombatAreaHoldPosition_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaHoldPosition_GetClassType()
{
    if ((CombatAreaHoldPosition_GetClassType_local_static_guard & 1) == 0) {
        CombatAreaHoldPosition_GetClassType_local_static_guard |= 1;
        CombatAreaHoldPosition_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAreaHoldPosition);
    }
    return CombatAreaHoldPosition_GetClassType_uiclassType;
}
}   // namespace ns_CombatAreaHoldPosition_GetClassType

// @f4 0x1408a9130  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, CombatBehaviorTree*>: one slot of the hash table.
struct BSFixedStringCombatBehaviorTreeEntry {
    void* key;
    void* value;
    BSFixedStringCombatBehaviorTreeEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values CombatBehaviorTree*: the counts of a hash table.
struct BSFixedStringCombatBehaviorTreeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCombatBehaviorTreeEntry* GetNewEntry(BSFixedStringCombatBehaviorTreeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCombatBehaviorTreeEntry* BSFixedStringCombatBehaviorTreeEntryKernel::GetNewEntry(BSFixedStringCombatBehaviorTreeEntry* entries)
{
    BSFixedStringCombatBehaviorTreeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x1408a9290  game/ai/combat/CombatGroup.h:449
namespace ns_CombatGroup_IsSearching {
    struct CombatGroup { unsigned char unknown[0x98]; unsigned count;
    bool IsSearching() const;
};

bool CombatGroup::IsSearching() const
{
    return count > 0;
}
}   // namespace ns_CombatGroup_IsSearching

// @f4 0x1408a92a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_CombatAimController_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_MoveItems

// @f4 0x1408a92d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_MoveItems

// @f4 0x1408a9300  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_CombatViewController_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_MoveItems

// @f4 0x1408a9330  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_MoveItems

// @f4 0x1408a9360  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_MoveItems

// @f4 0x1408a9390  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatDelegateBase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatDelegateBase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatDelegateBase

// @f4 0x1408a93a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatController {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatController()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatController

// @f4 0x1408a93b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatController_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatController_2()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatController_2

// @f4 0x1408a93c0  game/ai/combat/CombatAimController.h:70
// A holder of package-style state. Only the state at +0x34 is read here, and it is read two ways:
// as the single flag bit that gates the answer, and as a whole word, so the byte and the word are
// the same storage.
struct StateHolder {
    unsigned char pad_00[0x34];  // +0x00: nothing outside the state is read here
    union {
        unsigned char byte;      // +0x34, seen a byte at a time
        unsigned int word;       // +0x34, seen as a whole
    };
};

// True while the gate bit (bit 0) is set and the bit above it (bit 14) is clear.
bool CombatAimController_QActive(const StateHolder* holder)
{
    if ((holder->byte & 1) != 0) {
        bool vetoed = ((holder->word >> 14) & 1) != 0;

        if (!vetoed) {
            return true;
        }
    }

    return false;
}

// @f4 0x1408a93e0  game/ai/combat/CombatArea.h:70
// src: reasoned name. An object with a uint8_t field at +0x2d.
struct FieldHolder_u8_2d {
    char unk00[0x2d];
    uint8_t field;  // 2d
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t CombatArea_QActive(const FieldHolder_u8_2d* holder)
{
    return holder->field;
}

// @f4 0x1408a93f0  game/ai/combat/CombatTargetSelector.h:58
unsigned CombatTargetSelector_QActive(unsigned* values) {
    return values[8] & 1u;
}

// @f4 0x1408a9400  game/ai/combat/CombatViewController.h:59
unsigned CombatViewController_QActive(unsigned* values) {
    return values[11] & 1u;
}

// @f4 0x1408a9410  game/ai/combat/CombatController.h:173
// src: reasoned name. An object with a void* field at +0xb0.
struct FieldHolder_ptr_b0 {
    char unk00[0xb0];
    void* field;  // b0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QActiveAimController(const FieldHolder_ptr_b0* holder)
{
    return holder->field;
}

// @f4 0x1408a9420  shared/tesforms/character/TESRace.h:552
// src: reasoned name. An object with a float field at +0x1c8.
struct FieldHolder_f32_1c8 {
    char unk00[0x1c8];
    float field;  // 1c8
};

// src: reasoned name (one instance of a field getter). Returns the field.
float TESRace_QAimAngleTolerance(const FieldHolder_f32_1c8* holder)
{
    return holder->field;
}

// @f4 0x1408a9430  game/ai/combat/CombatAimController.h:83
namespace ns_CombatAimController_QAimEnabled {
// src: reasoned name. A request's flags word at +0x34.
struct CombatAimController {
    char unk00[0x34];
    uint32_t Flags;  // 34
    bool QAimEnabled();
};

// Whether flag bit 1 is clear.
inline bool IsNotFinished(CombatAimController* request)
{
    return !((request->Flags >> 1) & 1);
}

// Whether flag bit 14 (paused) is set.
inline bool IsPaused(uint32_t flags)
{
    return (flags >> 14) & 1;
}

// Whether flag bit 4 (failed) is set.
inline bool HasFailed(uint32_t flags)
{
    return (flags >> 4) & 1;
}

// src: reasoned name. Whether the request is started (bit 0) and neither finished (bit 1), paused (bit 14) nor
// failed (bit 4).
bool CombatAimController::QAimEnabled()
{
    uint32_t flags = Flags;
    if (IsNotFinished(this) && (flags & 1) && !IsPaused(flags) && !HasFailed(flags)) {
        return true;
    }
    return false;
}
}   // namespace ns_CombatAimController_QAimEnabled

// @f4 0x1408a9460  game/ai/combat/CombatAimController.h:68
// src: reasoned name. An owner with an embedded member at +0x18.
struct MemberOwner18 {
    char unk00[0x18];
    char member[1];  // 18
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatAimController_QAimLocation(MemberOwner18* owner)
{
    return owner->member;
}

// @f4 0x1408a9470  bscore/BSTArray.inl:367
unsigned BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_QAllocSize(unsigned* value)
{
    return *value & 0x7FFFFFFFu;
}

// @f4 0x1408a9480  bscore/BSTSmallArray.inl:28
unsigned BSTSmallArrayHeapAllocator_384_QAllocSize(unsigned* value)
{
    return *value & 0x7FFFFFFFu;
}

// @f4 0x1408a9490  game/ai/combat/CombatEvents.h:85
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathStateChangeEvent_QAttacker(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}

// @f4 0x1408a94a0  game/ai/combat/CombatController.h:82
namespace ns_CombatController_QAttackerHandle {
// CombatController_QAttackerHandle: returns the 32-bit handle at +0x68 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatController {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t Map_pTerminator;  // 18
    uint64_t unk20;  // 20
    uint64_t Map_pTable;  // 28
    uint64_t Lock;  // 30
    uint64_t unk38;  // 38
    uint64_t pCombatGroup;  // 40
    uint64_t pCombatState;  // 48
    uint64_t pCombatInventory;  // 50
    uint64_t pCombatBlackboard;  // 58
    uint64_t pBehaviorController;  // 60
    uint32_t hAttacker;  // 68

    Handle CombatController_QAttackerHandle();
};

Handle CombatController::CombatController_QAttackerHandle()
{
    return Handle(hAttacker);
}
}   // namespace ns_CombatController_QAttackerHandle

// @f4 0x1408a94b0  game/ai/combat/CombatGroup.h:278
// src: reasoned name. An owner with an embedded member at +0x30.
struct MemberOwner30 {
    char unk00[0x30];
    char member[1];  // 30
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatCluster_QBox(MemberOwner30* owner)
{
    return owner->member;
}

// @f4 0x1408a94c0  bscore/BSTSmallArray.inl:68
namespace ns_BSTSmallArrayHeapAllocator_384_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_384_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_384_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_384_QBuffer

// @f4 0x1408a94e0  game/ai/combat/Projectile.h:621
// src: reasoned name. An object with a uint32_t field at +0x1d0.
struct FieldHolder_u32_1d0 {
    char unk00[0x1d0];
    uint32_t field;  // 1d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t Projectile_QCastingSource(const FieldHolder_u32_1d0* holder)
{
    return holder->field;
}

// @f4 0x1408a94f0  game/ai/combat/CombatGroup.h:279
// src: reasoned name. An owner with an embedded member at +0x70.
struct MemberOwner70 {
    char unk00[0x70];
    char member[1];  // 70
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatCluster_QCenter(MemberOwner70* owner)
{
    return owner->member;
}

// @f4 0x1408a9500  game/ai/combat/CombatArea.h:68
// src: reasoned name. An object with a uint8_t field at +0x2c.
struct FieldHolder_u8_2c {
    char unk00[0x2c];
    uint8_t field;  // 2c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t CombatArea_QEnabled(const FieldHolder_u8_2c* holder)
{
    return holder->field;
}

// @f4 0x1408a9510  game/ai/combat/CombatViewController.h:63
// src: reasoned name. An object with a flags word at +0x2c.
struct FlagsAt2c {
    char unk00[0x2c];
    uint32_t flags;  // 2c
};

// src: reasoned name (one instance of a flag-test template). 1 when bit 1 of the flags is clear.
uint32_t CombatViewController_QEnabled(const FlagsAt2c* object)
{
    return (uint8_t)~(object->flags >> 1) & 1;
}

// @f4 0x1408a9520  game/ai/AITimer.h:40
namespace ns_AITimer_QEndTime {
// src: reasoned name. The fields this function touches.
struct AITimer {
    float fStartTime;  // 0
    float fTargetTime;  // 4
    float QEndTime() const;
};

// src: reasoned name. Returns the sum of the two floats.
float AITimer::QEndTime() const
{
    return fTargetTime + fStartTime;
}
}   // namespace ns_AITimer_QEndTime

// @f4 0x1408a9530  game/ai/combat/Projectile.h:545
namespace ns_Projectile_QEquipIndex {
// Projectile_QEquipIndex: returns the 32-bit handle at +0x250 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Projectile {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    uint64_t spExtraList;  // 100
    uint64_t unk108;  // 108
    uint64_t ImpactsA_pBuffer;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t spCollisionObject;  // 170
    uint64_t spDroppedRefr;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t spLight;  // 198
    uint64_t spActorCause;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t hSndHandle;  // 1B0
    uint64_t hSndCountdown;  // 1B8
    uint64_t pExplosion;  // 1C0
    uint64_t pSpell;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t pAVEffect;  // 1D8
    uint64_t spProjectileDBFiles;  // 1E0
    uint64_t hMuzzleFlashDBHandle;  // 1E8
    uint64_t spMuzzleFlashArt;  // 1F0
    uint64_t pParticles;  // 1F8
    uint64_t unk200;  // 200
    uint64_t spTargetLimbObj;  // 208
    uint64_t pClonePoolKey;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t WeaponSource_pObject;  // 238
    uint64_t WeaponSource_spInstanceData;  // 240
    uint64_t pAmmoSource;  // 248
    uint32_t EquipIndex;  // 250

    Handle Projectile_QEquipIndex();
};

Handle Projectile::Projectile_QEquipIndex()
{
    return Handle(EquipIndex);
}
}   // namespace ns_Projectile_QEquipIndex

// @f4 0x1408a9540  game/ai/combat/CombatEvent.h:38
namespace ns_CombatEventT_CombatAreaChangedEvent_QEventID {
extern uint32_t CombatEventT_CombatAreaChangedEvent_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_CombatAreaChangedEvent_QEventID()
{
    return CombatEventT_CombatAreaChangedEvent_uiEventID;
}
}   // namespace ns_CombatEventT_CombatAreaChangedEvent_QEventID

// @f4 0x1408a9550  game/ai/combat/CombatEvent.h:38
namespace ns_CombatEventT_CombatPathStartedEvent_QEventID {
extern uint32_t CombatEventT_CombatPathStartedEvent_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_CombatPathStartedEvent_QEventID()
{
    return CombatEventT_CombatPathStartedEvent_uiEventID;
}
}   // namespace ns_CombatEventT_CombatPathStartedEvent_QEventID

// @f4 0x1408a9560  game/ai/combat/CombatEvent.h:38
namespace ns_CombatEventT_CombatPathStateChangeEvent_QEventID {
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_CombatPathStateChangeEvent_QEventID()
{
    return CombatEventT_CombatPathStateChangeEvent_uiEventID;
}
}   // namespace ns_CombatEventT_CombatPathStateChangeEvent_QEventID

// @f4 0x1408a9570  game/ai/combat/CombatEvent.h:38
namespace ns_CombatEventT_CombatProjectileFiredEvent_QEventID {
extern uint32_t CombatEventT_CombatProjectileFiredEvent_uiEventID;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t CombatEventT_CombatProjectileFiredEvent_QEventID()
{
    return CombatEventT_CombatProjectileFiredEvent_uiEventID;
}
}   // namespace ns_CombatEventT_CombatProjectileFiredEvent_QEventID

// @f4 0x1408a9580  game/ai/combat/CombatViewController.h:44
bool CombatViewController_QFlag(unsigned* flags, uint32_t mask)
{
    return (flags[11] & mask) != 0;
}

// @f4 0x1408a9590  game/ai/combat/CombatState.h:157
// src: reasoned name. An object with a uint8_t field at +0x6d.
struct FieldHolder_u8_6d {
    char unk00[0x6d];
    uint8_t field;  // 6d
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t CombatState_QFleeing(const FieldHolder_u8_6d* holder)
{
    return holder->field;
}

// @f4 0x1408a95a0  game/ai/combat/CombatMathUtilities.h:282
// src: reasoned name. An owner with an embedded member at +0x4c.
struct MemberOwner4c {
    char unk00[0x4c];
    char member[1];  // 4c
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatMathUtilities_Box_QHalfExtents(MemberOwner4c* owner)
{
    return owner->member;
}

// @f4 0x1408a95b0  game/ai/combat/CombatController.h:161
// src: reasoned name. An object with a uint8_t field at +0x18c.
struct FieldHolder_u8_18c {
    char unk00[0x18c];
    uint8_t field;  // 18c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t CombatController_QInactive(const FieldHolder_u8_18c* holder)
{
    return holder->field;
}

// @f4 0x1408a95c0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance {
// src: PC_PDB_2019 0x1408a95c0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IAIWorldLocation>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_3;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
class CombatBehaviorTreeManager {
public:
 CombatBehaviorTreeManager():uiCapacity(0),uiFree(0),uiGood(0),pSentinel(&BSTScatterTableKernel_deadbeef_3),pEntries(0){}
 ~CombatBehaviorTreeManager();
 uint64_t field00; uint32_t field08,uiCapacity,uiFree,uiGood;
 void* pSentinel; uint64_t field20; void* pEntries;
};
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef CombatBehaviorTreeManager CombatManager;

extern unsigned int BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance_initBarrier;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorTreeManager;
extern CombatManager BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance_instance;
void atexit_BSTSingletonImplicit_instance_CombatBehaviorTreeManager();

template <>
CombatManager& BSTSingletonImplicit<CombatManager>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance_initBarrier;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance_initBarrier, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance_initBarrier;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorTreeManager & 1))
    {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorTreeManager |= 1;
        new (&BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance_instance) CombatManager;
        atexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorTreeManager);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance_initBarrier = 2;
    }
    return BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance_instance;
}
}   // namespace ns_BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance

// @f4 0x1408a9920  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x180-byte elements.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Reallocate(BlockStoreOwner* owner, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x180);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_384_Reallocate

// @f4 0x1408a9950  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_384_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x180-byte elements.
void BSTSmallArrayHeapAllocator_384_Reallocate(BlockStore* store, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x180);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_384_Reallocate

// @f4 0x1408a9980  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatController {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_CombatController_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_CombatController();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CombatController() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_CombatController_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatController

// @f4 0x1408a9af0  bscore/BSTArray.inl:1040
void BSTArray_CombatAimController_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1408a9b50  bscore/BSTArray.inl:1040
void BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1408a9bb0  bscore/BSTArray.inl:1040
void BSTArray_CombatViewController_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1408a9c10  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Remove {

// src: RTTI (class key)
class CombatArea : public NiRefObject {
};


// BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>
struct NiPointerCombatAreaArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1408a9c10
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatAreaArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<CombatArea>* items = (NiPointer<CombatArea>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatArea>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatArea>* items = (NiPointer<CombatArea>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<CombatArea>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<CombatArea>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_Remove

// @f4 0x1408a9cf0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Remove {

// src: RTTI (class key)
class CombatObject : public NiRefObject {
};


// BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>
struct NiPointerCombatObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1408a9cf0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatObjectArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<CombatObject>* items = (NiPointer<CombatObject>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatObject>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatObject>* items = (NiPointer<CombatObject>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<CombatObject>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<CombatObject>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_Remove

// @f4 0x1408a9dd0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_CombatBehaviorTree {
// BSTHashMapBase_RemoveAt_CombatBehaviorTree: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorTree(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_CombatBehaviorTree(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_CombatBehaviorTree(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorTree(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_CombatBehaviorTree

// @f4 0x1408a9e30  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_CombatBehaviorTree {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorTree(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_CombatBehaviorTree(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorTree(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_CombatBehaviorTree

// @f4 0x1408a9e60  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_CombatBehaviorTree {
// BSTScatterTableBase_RemoveAtImpl_CombatBehaviorTree: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorTree(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_CombatBehaviorTree(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_CombatBehaviorTree(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorTree(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_CombatBehaviorTree

// @f4 0x1408a9ed0  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_SetAllocSize {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // grows the block to hold the count

// src: reasoned name (one instance of a template). Makes room for count items of 0x18 bytes, passing the current
// capacity with the allocator functor.
void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_SetAllocSize(SmallArray180* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x180> > allocator(array);
    BSTArrayBase_SetAllocSize(array, allocator, capacity, aiAllocSize, 0x18);
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_SetAllocSize

// @f4 0x1408a9f20  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatController_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_CombatController_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_CombatController(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_CombatController_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_CombatController(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatController_2

// @f4 0x1408aa070  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_CombatController_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatController(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CombatController(HashMap* map);

void BSTScatterTableBase_SetAtImpl_CombatController_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_CombatController(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CombatController(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_CombatController_2

// @f4 0x1408aa200  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_SetSize {
struct PointerStorage
{
    void** entries;
    uint32_t capacity;
};

bool BSTArrayHeapAllocator_Allocate(PointerStorage* storage, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PointerStorage* storage, uint32_t capacity, uint32_t count,
                   uint32_t firstMovedEntry, uint32_t firstNewEntry, uint32_t entrySize);

struct PointerArray
{
    PointerStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
            count = 0;
    }

    bool BSTArray_CombatAimController_BSTArrayHeapAllocator_SetSize(uint32_t newCount);
};

bool PointerArray::BSTArray_CombatAimController_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool resized = true;
    if (aiNewSize == 0)
    {
        Clear();
    }
    else if (aiNewSize == count)
    {
        resized = aiNewSize == count;
    }
    else if (aiNewSize > storage.capacity)
    {
        resized = storage.capacity == 0
            ? BSTArrayHeapAllocator_Allocate(&storage, aiNewSize, sizeof(void*))
            : BSTArrayHeapAllocator_Reallocate(&storage, aiNewSize, count, 0, 0, sizeof(void*));
    }

    if (resized)
        count = aiNewSize;
    return resized;
}
}   // namespace ns_BSTArray_CombatAimController_BSTArrayHeapAllocator_SetSize

// @f4 0x1408aa290  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_CombatTargetSelector_BSTArrayHeapAllocator_SetSize

// @f4 0x1408aa320  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_CombatViewController_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_CombatViewController_BSTArrayHeapAllocator_SetSize

// @f4 0x1408aa3b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);


// src: PC_PDB_2019 (class name)
class CombatArea : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1408aa3b0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatArea> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_NiPointer_CombatArea_BSTArrayHeapAllocator_SetSize

// @f4 0x1408aa4e0  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);


// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatObject : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1408aa4e0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatObject> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_NiPointer_CombatObject_BSTArrayHeapAllocator_SetSize

// @f4 0x1408aa610  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_SetSize {
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(uint32_t aiCount, uint32_t aiItemSize, uint32_t aiLocalSize);
    bool Reallocate(uint32_t aiNewCount, uint32_t aiOldCount, uint32_t aiFront, uint32_t aiBack, uint32_t aiItemSize, uint32_t aiLocalSize);

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    uint32_t pad04;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return uiUsingInternalBuffer ? (void*)&buffer : buffer; }

    union
    {
        void* buffer;
        char local[N];
    };
};


template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t aiStart, uint32_t aiCount);
};

// src: PC_PDB_2019 0x1408aa610
template <>
bool BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<384> >::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (GetData())
            size = 0;
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else
    {
        uint32_t capacity = uiAllocSize;
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                result = Allocate(aiNewSize, sizeof(CombatDelegateBase), 384);
            else
                result = Reallocate(aiNewSize, size, 0, 0, sizeof(CombatDelegateBase), 384);
            if (result)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_384_SetSize

// @f4 0x142a71c50  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatController {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatController();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatController() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatController);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatController

// @f4 0x142a71c80  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatController()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a71c90  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatController;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatController);
}

// @f4 0x142a71ca0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatController;

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatController

// @f4 0x142a71cb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatController;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatController

// @f4 0x142a71cc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatController;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatController

// @f4 0x142a71cd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatController;

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatController

// @f4 0x142a71ce0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatController {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatController;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatController()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatController

// @f4 0x142a71cf0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatActorHitEvent_uiEventID_CombatController {
// Global counter pair at fixed executor addresses.
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatActorHitEvent_uiEventID;

// Advances the counter, recording the previous value.
void init_CombatEventT_CombatActorHitEvent_uiEventID_CombatController() {
    CombatEventT_CombatActorHitEvent_uiEventID = CombatEvent_GenerateEventID_uiEventTypeCounter++;
}
}   // namespace ns_init_CombatEventT_CombatActorHitEvent_uiEventID_CombatController

// @f4 0x142a71d10  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatController {
extern int32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern int32_t CombatEventT_CombatAreaChangedEvent_uiEventID;

// Snapshots the global counter and advances it by one.
// src: reasoned name from behaviour (post-increment of a global counter)
void AdvanceGlobalCounter() {
    int32_t previous = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatAreaChangedEvent_uiEventID = previous;
    CombatEvent_GenerateEventID_uiEventTypeCounter = previous + 1;
}
}   // namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatController

// @f4 0x142a71d30  game/ai/combat/CombatEvent.inl:23
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatMeleeAttackEvent_uiEventID;

void init_CombatEventT_CombatMeleeAttackEvent_uiEventID_CombatController()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMeleeAttackEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}

// @f4 0x142a71d50  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatPathStartedEvent_uiEventID_CombatController {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathStartedEvent_uiEventID;

void init_CombatEventT_CombatPathStartedEvent_uiEventID_CombatController()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathStartedEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatPathStartedEvent_uiEventID_CombatController

// @f4 0x142a71d70  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatController {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatPathStateChangeEvent_uiEventID;

void init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatController()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatPathStateChangeEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatPathStateChangeEvent_uiEventID_CombatController

// @f4 0x142a71d90  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatProjectileFiredEvent_uiEventID {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatProjectileFiredEvent_uiEventID;

void init_CombatEventT_CombatProjectileFiredEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatProjectileFiredEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatProjectileFiredEvent_uiEventID

// @f4 0x142a71db0  game/ai/combat/CombatController.cpp:92
namespace ns_init_CombatCanTunnelBlackboardFlag {
extern unsigned char CombatCanTunnelBlackboardFlag[];
void CombatBlackboardFlag_ctor(void*, const char*, int);
void atexit_atonexit(void (*)());
void atexit_CombatCanTunnelBlackboardFlag();

void init_CombatCanTunnelBlackboardFlag()
{
    CombatBlackboardFlag_ctor(CombatCanTunnelBlackboardFlag, "Can Tunnel", 0);
    atexit_atonexit(atexit_CombatCanTunnelBlackboardFlag);
}
}   // namespace ns_init_CombatCanTunnelBlackboardFlag

// @f4 0x142a71de0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatController {
extern float DEG_1_CombatController;
extern float real_41700000;
extern float DEG_15_CombatController;

void init_DEG_15_CombatController()
{
	DEG_15_CombatController = real_41700000 * DEG_1_CombatController;
}
}   // namespace ns_init_DEG_15_CombatController

// @f4 0x142a71e00  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatController {
extern float DEG_TO_RAD_CombatController;
extern float DEG_1_CombatController;

void init_DEG_1_CombatController()
{
    DEG_1_CombatController = DEG_TO_RAD_CombatController;
}
}   // namespace ns_init_DEG_1_CombatController

// @f4 0x142a71e20  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatController {
extern float DEG_1_CombatController;
extern float real_43b40000;
extern float DEG_360_CombatController;

void init_DEG_360_CombatController()
{
	DEG_360_CombatController = real_43b40000 * DEG_1_CombatController;
}
}   // namespace ns_init_DEG_360_CombatController

// @f4 0x142a71e40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatController, 0);
}

// @f4 0x142a72090  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatController {
extern float fHk2BSScaleSC_CombatController;
extern float fBS2HkScaleSC_CombatController;

float init_bhkConvert_fBS2HkScaleSC_CombatController()
{
    fBS2HkScaleSC_CombatController = 1.0f / fHk2BSScaleSC_CombatController;
    return 1.0f / fHk2BSScaleSC_CombatController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatController

// @f4 0x142a720b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatController {
extern float DEG_15_CombatController;
extern float fMaxAngleToConsiderForwardC_CombatController;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatController()
{
    fMaxAngleToConsiderForwardC_CombatController = DEG_15_CombatController;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatController

// @f4 0x142a720d0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatController {
extern float DEG_15_CombatController;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatController;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatController()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatController = DEG_15_CombatController;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatController

// @f4 0x142a720f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatController {
extern float DEG_1_CombatController;
extern float fSmallAngleS_CombatController;

void init_Movement_Constants_fSmallAngleS_CombatController()
{
    fSmallAngleS_CombatController = DEG_1_CombatController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatController

// @f4 0x142a72110  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatController {
extern float DEG_1_CombatController;
extern float fSmallAngleSpeedS_CombatController;

void init_Movement_Constants_fSmallAngleSpeedS_CombatController()
{
    fSmallAngleSpeedS_CombatController = DEG_1_CombatController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatController

// @f4 0x142a72130  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatController {
extern float fBS2HkScaleSC_CombatController;
extern float vBS2HkScaleSC_CombatController;
extern float vBS2HkScaleSC_m128_f32_1_CombatController;
extern float vBS2HkScaleSC_m128_f32_2_CombatController;

void init_bhkConvert_vBS2HkScaleSC_CombatController()
{
	vBS2HkScaleSC_CombatController = fBS2HkScaleSC_CombatController;
	vBS2HkScaleSC_m128_f32_1_CombatController = fBS2HkScaleSC_CombatController;
	vBS2HkScaleSC_m128_f32_2_CombatController = fBS2HkScaleSC_CombatController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatController

// @f4 0x142a72160  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatController {
extern float fHk2BSScaleSC_CombatController;
extern float vHk2BSScaleSC_CombatController;
extern float vHk2BSScaleSC_m128_f32_1_CombatController;
extern float vHk2BSScaleSC_m128_f32_2_CombatController;

void init_bhkConvert_vHk2BSScaleSC_CombatController()
{
	vHk2BSScaleSC_CombatController = fHk2BSScaleSC_CombatController;
	vHk2BSScaleSC_m128_f32_1_CombatController = fHk2BSScaleSC_CombatController;
	vHk2BSScaleSC_m128_f32_2_CombatController = fHk2BSScaleSC_CombatController;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatController

// @f4 0x142bc56b0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatController()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bc5710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatController

// @f4 0x142bc5720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatController

// @f4 0x142bc5730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatController

// @f4 0x142bc5740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatController

// @f4 0x142bc5750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatController

// @f4 0x142bc5760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatController

// @f4 0x142bc5770
namespace ns_atexit_CombatCanTunnelBlackboardFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatCanTunnelBlackboardFlag;
void BSFixedString_dtor(void *object);

void atexit_CombatCanTunnelBlackboardFlag() { BSFixedString_dtor(&CombatCanTunnelBlackboardFlag); }
}   // namespace ns_atexit_CombatCanTunnelBlackboardFlag

// @f4 0x142bc5900
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char chargingMovement;
void BSFixedString_dtor(void *object);

void atexit_CombatController_UpdateCurrentCombatStyle_chargingMovement() { BSFixedString_dtor(&chargingMovement); }

// @f4 0x142bc5910
namespace ns_atexit_CombatController_UpdateCurrentCombatStyle_closeMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char closeMovement;
void BSFixedString_dtor(void *object);

void atexit_CombatController_UpdateCurrentCombatStyle_closeMovement() { BSFixedString_dtor(&closeMovement); }
}   // namespace ns_atexit_CombatController_UpdateCurrentCombatStyle_closeMovement

// @f4 0x142bc5920
namespace ns_atexit_CombatController_UpdateCurrentCombatStyle_flankingMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char flankingMovement;
void BSFixedString_dtor(void *object);

void atexit_CombatController_UpdateCurrentCombatStyle_flankingMovement() { BSFixedString_dtor(&flankingMovement); }
}   // namespace ns_atexit_CombatController_UpdateCurrentCombatStyle_flankingMovement

// @f4 0x142bc5930
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorTreeManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_CombatController;
void BSTScatterTableBase_dtor_CombatController(void *object);

void atexit_BSTSingletonImplicit_instance_CombatBehaviorTreeManager() { BSTScatterTableBase_dtor_CombatController(&instance_at_8_CombatController); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorTreeManager

// Functions of game/ai/combat/CombatTacticalUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "BSPointerHandle.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "AITimer.h"
#include "Actor.h"

// @f4 0x1409b4d80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTacticalUtilities_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatTacticalUtilities_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatTacticalUtilities_lambda_3917b636_operator_call

// @f4 0x1409b4dd0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTacticalUtilities_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1409b4e20  game/ai/combat/CombatTacticalUtilities.cpp:78
namespace ns_CombatSuppressiveFireBehavior_ctor {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern float AITimer_fTimer;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    long refCount;   // 0x08
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

class Actor;


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class AITimer
{
public:
    AITimer() : fStart(AITimer_fTimer), fEnd(3.402823466e+38f) {}
    float fStart;
    float fEnd;
};

class CombatSuppressiveFireBehavior;


class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& key, const T& value) throw();
};

struct CombatController
{
    char pad[0x58];
    CombatBlackboard* pCombatBlackboard;
};

class Actor
{
public:
    ActorHandle GetActorHandle() throw();

    char pad[0x328];
    CombatController* combat;        // 0x328
};

extern CombatBlackboardKey<CombatSuppressiveFireBehavior*> CombatSuppressiveFireBehaviorKey;

// src: RTTI (vtable ??_7CombatSuppressiveFireBehavior@@6B@)
class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    enum TYPE { TYPE_0 };

    CombatSuppressiveFireBehavior(Actor* apSuppressor, Actor* apRequester, const NiPoint3& arThreatLocation, TYPE aeType, CombatFlagsT<int> aFlags);
    virtual ~CombatSuppressiveFireBehavior();

    float tx, ty, tz;           // 0x10
    ActorHandle hSuppressor;    // 0x1c
    ActorHandle hRequester;     // 0x20
    AITimer WaitTimer;          // 0x24
    TYPE eType;                 // 0x2c
    CombatFlagsT<int> Flags;    // 0x30
};

// src: PC_PDB_2019 0x1409b4e20
CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior(Actor* apSuppressor, Actor* apRequester, const NiPoint3& arThreatLocation, TYPE aeType, CombatFlagsT<int> aFlags)
    : tx(arThreatLocation.x), ty(arThreatLocation.y), tz(arThreatLocation.z), hSuppressor(apSuppressor->GetActorHandle()), hRequester(apRequester->GetActorHandle()), eType(aeType), Flags(aFlags)
{
    CombatController* combat = apSuppressor->combat;
    if (combat)
        combat->pCombatBlackboard->Set<CombatSuppressiveFireBehavior*>(CombatSuppressiveFireBehaviorKey, this);
    if (apSuppressor == apRequester)
        Flags.Flags &= ~1;
}
}   // namespace ns_CombatSuppressiveFireBehavior_ctor

// @f4 0x1409b4ef0  game/ai/combat/CombatTacticalUtilities.cpp:90
extern void* CombatSuppressiveFireBehavior_vftable[];
void CombatSuppressiveFireBehavior_ClearSuppressor(void* apThis);
void CombatObjectBase_dtor(void* apThis);

void CombatSuppressiveFireBehavior_dtor(void** apThis)
{
	*apThis = CombatSuppressiveFireBehavior_vftable;
	CombatSuppressiveFireBehavior_ClearSuppressor(apThis);
	CombatObjectBase_dtor(apThis);
}

// @f4 0x1409b4f20  game/ai/combat/CombatTacticalUtilities.cpp:96
namespace ns_CombatSuppressiveFireBehavior_ClearSuppressor {
// addr: 0x1409b4f20
// src: RTTI (CombatSuppressiveFireBehavior); PC_PDB_2019 0x1409b4f20 (CombatSuppressiveFireBehavior::ClearSuppressor); Gamebryo (NiPointer<T>)

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Blackboard;
struct CombatController {
    char pad00[0x58];
    Blackboard* pCombatBlackboard;
};

struct Actor {
    char pad00[0x20];
    NiRefObject handleRef;
    char pad01[0x328 - 0x20 - sizeof(NiRefObject)];
    CombatController* controller;
};

struct LocalNiPointer {
    Actor* m_pObject;
};
struct Pair {
    LocalNiPointer sp;
    void* extra;
};

struct CombatSuppressiveFireBehavior {
    char pad00[0x1c];
    uint32_t hSuppressor;
    void ClearSuppressor();
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern char CombatSuppressiveFireBehaviorKey[];

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, LocalNiPointer& out) throw();
void CombatBlackboard_Remove_CombatSuppressiveFireBehavior(Blackboard* bb, const void* key) throw();

void CombatSuppressiveFireBehavior::ClearSuppressor() {
    if (hSuppressor) {
        Pair spsuppressor;
        uint32_t h = hSuppressor;
        spsuppressor.sp.m_pObject = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(h, spsuppressor.sp);
        Actor* actor = spsuppressor.sp.m_pObject;
        if (actor) {
            if (actor->controller) {
                CombatBlackboard_Remove_CombatSuppressiveFireBehavior(actor->controller->pCombatBlackboard, CombatSuppressiveFireBehaviorKey);
            }
        }
        hSuppressor = BSUntypedPointerHandle_21_5_hNull;
        if (actor) {
            NiRefObject* ref = &actor->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace ns_CombatSuppressiveFireBehavior_ClearSuppressor

// @f4 0x1409b4fc0  game/ai/combat/CombatTacticalUtilities.cpp:111
namespace ns_CombatSuppressiveFireBehavior_CheckReady {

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
    Handle m_handle;
};


// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the current AI clock in seconds)
extern float AITimer_fTimer;
// src: reasoned name (the equip index the attack check uses)
extern BGSEquipIndex BGSEquipIndex_INVALID;


// src: PC_PDB_2019 (CombatSharedObject; 0x10 bytes)
// src: reasoned name (a counted object shared by combat members; the count at 08)
class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior; 0x38 bytes)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;

    NiPoint3 ThreatLocation;                // 10
    BSPointerHandle<Actor> hSuppressor;     // 1c
    BSPointerHandle<Actor> hRequester;      // 20
    AITimer WaitTimer;                      // 24
    uint32_t eType;                         // 2c
    int Flags;                              // 30
};

// src: PC_PDB_2019 0x1409b4fc0
bool CombatSuppressiveFireBehavior::CheckReady() const
{
    // One member is needed when the suppressor also made the request, two otherwise.
    uint32_t uiNeeded = (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle) ? 1 : 2;
    // Q14: the result is assigned in every branch; with it preset to true and only cleared when the wait is not
    // over, the 'true' return is placed after the 'false' return.
    bool bReady;
    if (!hSuppressor.m_handle.m_handle || uiRefCount < uiNeeded) {
        // No suppressor yet, or not enough members: nothing to wait for.
        bReady = true;
    } else if (AITimer_fTimer - WaitTimer.fStartTime >= WaitTimer.fTargetTime) {
        // The wait is over. A suppressor that made the request itself must not be starting an attack.
        bReady = true;
        if (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle) {
            CombatHandlePtrProxy<Actor> suppressor(hSuppressor);
            // Q14: the looked-up pointer is copied out and its reference dropped by hand; with an owning holder
            // that drops it in its destructor, the saved registers for the actor and the result are exchanged.
            Actor* spsuppressor = suppressor.spObject;
            bReady = spsuppressor && !spsuppressor->IsStartingAttack(BGSEquipIndex_INVALID);
            if (spsuppressor)
                spsuppressor->DecRefCount();
        }
    } else {
        // Still waiting.
        bReady = false;
    }
    return bReady;
}
}   // namespace ns_CombatSuppressiveFireBehavior_CheckReady

// Functions of game/ai/combat/CombatBehaviorMagic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <float.h>
#include <new>
#include <string.h>
#include <windows.h>
#include <emmintrin.h>
#include "shared/BehaviorThread.h"
#include "shared/ChildLink.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/DispatchObject.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/Member8_Object.h"
#include "shared/PointerList.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatBehaviorContextMagic.h"
#include "enums/BSContainer.h"
#include "types/MagicCaster.h"

// @f4 0x14115e6c0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorMagic_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14115e6e0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorMagic_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorMagic_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14115e720  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorMagic_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14115e730  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMagic_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorMagic_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorMagic_lambda_3917b636_operator_call

// @f4 0x14115e780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMagic_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMagic_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorMagic_lambda_4b841932_operator_call

// @f4 0x14115e7d0  game/ai/combat/CombatBehaviorMagic.cpp:87
namespace ns_CombatBehaviorContextMagic_ctor_CombatBehaviorMagic {
struct CombatBehaviorContextMagic
{
	char pad00[0x10];
	unsigned __int64 spCaster;
	unsigned __int64 spAimController;
};
void CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(CombatBehaviorContextMagic* apThis);

CombatBehaviorContextMagic* CombatBehaviorContextMagic_ctor_CombatBehaviorMagic(CombatBehaviorContextMagic* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(apThis);
	apThis->spCaster = 0;
	apThis->spAimController = 0;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextMagic_ctor_CombatBehaviorMagic

// @f4 0x14115ebd0  game/ai/combat/CombatBehaviorMagic.cpp:118
namespace ns_CombatBehaviorContextMagic_dtor {
struct CombatBehaviorContextMagic;
struct CombatProjectileAimController;
struct CombatMagicCaster;
struct Object4;
struct Object5;

struct CombatBehaviorContextMagic
{
    uint8_t pad0[0x10];
    CombatMagicCaster* spCaster;
    CombatProjectileAimController* spAimController;
};

struct CombatProjectileAimController
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct CombatMagicCaster
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object5
{
    virtual void vf0();
    virtual void GetObjectSize();
    virtual void vf2();
    virtual void vf3();
    virtual void DestroyObject(void*);
    uint8_t pad8[0x8];
    unsigned int m10;
};

Object4* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();

void CombatBehaviorContextMagic_dtor(CombatBehaviorContextMagic* apArg1)
{
    if (apArg1->spAimController != 0)
    {
        CombatProjectileAimController* value = apArg1->spAimController;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->spCaster != 0)
    {
        CombatMagicCaster* value3 = apArg1->spCaster;
        if (_InterlockedDecrement((long*)&apArg1->spCaster->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    Object4* result3 = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    if (result3->m10 != 0)
    {
        for (unsigned int cur = 0; cur < result3->m10; cur = cur + 1)
        {
            Object5* sub = ((Object5**)result3->m0)[cur];
            sub->DestroyObject((uint8_t*)apArg1 + sub->m10);
        }
    }
}
}   // namespace ns_CombatBehaviorContextMagic_dtor

// @f4 0x14115f150  game/ai/combat/CombatBehaviorMagic.cpp:224
namespace ns_CombatBehaviorContextMagic_StopCast {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
void MagicCaster_InterruptCast(uint64_t, uint64_t);

void CombatBehaviorContextMagic_StopCast(uint64_t *self)

{
  uint32_t *destination1;
  MagicCaster_InterruptCast((uint64_t)(*self),(uint64_t)(0));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)self[2] + 0x60)))((uint64_t)(self[2]), (uint64_t)(*(uint64_t *)
              (*(int64_t *)
                (CombatBehaviorController_pCurrentThread + 0x158) + 0x68)));
  if (self[3] != 0) {
    destination1 = (uint32_t *)(self[3] + 0x34);
    *destination1 = *destination1 & 0xfffffebf;
  }
  return;
}
}   // namespace ns_CombatBehaviorContextMagic_StopCast

// @f4 0x14115f1c0  game/ai/combat/CombatBehaviorMagic.cpp:235
namespace ns_CombatBehaviorContextMagic_GetTarget {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorContextMagic_GetTarget(int64_t argument1,uint64_t argument2)

{
  (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)
              (*(int64_t *)
                (CombatBehaviorController_pCurrentThread + 0x158) + 0x68)));
  return argument2;
}
}   // namespace ns_CombatBehaviorContextMagic_GetTarget

// @f4 0x14115f210  game/ai/combat/CombatBehaviorMagic.cpp:189
namespace ns_CombatBehaviorContextMagic_GetCastingType {
class MagicSystem
{
public:
    enum CastingType : int;
};
class MagicItem
{
public:
    virtual void unkVirtual00();
    virtual void unkVirtual01();
    virtual void unkVirtual02();
    virtual void unkVirtual03();
    virtual void unkVirtual04();
    virtual void unkVirtual05();
    virtual void unkVirtual06();
    virtual void unkVirtual07();
    virtual void unkVirtual08();
    virtual void unkVirtual09();
    virtual void unkVirtual0a();
    virtual void unkVirtual0b();
    virtual void unkVirtual0c();
    virtual void unkVirtual0d();
    virtual void unkVirtual0e();
    virtual void unkVirtual0f();
    virtual void unkVirtual10();
    virtual void unkVirtual11();
    virtual void unkVirtual12();
    virtual void unkVirtual13();
    virtual void unkVirtual14();
    virtual void unkVirtual15();
    virtual void unkVirtual16();
    virtual void unkVirtual17();
    virtual void unkVirtual18();
    virtual void unkVirtual19();
    virtual void unkVirtual1a();
    virtual void unkVirtual1b();
    virtual void unkVirtual1c();
    virtual void unkVirtual1d();
    virtual void unkVirtual1e();
    virtual void unkVirtual1f();
    virtual void unkVirtual20();
    virtual void unkVirtual21();
    virtual void unkVirtual22();
    virtual void unkVirtual23();
    virtual void unkVirtual24();
    virtual void unkVirtual25();
    virtual void unkVirtual26();
    virtual void unkVirtual27();
    virtual void unkVirtual28();
    virtual void unkVirtual29();
    virtual void unkVirtual2a();
    virtual void unkVirtual2b();
    virtual void unkVirtual2c();
    virtual void unkVirtual2d();
    virtual void unkVirtual2e();
    virtual void unkVirtual2f();
    virtual void unkVirtual30();
    virtual void unkVirtual31();
    virtual void unkVirtual32();
    virtual void unkVirtual33();
    virtual void unkVirtual34();
    virtual void unkVirtual35();
    virtual void unkVirtual36();
    virtual void unkVirtual37();
    virtual void unkVirtual38();
    virtual void unkVirtual39();
    virtual void unkVirtual3a();
    virtual void unkVirtual3b();
    virtual void unkVirtual3c();
    virtual void unkVirtual3d();
    virtual void unkVirtual3e();
    virtual void unkVirtual3f();
    virtual void unkVirtual40();
    virtual void unkVirtual41();
    virtual void unkVirtual42();
    virtual void unkVirtual43();
    virtual void unkVirtual44();
    virtual void unkVirtual45();
    virtual void unkVirtual46();
    virtual void unkVirtual47();
    virtual void unkVirtual48();
    virtual void unkVirtual49();
    virtual void unkVirtual4a();
    virtual void unkVirtual4b();
    virtual void unkVirtual4c();
    virtual void unkVirtual4d();
    virtual void unkVirtual4e();
    virtual void unkVirtual4f();
    virtual void unkVirtual50();
    virtual void unkVirtual51();
    virtual void unkVirtual52();
    virtual void unkVirtual53();
    virtual void unkVirtual54();
    virtual void unkVirtual55();
    virtual void unkVirtual56();
    virtual void unkVirtual57();
    virtual void unkVirtual58();
    virtual void unkVirtual59();
    virtual void unkVirtual5a();
    virtual void unkVirtual5b();
    virtual void unkVirtual5c();
    virtual void unkVirtual5d();
    virtual void unkVirtual5e();
    virtual void unkVirtual5f();
    virtual void unkVirtual60();
    virtual void unkVirtual61();
    virtual void unkVirtual62();
    virtual void unkVirtual63();
    virtual void unkVirtual64();
    virtual void unkVirtual65();
    virtual void unkVirtual66();
    virtual void unkVirtual67();
    virtual void unkVirtual68();
    virtual MagicSystem::CastingType GetCastingType() const;    // slot 105
};
class CombatBehaviorContextMagic
{
public:
    MagicSystem::CastingType GetCastingType() const;

    uint64_t pMagicCaster;
    MagicItem* magicItem;       // 0x08
};

// Selector of the "Casting Type Selector" node.
MagicSystem::CastingType CombatBehaviorContextMagic::GetCastingType() const
{
    return magicItem->GetCastingType();
}
}   // namespace ns_CombatBehaviorContextMagic_GetCastingType

// @f4 0x14115f3c0  game/ai/combat/CombatBehaviorMagic.cpp:274
namespace ns_CombatBehaviorContextMagic_CheckDetection {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatState: whether the target is detected at 0x22; name assumed)
class CombatState
{
public:
    char cData[0x22];
    bool bTargetDetected;   // 0x22
};

// src: PC_PDB_2019 (CombatController: pCombatState 0x48, hAttacker 0x68, hTarget 0x6c, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x48];
    CombatState* pCombatState;              // 0x48
    char cControllerData50[0x68 - 0x50];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    BSPointerHandle<Actor> hTarget;         // 0x6c
    char cControllerData2[0x178 - 0x70];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorController
{
    char cData[0x68];
    CombatController* pCombatController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorController* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatMagicCaster: slot 10 gives the target of the spell; its name assumed)
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetCategory();
    virtual void CheckStartCast();
    virtual void CheckStopCast();
    virtual void CalcCastMagicChance();
    virtual void CalcMagicHoldTime();
    virtual CombatTargetPtrProxy GetTarget(CombatController* apController) const;   // slot 10
};

// src: PC_PDB_2019 (CombatBehaviorContextMagic, 32 bytes: spCaster at 0x10)
class CombatBehaviorContextMagic
{
public:
    bool CheckDetection() const;

    char cContextData[0x10];
    NiPointer<CombatMagicCaster> spCaster;   // 0x10
};

// Whether the target can be cast at: true unless it is the controller's target and is not detected.
// src: PC_PDB_2019 0x14115f3c0
bool CombatBehaviorContextMagic::CheckDetection() const
{
    bool bDetected = true;
    const CombatTargetPtrProxy kTarget = spCaster->GetTarget(CombatBehaviorController_pCurrentThread->pContext->pCombatController);
    CombatTargetPtr sptarget(kTarget);
    CombatController* pController = CombatBehaviorController_pCurrentThread->pContext->pCombatController;
    if (sptarget.pActor)
    {
        const unsigned int uiTarget = pController->hTarget.kHandle.uiBits;
        if (sptarget->GetHandle().kHandle.uiBits == uiTarget)
            bDetected = pController->pCombatState->bTargetDetected;
    }
    return bDetected;
}
}   // namespace ns_CombatBehaviorContextMagic_CheckDetection

// @f4 0x14115f4b0  game/ai/combat/CombatBehaviorMagic.cpp:287
namespace ns_CombatBehaviorContextMagic_CheckAim {
// src: PC_PDB_2019 0x14115f4b0


template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

struct ActorLayout {
    char m_pad00[0x20];
    BSHandleRefObject m_refObject;
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    operator T*() const { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw()
{
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle const& handle, NiPointer<Actor>& out) throw();
};

struct PlayerHolder {
    char m_pad00[0x6c];
    unsigned int m_handle;
    char m_pad01[0x180 - 0x70];
    void* m_pDirect;
};

struct PlayerInner {
    char m_pad00[0x68];
    PlayerHolder* m_pHolder;
};

struct PlayerManager {
    char m_pad00[0x158];
    PlayerInner* m_pInner;
};

extern "C" __declspec(thread) PlayerManager* CombatBehaviorController_pCurrentThread;

struct TargetResult {
    void* m_p00;
    ActorPtrHandle m_handle;
};

class CombatMagicCaster {
public:
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetCategory();
    virtual void CheckStartCast();
    virtual void CheckStopCast();
    virtual void CalcCastMagicChance();
    virtual void CalcMagicHoldTime();
    virtual void GetTarget(TargetResult& out, PlayerHolder* holder);
};

class CombatProjectileAimController {
public:
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual bool CheckAim(float angle);
};

class ActorMagicCaster;
class MagicItem;
class CombatBehaviorContextMagic {
public:
    ActorMagicCaster* m_p00;
    MagicItem* m_p08;
    CombatMagicCaster* m_spCaster;
    CombatProjectileAimController* m_spAimController;

    bool CheckAim(float afMaxAngle) const throw();
};

// src: PC_PDB_2019 0x14115f4b0
bool CombatBehaviorContextMagic::CheckAim(float afMaxAngle) const throw()
{
    bool result = true;
    if (m_spAimController)
    {
        TargetResult target;
        PlayerHolder* holder = CombatBehaviorController_pCurrentThread->m_pInner->m_pHolder;
        m_spCaster->GetTarget(target, holder);

        NiPointer<Actor> sptarget;
        if (target.m_handle.m_handle.m_handle)
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(target.m_handle, sptarget);

        Actor* pTarget = sptarget.m_pObject;
        result = m_spAimController->CheckAim(afMaxAngle);
        if (pTarget)
            releaseActor(pTarget);
    }
    return result;
}
}   // namespace ns_CombatBehaviorContextMagic_CheckAim

// @f4 0x14115f580  game/ai/combat/CombatBehaviorMagic.cpp:302
namespace ns_CombatBehaviorContextMagic_CalcCastMagicChance {
class CombatController;
class CombatMagicCaster
{
public:
    virtual void unkVirtual00();
    virtual void unkVirtual01();
    virtual void unkVirtual02();
    virtual void unkVirtual03();
    virtual void unkVirtual04();
    virtual void unkVirtual05();
    virtual void unkVirtual06();
    virtual void unkVirtual07();
    virtual bool CheckCast(CombatController* controller);       // slot 8
};
struct CombatBehaviorController
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t pDefaultThread;
    CombatController* pCombatController;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorController* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;      // the combat behavior thread that runs now

class CombatBehaviorContextMagic
{
public:
    bool CalcCastMagicChance() const;

    uint64_t unk00, unk08;
    CombatMagicCaster* caster;          // 0x10
};

// Asks the caster with the combat controller of the behavior that runs now.
bool CombatBehaviorContextMagic::CalcCastMagicChance() const
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->behavior->pCombatController;
    return caster->CheckCast(controller);
}
}   // namespace ns_CombatBehaviorContextMagic_CalcCastMagicChance

// @f4 0x14115f5c0  game/ai/combat/CombatBehaviorMagic.cpp:309
namespace ns_CombatBehaviorContextMagic_CalcDualCastMagicChance {
// Per-thread object holding the world state (TLS offset 0x8f0).  src: reasoned name
extern "C" { extern __declspec(thread) void* CombatBehaviorController_pCurrentThread; }

// Scale applied to the sampled value.  src: reasoned name
extern "C" float fCombatMagicDualCastChance_uValue_str;

// Virtual table of the first object.  src: reasoned name
struct FirstVtbl {
    void* pad000[0x16];                 // +0x00 .. +0xaf
    int (*isReady)(void* self);         // +0xb0
};

struct ActorMagicCaster {
    FirstVtbl* vtable;
};

// Virtual table of the second object.  src: reasoned name
struct SecondVtbl {
    void* pad000[8];                            // +0x00 .. +0x3f
    float (*sample)(void* self, void* context); // +0x40
};

struct CombatMagicCaster {
    SecondVtbl* vtable;
};

// Object sampled by this function.  src: reasoned name
struct CombatBehaviorContextMagic {
    ActorMagicCaster* pMagicCaster;       // +0
    char pad008[8];
    CombatMagicCaster* spCaster;     // +0x10
    float CalcDualCastMagicChance();
};

// Returns the scaled sample from the thread's world state.  src: reasoned name
float CombatBehaviorContextMagic::CalcDualCastMagicChance()
{
    ActorMagicCaster* first = pMagicCaster;
    if (!first->vtable->isReady(first)) {
        float scale = fCombatMagicDualCastChance_uValue_str;
        CombatMagicCaster* second = spCaster;
        void* world = CombatBehaviorController_pCurrentThread;
        void* holder = *(void**)((char*)world + 0x158);
        void* context = *(void**)((char*)holder + 0x68);
        return second->vtable->sample(second, context) * scale;
    }
    return 0.0f;
}
}   // namespace ns_CombatBehaviorContextMagic_CalcDualCastMagicChance

// @f4 0x14115f890  game/ai/combat/CombatBehaviorMagic.cpp:347
namespace ns_CombatBehaviorContextMagic_SaveGame {
struct SaveStream;
struct SavedReference;
struct SavedPathA;
struct SavedPathB;

// Object with a numeric ID at virtual slot 22.
class ActorMagicCaster
{
public:
    virtual void Unk00();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual uint32_t GetID();
};

void BGSSaveGameBuffer_SaveDataEndian(SaveStream* stream, void* data, uint32_t size, uint32_t count, uint32_t flags);
void BGSSaveGameBuffer_SaveFormID_TESForm(SaveStream* stream, SavedReference* reference, uint32_t flags);
void CombatObjectT_Save_CombatFormObject(SaveStream* stream, SavedPathA* path);
void CombatObjectT_Save_CombatObject(SaveStream* stream, SavedPathB* path);

struct CombatBehaviorContextMagic
{
    ActorMagicCaster* owner;
    SavedReference* pMagic;  // 0x08
    SavedPathA* spCaster;      // 0x10
    SavedPathB* spAimController;     // 0x18

    void CombatBehaviorContextMagic_SaveGame(SaveStream* stream);
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorContextMagic(CombatBehaviorContextMagic* state, SaveStream* stream);

// Writes the base state, the owner ID, the reference and both paths.
void CombatBehaviorContextMagic::CombatBehaviorContextMagic_SaveGame(SaveStream* apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextMagic(this, apSaveGameBuffer);
    uint32_t esource = owner->GetID();
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &esource, 4, 4, 0);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pMagic, 0);
    CombatObjectT_Save_CombatFormObject(apSaveGameBuffer, spCaster);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
}
}   // namespace ns_CombatBehaviorContextMagic_SaveGame

// @f4 0x14115fac0  game/ai/combat/CombatBehaviorMagic.cpp:380
namespace ns_CombatBehaviorCastImmediateSpell_Enter {
class CombatController;

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController
{
public:
    bool CheckRange() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextMagic: the aim controller at 0x18)
class CombatBehaviorContextMagic
{
public:
    bool CheckStartCast() const throw();
    bool CastSpell(bool abImmediate) const throw();

    char cContextData[0x18];
    CombatProjectileAimController* pAimController;   // 0x18
};

// One context on the behavior thread's stack: its offset in the stack's buffer at 0x8 (16 bytes).
struct CombatBehaviorStackEntry
{
    void* pBehavior;
    unsigned int uiOffset;
    unsigned int uiPad0C;
};

// The behavior thread's context stack: a buffer, and a small array of entries (local while bit 31 of the size is set).
struct CombatBehaviorStackEntries
{
    unsigned int uiAllocSize;
    unsigned int uiPad04;
    union
    {
        CombatBehaviorStackEntry* pHeap;
        CombatBehaviorStackEntry kLocal[1];
    };

    const CombatBehaviorStackEntry* GetData() const { return (uiAllocSize & 0x80000000) ? kLocal : pHeap; }
};

struct CombatBehaviorStack
{
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPad0C;
    CombatBehaviorStackEntries kEntries;

    template <class T>
    T* GetContext(unsigned int auiIndex) const
    {
        return reinterpret_cast<T*>(pBuffer + kEntries.GetData()[auiIndex].uiOffset);
    }
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorController
{
    char cData[0x68];
    CombatController* pCombatController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the context stack at 0x128, the current index at 0x130, the tree context at 0x158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() const { unsigned int i = uiStackIndex; return pStack->GetContext<T>(i); }
    void SetFailed(bool abFailed) throw();
    void Ascend() throw();

    char cThreadData[0x128];
    CombatBehaviorStack* pStack;            // 0x128
    unsigned int uiStackIndex;              // 0x130
    char cThreadData2[0x158 - 0x134];
    CombatBehaviorController* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatBehaviorCastImmediateSpell: its cast flag at 0x8)
class CombatBehaviorCastImmediateSpell
{
public:
    void Enter();

    char cBehaviorData[8];
    bool bDualCast;   // 0x08
};

// Casts the spell at once when the target is in range and the cast can start; else fails the behavior.
// src: PC_PDB_2019 0x14115fac0
void CombatBehaviorCastImmediateSpell::Enter()
{
    CombatBehaviorContextMagic* pContext = CombatBehaviorController_pCurrentThread->GetCurrentContext<CombatBehaviorContextMagic>();
    CombatProjectileAimController* pAimController = pContext->pAimController;
    if ((!pAimController || pAimController->CheckRange()) && pContext->CheckStartCast() && pContext->CastSpell(bDualCast))
        return;
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorCastImmediateSpell_Enter

// @f4 0x14115fb80  game/ai/combat/CombatBehaviorMagic.cpp:397
namespace ns_CombatBehaviorCastImmediateSpell_Update {
// CombatBehaviorThread and the small-array frame stack of the behaviour tree.
// src: PDB 1.10.155
struct CombatBehaviorThread;


struct ObjectPtr
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        unsigned int uiStackIndex;     // 0x08
        unsigned __int64 uiStackIndexAndPad;
    };
};

struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        unsigned __int8 InternalA[8];
        void* pExternal;
    } Buffer;
};

struct CombatBehaviorStackFrame   // BSTTuple<CombatBehaviorTreeNode const *, unsigned int>
{
    const void* pNode;
    unsigned int uiOffset;
    unsigned int uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                  // 0x000
    unsigned __int8 InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                                       // 0x108
};

struct CombatController;

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned __int8 gapResourceAndThreadArrays[0x68];  // ResourceMap, ThreadArray, CurrentThreadStack, pDefaultThread
    CombatController* pCombatController;               // 0x68
};

struct CombatBehaviorThread   // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    unsigned int uiStackPosition;                  // 0x120
    unsigned int uiReserved;                       // 0x124
    ObjectPtr ContextPtr;            // 0x128
    unsigned __int8 gapAfterContext[0x158 - 0x138];
    CombatBehaviorController* pController;         // 0x158
};

// src: PDB 1.10.155
class MagicItem;
struct MagicCaster
{
    enum State
    {
        NO_SPELL = 0x0,
        REQUEST = 0x1,
        CHARGE = 0x2,
        CAST = 0x4,
        RELEASE = 0x5,
        FIND_TARGETS = 0x6,
        ERR_SPELL_DISABLED = 0x7,
        ERR_ALREADY_CASTING = 0x8,
        ERR_CANNOT_CAST = 0x9,
    };

    void* vftable;                    // 0x00
    BSTArrayHeapAllocator hSounds;    // 0x08
    BSTArrayBase hSoundsBase;         // 0x18
    unsigned int hDesiredTarget;      // 0x20
    unsigned int uiReserved;          // 0x24
    MagicItem* pCurrentSpell;              // 0x28  (MagicItem *)
    State eState;                     // 0x30
};

struct CombatMagicCaster;

// src: PDB 1.10.155 (entries of CombatMagicCaster's vtable up to CalcMagicHoldTime)
struct CombatMagicCasterVtbl
{
    void (__fastcall* Destroy)(CombatMagicCaster*);
    void (__fastcall* DeleteThis)(CombatMagicCaster*);
    unsigned int (__fastcall* GetObjectType)(CombatMagicCaster*);
    void (__fastcall* SaveGame)(CombatMagicCaster*, void*);
    void (__fastcall* LoadGame)(CombatMagicCaster*, void*);
    int (__fastcall* GetCategory)(CombatMagicCaster*);
    bool (__fastcall* CheckStartCast)(CombatMagicCaster*, const CombatController*);
    bool (__fastcall* CheckStopCast)(CombatMagicCaster*, const CombatController*);
    float (__fastcall* CalcCastMagicChance)(CombatMagicCaster*, const CombatController*);
    float (__fastcall* CalcMagicHoldTime)(CombatMagicCaster*, const CombatController*);
};

struct CombatMagicCaster   // src: PDB 1.10.155
{
    CombatMagicCasterVtbl* vftable;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PDB 1.10.155 (its bases are empty, so pMagicCaster is the first member)
struct CombatBehaviorContextMagic
{
    MagicCaster* pMagicCaster;                        // 0x00
    MagicItem* pMagic;                                     // 0x08  (MagicItem *)
    NiPointer<CombatMagicCaster> spCaster;            // 0x10
    NiPointer<void> spAimController;                  // 0x18
};


// src: PC_PDB_2019 0x14115fb80
struct CombatBehaviorCastImmediateSpell
{
    void Update();

    AITimer HoldTimer;   // 0x00
    bool bDualCast;      // 0x08
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the running behaviour thread
extern float AITimer_fTimer;                                      // AITimer::fTimer
extern float fCombatMagicProjectileFiringArc_uValue_str;                                      // fCombatMagicProjectileFiringArc
extern const float real_ff7fffff;                                // -FLT_MAX

void CombatBehaviorThread_Ascend(CombatBehaviorThread* pThread);                             // CombatBehaviorThread::Ascend
void CombatBehaviorThread_SetFailed(CombatBehaviorThread* pThread, bool bFailed);               // CombatBehaviorThread::SetFailed
void CombatBehaviorContextMagic_ReadyCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::ReadyCast
void CombatBehaviorContextMagic_ReleaseCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::ReleaseCast
void CombatBehaviorContextMagic_StopCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::StopCast
bool CombatBehaviorContextMagic_CheckDetection(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::CheckDetection
bool CombatBehaviorContextMagic_CheckAim(CombatBehaviorContextMagic* pContext, float fFiringArc);    // CombatBehaviorContextMagic::CheckAim

// src: PC_PDB_2019 0x14115fb80
void CombatBehaviorCastImmediateSpell::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread* pContextThread = pThread->ContextPtr.pThread;
    CombatBehaviorStackFrame* pFrames =
        pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
            ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
            : reinterpret_cast<CombatBehaviorStackFrame*>(
                pContextThread->StackFrameArray.Allocator.Buffer.pExternal);
    CombatBehaviorContextMagic* pContext = reinterpret_cast<CombatBehaviorContextMagic*>(
        pContextThread->Stack.pBuffer + pFrames[pThread->ContextPtr.uiStackIndex].uiOffset);

    if (!(HoldTimer.fTargetTime > real_ff7fffff))
    {
        MagicCaster::State eState = pContext->pMagicCaster->eState;
        if (eState == (MagicCaster::CHARGE | MagicCaster::REQUEST))
        {
            CombatBehaviorContextMagic_ReadyCast(pContext);

            CombatMagicCaster* pCaster = pContext->spCaster.m_pObject;
            const CombatController* pCombatController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
            float fHoldTime = pCaster->vftable->CalcMagicHoldTime(pCaster, pCombatController);

            HoldTimer.fStartTime = AITimer_fTimer;
            HoldTimer.fTargetTime = fHoldTime;
        }
        else if (eState == MagicCaster::NO_SPELL)
        {
            CombatBehaviorContextMagic_StopCast(pContext);
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }
    }
    else if (AITimer_fTimer - HoldTimer.fStartTime >= HoldTimer.fTargetTime)
    {
        if (pContext->pMagicCaster->eState == MagicCaster::NO_SPELL)
        {
            CombatBehaviorThread_SetFailed(pThread, true);
            CombatBehaviorThread_Ascend(pThread);
        }
        else if (CombatBehaviorContextMagic_CheckDetection(pContext) && CombatBehaviorContextMagic_CheckAim(pContext, fCombatMagicProjectileFiringArc_uValue_str))
        {
            CombatBehaviorContextMagic_ReleaseCast(pContext);
            HoldTimer.fStartTime = -FLT_MAX;
            HoldTimer.fTargetTime = -FLT_MAX;
        }
        else
        {
            float fCurrentTime = AITimer_fTimer;
            HoldTimer.fTargetTime = 0.25f;
            HoldTimer.fStartTime = fCurrentTime;
        }
    }
}
}   // namespace ns_CombatBehaviorCastImmediateSpell_Update

// @f4 0x14115fd50  game/ai/combat/CombatBehaviorMagic.cpp:442
namespace ns_CombatBehaviorCastImmediateSpell_SaveGame {
// The source object whose byte value is appended.  src: reasoned name
struct CombatBehaviorCastImmediateSpell {
    char pad00[8];
    uint8_t bDualCast;        // +0x08
};

// A growable array of bytes.  src: reasoned name
struct BGSSaveFormBuffer {
    char pad00[8];
    uint8_t* Buffer;        // +0x08
    uint32_t iBufferSize;    // +0x10
    uint32_t iBufferPosition;       // +0x14
};

extern "C" void AITimer_SaveGame(CombatBehaviorCastImmediateSpell* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* array, uint32_t count);

// Appends the source's byte value to the array, growing it when full.
// src: reasoned name
void CombatBehaviorCastImmediateSpell_SaveGame(CombatBehaviorCastImmediateSpell* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    AITimer_SaveGame(self);

    uint8_t value = self->bDualCast;
    uint32_t newCount = apSaveGameBuffer->iBufferPosition + 1;

    if (newCount > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newCount);

    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = value;
    apSaveGameBuffer->iBufferPosition = newCount;
}
}   // namespace ns_CombatBehaviorCastImmediateSpell_SaveGame

// @f4 0x14115fdb0  game/ai/combat/CombatBehaviorMagic.cpp:452
namespace ns_CombatBehaviorCastImmediateSpell_LoadGame {
struct CombatBehaviorCastImmediateSpell;

struct CombatBehaviorCastImmediateSpell
{
	char pad00[0x8];
	Member8_Object k8;
    void LoadGame(unsigned __int64 auiArg1);
};

void AITimer_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatBehaviorCastImmediateSpell::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	AITimer_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k8, 1, 1);
}
}   // namespace ns_CombatBehaviorCastImmediateSpell_LoadGame

// @f4 0x14115fdf0  game/ai/combat/CombatBehaviorMagic.cpp:476
namespace ns_CombatBehaviorCastConcentrationSpell_Enter {
// The per-thread holder whose indexed entry is inspected here (TLS offset 0x8f0).
// src: reasoned name
struct TlsHolder;

// The resolved display object.  src: reasoned name
class CombatProjectileAimController;
struct CombatBehaviorContextMagic {
    uint8_t pad000[0x18];
    CombatProjectileAimController* spAimController;            // 0x18
};

// The container that owns the indexed entry table.  src: reasoned name
struct EntryContainer {
    uint8_t* m_pBase;           // 0x00
    uint8_t pad008[0x8];
    uint32_t m_uiFlags;         // 0x10
    uint8_t pad014[0x4];
    void* m_pInline;            // 0x18
};

// One entry of the container's index table: the byte offset of the object.
struct Entry {
    uint8_t pad000[0x8];
    uint32_t m_uiOffset;        // 0x08
    uint8_t pad00c[0x4];
};

struct TlsHolder {
    uint8_t pad000[0x128];
    EntryContainer* m_pContainer;   // 0x128
    uint32_t m_uiIndex;             // 0x130
};

// The two-value result written on success.  src: reasoned name
struct CombatBehaviorCastConcentrationSpell {
    float CheckCastTimer_fStartTime;                 // 0x00
    float CheckCastTimer_fTargetTime;                 // 0x04
    uint8_t bDualCast;            // 0x08
    void Enter();
};

// Threshold and result constants.  src: reasoned name
extern "C" float fCombatMagicProjectileFiringArc_uValue_str;
extern "C" float AITimer_fTimer;

// The per-thread holder (TLS offset 0x8f0).  src: reasoned name
extern "C" __declspec(thread) TlsHolder* CombatBehaviorController_pCurrentThread;

extern "C" bool CombatProjectileAimController_CheckRange(void* linked);
extern "C" bool CombatBehaviorContextMagic_CheckStartCast(CombatBehaviorContextMagic* object);
extern "C" bool CombatBehaviorContextMagic_CheckDetection(CombatBehaviorContextMagic* object);
extern "C" bool CombatBehaviorContextMagic_CheckAim(CombatBehaviorContextMagic* object, float limit);
extern "C" bool CombatBehaviorContextMagic_CastSpell(CombatBehaviorContextMagic* object, uint8_t mode);
extern "C" void CombatBehaviorThread_SetFailed(TlsHolder* holder, bool flag);
extern "C" void CombatBehaviorThread_Ascend(TlsHolder* holder);

// Resolves the current entry and writes its position when it is displayable.
// src: reasoned name
void CombatBehaviorCastConcentrationSpell::Enter()
{
    TlsHolder* holder = CombatBehaviorController_pCurrentThread;
    EntryContainer* container = holder->m_pContainer;
    Entry* pEntries = (container->m_uiFlags & 0x80000000) ? (Entry*)&container->m_pInline : (Entry*)container->m_pInline;
    CombatBehaviorContextMagic* object = (CombatBehaviorContextMagic*)(holder->m_pContainer->m_pBase + pEntries[holder->m_uiIndex].m_uiOffset);

    if ((object->spAimController == 0 || CombatProjectileAimController_CheckRange(object->spAimController))
        && CombatBehaviorContextMagic_CheckStartCast(object)
        && CombatBehaviorContextMagic_CheckDetection(object)
        && CombatBehaviorContextMagic_CheckAim(object, fCombatMagicProjectileFiringArc_uValue_str)
        && CombatBehaviorContextMagic_CastSpell(object, bDualCast))
    {
        CheckCastTimer_fStartTime = AITimer_fTimer;
        CheckCastTimer_fTargetTime = 1.0f;
    }
    else
    {
        TlsHolder* current = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(current, 1);
        CombatBehaviorThread_Ascend(current);
    }
}
}   // namespace ns_CombatBehaviorCastConcentrationSpell_Enter

// @f4 0x14115fee0  game/ai/combat/CombatBehaviorMagic.cpp:496
namespace ns_CombatBehaviorCastConcentrationSpell_Update {
// CombatBehaviorCastConcentrationSpell::Update  // src: PC_PDB_2019 0x14115fee0
// A concentration spell that is already casting is stopped and the behaviour thread
// leaves the context when the caster is done, the target is out of range or out of the
// firing arc; otherwise the check timer is restarted.

struct CombatController;
struct CombatProjectileAimController;


// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// Combat caster state; 0 = the caster holds no spell.  // src: PDB 1.10.155
struct ActorMagicCaster
{
    unsigned char pad00[0x30];
    int eState;  // 0x30
};

// src: PDB 1.10.155 (CombatMagicCaster_vtbl)
struct CombatMagicCaster
{
    virtual void Destructor();                                              // 0x00
    virtual void DeleteThis();                                              // 0x08
    virtual unsigned int GetObjectType();                                   // 0x10
    virtual void SaveGame(void* pBuffer);                                   // 0x18
    virtual void LoadGame(void* pBuffer);                                   // 0x20
    virtual int GetCategory();                                              // 0x28
    virtual bool CheckStartCast(const CombatController* pCombatController); // 0x30
    virtual bool CheckStopCast(const CombatController* pCombatController);  // 0x38
};

// src: PDB 1.10.155
class MagicItem;
struct CombatBehaviorContextMagic
{
    ActorMagicCaster* pMagicCaster;                            // 0x00
    MagicItem* pMagic;                                              // 0x08
    NiPointer<CombatMagicCaster> spCaster;                     // 0x10
    NiPointer<CombatProjectileAimController> spAimController;  // 0x18
};


// src: PDB 1.10.155
struct ObjectPtr
{
    struct CombatBehaviorThread* pThread;  // 0x00
    unsigned int uiStackIndex;             // 0x08
};

// src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  // src: PDB 1.10.155
struct CombatBehaviorStackFrame
{
    const void* pNode;   // 0x00
    unsigned int uiOffset;  // 0x08
    unsigned int uiPad;     // 0x0c
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  // src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;  // 0x000
    unsigned char InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                       // 0x108
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;  // 0x68

    CombatController* GetCombatController() const { return pCombatController; }
};

// src: PDB 1.10.155
class CombatBehaviorTreeNode;
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;                      // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;  // 0x010
    unsigned int uiStackPosition;                   // 0x120
    unsigned int uiReserved;                        // 0x124
    ObjectPtr ContextPtr;             // 0x128
    const CombatBehaviorTreeNode* pCurrentNode;                       // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;                      // 0x140
    int eStatus;                                    // 0x148
    int eState;                                     // 0x14c
    int Flags;                                      // 0x150
    unsigned int uiThreadID;                        // 0x154
    CombatBehaviorController* pController;          // 0x158
};

// src: PC_PDB_2019 0x14115fee0
struct CombatBehaviorCastConcentrationSpell
{
    AITimer CheckCastTimer;  // 0x00
    bool bDualCast;          // 0x08

    void Update();
};

extern float AITimer_fTimer;  // AITimer::fTimer  // src: PDB 1.10.155
extern float fCombatMagicProjectileFiringArc_uValue_str;  // fCombatMagicProjectileFiringArc, 30 degrees  // src: PDB 1.10.155
extern float fCombatMagicConcentrationFiringArcMult_uValue_str;  // fCombatMagicConcentrationFiringArcMult, 1.5  // src: PDB 1.10.155

// behaviour thread of the calling thread  // src: reasoned
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// CombatProjectileAimController::CheckRange  // src: PDB 1.10.155
extern "C" bool CombatProjectileAimController_CheckRange(CombatProjectileAimController* pAimController);
// CombatBehaviorThread::Ascend  // src: PDB 1.10.155
extern "C" void CombatBehaviorThread_Ascend(CombatBehaviorThread* pThread);
// CombatBehaviorContextMagic::StopCast  // src: PDB 1.10.155
extern "C" void CombatBehaviorContextMagic_StopCast(CombatBehaviorContextMagic* pContext);
// CombatBehaviorContextMagic::CheckAim  // src: PDB 1.10.155
extern "C" bool CombatBehaviorContextMagic_CheckAim(CombatBehaviorContextMagic* pContext, float fArc);

// src: PC_PDB_2019 0x14115fee0
void CombatBehaviorCastConcentrationSpell::Update()
{
    if ( AITimer_fTimer - CheckCastTimer.fStartTime >= CheckCastTimer.fTargetTime )
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread* pContextThread = pThread->ContextPtr.pThread;
        CombatBehaviorStackFrame* pFrames =
            pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
                ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
                : reinterpret_cast<CombatBehaviorStackFrame*>(
                      pContextThread->StackFrameArray.Allocator.Buffer.pExternal);
        CombatBehaviorContextMagic* pContext = reinterpret_cast<CombatBehaviorContextMagic*>(
            pContextThread->Stack.pBuffer + pFrames[pThread->ContextPtr.uiStackIndex].uiOffset);

        if ( pContext->pMagicCaster->eState == MagicCaster::NO_SPELL
             || pContext->spCaster.m_pObject->CheckStopCast(pThread->pController->GetCombatController())
             || (pContext->spAimController.m_pObject != NULL
                 && !CombatProjectileAimController_CheckRange(pContext->spAimController.m_pObject))
             || !CombatBehaviorContextMagic_CheckAim(pContext, fCombatMagicProjectileFiringArc_uValue_str * fCombatMagicConcentrationFiringArcMult_uValue_str) )
        {
            CombatBehaviorContextMagic_StopCast(pContext);
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }

        float fTimerNow = AITimer_fTimer;
        CheckCastTimer.fTargetTime = 0.25f;
        CheckCastTimer.fStartTime = fTimerNow;
    }
}
}   // namespace ns_CombatBehaviorCastConcentrationSpell_Update

// @f4 0x141160050  game/ai/combat/CombatBehaviorMagic.cpp:523
namespace ns_CombatBehaviorCastConcentrationSpell_SaveGame {
// Growable byte buffer that values are appended to.
struct BGSSaveFormBuffer
{
    void* owner;        // 0x00
    uint8_t* Buffer;      // 0x08
    uint32_t iBufferSize;  // 0x10
    uint32_t iBufferPosition;      // 0x14

    void Write(uint8_t value);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t newCapacity);

inline void BGSSaveFormBuffer::Write(uint8_t value)
{
    uint32_t newSize = iBufferPosition + 1;
    if (newSize > iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(this, newSize);
    Buffer[iBufferPosition] = value;
    iBufferPosition = newSize;
}

struct CombatBehaviorCastConcentrationSpell
{
    void* CheckCastTimer;    // 0x00
    uint8_t bDualCast;   // 0x08

    void CombatBehaviorCastConcentrationSpell_SaveGame(BGSSaveFormBuffer* buffer);
};

void AITimer_SaveGame(CombatBehaviorCastConcentrationSpell* record, BGSSaveFormBuffer* buffer);

// Writes the base record, then appends the one-byte value.
void CombatBehaviorCastConcentrationSpell::CombatBehaviorCastConcentrationSpell_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    AITimer_SaveGame(this, apSaveGameBuffer);
    apSaveGameBuffer->Write(bDualCast);
}
}   // namespace ns_CombatBehaviorCastConcentrationSpell_SaveGame

// @f4 0x1411600b0  game/ai/combat/CombatBehaviorMagic.cpp:533
namespace ns_CombatBehaviorCastConcentrationSpell_LoadGame {
struct CombatBehaviorCastConcentrationSpell;

struct CombatBehaviorCastConcentrationSpell
{
	char pad00[0x8];
	Member8_Object k8;
    void LoadGame(unsigned __int64 auiArg1);
};

void AITimer_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatBehaviorCastConcentrationSpell::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	AITimer_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k8, 1, 1);
}
}   // namespace ns_CombatBehaviorCastConcentrationSpell_LoadGame

// @f4 0x141161230  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMagic_lambda_14e183bb_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorMagic_lambda_14e183bb_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorMagic_lambda_14e183bb_operator_call

// @f4 0x1411612b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMagic_lambda_3013e347_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorMagic_lambda_3013e347_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorMagic_lambda_3013e347_operator_call

// @f4 0x141161330  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMagic_lambda_877a01e6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorMagic_lambda_877a01e6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorMagic_lambda_877a01e6_operator_call

// @f4 0x1411613c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMagic_lambda_3ff29791_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorMagic_lambda_3ff29791_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorMagic_lambda_3ff29791_operator_call

// @f4 0x1411613e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorMagic_lambda_3ff29791_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x141161430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMagic_lambda_bb457d99_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMagic_lambda_bb457d99_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorMagic_lambda_bb457d99_operator_call

// @f4 0x141161480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMagic_lambda_bb457d99_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMagic_lambda_bb457d99_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorMagic_lambda_bb457d99_helper_func_cdecl

// @f4 0x1411614e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMagic_lambda_50634135_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMagic_lambda_50634135_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorMagic_lambda_50634135_operator_call

// @f4 0x141161530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMagic_lambda_50634135_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMagic_lambda_50634135_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorMagic_lambda_50634135_helper_func_cdecl

// @f4 0x141161760  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorMagic {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x141161760
template <>
template <>
CombatBehaviorExpression<EquipItemFunc>::operator CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*kFunction.pFunction)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorMagic

// @f4 0x1411617c0  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorMagic {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*pFunction)();
    }

    F pFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x1411617c0
template <>
template <>
EquipItemFunc::operator CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*pFunction)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorMagic

// @f4 0x141161820  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextMagic {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMagic {
public:
    float GetChargeTime() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

template <class F, class A>
class CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > {
public:
    template <class R>
    operator R() const {
        return kFunction.pFunction(kFunction.kArgument);
    }

    CombatBehaviorFunc1<F, A> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;

typedef CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<MagicFloatFunc> > Func1Type;

// src: PC_PDB_2019 0x141161820
template CombatBehaviorExpression<Func1Type>::operator bool() const;
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextMagic

// @f4 0x141161880  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorContextMagic {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMagic {
public:
    float GetChargeTime() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;

// src: PC_PDB_2019 0x141161880
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<MagicFloatFunc> >::operator bool() const;
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorContextMagic

// @f4 0x1411619f0  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextMagic {
struct CombatBehaviorTree_AddValueNode_CombatBehaviorContextMagic_Object;

void CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextMagic(CombatBehaviorTree_AddValueNode_CombatBehaviorContextMagic_Object* object);

// Constructor wrapper: runs the base initialisation and returns the object.
CombatBehaviorTree_AddValueNode_CombatBehaviorContextMagic_Object* CombatBehaviorTree_AddValueNode_CombatBehaviorContextMagic(CombatBehaviorTree_AddValueNode_CombatBehaviorContextMagic_Object* object)
{
    CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextMagic(object);
    return object;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextMagic

// @f4 0x141161a10  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_MagicSystem_CastingType {
void CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType(void* apThis);

void* CombatBehaviorTree_AddValueNode_MagicSystem_CastingType(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_MagicSystem_CastingType

// @f4 0x141161a30  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextMagic {
struct Allocator {
    uint32_t state;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextMagic;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextMagic(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextMagic;
        memory->field_28 = apNode;
        memory->field_30 = *arValue;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_2(&apNode->field_08, BSFixedString_ctor_char(&string, apName));
    BSFixedString_dtor(&string);
    char pname[0x104];
    BSsprintf_char_uint64(pname, 0x104, "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextMagic

// @f4 0x141161b20  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType {
// CombatBehaviorTreeNode base (8 bytes: vftable pointer) // src: PDB 1.10.155
// The allocated block is 0x38 bytes: node at offset 0, then a second struct at offset 0x8
// with vtable slot at +0x28 (offset 0x28 from node base = offset 0x20 from second struct)
// and value at +0x30 (offset 0x28 from second struct)
struct CombatBehaviorTreeNode {
    void* vftable;
};

// CombatBehaviorTree::TreeBuilder // src: PDB 1.10.155
struct TreeBuilder;

// --- Forward declarations ---

extern const char str_ValueNode_s[];
extern const unsigned char CombatBehaviorTreeValueNodeT_vftable_MagicSystem_CastingType[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* pInitialized, uint32_t* puiinitFence);
void* MemoryManager_Allocate(void* pBuffer, uint32_t size, uint32_t alignment, bool zeroInit);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* thisptr);
BSFixedString* BSFixedString_ctor_char(BSFixedString* thisptr, const char* apName);
void BSFixedString_dtor(BSFixedString* thisptr);
BSFixedString* BSFixedString_operator_assign_2(BSFixedString* thisptr, const BSFixedString* src);
void BSsprintf_char_uint64(char* buf, uint32_t bufSize, const char* fmt, ...);
void CombatBehaviorTree_AddNode(TreeBuilder* builder, const char* name, CombatBehaviorTreeNode* node);

// CombatBehaviorTree::AddValueNodeT<unsigned int,enum MagicSystem::CastingType> // src: PDB 1.10.155
TreeBuilder* CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType(TreeBuilder* result, const char* apName, uint32_t* arValue, const unsigned char* apNode)
{
    CombatBehaviorTreeNode* node;
    char pname[272];

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* pAlloc = MemoryManager_Allocate((void*)&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    node = (CombatBehaviorTreeNode*)pAlloc;

    if (pAlloc != nullptr) {
        CombatBehaviorTreeNode_ctor(node);
        *(const unsigned char**)((char*)node + 0x28) = apNode;
        node->vftable = (void*)&CombatBehaviorTreeValueNodeT_vftable_MagicSystem_CastingType;
        *(uint32_t*)((char*)node + 0x30) = *arValue;
    } else {
        node = nullptr;
    }

    BSFixedString v13;
    BSFixedString* pStr = BSFixedString_ctor_char(&v13, apName);
    BSFixedString_operator_assign_2((BSFixedString*)(apNode + 8), pStr);
    BSFixedString_dtor(&v13);

    BSsprintf_char_uint64(pname, 0x104, str_ValueNode_s, apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType

// @f4 0x141161c10  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastConcentrationSpell {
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

// A behavior that casts a concentration spell.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCastConcentrationSpell {
public:
    CombatBehaviorCastConcentrationSpell() : startTime(-FLT_MAX), endTime(-FLT_MAX), casting(false) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    float startTime;
    float endTime;
    bool casting;
};

// Makes room for a CombatBehaviorCastConcentrationSpell on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCastConcentrationSpell) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCastConcentrationSpell;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastConcentrationSpell

// @f4 0x141161c70  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastConcentrationSpell_bool {
// Allocates a concentration-spell casting behavior on a combat behavior stack: the stack's buffer is made big enough,
// the new object's position is taken and the size advanced, the behavior is built in place (its cast timer unset, the
// dual-cast flag from the argument), and a pointer object (stack and position) is returned.
// Names from the PDB (src: PDB 1.10.155): CombatBehaviorStack with Allocate, CheckBuffer (in a comment), pBuffer,
// uiBufferSize and uiSize, its ObjectPtr with pStack, uiPosition and QPosition, CombatBehaviorCastConcentrationSpell
// with CheckCastTimer and bDualCast, AITimer with its members. The types are private stand-ins until include/ has them.

// src: PDB 1.10.155
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155 (members and constructor)
class CombatBehaviorCastConcentrationSpell
{
public:
    CombatBehaviorCastConcentrationSpell(bool dualCast) : bDualCast(dualCast) {}

    AITimer CheckCastTimer;
    bool    bDualCast;
};

// src: PDB 1.10.155 (class, members and methods)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* stack, uint32_t position) : pStack(stack), uiPosition(position) {}

        uint32_t QPosition() const { return uiPosition; }

        const CombatBehaviorStack* pStack;
        uint32_t                   uiPosition;
    };

    template <class T, class Data1>
    ObjectPtr Allocate(const Data1& data1);

    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // CheckBuffer (src: PDB 1.10.155)

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell, bool>(
    const bool& data1)
{
    uint32_t newSize = uiSize + sizeof(CombatBehaviorCastConcentrationSpell);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object(this, uiSize);
    uiSize = newSize;
    new (pBuffer + object.QPosition()) CombatBehaviorCastConcentrationSpell(data1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastConcentrationSpell_bool

// @f4 0x141161ce0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell {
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

// A behavior that casts a spell at once.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCastImmediateSpell {
public:
    CombatBehaviorCastImmediateSpell() : startTime(-FLT_MAX), endTime(-FLT_MAX), casting(false) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    float startTime;
    float endTime;
    bool casting;
};

// Makes room for a CombatBehaviorCastImmediateSpell on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastImmediateSpell>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCastImmediateSpell) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCastImmediateSpell;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell

// @f4 0x141161d40  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell_bool {
struct CombatBehaviorStack;

struct SampleHandle
{
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct SampleState
{
    float minimum;
    float maximum;
    uint8_t mode;

    explicit SampleState(uint8_t sampleMode)
        : minimum(-FLT_MAX), maximum(-FLT_MAX), mode(sampleMode) {}
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    SampleHandle CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell_bool(const uint8_t& mode);
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t requiredCapacity);

SampleHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell_bool(const uint8_t& arData1)
{
    const uint32_t newSize = uiSize + sizeof(SampleState);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = uiSize;
    SampleHandle result = { this, offset };
    uiSize = newSize;
    new (pBuffer + offset) SampleState(arData1);
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell_bool

// @f4 0x141161db0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMagic {
struct PayloadLayout
{
    void* fields;
    uint64_t field08;
    uint32_t fieldCount;
    uint32_t field14;
    uint32_t payloadSize;
};

struct Entry
{
    uint64_t field00;
    uint64_t field08;
    void* owner;
    void* next;
};

struct CombatBehaviorStack;
struct EntryHandle
{
    CombatBehaviorStack* arena;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    EntryHandle CombatBehaviorStack_Allocate_CombatBehaviorContextMagic();
};

const PayloadLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* arena, uint32_t capacity);
void CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(Entry* entry);

inline uint32_t AlignToWord(uint32_t size)
{
    return (size + 3) & ~3u;
}

EntryHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorContextMagic()
{
    const uint32_t payloadSize = AlignToWord(BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic()->payloadSize);
    const uint32_t newSize = uiSize + AlignToWord(sizeof(Entry) + payloadSize);
    CombatBehaviorStack_CheckBuffer(this, newSize);

    const uint32_t offset = uiSize;
    uiSize = newSize;
    EntryHandle handle = { this, offset };

    Entry* entry = reinterpret_cast<Entry*>(reinterpret_cast<uintptr_t>(pBuffer) + offset);
    if (entry)
    {
        CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(entry);
        entry->owner = 0;
        entry->next = 0;
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMagic

// @f4 0x141161e20  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMagic_CombatInventoryItem {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    Ret CombatBehaviorStack_Allocate_CombatBehaviorContextMagic_NiPointer(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(CombatBehaviorStack* b) throw();
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* b, uint32_t size) throw();
void CombatBehaviorContextMagic_ctor_CombatInventoryItem(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorContextMagic_NiPointer(Callback* arData1)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x20) + this->uiSize;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->uiSize;
    this->uiSize = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->pBuffer + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = arData1->fn(item);
        CombatBehaviorContextMagic_ctor_CombatInventoryItem(ptr, *res);
    }
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMagic_CombatInventoryItem

// @f4 0x141161ee0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPrepareDualCast {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorPrepareDualCast(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPrepareDualCast

// @f4 0x141161f30  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextMagic {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextMagic[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextMagic;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextMagic(const NodeExpression* arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*arCondition, abFail) : nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextMagic

// @f4 0x141161fd0  game/ai/combat/CombatBehaviorTree.inl:195
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextMagic {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextMagic;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext_CombatBehaviorContextMagic(uint64_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextMagic;
        node->field_28 = *arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextMagic

// @f4 0x141162080  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastConcentrationSpell {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCastConcentrationSpell;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastConcentrationSpell

// @f4 0x141162170  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCastImmediateSpell;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell

// @f4 0x1411621e0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell_bool {
// src: PC_PDB_2019 0x1411621e0 (declaration types; members are read and written at byte offsets)

extern uint8_t CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorCastImmediateSpell[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell_bool(uint8_t* arData1)
{
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    uint8_t* allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)(0 + 0x30), 0, false);
    if (((uint64_t)allocate != (uint64_t)0)) {
        CombatBehaviorTreeNode_ctor(allocate);
        *(uint64_t*)(allocate) = (uint64_t)CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorCastImmediateSpell;
        *(uint8_t*)(allocate + 0x28) = (uint8_t)*(uint8_t*)(arData1);
        return allocate;
    } else {
        return allocate;
    }
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell_bool

// @f4 0x141162260  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPrepareDualCast {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorPrepareDualCast;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPrepareDualCast

// @f4 0x1411622f0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMagic {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[4];
    uint32_t uiSize;
    void Deallocate();
};

struct Info
{
    uint8_t unknown000[0x18];
    uint32_t length;
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();

void CombatBehaviorContextMagic_dtor(void* buffer);

void CombatBehaviorStack::Deallocate()
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    uint32_t blockSize = (info->length + 3) & 0xfffffffc;
    blockSize += 0x20;
    void* buffer = pBuffer + (uiSize - blockSize);
    CombatBehaviorContextMagic_dtor(buffer);
    uiSize -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMagic

// @f4 0x141162340  bscore/BSTArray.h:712
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_e857d47e(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1411623c0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a

// @f4 0x1411625b0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMagic {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMagic()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMagic

// @f4 0x1411625d0  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMagic {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMagic()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMagic

// @f4 0x141162610  game/ai/combat/CombatObject.h:47
struct CombatFormObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

CombatFormObject* CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(void* apThis);

void CombatObjectT_Load_CombatMagicCaster(void* apThis, CombatFormObject** apOut)
{
	CombatFormObject* pNew = CombatObjectT_Load_CombatFormObject_BGSSaveFormBuffer(apThis);
	CombatFormObject* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->m_uiRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->m_uiRefCount))
			pOld->DeleteThis();
	}
}

// @f4 0x141162660
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextMagic_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_ctor

// @f4 0x1411626f0
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMagic {
void CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMagic(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMagic

// @f4 0x141162710  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextMagic {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextMagic[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextMagic(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextMagic;
	apThis->u28 = arCondition->u0;
	apThis->u30 = arCondition->u8;
	apThis->u38 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextMagic

// @f4 0x141162760  game/ai/combat/CombatBehaviorTreeNode.h:351
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextMagic {
extern void* CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextMagic[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextMagic(void** apThis, void* const* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextMagic;
	apThis[5] = *arData1;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextMagic

// @f4 0x1411627a0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_ctor

// @f4 0x1411627d0  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorCastConcentrationSpell {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorCastConcentrationSpell[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorCastConcentrationSpell(Object* apThis, Arg1* arData1)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorCastConcentrationSpell;
	apThis->u28 = (unsigned char)arData1->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorCastConcentrationSpell

// @f4 0x141162810  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorCastImmediateSpell_bool_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorCastImmediateSpell[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject1_CombatBehaviorCastImmediateSpell_bool_ctor(Object* apThis, Arg1* arData1)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorCastImmediateSpell;
	apThis->u28 = (unsigned char)arData1->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorCastImmediateSpell_bool_ctor

// @f4 0x141162850
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_ctor {
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorCastConcentrationSpell[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_vftable_CombatBehaviorCastConcentrationSpell;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_ctor

// @f4 0x141162880
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_ctor

// @f4 0x1411628b0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_ctor

// @f4 0x1411628e0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCastConcentrationSpell {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorCastConcentrationSpell[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCastConcentrationSpell();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCastConcentrationSpell()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorCastConcentrationSpell;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCastConcentrationSpell

// @f4 0x141162910
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_ctor {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::`vftable`  // src: PDB 1.10.155
extern const unsigned char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorCastImmediateSpell[];

// CombatBehaviorCastImmediateSpell  // src: PDB 1.10.155
class CombatBehaviorCastImmediateSpell;

// CombatBehaviorTreeNode  // src: PDB 1.10.155
class CombatBehaviorTreeNode
{
public:
    const void* __vftable;  // 0x00
};

// CombatBehaviorTreeNode::CombatBehaviorTreeNode  // src: PDB 1.10.155
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* this_);

// CombatBehaviorTreeNodeObjectBase<T>  // src: PDB 1.10.155
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObjectBase();
};

template <class T>
CombatBehaviorTreeNodeObjectBase<T>::CombatBehaviorTreeNodeObjectBase()
{
    CombatBehaviorTreeNode_ctor(this);
    this->__vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorCastImmediateSpell;
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_ctor

// @f4 0x141162940
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_ctor

// @f4 0x141162970  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextMagic {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextMagic[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBA?AW4CastingType@MagicSystem@@XZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextMagic;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextMagic

// @f4 0x1411629c0  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_MagicSystem_CastingType_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
};

extern void* CombatBehaviorTreeValueNodeT_vftable_MagicSystem_CastingType[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_unsigned_int_MagicSystem_CastingType_ctor(Object* apThis, Arg1* arValue, unsigned __int64 apNode)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = apNode;
	apThis->pVtable = CombatBehaviorTreeValueNodeT_vftable_MagicSystem_CastingType;
	apThis->u30 = arValue->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_MagicSystem_CastingType_ctor

// @f4 0x141162a10  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextMagic {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void GetObjectSize();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x20 is described by a layout.
struct LayoutData20 {
    char unk00[0x20];
    char block[1];  // 20
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData20* CombatStaticBlackboard_ctor_CombatBehaviorContextMagic(LayoutData20* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextMagic

// @f4 0x141162a90
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextMagic {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextMagic(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextMagic

// @f4 0x141162b00  game/ai/combat/CombatBehaviorMagic.cpp:43
namespace ns_CombatBehaviorTreeMagic_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMagic {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMagic (src: RTTI)
extern const void* const CombatBehaviorTreeMagic_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Magic": constructor of CombatBehaviorTreeMagic
CombatBehaviorTreeMagic* ConstructCombatBehaviorTreeMagic(CombatBehaviorTreeMagic* tree)
{
    CombatBehaviorTree_ctor(tree, "Magic");
    tree->vtable = CombatBehaviorTreeMagic_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeMagic_ctor

// @f4 0x141162b40
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(void* object);

void CombatBehaviorContext_CombatBehaviorContextMagic_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_dtor

// @f4 0x141162ba0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMagic {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMagic(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMagic

// @f4 0x141162cd0  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextMagic {
struct CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_Owner;

struct CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_Member {
    virtual void Unknown00();
    virtual void GetObjectSize();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Visit(void* target);

    uint64_t reserved;
    uint32_t offset;
};

struct CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_List {
    CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_Member** data;
    uint64_t capacity;
    uint32_t size;
};

CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_List* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_Owner* owner);

// Visits every registered member of the owner with the address of its field inside the owner.
void CombatStaticBlackboard_dtor_CombatBehaviorContextMagic(CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_Owner* owner)
{
    CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_List* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(owner);
    if (list->size) {
        for (uint32_t i = 0; i < list->size; ++i) {
            CombatStaticBlackboard_dtor_CombatBehaviorContextMagic_Member* member = list->data[i];
            member->Visit((char*)owner + member->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextMagic

// @f4 0x141162d30
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMagic {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMagic(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMagic

// @f4 0x141162da0  gamebryo/corelibs/nimain/nismartpointer.h:155
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ObjectPointer
{
    RefCountedObject* object;

    ObjectPointer& NiPointer_CombatMagicCaster_operator_assign(RefCountedObject* replacement);
};

ObjectPointer& ObjectPointer::NiPointer_CombatMagicCaster_operator_assign(RefCountedObject* replacement)
{
    RefCountedObject* previous = object;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        object = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
            previous->DeleteThis();
    }
    return *this;
}

// @f4 0x141162e00
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBAMXZ@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextMagic

// @f4 0x141162e60
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextMagic@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextMagic

// @f4 0x141162ec0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextMagic@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextMagic

// @f4 0x141162f20
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorCastConcentrationSpell {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorCastConcentrationSpell@@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorCastConcentrationSpell

// @f4 0x141162f80
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorCastImmediateSpell {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorCastImmediateSpell@@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorCastImmediateSpell

// @f4 0x141162fe0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCastConcentrationSpell {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCastConcentrationSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCastConcentrationSpell

// @f4 0x141163040
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCastImmediateSpell {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCastImmediateSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCastImmediateSpell

// @f4 0x1411630a0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorPrepareDualCast {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPrepareDualCast@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorPrepareDualCast

// @f4 0x141163100
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCastConcentrationSpell {
struct BehaviorObject;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(BehaviorObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BehaviorObject* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCastConcentrationSpell(BehaviorObject* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCastConcentrationSpell

// @f4 0x141163160
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCastImmediateSpell {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorCastImmediateSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCastImmediateSpell

// @f4 0x1411631c0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorPrepareDualCast {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPrepareDualCast@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorPrepareDualCast

// @f4 0x141163220
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextMagic {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextMagic(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextMagic

// @f4 0x141163280
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_MagicSystem_CastingType {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_MagicSystem_CastingType(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_MagicSystem_CastingType

// @f4 0x1411632e0
namespace ns_CombatBehaviorContextMagic_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextMagic_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextMagic_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMagic_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextMagic_scalar_deleting_dtor

// @f4 0x141163340  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Abort {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_CombatBehaviorContextMagic_Abort();
    void CombatBehaviorContext_CombatBehaviorContextMagic_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_CombatBehaviorContextMagic_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_CombatBehaviorContextMagic_Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Abort

// @f4 0x1411633b0  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextMagic_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Abort(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextMagic_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Abort

// @f4 0x1411633c0  game/ai/combat/CombatBehaviorTreeNode.inl:48
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}

// @f4 0x1411633f0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Abort

// @f4 0x141163420  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Abort

// @f4 0x141163450  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatMagicCaster_Acquire {
extern "C" long _InterlockedIncrement(long* addend);

struct CombatMagicCaster
{
    uint8_t unknown000[8];
    long m_uiRefCount;
};

CombatMagicCaster* NiPointer_CombatMagicCaster_Acquire(void* context, CombatMagicCaster* apObject)
{
    if (apObject != NULL)
        _InterlockedIncrement(&apObject->m_uiRefCount);
    return apObject;
}
}   // namespace ns_NiPointer_CombatMagicCaster_Acquire

// @f4 0x141163460  game/ai/combat/CombatBlackboard.inl:697
struct Obj {
    char m_pad_0[0x20];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextMagic(Obj* self, int a) { memset_2(self->m_arr, 0, a); }

// @f4 0x141163470  game/ai/combat/CombatBlackboard.inl:706
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextMagic()
{
}

// @f4 0x141163480  game/ai/combat/CombatBehaviorContext.h:54
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextMagic_Enter()
{
}

// @f4 0x141163490  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextMagic {
struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    RecordEntry* Entries()
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint32_t index;
};

extern __declspec(thread) RecordCursor* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorThread
{
    uint8_t traversalData[0x148];
    uint32_t eStatus;
};

void CombatBehaviorThread_Ascend(CombatBehaviorThread* traversal);
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* traversal, uint32_t childIndex);

struct TraversalVisitor
{
    uint8_t visitorData[0x28];
    bool (*ShouldVisitChild)();
    void (*VisitRecord)(void* record);
    bool skipChildren;

    void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextMagic(CombatBehaviorThread* traversal);
};

void TraversalVisitor::CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextMagic(CombatBehaviorThread* apThread)
{
    RecordCursor* cursor = CombatBehaviorController_pCurrentThread;
    RecordStorage* storage = cursor->storage;
    VisitRecord(storage->data + storage->Entries()[cursor->index].offset);
    if (ShouldVisitChild())
        return CombatBehaviorThread_Descend_uint(apThread, 0);

    if (skipChildren)
        apThread->eStatus = 1;
    return CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextMagic

// @f4 0x141163530  game/ai/combat/CombatBehaviorTreeNode.inl:379
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextMagic {
// src: PC_PDB_2019 0x141163530

class CombatBehaviorThread;
class CombatInventoryItem;
class CombatBehaviorContextMagic;


class CombatBehaviorEquipContext;

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    Func pFunc;
};


// The byte stack the contexts of a behaviour thread live on.
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class Context, class Arg>
    ObjectPtr Allocate(const Arg& arArg);

    template <class T>
    void Push(const T& arValue)
    {
        unsigned int uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* pValue = (T*)(pBuffer + uiSize);
        uiSize = uiNewSize;
        *pValue = arValue;
    }

    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiPosition) : pThread(apThread), uiPosition(auiPosition) {}

        CombatBehaviorThread* pThread;
        unsigned int uiPosition;
    };

    void Descend(unsigned int auiFlags);

    CombatBehaviorStack Stack;
    char StackFrameArray[0x108];
    unsigned int uiStackFrameCount;
    unsigned int unk11c;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    int eStatus;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void GetName() const;
    virtual void Enter(CombatBehaviorThread* apThread) const;

    char unk08[0x20];
};

template <class Context, class Arg>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    Arg Argument;
};

template <class Context, class Arg>
void CombatBehaviorTreeCreateContextNode1<Context, Arg>::Enter(CombatBehaviorThread* apThread) const
{
    {
        CombatBehaviorStack::ObjectPtr pcontextPtr = apThread->Stack.Allocate<Context>(Argument);
    }
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
    if (apThread->eStatus != 1)
        apThread->Descend(0);
}

typedef const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*EquipItemFunc)() const;

template class CombatBehaviorTreeCreateContextNode1<
    CombatBehaviorContextMagic,
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, EquipItemFunc> > >;
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextMagic

// @f4 0x141163680  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCastConcentrationSpell {
// The behavior stack the node appends its state to.  src: reasoned name
struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;        // 0x00
    uint32_t Stack_uiBufferSize;   // 0x08
    uint32_t Stack_uiSize;       // 0x0c
    uint8_t m_auGap10[0x110];
    uint32_t uiStackPosition;  // 0x120
};

// One appended stack element: two coordinates and the node type.
// src: reasoned name
struct StackEntry
{
    float m_fA;        // 0x00
    float m_fB;        // 0x04
    uint8_t m_ucType;  // 0x08
    uint8_t m_auGap09[3];
};

// The behavior node whose type is pushed.  src: reasoned name
struct BehaviorNode
{
    uint8_t m_auGap00[0x28];
    uint8_t m_ucType;  // 0x28
};

// Grows the stack's data buffer to at least the requested size.  src: reasoned name
extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);

// Processes the stack's active element.  src: reasoned name
extern "C" void CombatBehaviorCastConcentrationSpell_Enter(uint8_t* element);

// src: reasoned name — pushes the node's state onto the behavior stack.
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCastConcentrationSpell(BehaviorNode* self, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->Stack_uiSize + 12;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);

    StackEntry* entry = (StackEntry*)(apThread->Stack_pBuffer + apThread->Stack_uiSize);
    apThread->Stack_uiSize = newSize;

    if (entry != NULL)
    {
        entry->m_ucType = self->m_ucType;
        entry->m_fA = -FLT_MAX;
        entry->m_fB = -FLT_MAX;
    }

    CombatBehaviorCastConcentrationSpell_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCastConcentrationSpell

// @f4 0x1411636f0  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCastImmediateSpell {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorCastImmediateSpell_Enter(void* self);

struct Cls {
    uint8_t unk00[0x28];
    uint8_t unk28;
};

struct CombatBehaviorThread {
    void* Stack_pBuffer;
    uint8_t unk08[0x4];
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCastImmediateSpell(Cls* self, CombatBehaviorThread* apThread)
{
    uint32_t ebx = apThread->Stack_uiSize + 0xc;
    CombatBehaviorStack_CheckBuffer(apThread, ebx);
    uint32_t edx = apThread->Stack_uiSize;
    apThread->Stack_uiSize = ebx;
    uint8_t* rdx = static_cast<uint8_t*>(apThread->Stack_pBuffer) + edx;
    if (rdx != nullptr) {
        uint8_t al = self->unk28;
        *reinterpret_cast<uint32_t*>(rdx) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(rdx + 4) = 0xff7fffff;
        rdx[8] = al;
    }
    uint32_t ecx = apThread->uiStackPosition;
    void* rcx = static_cast<uint8_t*>(apThread->Stack_pBuffer) + ecx;
    CombatBehaviorCastImmediateSpell_Enter(rcx);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCastImmediateSpell

// @f4 0x141163760  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_Enter {
struct ConcentrationSpellFrame {
    float startTime;
    float updateTime;
    bool started;

    ConcentrationSpellFrame() : startTime(-FLT_MAX), updateTime(-FLT_MAX), started(false)
    {}
};

struct BehaviorStack {
    unsigned char* storage;
    uint32_t unknown08;
    uint32_t usedBytes;
};

class CombatBehaviorCastConcentrationSpell;

template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(BehaviorStack& stack);
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t bytes);
void CombatBehaviorCastConcentrationSpell_Enter(void* behaviorData);

// src: RTTI (owning behavior type) and the creation of its active frame.
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Enter(BehaviorStack& apThread)
{
    const uint32_t end = apThread.usedBytes + sizeof(ConcentrationSpellFrame);
    CombatBehaviorStack_CheckBuffer(&apThread, end);

    const uint32_t frameOffset = apThread.usedBytes;
    apThread.usedBytes = end;
    ::new (apThread.storage + frameOffset) ConcentrationSpellFrame();

    const uint32_t behaviorDataOffset = *reinterpret_cast<const uint32_t*>(
        reinterpret_cast<unsigned char*>(&apThread) + 0x120);
    CombatBehaviorCastConcentrationSpell_Enter(apThread.storage + behaviorDataOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_Enter

// @f4 0x1411637c0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorCastImmediateSpell_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_Enter(void* context, CombatBehaviorThread* apThread)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0xc;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0;
    }
    CombatBehaviorCastImmediateSpell_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_Enter

// @f4 0x141163820  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorPrepareDualCast {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorPrepareDualCast::Enter  // src: modding community (Buffout 4 PDB)
    void Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorPrepareDualCast::Context>();
    apThread->GetObject<CombatBehaviorPrepareDualCast>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_Enter

// @f4 0x141163860  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextMagic {
class CombatBehaviorThread;

class CombatBehaviorStack
{
public:
    // A position inside a behavior stack.
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        const CombatBehaviorStack* pStack;  // 00
        unsigned int uiPosition;            // 08
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T>
    void Push(const T& arValue)
    {
        unsigned int uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* pValue = reinterpret_cast<T*>(pBuffer + uiSize);
        uiSize = uiNewSize;
        *pValue = arValue;
    }

    char* pBuffer;          // 00
    unsigned int uiCapacity; // 08
    unsigned int uiSize;    // 0C
};

class CombatBehaviorTreeNode;
class CombatBehaviorThread
{
public:
    // A position inside the thread's stack frames.
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiFrame) : pThread(apThread), uiFrame(auiFrame) {}

        CombatBehaviorThread* pThread;  // 00
        unsigned int uiFrame;           // 08
    };

    enum STATUS { STATUS_ZERO = 0, STATUS_ONE = 1 };

    void Descend(unsigned int auiChild);

    CombatBehaviorStack Stack;                  // 000
    char StackFrameArrayHead[0x118 - 0x10];     // 010 BSTSmallArray<...,16> (capacity + inline frames)
    unsigned int uiFrameCount;                  // 118 StackFrameArray size
    unsigned int pad11c;
    unsigned int uiStackPosition;               // 120
    unsigned int pad124;
    ObjectPtr ContextPtr;                       // 128
    const CombatBehaviorTreeNode* pCurrentNode;                   // 138
    const CombatBehaviorTreeNode* pPreviousNode;                  // 140
    STATUS eStatus;                             // 148
};

class CombatBehaviorContextMagic;

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    char pad00[0x28];
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
protected:
    void EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr) const;
};

// src: PC_PDB_2019 0x141163860
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::EnterContext(CombatBehaviorThread* apThread,
                                                                                  CombatBehaviorStack::ObjectPtr apContextPtr) const
{
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiFrameCount - 1);
    if (apThread->eStatus != CombatBehaviorThread::STATUS_ONE)
        apThread->Descend(0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextMagic

// @f4 0x1411638f0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Exit {
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorContextMagic
{
public:
    ~CombatBehaviorContextMagic();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};


class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x20;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void GetName();
    virtual void Enter();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1411638f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextMagic>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Exit

// @f4 0x141163970  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCastConcentrationSpell {
struct SpellCastState {
    unsigned char castingData[0x30];
    unsigned active;
};
struct SpellContext {
    SpellCastState* cast;
};
extern void CombatBehaviorContextMagic_StopCast(SpellContext*);


struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct ObjectPtr {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    ObjectPtr current;
    ObjectPtr GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorCastConcentrationSpell {
    unsigned char state[12];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x141163970
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Exit(CombatBehaviorThread* apThread) const {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    SpellContext* context = reinterpret_cast<SpellContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->cast->active)
        CombatBehaviorContextMagic_StopCast(context);
    apThread->stack.uiSize -= sizeof(CombatBehaviorCastConcentrationSpell);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCastConcentrationSpell

// @f4 0x1411639e0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Exit {
struct CombatAction
{
    uint64_t actionData[6];
    uint32_t activeCount;
};

struct CombatSpellRecord
{
    CombatAction* action;
};

struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    const RecordEntry* Entries() const
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint64_t index;
};

extern __declspec(thread) RecordCursor* CombatBehaviorController_pCurrentThread;
void CombatBehaviorContextMagic_StopCast(CombatSpellRecord* spell);

struct CombatBehaviorThread
{
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

struct ImmediateSpellBehavior
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Exit(CombatBehaviorThread& traversal);
};

void ImmediateSpellBehavior::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Exit(CombatBehaviorThread& apThread)
{
    RecordCursor* cursor = CombatBehaviorController_pCurrentThread;
    RecordStorage* storage = cursor->storage;
    const uint64_t index = cursor->index;
    CombatSpellRecord* spell = reinterpret_cast<CombatSpellRecord*>(
        storage->data + storage->Entries()[static_cast<uint32_t>(index)].offset);
    if (spell->action->activeCount != 0)
        CombatBehaviorContextMagic_StopCast(spell);

    apThread.Stack_uiSize -= 12;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Exit

// @f4 0x141163a50  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Exit {
// Virtual function slot 3 of the combat behavior tree node object base used
// with CombatBehaviorPrepareDualCast (RTTI): lowers the signed child counter
// at +0x0C of the node it is given by four.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::Exit(void* apThread)
{
    int* counter = static_cast<int*>(apThread);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Exit

// @f4 0x141163a60  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextMagic_Fail(void* address)
{
    CombatBehaviorThread* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->StackFrameArray.size - 1;
    if (stack->Stack_pBuffer + stack->StackFrameArray[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Fail

// @f4 0x141163ad0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMagic {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMagic(EntryArray* array, void* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], arName)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMagic

// @f4 0x141163b90  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextMagic {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextMagic;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextMagic()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextMagic & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextMagic = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextMagic | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextMagic

// @f4 0x141163bf0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCastConcentrationSpell {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastConcentrationSpell;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCastConcentrationSpell()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastConcentrationSpell & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastConcentrationSpell = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastConcentrationSpell | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCastConcentrationSpell

// @f4 0x141163c50  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCastImmediateSpell {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastImmediateSpell;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCastImmediateSpell()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastImmediateSpell & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastImmediateSpell = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastImmediateSpell | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCastImmediateSpell

// @f4 0x141163cb0  game/ai/combat/CombatBehaviorTreeNode.h:92
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPrepareDualCast;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorPrepareDualCast()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPrepareDualCast & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPrepareDualCast = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPrepareDualCast | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast;
}

// @f4 0x141163e00  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMagic {
struct Data {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMagic(void* object)
{
    return BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(object)->value;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMagic

// @f4 0x141163e20  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_GetObjectExtraSize {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();

extern "C" uint32_t CombatBehaviorContext_CombatBehaviorContextMagic_GetObjectExtraSize()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_GetObjectExtraSize

// @f4 0x141163e40  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextMagic {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextMagic;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextMagic()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextMagic & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextMagic = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextMagic | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextMagic

// @f4 0x141163ea0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCastConcentrationSpell {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastConcentrationSpell;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCastConcentrationSpell()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastConcentrationSpell & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastConcentrationSpell = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastConcentrationSpell | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCastConcentrationSpell

// @f4 0x141163f00  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCastImmediateSpell {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastImmediateSpell;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCastImmediateSpell()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastImmediateSpell & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastImmediateSpell = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCastImmediateSpell | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCastImmediateSpell

// @f4 0x141163f60  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPrepareDualCast;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPrepareDualCast & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPrepareDualCast = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPrepareDualCast | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_GetType

// @f4 0x141163fc0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextMagic {
struct CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
struct MagicSystem { public: enum CastingType { kCastingType }; };
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x141163fc0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextMagic>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextMagic

// @f4 0x141164010  game/ai/combat/CombatBehaviorTreeNode.h:283
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_GetValue_MagicSystem(const UnknownRecord* record)
{
    return record->unk30;
}

// @f4 0x141164020  game/ai/combat/CombatBehaviorContext.inl:84
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_LoadGame {
void CombatStaticBlackboard_LoadGame_CombatBehaviorContextMagic();

void CombatBehaviorContext_CombatBehaviorContextMagic_LoadGame(void)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorContextMagic();
    return;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_LoadGame

// @f4 0x141164100  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCastConcentrationSpell {
struct CombatController;

// The state of the concentration-spell behavior on a thread's stack.  src: RTTI (name of the owning node's object)
struct CombatBehaviorCastConcentrationSpell {
    CombatBehaviorCastConcentrationSpell() : CheckCastTimer_fStartTime(-FLT_MAX), CheckCastTimer_fTargetTime(-FLT_MAX), bDualCast(false) {}

    void AITimer_LoadGame(CombatController* controller);

    float CheckCastTimer_fStartTime;
    float CheckCastTimer_fTargetTime;
    bool bDualCast;
};

void BGSLoadGameBuffer_LoadDataEndian(CombatController* controller, bool* flag, uint32_t unknown1, uint32_t unknown2);

// A behavior thread: a byte stack of behavior objects and the offset of the current one.
struct CombatBehaviorThread {
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    // Makes room for one more object on the stack and returns where it goes.
    template <class Type>
    Type* Push()
    {
        uint32_t newSize = size + sizeof(Type);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return reinterpret_cast<Type*>(buffer + offset);
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
    uint64_t unk10;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t current;
};

struct CombatBehaviorTreeNodeObject {
    void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCastConcentrationSpell(CombatBehaviorThread* thread, CombatController* controller);
};

// Enters the node: builds the behavior object on the thread's stack, then starts the current object and reports
// its flag to the controller.
void CombatBehaviorTreeNodeObject::CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCastConcentrationSpell(CombatBehaviorThread* apThread, CombatController* apLoadGameBuffer)
{
    new (apThread->Push<CombatBehaviorCastConcentrationSpell>()) CombatBehaviorCastConcentrationSpell;

    CombatBehaviorCastConcentrationSpell* object =
        reinterpret_cast<CombatBehaviorCastConcentrationSpell*>(apThread->buffer + apThread->current);
    object->AITimer_LoadGame(apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &object->bDualCast, 1, 1);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCastConcentrationSpell

// @f4 0x141164180  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCastImmediateSpell {
struct CombatBehaviorThread;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);

struct StackBounds {
    __forceinline StackBounds() : minimum(-3.402823466e+38f), maximum(-3.402823466e+38f), valid(false) {}

    float minimum;
    float maximum;
    bool valid;
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

struct StackFrame;
struct ScriptArgs;
void AITimer_LoadGame(StackFrame* frame, ScriptArgs* args);
void BGSLoadGameBuffer_LoadDataEndian(ScriptArgs* args, void* data, uint32_t a, uint32_t b);

struct BoundsPusher {
    void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCastImmediateSpell(CombatBehaviorThread* stack, ScriptArgs* args);
};

// Pushes empty bounds and binds the arguments to the current frame.
void BoundsPusher::CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCastImmediateSpell(CombatBehaviorThread* apThread, ScriptArgs* apLoadGameBuffer) {
    uint32_t newTop = apThread->Stack_uiSize + sizeof(StackBounds);
    CombatBehaviorStack_CheckBuffer(apThread, newTop);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newTop;
    new (apThread->Stack_pBuffer + offset) StackBounds();
    StackFrame* frame = reinterpret_cast<StackFrame*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    AITimer_LoadGame(frame, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uint8_t*>(frame) + 8, 1, 1);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCastImmediateSpell

// @f4 0x141164200  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_LoadGame

// @f4 0x141164230  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextMagic {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextMagic(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextMagic(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t oldVal = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, apLoadGameBuffer, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextMagic

// @f4 0x141164350  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMagic();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextMagic;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMagic;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextMagic;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextMagic;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextMagic, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextMagic;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMagic & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMagic |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextMagic.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMagic);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextMagic = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextMagic;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic

// @f4 0x141164460  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct CombatBehaviorThread
{
    void* Stack_pBuffer;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* StackFrameArray_ExtendedBuffer_Core_Buffer;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t uiStackPosition;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorContextMagic_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_SaveGame(void* unused, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    CombatBehaviorContextMagic_SaveGame(static_cast<char*>(apThread->Stack_pBuffer) + apThread->uiStackPosition, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_SaveGame

// @f4 0x141164480  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCastConcentrationSpell {
struct BGSSaveFormBuffer;
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);

struct BGSSaveFormBuffer {
    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct SavedField {
    uint64_t unk00;
    uint8_t value;
};

void AITimer_SaveGame(SavedField* field, BGSSaveFormBuffer* buffer);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint8_t unk008[0x118];
    uint32_t uiStackPosition;
};

// Writes the record's field header, then its one-byte value.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCastConcentrationSpell(void* unused, CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer) {
    SavedField* field = reinterpret_cast<SavedField*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    AITimer_SaveGame(field, apSaveGameBuffer);
    uint8_t value = field->value;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 1;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCastConcentrationSpell

// @f4 0x1411644e0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCastImmediateSpell {
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCastImmediateSpell(uint64_t self, uint64_t apThread, uint64_t apSaveGameBuffer)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(apThread + 0x120);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(apThread);
    AITimer_SaveGame((static_cast<uint64_t>(value151) + value241), apSaveGameBuffer);
    const uint8_t value381 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(value151) + value241) + 0x8);
    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
    if (!((value421 + 1) <= value471)) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value421 + 1));
    }
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value621) + value651) = static_cast<uint8_t>(static_cast<uint32_t>(value381));
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value421 + 1);
    return value651;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCastImmediateSpell

// @f4 0x141164540  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_SaveGame()
{
}

// @f4 0x141164550  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextMagic {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextMagic(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t start = apSaveGameBuffer->iBufferPosition;
        entry->vtable->write(entry, apSaveGameBuffer, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextMagic

// @f4 0x141164620  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCastConcentrationSpell {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCastConcentrationSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCastConcentrationSpell(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCastConcentrationSpell(BehaviorThread* apThread)
{
    CombatBehaviorCastConcentrationSpell_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCastConcentrationSpell

// @f4 0x141164630  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCastImmediateSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Update(BehaviorThread* apThread)
{
    CombatBehaviorCastImmediateSpell_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Update

// @f4 0x141164640  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorPrepareDualCast_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Update(BehaviorThread* apThread)
{
    CombatBehaviorPrepareDualCast_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Update

// @f4 0x141164650  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextMagic {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Magic_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextMagic

// @f4 0x141164680  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextMagic {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextMagic: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct CombatBehaviorTreeNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint32_t uiChildCount;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextMagic(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextMagic(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextMagic

// @f4 0x141164690  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate {
// CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct CombatBehaviorTreeNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint32_t uiChildCount;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Validate

// @f4 0x1411646a0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCastConcentrationSpell {
class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCastConcentrationSpell(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCastConcentrationSpell

// @f4 0x1411646b0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCastImmediateSpell {
class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCastImmediateSpell(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCastImmediateSpell

// @f4 0x1411646c0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Validate {
class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Validate

// @f4 0x142abe240  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic

// @f4 0x142abe270  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMagic()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abe280  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMagic {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMagic();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMagic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMagic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMagic

// @f4 0x142abe290  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMagic();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMagic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMagic);
}

// @f4 0x142abe2a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMagic {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMagic();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMagic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMagic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMagic

// @f4 0x142abe2b0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic();

void init_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic

// @f4 0x142abe2c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorMagic {
extern float DEG_1_CombatBehaviorMagic;
extern float DEG_15_CombatBehaviorMagic;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorMagic()
{
    DEG_15_CombatBehaviorMagic = DEG_1_CombatBehaviorMagic * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorMagic

// @f4 0x142abe2e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorMagic {
extern float DEG_TO_RAD_CombatBehaviorMagic;
extern float DEG_1_CombatBehaviorMagic;

void init_DEG_1_CombatBehaviorMagic()
{
    DEG_1_CombatBehaviorMagic = DEG_TO_RAD_CombatBehaviorMagic;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMagic

// @f4 0x142abe300  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorMagic[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMagic()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorMagic, 0);
}

// @f4 0x142abe310  game/ai/combat/CombatBehaviorMagic.cpp:83
namespace ns_init_MagicTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMagic {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMagic MagicTree;
// vtable of CombatBehaviorTreeMagic (src: RTTI)
extern const void* const CombatBehaviorTreeMagic_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_MagicTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Magic": dynamic initializer of the global CombatBehaviorTreeMagic
void InitCombatBehaviorTreeMagic()
{
    CombatBehaviorTree_ctor(&MagicTree, "Magic");
    MagicTree.vtable = CombatBehaviorTreeMagic_vftable;
    atexit_atonexit(atexit_MagicTree);
}
}   // namespace ns_init_MagicTree

// @f4 0x142abe350  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMagic {
extern float fHk2BSScaleSC_CombatBehaviorMagic;
extern float fBS2HkScaleSC_CombatBehaviorMagic;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMagic()
{
    fBS2HkScaleSC_CombatBehaviorMagic = 1.0f / fHk2BSScaleSC_CombatBehaviorMagic;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMagic

// @f4 0x142abe370  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMagic {
extern float DEG_15_CombatBehaviorMagic;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMagic;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMagic()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMagic = DEG_15_CombatBehaviorMagic;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMagic

// @f4 0x142abe390  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatBehaviorMagic;
extern float fSmallAngleS_CombatBehaviorMagic;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMagic()
{
    fSmallAngleS_CombatBehaviorMagic = DEG_1_CombatBehaviorMagic;
}

// @f4 0x142abe3b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMagic {
extern float DEG_1_CombatBehaviorMagic;
extern float fSmallAngleSpeedS_CombatBehaviorMagic;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMagic()
{
    fSmallAngleSpeedS_CombatBehaviorMagic = DEG_1_CombatBehaviorMagic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMagic

// @f4 0x142abe3d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMagic {
extern float fBS2HkScaleSC_CombatBehaviorMagic;
extern float vBS2HkScaleSC_CombatBehaviorMagic;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMagic;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMagic;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMagic()
{
	vBS2HkScaleSC_CombatBehaviorMagic = fBS2HkScaleSC_CombatBehaviorMagic;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMagic = fBS2HkScaleSC_CombatBehaviorMagic;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMagic = fBS2HkScaleSC_CombatBehaviorMagic;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMagic

// @f4 0x142abe400  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMagic {
extern float fHk2BSScaleSC_CombatBehaviorMagic;
extern float vHk2BSScaleSC_CombatBehaviorMagic;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMagic;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMagic;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMagic()
{
	vHk2BSScaleSC_CombatBehaviorMagic = fHk2BSScaleSC_CombatBehaviorMagic;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMagic = fHk2BSScaleSC_CombatBehaviorMagic;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMagic = fHk2BSScaleSC_CombatBehaviorMagic;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMagic

// @f4 0x142bec910
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic {
// A slot in the global registration table: an object pointer plus bookkeeping.
struct TableEntry {
    void* obj;
    uint64_t unk08;
};

// Registered objects carry an atomic reference count and a virtual table.
struct NiRefObject {
    virtual void unk00();
    virtual void onReleased();
    long m_uiRefCount;
};

extern char BSTSingletonSDMBase_pinstanceS_Pathing;

// Walks the registration table backwards, releasing every live entry.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic() {
    int i = 0x1fffff;
    TableEntry* cursor = reinterpret_cast<TableEntry*>(&BSTSingletonSDMBase_pinstanceS_Pathing);
    for (; i >= 0; --i) {
        TableEntry* entry = --cursor;
        NiRefObject* object = reinterpret_cast<NiRefObject*>(entry->obj);
        if (object) {
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0)
                object->onReleased();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic

// @f4 0x142bec970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMagic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMagic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMagic

// @f4 0x142bec980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMagic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMagic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMagic

// @f4 0x142bec990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMagic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMagic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMagic

// @f4 0x142bec9a0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_CombatBehaviorMagic;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_CombatBehaviorMagic); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic

// @f4 0x142bec9b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_MagicTree() { CombatBehaviorTree_dtor(&MagicTree); }

// @f4 0x142bec9c0
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMagic {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextMagic;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMagic()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextMagic.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextMagic, 0, BSTSingletonImplicit_instance_CombatBehaviorContextMagic.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextMagic.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextMagic.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextMagic.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextMagic.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMagic

// @f4 0x142beca20
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextMagic

// @f4 0x142beca30
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastConcentrationSpell

// @f4 0x142beca40
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCastImmediateSpell

// @f4 0x142beca50
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPrepareDualCast

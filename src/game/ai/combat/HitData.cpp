// Functions of game/ai/combat/HitData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3A.h"
#include <stdint.h>
#include "shared/BGSEquipIndex.h"
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/TESEnchantableForm.h"
#include "shared/TESObjectWEAP.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "shared/RefCountedObject.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include "shared/Output.h"
#include "Actor.h"
#include "fields/HitData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSAttackData.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSBodyPartData.h"
#include "types/TESObject.h"
#include "types/ExtraDataList.h"
#include "enums/BSContainer.h"

// @f4 0x140fbdd80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HitData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool HitData_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_HitData_lambda_3917b636_operator_call

// @f4 0x140fbddd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HitData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HitData_lambda_4b841932_operator_call

// @f4 0x140fbde20  game/ai/combat/HitData.cpp:80
namespace ns_HitData_ctor {
struct TimerBlock;
struct HitData;

void DamageImpactData_ctor(HitData* object);
void BGSObjectInstance_ctor_TESForm(TimerBlock* block, void* first, void* second);
void HitData_ClearData(HitData* object);

// Reference to another object by pointer and ID.
struct ObjectRef
{
    void* object;
    uint32_t id;

    void Clear()
    {
        object = 0;
        id = 0;
    }
};

// Pair of links with a count between them.
struct LinkPair
{
    void* first;
    uint64_t count;
    void* second;

    void Clear()
    {
        first = 0;
        second = 0;
    }
};

class BGSAttackData;
struct HitData
{
    uint8_t base[0x40];
    ObjectRef target;    // 0x40
    BGSAttackData* spAttackData;        // 0x50
    uint8_t timer[0x20]; // 0x58
    LinkPair links;      // 0x78
    uint8_t pad90[0x38];
    int32_t EquipIndex;       // 0xc8

    HitData* HitData_ctor();
};

// Constructs the object: base part, cleared references, the timer, no index, then the shared reset.
HitData* HitData::HitData_ctor()
{
    DamageImpactData_ctor(this);
    target.Clear();
    spAttackData = 0;
    BGSObjectInstance_ctor_TESForm((TimerBlock*)timer, 0, 0);
    links.Clear();
    EquipIndex = -1;
    HitData_ClearData(this);
    return this;
}
}   // namespace ns_HitData_ctor

// @f4 0x140fbde80  game/ai/combat/HitData.cpp:87
namespace ns_HitData_ctor_2 {
struct HitData;

class BGSAttackData;
class VATSCommand;
struct HitData
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int hSourceRef; // +0x48
    uint8_t pad4c[0x4];
    BGSAttackData* spAttackData; // +0x50
    unsigned char m58; // +0x58
    uint8_t pad59[0x1f];
    VATSCommand* spVATSCommand; // +0x78
    uint8_t pad80[0x8];
    void* pDamageTypesA; // +0x88
    uint8_t pad90[0x38];
    unsigned int EquipIndex; // +0xc8
};

void BGSObjectInstance_ctor_TESForm(void*, int, int);
void HitData_Copy(void*, void*);
void DamageImpactData_ctor(void*, void*);

void* HitData_ctor_2(HitData* apArg1, void* arThat)
{
    DamageImpactData_ctor(apArg1, arThat);
    apArg1->m40 = 0;
    (&apArg1->hSourceRef)[0] = 0;
    apArg1->spAttackData = 0;
    BGSObjectInstance_ctor_TESForm(&apArg1->m58, 0, 0);
    apArg1->spVATSCommand = 0;
    (&apArg1->pDamageTypesA)[0] = 0;
    apArg1->EquipIndex = 0xffffffff;
    HitData_Copy(apArg1, arThat);
    return apArg1;
}
}   // namespace ns_HitData_ctor_2

// @f4 0x140fbdef0  game/ai/combat/HitData.cpp:94
namespace ns_HitData_dtor {
struct HitData;
struct Object2;
struct TBO_InstanceData;
struct BGSAttackData;
struct bhkNPCollisionObject;

class VATSCommand;
struct HitData
{
    uint8_t pad0[0x30];
    bhkNPCollisionObject* ImpactData_spColObj; // +0x30
    uint8_t pad38[0x18];
    BGSAttackData* spAttackData; // +0x50
    uint8_t pad58[0x8];
    TBO_InstanceData* Weapon_spInstanceData; // +0x60
    uint8_t pad68[0x10];
    VATSCommand* spVATSCommand; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
};

struct Object2
{
    void* m0; // +0x0
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct BGSAttackData
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct bhkNPCollisionObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BGSTypedFormValuePair_Clear(Object2*);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void*);

void HitData_dtor(HitData* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m88;
    if (sub->m0 != 0)
    {
        BGSTypedFormValuePair_Clear(sub);
    }
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(apArg1->spVATSCommand);
    if (apArg1->Weapon_spInstanceData != 0)
    {
        TBO_InstanceData* value4 = apArg1->Weapon_spInstanceData;
        if (_InterlockedDecrement((long*)&apArg1->Weapon_spInstanceData->uiRefCount) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->spAttackData != 0)
    {
        BGSAttackData* value6 = apArg1->spAttackData;
        if (_InterlockedDecrement((long*)&apArg1->spAttackData->m_uiRefCount) == 0)
        {
            value6->DeleteThis();
        }
    }
    if (apArg1->ImpactData_spColObj != 0)
    {
        bhkNPCollisionObject* value8 = apArg1->ImpactData_spColObj;
        long count2 = _InterlockedDecrement((long*)&apArg1->ImpactData_spColObj->m_uiRefCount);
        if (count2 == 0)
        {
            value8->DeleteThis();
        }
    }
}
}   // namespace ns_HitData_dtor

// @f4 0x140fbdf70  game/ai/combat/HitData.cpp:102
namespace ns_HitData_ClearData {
struct TBO_InstanceData
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

// A temporary holding a counted reference; releases it on destruction.
struct Handle
{
    ~Handle() throw()
    {
        TBO_InstanceData* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    TBO_InstanceData* object;    // 0x08
};

void BGSObjectInstance_ctor_TESForm(Handle* out, void* a, void* b) throw();
void BGSObjectInstance_operator_assign(void* out, const Handle& handle) throw();
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* p) throw();
void BGSTypedFormValuePair_Clear(void* p) throw();

class SpellItem;
class VATSCommand;
class TESAmmo;
struct HitData
{
    char pad00[0x58];
    char field58[0x10];
    void* pCriticalEffect;                      // 0x68
    SpellItem* pHitEffect;                      // 0x70
    VATSCommand* spVATSCommand;                      // 0x78
    TESAmmo* pAmmo;                      // 0x80
    char field88[0x8];              // 0x88
    void* p90;                      // 0x90
    void* p98;                      // 0x98
    void* pa0;                      // 0xa0
    void* pa8;                      // 0xa8
    float fSneakAttackBonus;                      // 0xb0
    float fBonusHealthDamageMult;                      // 0xb4
    uint64_t pb8;                   // 0xb8
    uint64_t pc0;                   // 0xc0
    char padc8[4];
    uint32_t uiMaterial;                   // 0xcc
    int32_t eDamageLimb;                    // 0xd0

    void HitData_ClearData();
};

void HitData::HitData_ClearData()
{
    eDamageLimb = -1;
    p90 = 0;
    p98 = 0;
    pa0 = 0;
    pa8 = 0;
    {
        Handle h;
        BGSObjectInstance_ctor_TESForm(&h, 0, 0);
        BGSObjectInstance_operator_assign(&field58, h);
    }
    void** q = &pCriticalEffect;
    q[0] = 0;
    q[1] = 0;
    void* p = spVATSCommand;
    if (p)
    {
        spVATSCommand = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(p);
    }
    pAmmo = 0;
    BGSTypedFormValuePair_Clear(&field88);
    pb8 = 0;
    uiMaterial = 0;
    pc0 = 0x3f800000;
    fBonusHealthDamageMult = 1.0f;
    fSneakAttackBonus = 1.0f;
}
}   // namespace ns_HitData_ClearData

// @f4 0x140fbe050  game/ai/combat/HitData.cpp:244
namespace ns_HitData_InitializeHitData_BSTSmartPointer {
struct BSTSmartPointerIntrusiveRefCount {};
class VATSCommand {
public:
    volatile long refCount;
    uint32_t actionID;
    uint32_t hTargetRef;
    uint8_t pad[0x121 - 0xc];
    uint8_t flags121;
};
template <class T, class Policy> struct BSTSmartPointer { T* pPtr; };

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw() {}
    volatile long refCount;
};
template <class T> class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT() throw()
    {
        TBO_InstanceData* pending = spInstanceData;
        if (pending && !_InterlockedDecrement(&pending->refCount))
            delete pending;
    }
    void* pObject;
    TBO_InstanceData* spInstanceData;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw() {}
    virtual void DeleteThis() throw() {}
    volatile long refCount;
    __forceinline void DecRef() throw()
    {
        if (!((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1[5];
    BSHandleRefObject handleRef;
};
class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const throw();
};
template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

extern Actor* pPlayer_2;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
bool __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* hRef, NiPointer<TESObjectREFR>* out) throw();
void __declspec(noalias) BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand* p) throw();
bool ActionPoints_IsMeleeAttackAction(uint32_t actionID) throw();

class HitData {
public:
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& aWeapon, BGSEquipIndex aIndex, bool abIsMelee) throw();
    void InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand) throw();

    uint8_t pad0[120];
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    uint8_t pad1[16];
    float fHealthDamage, fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage, fResistedTypedDamage;
    uint32_t eStagger;
    uint8_t pad2[20];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140fbe050
void HitData::InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand) throw()
{
    VATSCommand* command = aspVATSCommand.pPtr;
    if (!command || !command->hTargetRef)
        return;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&command->hTargetRef, &spref);
    TESObjectREFR* refr = spref.m_pObject;
    if (!refr)
        return;
    VATSCommand* incoming = aspVATSCommand.pPtr;
    VATSCommand* previous = spVATSCommand.pPtr;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        spVATSCommand.pPtr = incoming;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(previous);
    }
    VATSCommand* current = spVATSCommand.pPtr;
    {
        BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        Actor* target = refr->formType == 0x41 ? (Actor*)refr : 0;
        Actor* player = pPlayer_2;
        InitializeHitData(player, target, weapon, BGSEquipIndex_DEFAULT, ActionPoints_IsMeleeAttackAction(current->actionID));
    }
    if (!(aspVATSCommand.pPtr->flags121 & 0x80)) {
        uiFlags &= 0xfffffe07;
        *(uint64_t*)&fHealthDamage = 0;
        fTargetedLimbDamage = 0;
        *(uint64_t*)&fResistedPhysicalDamage = 0;
        eStagger = 0;
    }
    refr->handleRef.DecRef();
}
}   // namespace ns_HitData_InitializeHitData_BSTSmartPointer

// @f4 0x140fbe1d0  game/ai/combat/HitData.cpp:267
namespace ns_HitData_InitializeHitData_TrapData {
// src: PC_PDB_2019 0x140fbe1d0

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle) {
        m_uiHandle = arHandle.m_uiHandle;
        return *this;
    }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};



// Havok-to-game world scale.
extern __m128 vHk2BSScaleSC_HitData;  // vHk2BSScaleSC


inline void HkToNi(const hkVector4f& arVector, NiPoint3& arPoint) {
    const __m128 v = _mm_mul_ps(arVector.m_quad, vHk2BSScaleSC_HitData);
    arPoint.x = _mm_cvtss_f32(v);
    arPoint.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
    arPoint.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
}

inline void HkToNiPair(const hkVector4f& arVector, NiPoint3& arA, NiPoint3& arB) {
    const __m128 v = _mm_mul_ps(arVector.m_quad, vHk2BSScaleSC_HitData);
    const float x = _mm_cvtss_f32(v);
    const float y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
    const float z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
    arA.x = x;
    arA.y = y;
    arA.z = z;
    arB.x = x;
    arB.y = y;
    arB.z = z;
}


struct DamageImpactData {
    NiPoint3A kLocation;   // 0x00
    NiPoint3A kNormal;     // 0x10
    NiPoint3A kVelocity;   // 0x20
    NiPointer<bhkNPCollisionObject> spCollisionObj;  // 0x30
    void* pUnknown38;
};

class Actor;

class TESObjectREFRBases {
public:
    virtual ~TESObjectREFRBases();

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
};

class Actor : public TESObjectREFRBases, public ActorValueOwner {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

enum STAGGER_MAGNITUDE { STAGGER_NONE = 0 };

class CombatFormulas {
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStagger);
};

class TrapData {
public:
    BSPointerHandle<TESObjectREFRBases> hTrap;  // 0x00
    float fDamage;                         // 0x04
    float fLeveledDamage;                  // 0x08
    float fMinVelocity;                    // 0x0c
    float fPushBack;                       // 0x10
    float fDeathPushback;                  // 0x14
    float fStagger;                        // 0x18
    bool bContinuous;                      // 0x1c
    hkVector4f kPushbackVector;            // 0x20
    hkVector4f kHitLocation;               // 0x30
    unsigned int eMaterial;                // 0x40
};

class SpellItem;
class VATSCommand;
class TESAmmo;
class HitData {
public:
    void InitializeHitData(TrapData& arTrapData, Actor* apTarget);

private:
    void ReduceDamage(bool abUnknown);
    void SetSourceRef(BSPointerHandle<TESObjectREFRBases> ahSourceRef) { hSourceRef = ahSourceRef; }
    void DetermineOutcome();

public:
    DamageImpactData ImpactData;               // 0x00
    BSPointerHandle<Actor> hAggressor;         // 0x40
    BSPointerHandle<Actor> hTarget;            // 0x44
    BSPointerHandle<TESObjectREFRBases> hSourceRef;  // 0x48
    BGSAttackData* spAttackData;       // 0x50
    TESForm* pWeaponObject;      // 0x58
    TBO_InstanceData* pWeaponData;        // 0x60
    SpellItem* pCriticalEffect;    // 0x68
    SpellItem* pHitEffect;         // 0x70
    VATSCommand* spVATSCommand;      // 0x78
    const TESAmmo* pAmmo;        // 0x80
    void* pDamageTypesA;      // 0x88
    float fHealthDamage;      // 0x90
    float fTotalDamage;       // 0x94
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    STAGGER_MAGNITUDE eStagger;  // 0xac
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;          // 0xb8
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    unsigned int EquipIndex;  // 0xc8
    unsigned int uiMaterial;  // 0xcc
    unsigned int eDamageLimb; // 0xd0
};

// Fills the hit from a trap's damage, impact vectors (scaled from Havok space), push-back, stagger and material.
void HitData::InitializeHitData(TrapData& arTrapData, Actor* apTarget) {
    const float fDamage = arTrapData.fLeveledDamage + arTrapData.fDamage;
    if (apTarget) {
        hTarget = apTarget->GetActorHandle();
    }
    fHealthDamage = fDamage;
    fTotalDamage = fDamage;
    ReduceDamage(false);
    DetermineOutcome();
    SetSourceRef(arTrapData.hTrap);
    ImpactData.spCollisionObj = nullptr;
    HkToNi(arTrapData.kHitLocation, ImpactData.kLocation);
    HkToNiPair(arTrapData.kPushbackVector, ImpactData.kNormal, ImpactData.kVelocity);
    fPushBack = arTrapData.fPushBack;
    eStagger = CombatFormulas::CalcStagger(nullptr, apTarget, static_cast<int>(arTrapData.fStagger));
    uiMaterial = arTrapData.eMaterial;
}
}   // namespace ns_HitData_InitializeHitData_TrapData

// @f4 0x140fbea70  game/ai/combat/HitData.cpp:434
namespace ns_HitData_InitializeHitData_Projectile {
// src: PC_PDB_2019 0x140fbea70 (function name and parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, bases, layouts and sizes of the
// stand-in types; ranges this function does not touch are gaps named by their offset)

// TESObjectWEAP::ucDefaultNumProjectiles (src: PDB 1.10.155): the shared map has no name at this address, so it is
// read through its address.
extern const unsigned char TESObjectWEAP_ucDefaultNumProjectiles;

class Actor;
class SpellItem;
class TESAmmo;
class VATSCommand;
template <class TTupleFirst, class TTupleSecond>
struct BSTTuple;
namespace BGSTypedFormValuePair
{
    union SharedVal;
}
enum STAGGER_MAGNITUDE : int;
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM : int;
}


// src: PDB 1.10.155 (struct, members, the size, 0x40; 16-byte aligned like the shared OBJ_REFR over NiPoint3A)
struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;
};


// src: PDB 1.10.155 (class, base, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x68 - 0x20];
};


// src: PDB 1.10.155 (class template over the shared BSUntypedPointerHandle<21,5>: base, the copy constructor and the
// copy assignment with their parameters, the bodies of their kept copies 0x14001ea00 and 0x140020520)
template <class THandleTarget, class THandleType>
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) { this->iBits = ahThat.iBits; }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class, GetHandle, the size, 0x110)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    unsigned char unknown000[0x110];
};

// src: PDB 1.10.155 (class, base, GetActorHandle, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();

    unsigned char unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (struct, empty)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template, the member, the size, 0x8)
template <class TSmartTarget, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    TSmartTarget* pPtr;
};

// src: PDB 1.10.155 (class, base, members, GetNumProjectiles with its parameter and its body, the size, 0x300)
class TESObjectWEAP : public TESBoundObject
{
public:
    // src: PDB 1.10.155 (struct, the member read here at its offset, the size, 0x30)
    struct RangedData
    {
        unsigned char unknown000[0x2c];
        unsigned char cNumProjectiles;
        unsigned char unknown02d[0x3];
    };

    // src: PDB 1.10.155 (struct, base, the member read here at its offset, the size, 0x138)
    struct InstanceData : public TBO_InstanceData
    {
        unsigned char unknown010[0x98 - 0x10];
        RangedData* pRangedData;
        unsigned char unknown0a0[0x138 - 0xa0];
    };

    // src: PDB 1.10.155 (struct, base, the size, 0x138)
    struct Data : public InstanceData
    {
    };

    unsigned char GetNumProjectiles(const InstanceData* apData) const
    {
        unsigned char ucNumProjectiles = TESObjectWEAP_ucDefaultNumProjectiles;
        if (apData && apData->pRangedData)
            ucNumProjectiles = apData->pRangedData->cNumProjectiles;
        else if (WeaponData.pRangedData)
            ucNumProjectiles = WeaponData.pRangedData->cNumProjectiles;
        return ucNumProjectiles;
    }

    unsigned char unknown068[0x198 - 0x68];
    Data WeaponData;
    unsigned char unknown2d0[0x300 - 0x2d0];
};

// src: PDB 1.10.155 (class, members, the assignment, the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template, base, QObject, QInstanceData, the size, 0x10)
template <class TInstanceForm>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    TInstanceForm* QObject() const { return static_cast<TInstanceForm*>(pObject); }
    const typename TInstanceForm::InstanceData* QInstanceData() const
    {
        return static_cast<const typename TInstanceForm::InstanceData*>(spInstanceData.pPtr);
    }
};

// src: PDB 1.10.155 (class, base, members, IsFlagSet with its parameter and its body, GetDistanceDamageMult, the
// size, 0x270)
class Projectile : public TESObjectREFR
{
public:
    bool IsFlagSet(unsigned __int64 aeFlag) const { return (uiFlags & aeFlag) != 0; }
    float GetDistanceDamageMult(TESObjectREFR* apTarget) const;

    unsigned char unknown110[0x218 - 0x110];
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    BGSEquipIndex EquipIndex;
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
    unsigned char unknown26a[0x270 - 0x26a];
};

// src: PDB 1.10.155 (class, members, Flag with its enumerators, IsFlagSet and SetFlag with their parameters and
// bodies, the called members with their parameters, the size, 0xe0)
class HitData
{
public:
    enum Flag
    {
        HD_BLOCKED = 1,
        HD_BLOCK_WITH_WEAPON = 2,
        HD_BLOCK_CANDIDATE = 4,
        HD_CRITICAL = 8,
        HD_CRITICAL_ON_DEATH = 0x10,
        HD_FATAL = 0x20,
        HD_DISMEMBER_LIMB = 0x40,
        HD_EXPLODE_LIMB = 0x80,
        HD_CRIPPLE_LIMB = 0x100,
        HD_DISARM = 0x200,
        HD_DISABLE_WEAPON = 0x400,
        HD_SNEAK_ATTACK = 0x800,
        HD_IGNORE_CRITICAL = 0x1000,
        HD_PREDICT_DAMAGE = 0x2000,
        HD_PREDICT_BASE_DAMAGE = 0x4000,
        HD_BASH = 0x8000,
        HD_TIMED_BASH = 0x10000,
        HD_POWER_ATTACK = 0x20000,
        HD_MELEE_ATTACK = 0x40000,
        HD_RICOCHET = 0x80000,
        HD_EXPLOSION = 0x100000
    };

    void InitializeHitData(Actor* apAggressor, Actor* apTarget, Projectile* apProjectile);

    bool IsFlagSet(Flag aeFlag) const { return (uiFlags & aeFlag) != 0; }
    void SetFlag(Flag aeFlag, bool abValue)
    {
        if (abValue)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }
    void MultLimbDamage();

private:
    float DetermineCriticalDamage();
    void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDamageMult);
    void AdjustAttackDamage();
    void SetTargetedLimb(Projectile* apProjectile);
    void ReduceDamage(bool abIgnoreBlocking);
    void DetermineOutcome();

public:
    DamageImpactData ImpactData;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;
    NiPointer<BGSAttackData> spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    const TESAmmo* pAmmo;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    STAGGER_MAGNITUDE eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    BGSEquipIndex EquipIndex;
    unsigned int uiMaterial;
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
    unsigned char unknown0d4[0xe0 - 0xd4];
};

// src: PC_PDB_2019 0x140fbea70
void HitData::InitializeHitData(Actor* apAggressor, Actor* apTarget, Projectile* apProjectile)
{
    SetFlag(HD_RICOCHET, apProjectile->IsFlagSet(0x1000000000ull)); // the projectile's flag bit 36
    if (apAggressor)
        hAggressor = apAggressor->GetActorHandle();
    if (apTarget)
        hTarget = apTarget->GetActorHandle();
    Weapon = apProjectile->WeaponSource;
    EquipIndex = apProjectile->EquipIndex;
    pAmmo = apProjectile->pAmmoSource;
    hSourceRef = apProjectile->GetHandle();
    fHealthDamage = apProjectile->fDamage;
    float fProjectileCount;
    if (Weapon.QObject())
        fProjectileCount = (float)Weapon.QObject()->GetNumProjectiles(Weapon.QInstanceData());
    else
        fProjectileCount = 1.0f;
    float fPower = 0.0f;
    if (apProjectile->fPower >= 0.0f)
        fPower = apProjectile->fPower;
    float fDamageMult = apProjectile->GetDistanceDamageMult(apTarget) * fPower * fProjectileCount;
    fHealthDamage *= fDamageMult;
    float fCriticalHealthDamage = DetermineCriticalDamage();
    float fCriticalPhysicalDamage = fCriticalHealthDamage;
    float fBaseHealthDamage = fHealthDamage;
    float fBasePhysicalDamage = fHealthDamage; // Q14: the physical damage before the weapon damage is collected, kept for the bytes (the PDB lists no such local); without it (fBaseHealthDamage used in its place) the function is the same 789 B with 8 B differing, the float register choices in the critical-damage sums
    fPhysicalDamage = fBasePhysicalDamage;
    CollectDamage(Weapon, fDamageMult);
    fCriticalHealthDamage += (fHealthDamage - fBaseHealthDamage) * (fCriticalDamageMult - 1.0f);
    fCriticalPhysicalDamage += (fPhysicalDamage - fBasePhysicalDamage) * (fCriticalDamageMult - 1.0f);
    fTotalDamage = fHealthDamage;
    AdjustAttackDamage();
    SetFlag(HD_BLOCK_CANDIDATE, apProjectile->IsFlagSet(0x8000000ull)); // the projectile's flag bit 27
    fHealthDamage += fCriticalHealthDamage;
    fPhysicalDamage += fCriticalPhysicalDamage;
    SetTargetedLimb(apProjectile);
    ReduceDamage(!IsFlagSet(HD_BLOCK_CANDIDATE));
    if (fProjectileCount > 1.0f)
    {
        float fInverseCount = 1.0f / fProjectileCount;
        fHealthDamage *= fInverseCount;
        fPhysicalDamage *= fInverseCount;
        fTotalDamage *= fInverseCount;
        fTargetedLimbDamage *= fInverseCount;
        fResistedTypedDamage *= fInverseCount;
        fResistedPhysicalDamage *= fInverseCount;
    }
    MultLimbDamage();
    DetermineOutcome();
}
}   // namespace ns_HitData_InitializeHitData_Projectile

// @f4 0x140fbed90  game/ai/combat/HitData.cpp:496
namespace ns_HitData_InitializeHitData_float {
class Actor;
struct HitData {
    uint8_t unk00[0x40];
    uint32_t hAggressor;
    uint32_t hTarget;
    uint32_t hSourceRef;
    uint8_t unk4c[0x44];
    float fHealthDamage;
    float fTotalDamage;
    void InitializeHitData(Actor* sourceA, Actor* sourceB, float value);
};

uint32_t* Actor_GetActorHandle(void* source, void* out);
uint32_t* TESObjectREFR_GetHandle(void* source, void* out);
void HitData_ReduceDamage(HitData* target, int flag);
void HitData_DetermineOutcome(HitData* target);

void HitData::InitializeHitData(Actor* apAggressor, Actor* apTarget, float value)
{
    if (apAggressor != 0) {
        uint32_t scratch;
        hAggressor = *Actor_GetActorHandle(apAggressor, &scratch);
        hSourceRef = *TESObjectREFR_GetHandle(apAggressor, &scratch);
    }

    if (apTarget != 0) {
        uint32_t scratch;
        hTarget = *Actor_GetActorHandle(apTarget, &scratch);
    }

    fHealthDamage = value;
    fTotalDamage = value;
    HitData_ReduceDamage(this, 0);
    HitData_DetermineOutcome(this);
}
}   // namespace ns_HitData_InitializeHitData_float

// @f4 0x140fbee30  game/ai/combat/HitData.cpp:517
namespace ns_HitData_InitializeExplosionData_Explosion {
class Actor;

// Object pointer plus a counted owner reference; released by hand.
struct SharedTarget {
    void* object;
    RefCountedObject* owner;

    SharedTarget* BGSObjectInstance_ctor(const SharedTarget& other);
    void Release() {
        RefCountedObject* current = owner;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class ObjectHandle {
public:
    ObjectHandle();
    uint32_t handle;
};

extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;

struct Explosion {
    uint8_t unk000[0x5b0];
    SharedTarget WeaponSource;
    uint8_t unk5c0[0x38];
    uint32_t uiFlags;

    bool IsFlag7Set() const { return (uiFlags >> 7) & 1; }
    float Explosion_GetDamage();
    void* Explosion_GetExplosionBase();
    ObjectHandle TESObjectREFR_GetHandle();
};

struct HitData {
    uint8_t unk00[0x40];
    ObjectHandle hAggressor;
    uint32_t hTarget;
    ObjectHandle hSourceRef;

    void HitData_InitializeExplosionData_BGSObjectInstanceT(void* first, void* second, SharedTarget* target, void* extra, float scale, float value);
    void HitData_InitializeExplosionData_Explosion(Actor* first, Actor* second, Explosion& source, float value);
};

void HitData::HitData_InitializeExplosionData_Explosion(Actor* apExplosionOwner, Actor* apTarget, Explosion& arExplosion, float afPower) {
    SharedTarget target;
    target.BGSObjectInstance_ctor(arExplosion.WeaponSource);
    HitData_InitializeExplosionData_BGSObjectInstanceT(apExplosionOwner, apTarget, &target, arExplosion.Explosion_GetExplosionBase(), arExplosion.Explosion_GetDamage(), afPower);
    target.Release();
    hSourceRef = arExplosion.TESObjectREFR_GetHandle();
    if (arExplosion.IsFlag7Set())
        hAggressor = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_HitData_InitializeExplosionData_Explosion

// @f4 0x140fbef10  game/ai/combat/HitData.cpp:534
namespace ns_HitData_InitializeExplosionData_BGSObjectInstanceT {
enum STAGGER_MAGNITUDE { kNone };
template <int IndexBits, int GenerationBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &r) : value(r.value) {}
  BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &r) {
    value = r.value;
    return *this;
  }
};
template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
  U handle;
  BSPointerHandle(const BSPointerHandle &rhs) : handle(rhs.handle) {}
};
class ActorBase {
public:
  virtual ~ActorBase();
  char state[0x50];
};
class Actor : public ActorBase, public ActorValueOwner {
public:
  BSPointerHandle<Actor> GetActorHandle();
};
class TESAmmo;
class BGSExplosion;
class BGSObjectInstance {
public:
  TESForm* object;
  TBO_InstanceData* data;
  BGSObjectInstance &operator=(const BGSObjectInstance &);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatFormulas {
public:
  static STAGGER_MAGNITUDE CalcExplosionStagger(ActorValueOwner *apTarget,
                                                BGSExplosion *apExplosion,
                                                float afPower);
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT {};
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...);
};
extern Actor *TESObjectREFR_pPlayerRefr;

class HitData {
public:
  char ImpactData[64];
  BSPointerHandle<Actor> hAggressor, hTarget;
  BSPointerHandle<TESObjectREFR> hSourceRef;
  BGSAttackData* spAttackData;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  void *pCriticalEffect, *pHitEffect, *spVATSCommand;
  TESAmmo *pAmmo;
  void *pDamageTypesA;
  float fHealthDamage, fTotalDamage, fPhysicalDamage, fTargetedLimbDamage,
      fPercentBlocked, fResistedPhysicalDamage, fResistedTypedDamage;
  STAGGER_MAGNITUDE eStagger;
  float fSneakAttackBonus, fBonusHealthDamageMult, fPushBack, fReflectedDamage,
      fCriticalDamageMult;
  unsigned uiFlags, EquipIndex;
  bool HasFlag(unsigned i) const { return ((uiFlags >> i) & 1) != 0; }
  void InitializeExplosionData(Actor *apExplosionOwner, Actor *apTarget,
                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                               BGSExplosion &arExplosion, float afDamage,
                               float afPower);

private:
  float DetermineCriticalDamage();
  void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP> &, float);
  void AdjustAttackDamage();
  void ReduceDamage(bool);
  void DetermineOutcome();
};

// src: PC_PDB_2019 0x140fbef10
void HitData::InitializeExplosionData(
    Actor *apExplosionOwner, Actor *apTarget,
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSExplosion &arExplosion,
    float afDamage, float afPower) {
  uiFlags |= 0x100000;
  if (apExplosionOwner)
    hAggressor = apExplosionOwner->GetActorHandle();
  if (apTarget)
    hTarget = apTarget->GetActorHandle();
  Weapon = arWeapon;
  fHealthDamage = afDamage * afPower;
  float criticalHealth = DetermineCriticalDamage();
  float criticalPhysical = criticalHealth;
  float base = fHealthDamage;
  fPhysicalDamage = base;
  CollectDamage(arWeapon, afPower);
  criticalHealth += (fHealthDamage - base) * (fCriticalDamageMult - 1.0f);
  criticalPhysical += (fPhysicalDamage - base) * (fCriticalDamageMult - 1.0f);
  eStagger = !HasFlag(14) ? CombatFormulas::CalcExplosionStagger(
                               apTarget, &arExplosion, afPower) : kNone;
  if (apExplosionOwner && apExplosionOwner == TESObjectREFR_pPlayerRefr)
    BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x63,
                                    apExplosionOwner, &Weapon, &fHealthDamage);
  BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x7c, apTarget,
                                  &fHealthDamage);
  AdjustAttackDamage();
  fHealthDamage += criticalHealth;
  fPhysicalDamage += criticalPhysical;
  ReduceDamage(true);
  DetermineOutcome();
}
}   // namespace ns_HitData_InitializeExplosionData_BGSObjectInstanceT

// @f4 0x140fbf360  game/ai/combat/HitData.cpp:653
namespace ns_HitData_SetAllDamageToZero {
struct HitData;

#pragma pack(push, 1)
struct HitData
{
	char pad00[0x90];
	unsigned __int64 u90;
	char pad98[0x4];
	unsigned int fTargetedLimbDamage;
	char pada0[0x4];
	unsigned __int64 ua4;
	unsigned int eStagger;
	char padb0[0x14];
	unsigned int uiFlags;
    void SetAllDamageToZero();
};
#pragma pack(pop)

void HitData::SetAllDamageToZero()
{
	uiFlags = uiFlags & 0xfffffe07;
	u90 = 0;
	fTargetedLimbDamage = 0;
	ua4 = 0;
	eStagger = 0;
}
}   // namespace ns_HitData_SetAllDamageToZero

// @f4 0x140fbfc00  game/ai/combat/HitData.cpp:749
namespace ns_HitData_ApplyTypedDamageToDestructibleRef {
// src: PC_PDB_2019 0x140fbfc00
class ActorValueInfo;
class TESForm {
public:
    char header[0x1a];
    unsigned char type;
};
struct DamageType : TESForm {
    char alignment[5];
    ActorValueInfo* resistance;
};
struct DamageValue { DamageType* type; unsigned value; };
struct Damages : BSTArrayHeapAllocator, BSTArrayBase {};
struct InstanceData { char properties[0xb0]; Damages* damages; };
struct Weapon {
    struct Methods { void* slots[87]; InstanceData* (*GetInstanceData)(Weapon*); };
    Methods* methods;
};
class TESObjectREFR {
public:
    char refState[0xe0];
    TESForm* baseForm;
};
class BGSDestructibleObjectForm {
public:
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm*);
};
class TaskQueueInterface {
public:
    void QueueUpdateDestructibleObject(TESObjectREFR*, float, const ActorValueInfo*, bool);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;
class HitData {
    char hitState[0x58];
    Weapon* weapon;
    InstanceData* instance;
public:
    void ApplyTypedDamageToDestructibleRef(TESObjectREFR* target, float multiplier);
};
void HitData::ApplyTypedDamageToDestructibleRef(TESObjectREFR* apTarget, float afDamageMultiplier) {
    BGSDestructibleObjectForm* destruction = apTarget ? BGSDestructibleObjectForm::GetDestructionForm(apTarget->baseForm) : 0;
    InstanceData* data = instance ? instance : weapon ? weapon->methods->GetInstanceData(weapon) : 0;
    if (destruction && data && data->damages) {
        Damages* values = data->damages;
        DamageValue* it = 0;
        if (values->size) it = static_cast<DamageValue*>(values->data);
        DamageValue* end = values->size ? static_cast<DamageValue*>(values->data) + values->size : 0;
        for (; it != end; ++it) {
            DamageType* type = it->type;
            unsigned value = it->value;
            if (type && value && type->type == 12)
                TaskQueueInterface_pInstance->QueueUpdateDestructibleObject(apTarget, value * afDamageMultiplier, type->resistance, false);
        }
    }
}
}   // namespace ns_HitData_ApplyTypedDamageToDestructibleRef

// @f4 0x140fbfd40  game/ai/combat/HitData.cpp:1473
namespace ns_HitData_ClearVATSCommand {
class HitData;
struct HitData_ClearVATSCommand_Object
{
    uint8_t unk00[0x78];
    void* target;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* rcx);

extern "C" void HitData_ClearVATSCommand(HitData* rcx)
{
    HitData_ClearVATSCommand_Object* self = (HitData_ClearVATSCommand_Object*)rcx;
    void* target = self->target;

    if (target != nullptr)
    {
        self->target = nullptr;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(target);
    }
}
}   // namespace ns_HitData_ClearVATSCommand

// @f4 0x140fbfd70  game/ai/combat/HitData.cpp:1459
namespace ns_HitData_SetAttackData {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(const NiObjectPointer& other) {
        NiRefObject* old = object;
        NiRefObject* incoming = other.object;
        if (old != incoming) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct HitData {
    uint8_t unk00[0x50];
    NiObjectPointer spAttackData;

    void HitData_SetAttackData(const NiObjectPointer& incoming);
};

// Replaces the slot's object.
void HitData::HitData_SetAttackData(const NiObjectPointer& arspAttackData) {
    spAttackData = arspAttackData;
}
}   // namespace ns_HitData_SetAttackData

// @f4 0x140fbfdb0  game/ai/combat/HitData.cpp:1470
namespace ns_HitData_SetVATSCommand {
struct Counted {
    volatile long refCount;
};

void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(Counted* object);  // drops one reference

// Assigns a reference-counted pointer to the member at +0x78: takes a reference on the new pointee and drops the old one.
void HitData_SetVATSCommand(char* object, Counted* const* aspVATSCommand)
{
    Counted* incoming = *aspVATSCommand;
    Counted* old = *reinterpret_cast<Counted**>(object + 0x78);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted**>(object + 0x78) = incoming;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
    }
}
}   // namespace ns_HitData_SetVATSCommand

// @f4 0x140fbfde0  game/ai/combat/HitData.cpp:134
namespace ns_HitData_Copy {
// src: PC_PDB_2019 0x140fbfde0 (declaration types; members are read and written at byte offsets)

uint8_t* BGSObjectInstance_operator_assign(uint8_t*, uint8_t*);
uint8_t* DamageImpactData_operator_assign(uint8_t*, uint8_t*);
void BGSTypedFormValuePair_Copy(uint8_t*, uint8_t*);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(uint8_t*);

void HitData_Copy(uint8_t* self, uint8_t* arSource)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint64_t t3;
    uint64_t t4;
    DamageImpactData_operator_assign(self, arSource);
    ((fields::HitData *)self)->hAggressor_iBits = *(uint32_t*)(arSource + 0x40);
    ((fields::HitData *)self)->hTarget_iBits = *(uint32_t*)(arSource + 0x44);
    ((fields::HitData *)self)->hSourceRef_iBits = *(uint32_t*)(arSource + 0x48);
    t0 = ((uint64_t*)(self + 0x50))[0];
    t1 = *(uint64_t*)(arSource + 0x50);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t *)&((fields::HitData *)self)->spAttackData_m_pObject = v0;
        if ((t0 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    BGSObjectInstance_operator_assign((self + 0x58), (arSource + 0x58));
    *(uint64_t *)&((fields::HitData *)self)->pCriticalEffect = *(uint64_t*)(arSource + 0x68);
    *(uint64_t *)&((fields::HitData *)self)->pHitEffect = *(uint64_t*)(arSource + 0x70);
    t3 = *(uint64_t*)(arSource + 0x78);
    t4 = ((uint64_t*)(self + 0x78))[0];
    if ((t3 != t4)) {
        if ((t3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(uint8_t*)t3);
            v1 = t3;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t *)&((fields::HitData *)self)->spVATSCommand_pPtr = v1;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release((uint8_t*)t4);
    }
    *(uint64_t *)&((fields::HitData *)self)->pAmmo = *(uint64_t*)(arSource + 0x80);
    BGSTypedFormValuePair_Copy((self + 0x88), (uint8_t*)*(uint64_t*)(arSource + 0x88));
    *(uint32_t *)&((fields::HitData *)self)->fHealthDamage = *(uint32_t*)(arSource + 0x90);
    *(uint32_t *)&((fields::HitData *)self)->fTotalDamage = *(uint32_t*)(arSource + 0x94);
    *(uint32_t *)&((fields::HitData *)self)->fPhysicalDamage = *(uint32_t*)(arSource + 0x98);
    *(uint32_t *)&((fields::HitData *)self)->fTargetedLimbDamage = *(uint32_t*)(arSource + 0x9c);
    *(uint32_t *)&((fields::HitData *)self)->fPercentBlocked = *(uint32_t*)(arSource + 0xa0);
    *(uint32_t *)&((fields::HitData *)self)->fResistedPhysicalDamage = *(uint32_t*)(arSource + 0xa4);
    *(uint32_t *)&((fields::HitData *)self)->fResistedTypedDamage = *(uint32_t*)(arSource + 0xa8);
    *(uint32_t *)&((fields::HitData *)self)->eStagger = *(uint32_t*)(arSource + 0xac);
    *(uint32_t *)&((fields::HitData *)self)->fSneakAttackBonus = *(uint32_t*)(arSource + 0xb0);
    *(uint32_t *)&((fields::HitData *)self)->fBonusHealthDamageMult = *(uint32_t*)(arSource + 0xb4);
    *(uint32_t *)&((fields::HitData *)self)->fPushBack = *(uint32_t*)(arSource + 0xb8);
    *(uint32_t *)&((fields::HitData *)self)->fReflectedDamage = *(uint32_t*)(arSource + 0xbc);
    *(uint32_t *)&((fields::HitData *)self)->fCriticalDamageMult = *(uint32_t*)(arSource + 0xc0);
    ((fields::HitData *)self)->uiFlags = *(uint32_t*)(arSource + 0xc4);
    ((fields::HitData *)self)->EquipIndex_uiIndex = *(uint32_t*)(arSource + 0xc8);
    ((fields::HitData *)self)->uiMaterial = *(uint32_t*)(arSource + 0xcc);
    *(uint32_t *)&((fields::HitData *)self)->eDamageLimb = *(uint32_t*)(arSource + 0xd0);
}
}   // namespace ns_HitData_Copy

// @f4 0x140fc1b00  game/ai/combat/HitData.cpp:1211
namespace ns_HitData_DetermineCriticalDamage {

struct BSPHandle
{
    unsigned int iBits;
};

struct HandleRefVtbl
{
    void* destructor;
    void (*deleteThis)(void* self);
};

struct HandleRef
{
    HandleRefVtbl* vtable;
    volatile long count;
};

struct ActorMethods
{
    void* base[182];
    void* (*isProjectile)(void* self);
};

struct Actor
{
    ActorMethods* vtable;
    char pad0[0x20 - 8];
    HandleRef handleRef;
    char pad1[0x260 - 0x30];
    unsigned int formFlags;
};

struct TESObjectREFR
{
    ActorMethods* vtable;
    char pad0[0x20 - 8];
    HandleRef handleRef;
    char pad1[0x260 - 0x30];
    unsigned long long formFlags;
};

struct ActorRef
{
    Actor* ptr;
};

struct RefrRef
{
    TESObjectREFR* ptr;
};

class SpellItem;
struct TESObjectWEAP
{
    char pad0[0x210];
    void* criticalEffect;
    char pad1[0x29c - 0x218];
    float criticalMultiplier;
    char pad2[0x2a8 - 0x2a0];
    unsigned int flags2a8;
    char pad3[0x2cf - 0x2ac];
    unsigned char type;
};

struct TBO_InstanceDataVtbl
{
    void (*destructor)(void* self, int flag);
};

struct TBO_InstanceData
{
    TBO_InstanceDataVtbl* vtable;
    volatile long refCount;
    char pad0[0x78 - 0x10];
    void* criticalEffect;
    char pad1[0x104 - 0x80];
    float criticalMultiplier;
    char pad2[0x110 - 0x108];
    unsigned int flags;
};

struct BGSObjectInstance
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct VATSCommand
{
    char pad0[0x122];
    unsigned char criticalAttack;
};

struct HitData
{
    char pad0[0x40];
    BSPHandle hAggressor;
    BSPHandle hTarget;
    BSPHandle hSourceRef;
    char pad1[0x58 - 0x4c];
    TESObjectWEAP* pWeapon;
    TBO_InstanceData* pInstanceData;
    void* pCriticalEffect;
    char pad2[0x78 - 0x70];
    VATSCommand* pVATSCommand;
    char pad3[0x90 - 0x80];
    float fHealthDamage;
    char pad4[0xc0 - 0x94];
    float fCriticalDamageMult;
    unsigned int uiFlags;

    float DetermineCriticalDamage();  // src: PC_PDB_2019 0x140fc1b00
};

extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPHandle* handle, Actor** out);
extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPHandle* handle, TESObjectREFR** out);
extern "C" void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* self, void* form, TBO_InstanceData* instance);
extern "C" float CombatFormulas_GetCriticalChance(Actor* actor);
extern "C" bool BGSEntryPoint_HandleEntryPoint(int entry, void* actor, ...);
extern "C" float BSRandom_Float0To1();

float HitData::DetermineCriticalDamage()  // src: PC_PDB_2019 0x140fc1b00
{
    bool bCritical = false;

    ActorRef spaggressor;
    spaggressor.ptr = nullptr;
    BSPHandle aggressorHandle;
    aggressorHandle.iBits = hAggressor.iBits;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&aggressorHandle, &spaggressor.ptr);

    ActorRef sptarget;
    sptarget.ptr = nullptr;
    BSPHandle targetHandle;
    targetHandle.iBits = hTarget.iBits;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&targetHandle, &sptarget.ptr);

    BGSObjectInstance aggressorInstance;
    BGSObjectInstance_ctor_TESForm(&aggressorInstance, spaggressor.ptr, nullptr);
    BGSObjectInstance targetInstance;
    BGSObjectInstance_ctor_TESForm(&targetInstance, sptarget.ptr, nullptr);

    if (!(((unsigned char)(uiFlags >> 12) & 1) ||
          ((unsigned char)(uiFlags >> 14) & 1) ||
          ((unsigned char)(uiFlags >> 13) & 1)))
    {
        float fchance = CombatFormulas_GetCriticalChance(spaggressor.ptr);
        BGSEntryPoint_HandleEntryPoint(1, spaggressor.ptr, &pWeapon, &targetInstance, &fchance);
        BGSEntryPoint_HandleEntryPoint(17, sptarget.ptr, &pWeapon, &aggressorInstance, &fchance);
        if (((unsigned char)(uiFlags >> 18) & 1) && pWeapon != nullptr && pWeapon->type == 9)
            BGSEntryPoint_HandleEntryPoint(154, spaggressor.ptr, &pWeapon, &fchance);

        float chance = fchance * 0.01f;
        bCritical = chance >= BSRandom_Float0To1();

        RefrRef spsource;
        spsource.ptr = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hSourceRef, &spsource.ptr);
        if (spsource.ptr != nullptr)
        {
            if (spsource.ptr->vtable->isProjectile(spsource.ptr) != nullptr &&
                (bCritical || (((unsigned char)(spsource.ptr->formFlags >> 24) & 1) != 0)))
                bCritical = true;
            HandleRef* ref = &spsource.ptr->handleRef;
            if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
                ref->vtable->deleteThis(ref);
        }
    }

    if (!bCritical && pVATSCommand != nullptr)
        bCritical = ((unsigned char)(pVATSCommand->criticalAttack >> 1) & 1) != 0;

    float result = 0.0f;
    if (bCritical)
    {
        uiFlags |= 8;
        if (pWeapon != nullptr)
        {
            float mult = (pInstanceData != nullptr) ? pInstanceData->criticalMultiplier : pWeapon->criticalMultiplier;
            fCriticalDamageMult = mult;
            BGSEntryPoint_HandleEntryPoint(2, spaggressor.ptr, &pWeapon, &targetInstance, &fCriticalDamageMult);
            result = (fCriticalDamageMult - 1.0f) * fHealthDamage;
            if (pWeapon->type != 9 || !((unsigned char)(uiFlags >> 18) & 1))
            {
                bool significant = (pInstanceData != nullptr)
                    ? (((pInstanceData->flags >> 8) & 1) != 0)
                    : (((pWeapon->flags2a8 >> 8) & 1) != 0);
                if (significant)
                    uiFlags |= 0x10;
                else
                    uiFlags &= ~0x10u;
                pCriticalEffect = (pInstanceData != nullptr) ? pInstanceData->criticalEffect : pWeapon->criticalEffect;
            }
        }
    }

    TBO_InstanceData* targetInst = targetInstance.spInstanceData;
    if (targetInst != nullptr && _InterlockedDecrement(&targetInst->refCount) == 0)
        targetInst->vtable->destructor(targetInst, 1);

    TBO_InstanceData* aggressorInst = aggressorInstance.spInstanceData;
    if (aggressorInst != nullptr && _InterlockedDecrement(&aggressorInst->refCount) == 0)
        aggressorInst->vtable->destructor(aggressorInst, 1);

    if (sptarget.ptr != nullptr)
    {
        HandleRef* ref = &sptarget.ptr->handleRef;
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ref->vtable->deleteThis(ref);
    }

    if (spaggressor.ptr != nullptr)
    {
        HandleRef* ref = &spaggressor.ptr->handleRef;
        if ((_InterlockedDecrement(&ref->count) & 0x3ff) == 0)
            ref->vtable->deleteThis(ref);
    }

    return result;
}
}   // namespace ns_HitData_DetermineCriticalDamage

// @f4 0x140fc1e70  game/ai/AIProcess.h:1380
namespace ns_HitData_lambda_31dc6531_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int HitData_lambda_31dc6531_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_HitData_lambda_31dc6531_operator_call

// @f4 0x140fc1ea0  game/ai/AIProcess.h:1395
namespace ns_HitData_lambda_52b39d6e_operator_call {
// Appends an element to the container held by the wrapper. src: reasoned name
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* array, const void* element);

int WrapperArrayAppend(void** owner, const void* arEquippedWeapon)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner, arEquippedWeapon);
    return BSContainer::Continue;
}
}   // namespace ns_HitData_lambda_52b39d6e_operator_call

// @f4 0x140fc2030  game/ai/combat/HitData.cpp:225
namespace ns_HitData_lambda_268abb99_operator_call {
class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0xd8];
    ActorValueInfo* avA;            // 0xd8
    char padE0[0x1d0 - 0xe0];
    ActorValueInfo* avB;            // 0x1d0
};


class EffectSetting
{
public:
    char pad00[0x70];
    uint32_t flags;                 // 0x70
    char pad74[0xd0 - 0x74];
    int archetype;                  // 0xd0
    char padD4[4];
    ActorValueInfo* primaryAV;      // 0xd8

    bool HasFlag() const { return (flags >> 2) & 1; }
};

class EffectItem
{
public:
    char pad00[0x10];
    EffectSetting* pEffectSetting;  // 0x10

    float GetMagnitude() const;
    int GetDuration() const;
};

struct Lambda
{
    float* total;

    int operator()(EffectItem* apEffect) const;
};

int Lambda::operator()(EffectItem* apEffect) const
{
    if (apEffect)
    {
        EffectSetting* setting = apEffect->pEffectSetting;
        if (setting->archetype == 0 && setting->HasFlag())
        {
            ActorValueInfo* av = setting->primaryAV;
            if (av == BSTSingletonImplicit<ActorValue>::QInstance().avA ||
                (av = apEffect->pEffectSetting->primaryAV) == BSTSingletonImplicit<ActorValue>::QInstance().avB)
            {
                int duration = apEffect->GetDuration();
                float* sum = total;
                int count = duration > 1 ? duration : 1;
                *sum += apEffect->GetMagnitude() * (float)count;
            }
        }
    }
    return 1;
}
}   // namespace ns_HitData_lambda_268abb99_operator_call

// @f4 0x140fc24c0  game/ai/combat/HitData.cpp:756
namespace ns_HitData_lambda_591cfa57_operator_call {
uint64_t TaskQueueInterface_QueueUpdateDestructibleObject(uint64_t, uint64_t, float, uint64_t, uint8_t);

extern uint64_t TaskQueueInterface_pInstance;

uint32_t HitData_lambda_591cfa57_operator_call(uint64_t self, uint64_t apwForm, uint64_t auiValue)
{
    if (!(apwForm == 0)) {
        if (!(static_cast<uint32_t>(auiValue) == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apwForm + 0x1a);
            if (!(value1 != 12)) {
                const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
                const uint64_t value4 = TaskQueueInterface_pInstance;
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
                const float value6 = *reinterpret_cast<const float*>(value2);
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(apwForm + 0x20);
                TaskQueueInterface_QueueUpdateDestructibleObject(value4, value5, (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(auiValue)))) * value6), value7, 0);
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_HitData_lambda_591cfa57_operator_call

// @f4 0x140fc2530  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HitData_lambda_a0a3f5ed_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool HitData_lambda_a0a3f5ed_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_HitData_lambda_a0a3f5ed_operator_call

// @f4 0x140fc25b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HitData_lambda_b8f09657_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool HitData_lambda_b8f09657_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_HitData_lambda_b8f09657_operator_call

// @f4 0x140fc2630  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HitData_lambda_9544e600_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool HitData_lambda_9544e600_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_HitData_lambda_9544e600_operator_call

// @f4 0x140fc26c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitData_lambda_3dbcd7a6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HitData_lambda_3dbcd7a6_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HitData_lambda_3dbcd7a6_operator_call

// @f4 0x140fc2710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitData_lambda_3dbcd7a6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HitData_lambda_3dbcd7a6_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HitData_lambda_3dbcd7a6_helper_func_cdecl

// @f4 0x140fc2790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitData_lambda_f0a9df85_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HitData_lambda_f0a9df85_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HitData_lambda_f0a9df85_operator_call

// @f4 0x140fc27b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitData_lambda_f0a9df85_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool HitData_lambda_f0a9df85_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HitData_lambda_f0a9df85_helper_func_cdecl

// @f4 0x140fc2800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitData_lambda_2916f4c0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HitData_lambda_2916f4c0_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HitData_lambda_2916f4c0_operator_call

// @f4 0x140fc2850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HitData_lambda_2916f4c0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HitData_lambda_2916f4c0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HitData_lambda_2916f4c0_helper_func_cdecl

// @f4 0x140fc28d0  game/ai/AIProcess.h:1441
namespace ns_HitData_lambda_6e2fd0db_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int HitData_lambda_6e2fd0db_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_HitData_lambda_6e2fd0db_operator_call

// @f4 0x140fc2910  game/ai/AIProcess.h:1453
namespace ns_HitData_lambda_697a13eb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int HitData_lambda_697a13eb_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_HitData_lambda_697a13eb_operator_call

// @f4 0x140fc2950  game/ai/AIProcess.h:1441
namespace ns_HitData_lambda_a8ec8d4f_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t HitData_lambda_a8ec8d4f_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_HitData_lambda_a8ec8d4f_operator_call

// @f4 0x140fc2980  bscore/BSTArray.h:712
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_268abb99 {
struct Item;
struct Context;

uint32_t HitData_lambda_268abb99_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_268abb99(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = HitData_lambda_268abb99_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_268abb99

// @f4 0x140fc29f0  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38 {
struct Item;
struct Context;

uint32_t HitData_lambda_a2ad2d38_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = HitData_lambda_a2ad2d38_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38

// @f4 0x140fc2ab0  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_a2ad2d38 {
struct TBO_InstanceData {
    virtual void* slot_00();
    virtual void* GetKeywordData();
    virtual void* DeleteKeywordData();
    virtual void* CreateKeywordData();
    virtual void* GetBlockBashData();
    virtual void* DeleteBlockBashData();
    virtual void* CreateBlockBashData();
    virtual void* GetTarget();
};


TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* owner);
void* ExtraDataList_GetEnchantment(ExtraDataList* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38(void* target, Output* output);
void HitData_lambda_a2ad2d38_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_a2ad2d38(TESForm* apForm, ExtraDataList* apExtra, TBO_InstanceData* apData, Output* arFunc)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(apForm);
    if (enchantable) {
        if (!apData && apExtra) {
            apData = ExtraDataList_GetInstanceData(apExtra);
        }
        if (apData) {
            void* target = apData->GetTarget();
            if (target) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_a2ad2d38(target, arFunc);
            }
        }
        void* value = enchantable->field_08;
        if (!value && apExtra) {
            value = ExtraDataList_GetEnchantment(apExtra);
        }
        HitData_lambda_a2ad2d38_operator_call(arFunc, value);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_a2ad2d38

// @f4 0x140fc2b60  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_591cfa57 {
// BGSTypedFormValuePair::ForEachPair<lambda>: src: PC_PDB_2019 0x140fc2b60. The lambda (Game/AI/Combat/HitData.cpp)
// queues destructible-object damage on the hit reference for each damage type of the hit, scaled by its value; it is
// written here as a named functor with the same by-reference captures.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = (const T*)this->data;
        return p;
    }

    const T* end() const
    {
        const T* p = 0;
        if (this->size)
            p = (const T*)this->data + this->size;
        return p;
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class ActorValueInfo;
class SpellItem;

enum { kFormType_DMGT = 0x0C };

// src: RTTI (BGSDamageType: the resisting actor value and an optional spell)
class BGSDamageType : public TESForm
{
public:
    struct Data
    {
        ActorValueInfo* pResistance;   // 20
        SpellItem* pSpell;             // 28
    };

    Data data;
};

class TaskQueueInterface
{
public:
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apRef, float afDamage, const ActorValueInfo* apDamageAV, bool abUnused);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

class BGSTypedFormValuePair
{
public:
    union SharedVal
    {
        uint32_t i;
        float f;
    };

    template <class F>
    static void ForEachPair(const F& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
};

template <class F>
void BGSTypedFormValuePair::ForEachPair(const F& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs) {
        for (const BSTTuple<TESForm*, SharedVal>* it = apPairs->begin(), *last = apPairs->end(); it != last; ++it)
            arFunc(it->first, it->second.i);
    }
}

// src: reasoned (stand-in for the HitData.cpp lambda)
struct QueueDestructibleDamageFunctor
{
    void operator()(TESForm* apForm, uint32_t auiValue) const
    {
        if (apForm && auiValue && apForm->cFormType == kFormType_DMGT) {
            const BGSDamageType* pDamageType = static_cast<const BGSDamageType*>(apForm);
            TaskQueueInterface_pInstance->QueueUpdateDestructibleObject(rpTarget, (float)auiValue * rfScale, pDamageType->data.pResistance, false);
        }
    }

    TESObjectREFR* const& rpTarget;
    const float& rfScale;
};

template void BGSTypedFormValuePair::ForEachPair<QueueDestructibleDamageFunctor>(const QueueDestructibleDamageFunctor&,
    const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*);
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_591cfa57

// @f4 0x140fc2c00  shared/formcomponents/TESForm.h:1571
extern "C" int HitData_lambda_86cde355_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_86cde355(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!HitData_lambda_86cde355_operator_call(self, it->first, it->second)) break;
    }
}

// @f4 0x140fc2d60  game/ai/combat/HitData.cpp:1180
namespace ns_HitData_MultLimbDamage {

struct BGSBodyPart
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    float fDamageMult;
    uint32_t unk84, unk88, unk8c, unk90, unk94, unk98, unk9c;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8, unkf0, unkf8, unk100, unk108;
    uint32_t Data_fExplosionSpecialDebrisScale;
    uint8_t Data_cFlags;
    uint8_t flags115;
};

struct HandleRefObject
{
    void* vtable;
    long uiRefCount;
};

struct LocalActor
{
    uint64_t unk00, unk08, unk10, unk18;
    HandleRefObject refObject;
};

struct NiPointerActor
{
    LocalActor* pObject;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* a_handle, NiPointerActor* a_pointer);
BGSBodyPartData* Actor_GetBodyPartData(const LocalActor* a_actor);
BGSBodyPart* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData* a_data, uint32_t a_limb);

extern LocalActor* TESObjectREFR_pPlayerRefr;
extern float real_3f800000;
extern float fCombatPlayerBodyPartDamageMult_uValue_str;

class SpellItem;
class VATSCommand;
class TESAmmo;
class HitData
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t hAggressor;
    uint32_t hTarget;
    uint32_t hSourceRef;
    BGSAttackData* spAttackData;
    uint64_t Weapon0, Weapon1;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    VATSCommand* spVATSCommand;
    TESAmmo* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    uint32_t eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    uint32_t uiFlags;
    uint32_t EquipIndex;
    uint32_t uiMaterial;
    uint32_t eDamageLimb;

    void MultLimbDamage();
};

// src: PC_PDB_2019 0x140fc2d60
void HitData::MultLimbDamage()
{
    NiPointerActor sptarget = { 0 };
    uint32_t handle = hTarget;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &sptarget);
    NiPointerActor target = sptarget;
    if (target.pObject)
    {
        if (eDamageLimb != 0xFFFFFFFFu)
        {
            BGSBodyPartData* data = Actor_GetBodyPartData(target.pObject);
            if (data)
            {
                BGSBodyPart* part = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(data, eDamageLimb);
                if (part)
                {
                    float mult = part->fDamageMult;
                    if (target.pObject == TESObjectREFR_pPlayerRefr)
                    {
                        if (part->flags115 == 1)
                            mult = real_3f800000;
                        mult *= fCombatPlayerBodyPartDamageMult_uValue_str;
                    }
                    fHealthDamage *= mult;
                    fTargetedLimbDamage *= mult;
                }
            }
        }
        HandleRefObject* ref = &target.pObject->refObject;
        long count = _InterlockedExchangeAdd(&ref->uiRefCount, -1) - 1;
        if ((count & 0x3FF) == 0)
            (*reinterpret_cast<void (**)(HandleRefObject*)>(reinterpret_cast<void**>(ref->vtable) + 1))(ref);
    }
}
}   // namespace ns_HitData_MultLimbDamage

// @f4 0x140fc2e40  bscore/bsweightedrandom.h:76
extern "C" uint32_t BSRandom_UnsignedInt_uint(uint32_t selector);

// Object holding a table of entries and the run length of each entry.
struct EntryTable {
    void* entries[26];       // 0x000
    uint32_t runs[26];       // 0x0d0
    uint32_t selector;       // 0x138
    uint32_t runCount;       // 0x13c
};

// src: reasoned name - resolves an entry by walking the run-length table.
void* BSWeightedRandom_BGSBodyPart_26_PickResult(EntryTable* table) {
    uint32_t selector = table->selector;
    uint32_t index = BSRandom_UnsignedInt_uint(selector);
    uint32_t count = table->runCount;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t run = table->runs[i];
        if (index < run)
            return table->entries[i];
        index -= run;
    }
    return nullptr;
}

// @f4 0x140fc2f10  shared/ai/ActorValue.h:253
namespace ns_ActorValue_QREFLECT_DAMAGE {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1E8() {
    return BSTSingletonImplicit_ActorValue_QInstance()[61];
}
}   // namespace ns_ActorValue_QREFLECT_DAMAGE

// @f4 0x140fc2f30  shared/ai/ActorValue.h:259
namespace ns_ActorValue_QSHIELD_PERKS {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot218() {
    return BSTSingletonImplicit_ActorValue_QInstance()[67];
}
}   // namespace ns_ActorValue_QSHIELD_PERKS

// @f4 0x142ab55b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HitData

// @f4 0x142ab55e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HitData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab55f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitData

// @f4 0x142ab5600  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitData);
}

// @f4 0x142ab5610  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HitData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HitData();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HitData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HitData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HitData

// @f4 0x142ab5620  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HitData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HitData();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HitData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HitData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HitData

// @f4 0x142ab5630  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HitData {
extern float DEG_1_HitData;
extern float DEG_15_HitData;

// Derives one global setting from another at startup.
void init_DEG_15_HitData()
{
    DEG_15_HitData = DEG_1_HitData * 15.0f;
}
}   // namespace ns_init_DEG_15_HitData

// @f4 0x142ab5650  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HitData {
extern float DEG_TO_RAD_HitData;
extern float DEG_1_HitData;

void init_DEG_1_HitData()
{
    DEG_1_HitData = DEG_TO_RAD_HitData;
}
}   // namespace ns_init_DEG_1_HitData

// @f4 0x142ab5670  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HitData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HitData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HitData, 0);
}

// @f4 0x142ab5680  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HitData {
extern float fHk2BSScaleSC_HitData;
extern float fBS2HkScaleSC_HitData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HitData()
{
    fBS2HkScaleSC_HitData = 1.0f / fHk2BSScaleSC_HitData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HitData

// @f4 0x142ab56a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HitData {
extern float DEG_15_HitData;
extern float fMaxAngleToConsiderForwardC_HitData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HitData()
{
    fMaxAngleToConsiderForwardC_HitData = DEG_15_HitData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HitData

// @f4 0x142ab56c0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_HitData;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_HitData;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HitData()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_HitData = DEG_15_HitData;
}

// @f4 0x142ab56e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HitData {
extern float DEG_1_HitData;
extern float fSmallAngleS_HitData;

void init_Movement_Constants_fSmallAngleS_HitData()
{
    fSmallAngleS_HitData = DEG_1_HitData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HitData

// @f4 0x142ab5700  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HitData {
extern float DEG_1_HitData;
extern float fSmallAngleSpeedS_HitData;

void init_Movement_Constants_fSmallAngleSpeedS_HitData()
{
    fSmallAngleSpeedS_HitData = DEG_1_HitData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HitData

// @f4 0x142ab5720  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HitData {
extern float fBS2HkScaleSC_HitData;
extern float vBS2HkScaleSC_HitData;
extern float vBS2HkScaleSC_m128_f32_1_HitData;
extern float vBS2HkScaleSC_m128_f32_2_HitData;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HitData()
{
    vBS2HkScaleSC_HitData = fBS2HkScaleSC_HitData;
    vBS2HkScaleSC_m128_f32_1_HitData = fBS2HkScaleSC_HitData;
    vBS2HkScaleSC_m128_f32_2_HitData = fBS2HkScaleSC_HitData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HitData

// @f4 0x142ab5750  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HitData {
extern float fHk2BSScaleSC_HitData;
extern float vHk2BSScaleSC_HitData;
extern float vHk2BSScaleSC_m128_f32_1_HitData;
extern float vHk2BSScaleSC_m128_f32_2_HitData;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HitData()
{
    vHk2BSScaleSC_HitData = fHk2BSScaleSC_HitData;
    vHk2BSScaleSC_m128_f32_1_HitData = fHk2BSScaleSC_HitData;
    vHk2BSScaleSC_m128_f32_2_HitData = fHk2BSScaleSC_HitData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HitData

// @f4 0x142be8990
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be89f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HitData

// @f4 0x142be8a00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HitData

// @f4 0x142be8a10
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HitData()
{
}

// @f4 0x142be8a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HitData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HitData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HitData

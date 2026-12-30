// Functions of game/ai/combat/CombatBehaviorMelee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/BGSSaveGameBuffer.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "types/CombatAttackData.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/MemoryManager.h"
#include "shared/IBSTCreator.h"

// @f4 0x141164d70  game/ai/combat/CombatBehaviorMelee.cpp:203
namespace ns_CombatBehaviorContextMelee_dtor {
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);




class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance
{
public:
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = pInstanceData;
        if (data)
        {
            long count = _InterlockedDecrement(&data->uiRefCount);
            if (count == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};


template <class T>
class CombatAttackDataArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~CombatAttackDataArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class CombatMeleeAimController;

// Per-context member handler: tears down one blackboard member at its offset in the context.
class CombatBehaviorStaticBlackboardMember
{
public:
    virtual ~CombatBehaviorStaticBlackboardMember();
    virtual void GetObjectSize();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Destroy(void* apMember);

    void* pName;
    uint32_t uiOffset;
};


template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    CombatBehaviorStaticBlackboardMember** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
};


template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >& members =
            BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance();
        if (members.uiSize)
        {
            for (uint32_t i = 0; i < members.uiSize; ++i)
            {
                CombatBehaviorStaticBlackboardMember* member = members.pData[i];
                member->Destroy(this + member->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
    enum ATTACK_TYPE
    {
        ATTACK_NONE = 0
    };

    ~CombatBehaviorContextMelee();

    CombatAttackDataArray<CombatAttackData> AttackDataArray;
    CombatAttackDataArray<CombatAttackData> ChargeAttackDataArray;
    ATTACK_TYPE eType;
    float fReach;
    float fMinAttackDistance;
    float fMaxAttackDistance;
    float fSpeedMult;
    uint64_t CurrentEquipmentSet;
    BGSObjectInstance Item;
    uint32_t EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
};

class CombatMeleeAimController : public NiRefObject
{
};

// src: PC_PDB_2019 0x141164d70
CombatBehaviorContextMelee::~CombatBehaviorContextMelee()
{
}
}   // namespace ns_CombatBehaviorContextMelee_dtor

// @f4 0x141169130  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_CombatAttackData_BGSAttackData {
struct BGSAttackData
{
    virtual void Unk00();
    virtual void Release();         // slot 1
    volatile long refCount;         // 0x08
};

struct SmartPointer_141169130
{
    SmartPointer_141169130(const SmartPointer_141169130& other)
    {
        BGSAttackData* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        pointer = p;
    }
    ~SmartPointer_141169130()
    {
        BGSAttackData* p = pointer;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->Release();
        }
    }

    BGSAttackData* pointer;
};

struct ItemArray_141169130 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct RawPointer_141169130
{
    BGSAttackData* pointer;
};

void BSTArray_ConstructItems_CombatAttackData(ItemArray_141169130* self, uint32_t index, uint32_t count, RawPointer_141169130* item);

uint32_t BSTArray_Add_CombatAttackData_BGSAttackData(ItemArray_141169130* self, SmartPointer_141169130 aP0)
{
    uint32_t capacity = self->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, capacity, 0x30);
    if (index != 0xffffffff)
    {
        RawPointer_141169130 copy;
        BGSAttackData* p = aP0.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        copy.pointer = p;
        BSTArray_ConstructItems_CombatAttackData(self, index, 1, &copy);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CombatAttackData_BGSAttackData

// @f4 0x14116b9b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatMeleeDebugData_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

template<class T, class A>
class BSTArray {
    A allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

template<unsigned Bits, unsigned AgeShift>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
class CombatMeleeDebugData : public CombatObject {
public:
    virtual ~CombatMeleeDebugData();
    struct AttackData;
    NiPoint3 AttackerLocation, AttackerRotation, TargetLocation;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSTArray<AttackData, BSTArrayHeapAllocator> ResultArray;
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14116b9b0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatMeleeDebugData_CombatObjectBase_Create

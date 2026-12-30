// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementArbiter.h"
#include "shared/Position.h"
#include "shared/StaticObject.h"
#include "shared/RefObject.h"
#include "BSFixedString.h"
#include "shared/IMovementPlannerAgent.h"
#include "fields/MovementPlannerArbiter.h"
#include "types/IMovementPlannerSetArbitration.h"
#include "types/MovementPlannerAgent.h"
#include "IMovementState.h"

// @f4 0x14253afe0  bspathfinding/MovementPlannerArbiter.cpp:115
namespace ns_MovementPlannerArbiter_ctor {
class MovementArbiter;
class MovementPlannerArbiter;
struct MovementPlannerManager;

extern const void* MovementPlannerArbiter_vftable_MovementArbiter[];
extern const void* MovementPlannerArbiter_vftable_IMovementPlannerSetArbitration[];

MovementArbiter* MovementArbiter_ctor(MovementPlannerArbiter* self);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
MovementPlannerManager* BSTSingletonImplicit_QInstance_IMovementPlannerAgent();

struct StateData
{
    uint32_t fTimeSinceLastUnblockedTranslation;
    bool bArbitrateResults;

    void Init()
    {
        fTimeSinceLastUnblockedTranslation = 0;
        bArbitrateResults = true;
    }
};

struct PlannerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// MovementArbiter base at +0x00, IMovementPlannerSetArbitration interface at +0x18.
class IMovementState;
class IMovementControllerRegisterInterface;
class MovementPlannerArbiter
{
public:
    const void* const* vtable;
    uint32_t uiRefCount;
    IMovementState* pMovementState;
    const void* const* arbitrationVtable;
    StateData state;
    uint32_t MyID;
    PlannerArray planners;
    void* spTranslationArbitrationScheme_pPtr;
    void* spAngleArbitrationScheme_pPtr;
    void* spParametersArbitrationScheme_pPtr;
    IMovementControllerRegisterInterface* pRegisterInterface;
    MovementPlannerManager* manager;

    MovementPlannerArbiter* MovementPlannerArbiter_ctor();
};

// Constructor: builds the MovementArbiter base, installs both vtables, clears the
// state and the planner array, and caches the planner manager singleton.
MovementPlannerArbiter* MovementPlannerArbiter::MovementPlannerArbiter_ctor()
{
    MovementArbiter_ctor(this);
    vtable = MovementPlannerArbiter_vftable_MovementArbiter;
    arbitrationVtable = MovementPlannerArbiter_vftable_IMovementPlannerSetArbitration;
    state.Init();
    MyID = 0;
    planners.Construct();
    spTranslationArbitrationScheme_pPtr = 0;
    spAngleArbitrationScheme_pPtr = 0;
    spParametersArbitrationScheme_pPtr = 0;
    pRegisterInterface = 0;
    manager = BSTSingletonImplicit_QInstance_IMovementPlannerAgent();
    return this;
}
}   // namespace ns_MovementPlannerArbiter_ctor

// @f4 0x14253b060  bspathfinding/MovementPlannerArbiter.cpp:121
namespace ns_MovementPlannerArbiter_dtor {
extern const unsigned char IMovementPlannerSetArbitration_vftable[];
extern const unsigned char MovementPlannerArbiter_vftable_MovementArbiter[];
extern const unsigned char MovementPlannerArbiter_vftable_IMovementPlannerSetArbitration[];
extern unsigned char IMovementPlannerSetArbitration_TypeString[];

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void IMovementInterface_dtor(void*);
void MovementArbiter_dtor(void*);

struct ArbitrationScheme {
    const void* const* vftable;
    volatile long refCount;
};

typedef void (__fastcall *SchemeDtr)(ArbitrationScheme*, int);

struct IMovementControllerRegisterInterface {
    const void* const* vftable;
};

typedef void (__fastcall *UnregisterInterfaceFn)(IMovementControllerRegisterInterface*, const unsigned char*);

struct AgentsArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct MovementPlannerArbiter {
    const void* vftableArbiter;
    unsigned int refCount;
    const IMovementState* pMovementState;
    const void* vftableSetArbitration;
    float timeSinceLastUnblockedTranslation;
    bool arbitrateResults;
    unsigned int myID;
    AgentsArray agents;
    ArbitrationScheme* spTranslation;
    ArbitrationScheme* spAngle;
    ArbitrationScheme* spParameters;
    IMovementControllerRegisterInterface* pRegisterInterface;
    void* pDataTracker;
};

// MovementPlannerArbiter::~MovementPlannerArbiter  // src: PDB 1.10.155
void MovementPlannerArbiter_dtor(MovementPlannerArbiter* self)
{
    self->vftableArbiter = MovementPlannerArbiter_vftable_MovementArbiter;
    self->vftableSetArbitration = MovementPlannerArbiter_vftable_IMovementPlannerSetArbitration;

    IMovementControllerRegisterInterface* registerInterface = self->pRegisterInterface;
    if (registerInterface != nullptr)
    {
        UnregisterInterfaceFn unregister =
            (UnregisterInterfaceFn)registerInterface->vftable[4];
        unregister(registerInterface, IMovementPlannerSetArbitration_TypeString);
        self->pRegisterInterface = nullptr;
    }

    ArbitrationScheme* scheme = self->spParameters;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    scheme = self->spAngle;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    scheme = self->spTranslation;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    if (self->agents.allocator.data != nullptr)
    {
        self->agents.allocator.Deallocate();
        self->agents.base.size = 0;
    }
    BSTArrayBase_dtor(&self->agents.base);
    BSTArrayHeapAllocator_dtor(&self->agents.allocator);

    self->vftableSetArbitration = IMovementPlannerSetArbitration_vftable;
    IMovementInterface_dtor(&self->vftableSetArbitration);

    return MovementArbiter_dtor(self);
}
}   // namespace ns_MovementPlannerArbiter_dtor

// @f4 0x14253b150  bspathfinding/MovementPlannerArbiter.cpp:130
namespace ns_MovementPlannerArbiter_GetPipelineStage {
extern char IMovementPlannerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementPlannerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementPlannerArbiter_GetPipelineStage() const
{
    return &IMovementPlannerAgent_StageString;
}
}   // namespace ns_MovementPlannerArbiter_GetPipelineStage

// @f4 0x14253b160  bspathfinding/MovementPlannerArbiter.cpp:140
namespace ns_MovementPlannerArbiter_GetArbiterType {
extern int S4_MovementPlannerArbiter;
extern unsigned char typeString_MovementPlannerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPlannerArbiter_QClassArbiterType_typeString();

void* MovementPlannerArbiter_GetArbiterType()
{
    if ((S4_MovementPlannerArbiter & 1) == 0)
    {
        S4_MovementPlannerArbiter = S4_MovementPlannerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPlannerArbiter, "Planner Arbiter");
        atexit_atonexit(atexit_MovementPlannerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPlannerArbiter;
}
}   // namespace ns_MovementPlannerArbiter_GetArbiterType

// @f4 0x14253b1c0  bspathfinding/MovementPlannerArbiter.cpp:150
namespace ns_MovementPlannerArbiter_QClassArbiterType {
extern int S4_MovementPlannerArbiter;
extern unsigned char typeString_MovementPlannerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPlannerArbiter_QClassArbiterType_typeString();

void* MovementPlannerArbiter_QClassArbiterType()
{
    if ((S4_MovementPlannerArbiter & 1) == 0)
    {
        S4_MovementPlannerArbiter = S4_MovementPlannerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPlannerArbiter, "Planner Arbiter");
        atexit_atonexit(atexit_MovementPlannerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPlannerArbiter;
}
}   // namespace ns_MovementPlannerArbiter_QClassArbiterType

// @f4 0x14253b220  bspathfinding/MovementPlannerArbiter.cpp:159
unsigned char MovementPlannerArbiter_GetArbiterSaveType()
{
    return 2;
}

// @f4 0x14253b230  bspathfinding/MovementPlannerArbiter.cpp:167
// Returns a small constant stage index.
unsigned char MovementPlannerArbiter_QClassArbiterSaveType()
{
    return 2;
}

// @f4 0x14253b240  bspathfinding/MovementPlannerArbiter.cpp:174
namespace ns_MovementPlannerArbiter_Activate {
struct RefObject
{
    virtual void unk00(int flags);
    long refCount;
};

struct IMovementState
{
    virtual void unk00();
    virtual uint32_t DoGetNumericID();
};

struct Embedded
{
    virtual void unk00();
    virtual void GetPipelineStage(RefObject** value);
    virtual void GetArbiterType(RefObject** value);
    virtual void GetArbiterSaveType(RefObject** value);
    uint64_t field08;
};

struct MovementPlannerArbiter
{
    void* unk00;
    void* field08;
    IMovementState* pMovementState;
    Embedded embedded;
    uint32_t MyID;
};

struct Globals
{
    RefObject* field00;
    void* field08;
    RefObject* field10;
    RefObject* field18;
};

extern Globals* BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;

static inline void retain(RefObject** dest, RefObject* const* src)
{
    *dest = *src;
    if (*src)
        _InterlockedIncrement(&(*src)->refCount);
}

static inline void releaseRef(RefObject* ref)
{
    if (ref && _InterlockedDecrement(&ref->refCount) == 0)
        ref->unk00(1);
}

void MovementPlannerArbiter_Activate(MovementPlannerArbiter* context)
{
    context->MyID = context->pMovementState->DoGetNumericID();

    RefObject* ref1;
    retain(&ref1, &BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->field00);
    context->embedded.GetPipelineStage(&ref1);
    releaseRef(ref1);

    RefObject* ref2;
    retain(&ref2, &BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->field10);
    context->embedded.GetArbiterType(&ref2);
    releaseRef(ref2);

    RefObject* ref3;
    retain(&ref3, &BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->field18);
    context->embedded.GetArbiterSaveType(&ref3);
    releaseRef(ref3);
}
}   // namespace ns_MovementPlannerArbiter_Activate

// @f4 0x14253b340  bspathfinding/MovementPlannerArbiter.cpp:187
namespace ns_MovementPlannerArbiter_Init {
struct MovementPlannerArbiter {
    char m_pad_0x0[0x20];
    int State_fTimeSinceLastUnblockedTranslation;
};

void MovementPlannerArbiter_Init(MovementPlannerArbiter* self) { self->State_fTimeSinceLastUnblockedTranslation = 0; }
}   // namespace ns_MovementPlannerArbiter_Init

// @f4 0x14253b350  bspathfinding/MovementPlannerArbiter.cpp:197
namespace ns_MovementPlannerArbiter_RegisterWithController {
class MovementPlannerArbiter;

extern const void* IMovementPlannerSetArbitration_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPlannerArbiter's vtable); the function's name is not known. Keeps the registry it is given at +0x60 and
// asks it (its second virtual function) for the interface IMovementPlannerSetArbitration_TypeString, stored at +0x18.
void MovementPlannerArbiter_RegisterWithController(MovementPlannerArbiter* object, IMovementControllerRegisterInterface& arRegisterInterface)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x60) = &arRegisterInterface;
    arRegisterInterface.Find(&IMovementPlannerSetArbitration_TypeString, bytes + 0x18);
}
}   // namespace ns_MovementPlannerArbiter_RegisterWithController

// @f4 0x14253b380  bspathfinding/MovementPlannerArbiter.cpp:210
namespace ns_MovementPlannerArbiter_UnregisterWithController {
class MovementPlannerArbiter;

extern const void* IMovementPlannerSetArbitration_TypeString;

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPlannerArbiter's vtable); the function's name is not known. Withdraws the interface IMovementPlannerSetArbitration_TypeString from the
// registry kept at +0x60 (its fifth virtual function) and forgets the registry.
void MovementPlannerArbiter_UnregisterWithController(MovementPlannerArbiter* object)
{
    IMovementControllerRegisterInterface*& registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0x60);
    if (registry) {
        registry->Remove(&IMovementPlannerSetArbitration_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementPlannerArbiter_UnregisterWithController

// @f4 0x14253b3c0  bspathfinding/MovementPlannerArbiter.cpp:337
namespace ns_MovementPlannerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta {
class MovementPlannerArbiter;

void MovementPlannerArbiter_UpdateSmallDelta_MovementPlannerUpdateDataSmallDelta(MovementPlannerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementPlannerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0x8 and +0x10) on to MovementPlannerArbiter_UpdateSmallDelta_MovementPlannerUpdateDataSmallDelta.
void MovementPlannerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta(MovementPlannerArbiter* object, char* arUpdateData)
{
    MovementPlannerArbiter_UpdateSmallDelta_MovementPlannerUpdateDataSmallDelta(object, arUpdateData + 0x8, arUpdateData + 0x10);
}
}   // namespace ns_MovementPlannerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta

// @f4 0x14253b3e0  bspathfinding/MovementPlannerArbiter.cpp:347
namespace ns_MovementPlannerArbiter_UpdateLargeDelta {
struct MovementUpdateDataLargeDelta
{
    char pad00[8];
    char data[1];               // 0x08
};

class IMovementPlannerAgent
{
public:
    virtual void Unk00();
    virtual void GetPlannerAgentType();
    virtual void UpdateSmallDelta();
    virtual void Plan(void* input);     // 0x18
};

struct PlannerArray
{
    IMovementPlannerAgent** data;       // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    bool empty() const { return !(size > 0); }
    IMovementPlannerAgent** begin() { return size == 0 ? 0 : data; }
    IMovementPlannerAgent** end() { return size == 0 ? 0 : data + size; }
};

class MovementPlannerArbiter
{
public:
    virtual void Unk00();
    virtual void GetPipelineStage();
    virtual void GetArbiterType();
    virtual void GetArbiterSaveType();
    virtual void RegisterWithController();
    virtual void GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init();
    virtual void UpdateSmallDelta();
    virtual void MovementPlannerArbiter_UpdateLargeDelta(MovementUpdateDataLargeDelta& input);     // slot 9

    char pad08[0x30 - 0x08];
    PlannerArray planners;    // 0x30
};

void MovementPlannerArbiter::MovementPlannerArbiter_UpdateLargeDelta(MovementUpdateDataLargeDelta& arUpdateData)
{
    if (!planners.empty())
    {
        IMovementPlannerAgent** it = planners.begin();
        IMovementPlannerAgent** last = planners.end();
        for (; it != last; ++it)
            (*it)->Plan(arUpdateData.data);
    }
}
}   // namespace ns_MovementPlannerArbiter_UpdateLargeDelta

// @f4 0x14253b450  bspathfinding/MovementPlannerArbiter.cpp:617
namespace ns_MovementPlannerArbiter_AddAgent {

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    unsigned int Add(const T& aValue) {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        if (uiIndex != (unsigned int)-1) {
            ConstructItems<const T&>(uiIndex, 1, aValue);
        }
        return uiIndex;
    }

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual IMovementPlannerAgent* QueryArbiterInterface(const BSFixedString& arArbiterType);   // vtable +0x18
};

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& QArbiterType() const;   // vtable +0x08

    uint8_t pad08[0x10];
};


class MovementPlannerArbiter : public MovementArbiter, public IMovementPlannerSetArbitration {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

    uint64_t State;      // MovementPlannerArbiter::StateData
    unsigned int MyID;
    BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator> pAgentsA;
};

// src: PC_PDB_2019 0x14253b450
bool MovementPlannerArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool bAdded = false;
    if (aspAgent) {
        IMovementPlannerAgent* pAgent = aspAgent->QueryArbiterInterface(QArbiterType());
        bAdded = pAgent != 0;
        if (bAdded) {
            pAgentsA.Add(pAgent);
        }
    }
    return bAdded;
}
}   // namespace ns_MovementPlannerArbiter_AddAgent

// @f4 0x14253b510  bspathfinding/MovementPlannerArbiter.cpp:644
namespace ns_MovementPlannerArbiter_RemoveAgent {
struct MovementAgent {
    virtual void V0();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void* GetKey(void* id);
};

struct MovementPlannerArbiter {
    virtual void V0();
    virtual void* GetId();
    uint8_t unk08[0x28];
    void** pAgentsA_pBuffer;
    uint32_t pAgentsA_iAllocSize;
    uint32_t unk3C;
    BSTArrayBase base;
};

bool MovementPlannerArbiter_RemoveAgent(MovementPlannerArbiter* obj, MovementAgent** aspAgent) {
    bool ok = false;
    MovementAgent* p = *aspAgent;
    if (p) {
        void* key = p->GetKey(obj->GetId());
        ok = (key != 0);
        if (ok) {
            uint32_t size = obj->base.size;
            int32_t idx = -1;
            for (uint32_t i = 0; i < size && idx == -1; ++i) {
                if (obj->pAgentsA_pBuffer[i] == key) {
                    idx = (int32_t)i;
                }
            }
            uint32_t moveCount = 1;
            if (size - (uint32_t)idx - 1 < moveCount) {
                moveCount = size - (uint32_t)idx - 1;
            }
            obj->base.MoveItems(obj->pAgentsA_pBuffer, (uint32_t)idx, size - moveCount, moveCount, sizeof(void*));
            obj->base.size--;
        }
    }
    return ok;
}
}   // namespace ns_MovementPlannerArbiter_RemoveAgent

// @f4 0x14253b5e0  bspathfinding/MovementPlannerArbiter.cpp:669
namespace ns_MovementPlannerArbiter_RemoveAllAgents {
struct MovementPlannerArbiter {
    char m_pad_0x0[0x30];
    void* pAgentsA_pBuffer;
    char m_pad_0x38[0x8];
    int pAgentsA_iSize;
};

void MovementPlannerArbiter_RemoveAllAgents(MovementPlannerArbiter* self) { if (self->pAgentsA_pBuffer) self->pAgentsA_iSize = 0; }
}   // namespace ns_MovementPlannerArbiter_RemoveAllAgents

// @f4 0x14253b600  bspathfinding/MovementPlannerArbiter.cpp:236
// Intrusive-refcounted object: vtable at +0x00, atomic refcount at +0x08.
// src: reasoned name (refcount slot at +0x08 and virtual release at slot 0 in the setter).
struct RefCountedObject
{
    virtual void Release(int a_destroy) = 0;   // vtable slot 0
    volatile long refCount;                    // +0x08
};

// Owner of the intrusive pointer at +0x30.  src: reasoned name (MovementPlannerArbiter, virtual slot 1).
struct LocalMovementPlannerArbiter
{
    void* m_standin00;
    void* m_standin08;
    void* m_standin10;
    void* m_standin18;
    void* m_standin20;
    void* m_standin28;
    RefCountedObject* m_currentPlan;   // +0x30

    // Installs a new intrusive-refcounted plan, releasing the previous one.
    // src: reasoned name (MovementPlannerArbiter virtual function slot 1).
    void SetCurrentPlan(RefCountedObject*& a_plan);
};

void LocalMovementPlannerArbiter::SetCurrentPlan(RefCountedObject*& a_plan)
{
    RefCountedObject* pNew = a_plan;
    RefCountedObject* pOld = m_currentPlan;
    if (pNew == pOld)
        return;
    if (pNew)
        _InterlockedIncrement(&pNew->refCount);
    m_currentPlan = pNew;
    if (pOld)
    {
        if (_InterlockedDecrement(&pOld->refCount) == 0)
            pOld->Release(1);
    }
}

// @f4 0x14253b640  bspathfinding/MovementPlannerArbiter.cpp:246
namespace ns_MovementPlannerArbiter_SetAngleArbitration {
class RefCounted
{
public:
    virtual ~RefCounted();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
};

class MovementPlannerArbiter
{
public:
    virtual void Unk00();
    virtual void GetPipelineStage();
    virtual void SetAngleArbitration(RefCounted* const& object);

    char pad08[0x38 - 0x08];
    RefCounted* target;   // 0x38
};

void MovementPlannerArbiter::SetAngleArbitration(RefCounted* const& aspAngleArbitration)
{
    RefCounted* old = target;
    RefCounted* incoming = aspAngleArbitration;
    if (incoming != old)
    {
        if (incoming)
            incoming->IncRef();
        target = incoming;
        if (old)
            old->DecRef();
    }
}
}   // namespace ns_MovementPlannerArbiter_SetAngleArbitration

// @f4 0x14253b680  bspathfinding/MovementPlannerArbiter.cpp:255
namespace ns_MovementPlannerArbiter_SetMovementParametersArbitration {
class MovementPlannerArbiter;

struct Counted {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// src: RTTI (slot 3 of MovementPlannerArbiter's vtable); the function's name is not known. Stores the reference-counted
// pointer it is given at +0x40, taking a reference on it and releasing the old one.
void MovementPlannerArbiter_SetMovementParametersArbitration(MovementPlannerArbiter* object, Counted* const* aspMovementParametersArbitration)
{
    Counted* incoming = *aspMovementParametersArbitration;
    Counted*& slot = *reinterpret_cast<Counted**>(reinterpret_cast<char*>(object) + 0x40);
    Counted* old = slot;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        slot = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeletingDestructor(1);
        }
    }
}
}   // namespace ns_MovementPlannerArbiter_SetMovementParametersArbitration

// @f4 0x14253b6c0  bspathfinding/MovementPlannerArbiter.cpp:265
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void MovementPlannerArbiter_DoNotArbitrateNextFrame(UnkObject* self) {
    self->unk0C = 0;
}

// @f4 0x14253b6d0  bspathfinding/MovementPlannerArbiter.cpp:272
struct Getter {
    void* f00;
    int f08;
    unsigned char value0c;
};

unsigned char MovementPlannerArbiter_GetArbitrateNextFrame(Getter* self) {
    return self->value0c;
}

// @f4 0x14253b6e0  bspathfinding/MovementPlannerArbiter.cpp:1073
// movss xmm0, dword ptr [rcx + 8]. // src: reasoned name

float MovementPlannerArbiter_GetTimeSinceLastUnblockedTranslation(void* self, void* a2)
{
    return *(float *)&((fields::MovementPlannerArbiter *)self)->uiRefCount;
}

// @f4 0x14253b6f0  bspathfinding/MovementPlannerArbiter.cpp:746
namespace ns_MovementPlannerArbiter_SaveGame {
class MovementPlannerArbiter;

struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void WriteFloat(float value);
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void WriteFlag(bool value);
};

// src: RTTI (slot 13 of MovementPlannerArbiter's vtable); the function's name is not known. Writes the flag at +0x24
// and the float at +0x20 to the stream.
void MovementPlannerArbiter_SaveGame(const MovementPlannerArbiter* object, BSPathingStreamWrite& arStream)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    arStream.WriteFlag(*reinterpret_cast<const bool*>(bytes + 0x24));
    arStream.WriteFloat(*reinterpret_cast<const float*>(bytes + 0x20));
}
}   // namespace ns_MovementPlannerArbiter_SaveGame

// @f4 0x14253b730  bspathfinding/MovementPlannerArbiter.cpp:755
extern "C" void MovementPlannerArbiter_LoadGame(void* self, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func50)(void*, void*);
    reinterpret_cast<Func50>(vtable[0x50 / 8])(obj, p + 0x24);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    typedef void (*Func8)(void*, void*);
    reinterpret_cast<Func8>(vtable2[1])(obj, p + 0x20);
}

// @f4 0x14253ccd0  bspathfinding/MovementPlannerArbiter.cpp:51
namespace ns_MovementPlannerAgent_ctor {
extern void* MovementPlannerAgent_vftable_MovementAgent[];
extern void* MovementPlannerAgent_vftable_IMovementPlannerAgent[];
void MovementAgent_ctor(void* apThis);

void** MovementPlannerAgent_ctor(void** apThis)
{
	MovementAgent_ctor(apThis);
	apThis[0] = MovementPlannerAgent_vftable_MovementAgent;
	apThis[3] = MovementPlannerAgent_vftable_IMovementPlannerAgent;
	return apThis;
}
}   // namespace ns_MovementPlannerAgent_ctor

// @f4 0x14253cd10  bspathfinding/MovementPlannerArbiter.cpp:56
namespace ns_MovementPlannerAgent_dtor {
// IMovementPlannerAgent subobject of MovementPlannerAgent: only its vtable is touched here
struct MovementPlannerAgent_IMovementPlannerAgent {
    const void* const* vtable;
};

// MovementPlannerAgent: a MovementAgent (vtable at +0) implementing IMovementPlannerAgent (vtable at +0x18).  src: RTTI
struct MovementPlannerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementPlannerAgent_IMovementPlannerAgent iface;
};

// vtables of MovementPlannerAgent and of its IMovementPlannerAgent subobject (src: RTTI)
extern const void* const MovementPlannerAgent_vftable_MovementAgent[];
extern const void* const MovementPlannerAgent_vftable_IMovementPlannerAgent[];
// IMovementPlannerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementPlannerAgent_IMovementPlannerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementPlannerAgent* agent);

// src: RTTI: destructor of MovementPlannerAgent
void DestroyMovementPlannerAgent(MovementPlannerAgent* agent)
{
    agent->vtable = MovementPlannerAgent_vftable_MovementAgent;
    agent->iface.vtable = MovementPlannerAgent_vftable_IMovementPlannerAgent;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace ns_MovementPlannerAgent_dtor

// @f4 0x14253cd50  bspathfinding/MovementPlannerArbiter.cpp:63
extern "C" {
    extern const void* IMovementPlannerAgent_StageString;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* MovementPlannerAgent_GetPipelineStageInterface(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == IMovementPlannerAgent_StageString)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}

// @f4 0x14253cd70  bspathfinding/MovementPlannerArbiter.cpp:69
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementPlannerAgent_GetPlannerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}

// @f4 0x14253cd90  bspathfinding/MovementPlannerArbiter.cpp:94
namespace ns_MovementPlannerAgentReturnDataSmallDelta_ctor {
// Default position (three consecutive floats).
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct Slot
{
    uint32_t count;     // 0x00
    char pad04[0xc];
};

class IMovementParameters;
struct MovementPlannerAgentReturnDataSmallDelta
{
    MovementPlannerAgentReturnDataSmallDelta* MovementPlannerAgentReturnDataSmallDelta_ctor(void* first, void* second);

    uint32_t Translation_fWeight;             // 0x00
    char pad04[0xc];
    NiPoint3 position;          // 0x10
    char pad1c[4];
    Slot slots[2];    // 0x20
    uint32_t spParameters_fWeight;             // 0x40
    char pad44[4];
    IMovementParameters* spParameters_Value;                 // 0x48
    void* rMovingSphereObstacles;                // 0x50
    void* rPolygonObstacles;               // 0x58
    void* unk60;                // 0x60
    void* unk68;                // 0x68
    uint16_t unk70;             // 0x70
    uint8_t bValidActionData;              // 0x72
};

// Resets the node: default position, zeroed counts and pointers, then stores the two given pointers.
MovementPlannerAgentReturnDataSmallDelta* MovementPlannerAgentReturnDataSmallDelta::MovementPlannerAgentReturnDataSmallDelta_ctor(void* arMovingSphereObstacles, void* arPolygonObstacles)
{
    Translation_fWeight = 0;
    position.x = NiPoint3_ZERO;
    position.y = NiPoint3_ZERO_y;
    position.z = NiPoint3_ZERO_z;
    spParameters_Value = 0;
    for (int i = 0; i < 2; i++)
        slots[i].count = 0;
    spParameters_fWeight = 0;
    unk60 = 0;
    unk68 = 0;
    unk70 = 0;
    bValidActionData = 0;
    rMovingSphereObstacles = arMovingSphereObstacles;
    rPolygonObstacles = arPolygonObstacles;
    return this;
}
}   // namespace ns_MovementPlannerAgentReturnDataSmallDelta_ctor

// @f4 0x14253cdf0  bspathfinding/MovementPlannerArbiter.cpp:99
namespace ns_MovementPlannerAgentReturnDataSmallDelta_dtor {
struct IMovementParameters {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Drops the reference the object holds at +0x48; the last reference destroys the pointee (deleting destructor).
void MovementPlannerAgentReturnDataSmallDelta_dtor(char* object)
{
    IMovementParameters* released = *reinterpret_cast<IMovementParameters**>(object + 0x48);
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        released->DeletingDestructor(1);
    }
}
}   // namespace ns_MovementPlannerAgentReturnDataSmallDelta_dtor

// @f4 0x14253ce20  bspathfinding/MovementPlannerArbiter.cpp:370
namespace ns_ComputeAccelerationDeceleration {
namespace Movement
{
struct MaxSpeeds
{
    float fSpeed[0x1c];
};
}

// The rotation data the state fills in and the rotation-speed helper writes to.
struct RotationData
{
    uint32_t unk00;
    uint32_t unk04;
    float    fMagnitude;
    uint32_t unk0c;
    NiPoint3 eulerAngles;
    uint32_t unk1c;
};

class MovementVector
{
public:
    uint32_t unk00[4];
    float    fSpeed;
    uint32_t unk14[3];
};

struct IMovementInterface
{
    virtual void unk00() = 0;
    virtual void DoGetNumericID() = 0;
    virtual void DoGetPathingLocation() = 0;
    virtual void DoGetLocation() = 0;
    virtual void DoGetEulerAngles() = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual void DoGetAnimationSpeed() = 0;
    virtual void DoGetCurrentSpeed() = 0;
    virtual void DoGetRotationSpeed(RotationData& arData) const = 0;
    virtual void DoGetMovementRotation() = 0;
    virtual void DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arMaxSpeeds) const = 0;
};

struct IMovementState : IMovementInterface
{
    float DenormalizeAcceleration(float afValue) const;
};

class IMovementParameters
{
public:
    virtual void unk00() = 0;
    virtual void GetMaxSpeed() = 0;
    virtual float GetAcceleration() const = 0;
    virtual float GetDeceleration() const = 0;
    virtual float GetAngleAcceleration() const = 0;
};

namespace MovementUtils
{
void GetMaxRotationSpeedFromSpeed(float afSpeed, Movement::MaxSpeeds const& arMaxSpeeds, NiPoint3& arRotation);
}

extern __m128 xmm_7fffffff7fffffff7fffffff7fffffff;

namespace {
// src: PC_PDB_2019 0x14253ce20
void ComputeAccelerationDeceleration(IMovementState const& arState, IMovementParameters const& arParameters, MovementVector const& arDesiredMovementVector, float& arfOutAcceleration, float& arfOutDeceleration, float& arfOutAngleAcceleration)
{
    Movement::MaxSpeeds maxSpeeds;
    for (unsigned int i = 0; i < 0x1c; ++i) ((uint32_t*)&maxSpeeds)[i] = 0;

    RotationData rotationData;

    arState.DoGetCurrentMaxSpeeds(maxSpeeds);
    float currentRotationSpeed = arState.DoGetMovementSpeed();

    float result;
    if (currentRotationSpeed > maxSpeeds.fSpeed[10])
    {
        arfOutAcceleration = arParameters.GetAcceleration() * currentRotationSpeed;
        result = arParameters.GetDeceleration() * currentRotationSpeed;
    }
    else
    {
        arfOutAcceleration = arState.DenormalizeAcceleration(arParameters.GetAcceleration());
        result = arState.DenormalizeAcceleration(arParameters.GetDeceleration());
    }
    arfOutDeceleration = result;

    MovementUtils::GetMaxRotationSpeedFromSpeed(arDesiredMovementVector.fSpeed, maxSpeeds, rotationData.eulerAngles);

    float maxRotationSpeed = rotationData.eulerAngles.z;
    arState.DoGetRotationSpeed(rotationData);

    float magnitude = _mm_cvtss_f32(_mm_and_ps(_mm_load_ss(&rotationData.fMagnitude), xmm_7fffffff7fffffff7fffffff7fffffff));
    float angleScale = arParameters.GetAngleAcceleration();
    arfOutAngleAcceleration = (magnitude > maxRotationSpeed) ? angleScale * magnitude : angleScale * maxRotationSpeed;
}
}
}   // namespace ns_ComputeAccelerationDeceleration

// @f4 0x14253cf60  bspathfinding/MovementPlannerArbiter.cpp:417
namespace ns_ComputeRotationSpeed {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(const NiPoint3& rhs) const {
        return NiPoint3(x * rhs.x, y * rhs.y, rhs.z * z);
    }
};

namespace Movement {
    struct MaxSpeeds {
        float data[28];
        MaxSpeeds() {
            for (int i = 0; i < 28; ++i) {
                data[i] = 0.0f;
            }
        }
    };
}

struct IMovementState {
    virtual ~IMovementState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& arOutMaxSpeeds) const;
};

class IMovementParameters {
public:
    virtual ~IMovementParameters();
    virtual void GetMaxSpeed();
    virtual void GetAcceleration();
    virtual void GetDeceleration();
    virtual void GetAngleAcceleration();
    virtual void GetMaxRotationSpeedMult(NiPoint3& arOutMult) const;
};

class MovementVector {
public:
    float eulerX, eulerY, eulerZ, eulerPad;
    float fSpeed;
    float pad14, pad18, pad1C;
};

namespace MovementUtils {
    void GetMaxRotationSpeedFromSpeed(float afSpeed, const Movement::MaxSpeeds& arMaxSpeeds, NiPoint3& arOutMaxRotationSpeed);
}

void ComputeRotationSpeed(const IMovementState& arState, const IMovementParameters& arParameters, const MovementVector& arDesiredMovementVector, NiPoint3& arOutMaxRotationSpeed) {
    Movement::MaxSpeeds maxSpeeds;
    if (arState.GetMaxSpeeds(maxSpeeds)) {
        NiPoint3 maxRotationSpeed;
        NiPoint3 maxRequestedRotationSpeedMult;
        arParameters.GetMaxRotationSpeedMult(maxRequestedRotationSpeedMult);
        MovementUtils::GetMaxRotationSpeedFromSpeed(arDesiredMovementVector.fSpeed, maxSpeeds, maxRotationSpeed);
        arOutMaxRotationSpeed = maxRotationSpeed * maxRequestedRotationSpeedMult;
    }
}
}   // namespace ns_ComputeRotationSpeed

// @f4 0x14253d1d0  bspathfinding/MovementPlannerArbiter.cpp:835
namespace ns_CheckVelocityAgainstObstacles {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

struct ProbeDirection
{
    float heading;  // 00
    float length;   // 04
    bool checkSecondary;  // 08
};

struct SecondaryProbe
{
    bool CheckVelocityAgainstPolygons(void* target, const NiPoint3& direction, float radius, float* distance);
};

struct DirectionalProbe
{
    uint8_t unk00[0x40];
    SecondaryProbe secondary;  // 40

    bool MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(void* target, const NiPoint3& direction, bool exact, float* distance);
    bool CheckVelocityAgainstObstacles(void* target, const ProbeDirection* probe, float radius, bool exact, float* distance);
};

bool DirectionalProbe::CheckVelocityAgainstObstacles(void* arLocation, const ProbeDirection* arSample, float afTimeToStop, bool abMovingOnly, float* arfInOutMinTOI)
{
    NiPoint3 velocity = NiPoint3(sinf(arSample->heading), cosf(arSample->heading), 0.0f) * arSample->length;
    *arfInOutMinTOI = FLT_MAX;
    bool result = MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(arLocation, velocity, abMovingOnly, arfInOutMinTOI);
    if (arSample->checkSecondary)
    {
        if (!secondary.CheckVelocityAgainstPolygons(arLocation, velocity, afTimeToStop, arfInOutMinTOI))
            result = false;
    }
    return result;
}
}   // namespace ns_CheckVelocityAgainstObstacles

// @f4 0x14253d330  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_MovementPlannerAgentReturnDataSmallDelta {
struct Object : BSTArrayBase
{
    void* __restrict m8;
    uint32_t m10;
    uint8_t pad14[0x4];
    uint8_t m18;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0xc];
    float m10;
    float m14;
    float m18;
    uint8_t pad1c[0x4];
    uint32_t m20;
    uint8_t pad24[0xc];
    uint32_t m30;
    uint8_t pad34[12];
    uint32_t m40;
    uint8_t pad44[0x4];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    uint16_t m70;
    uint8_t m72;
};

struct Functor
{
    void* __restrict m0;
    void* m8;
};

extern "C" uint8_t BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
static inline void Help_1(Object2*& item)
{
    (&item->m70)[0] = 0;
    (&item->m72)[0] = 0;
}

static __forceinline void Help_2(Object2*& item, void* apArg2, void* apArg3)
{
    (&item->m50)[0] = apArg2;
    (&item->m58)[0] = apArg3;
    (&item->m60)[0] = 0;
}

uint32_t BSTArray_Add_MovementPlannerAgentReturnDataSmallDelta(Object* apArg1, void* aP0, void* aP1)
{
    uint32_t result;

    Functor functor;

    (&functor.m0)[0] = BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable;
    (&functor.m8)[0] = apArg1;
    uint32_t hoist0 = (&apArg1->m10)[0];
    result = BSTArrayBase_AddUninitialized(0x18 + ((uint8_t*)apArg1), &functor, hoist0, 0x80);
    {
      Object2* item;
    if (0xFFFFFFFF != result)
    {
        auto t1 = (uint8_t*)apArg1->m8;
        item = (Object2*)(t1 + ((uint64_t)result << 7));
        if (item)
        {
            (&item->m0)[0] = 0;
            (&item->m10)[0] = NiPoint3_ZERO;
            (&item->m14)[0] = NiPoint3_ZERO_y;
            (&item->m18)[0] = NiPoint3_ZERO_z;
            (&item->m48)[0] = 0;
            (&item->m20)[0] = 0;
            (&item->m30)[0] = 0;
            (&item->m40)[0] = 0;
            {
                  Object2*& item_in1 = item;
                  void* apArg2_in1 = aP0;
                  void* apArg3_in1 = aP1;
                  (&item_in1->m50)[0] = apArg2_in1;
                  (&item_in1->m58)[0] = apArg3_in1;
                  (&item_in1->m60)[0] = 0;
              }
            (&item->m68)[0] = 0;
            Help_1(item);
          }
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_MovementPlannerAgentReturnDataSmallDelta

// @f4 0x14253d3f0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_VelocitySample {
// src: PC_PDB_2019 0x14253d3f0

namespace
{
    class VelocitySample
    {
    public:
        VelocitySample(float aP0, float aP1, bool aP2) : x(aP0), y(aP1), bFlag(aP2) {}

        float x;     // 0x00
        float y;     // 0x04
        bool bFlag;  // 0x08
    };
}

// src: RTTI (class key); the inline block lives at +0x08
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return sizeFlags & 0x7fffffff; }
    void* GetData() { return (sizeFlags & 0x80000000) ? static_cast<void*>(inlineData) : heapData; }

    uint32_t sizeFlags;  // 0x00
    uint32_t unk04;      // 0x04
    union
    {
        uint8_t inlineData[N];  // 0x08
        void* heapData;         // 0x08
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class A, class B, class C>
    unsigned int Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(aP0, aP1, aP2);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x80
};

template unsigned int BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::Add<float, float, bool>(float, float, bool);
}   // namespace ns_BSTArray_Add_VelocitySample

// @f4 0x14253d5a0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_IMovementPlannerAgent(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x14253d5f0  bscore/bstarrayalg.h:220
namespace ns_Find_IMovementPlannerAgent_BSTArrayHeapAllocator_IMovementPlannerAgent {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    uint32_t Find_IMovementPlannerAgent_BSTArrayHeapAllocator_IMovementPlannerAgent(TrackedObject* const& object) const;
};

// Index of the first slot holding object, or 0xffffffff.
uint32_t ObjectArray::Find_IMovementPlannerAgent_BSTArrayHeapAllocator_IMovementPlannerAgent(TrackedObject* const& arValue) const
{
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
    {
        if (items()[i] == arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_IMovementPlannerAgent_BSTArrayHeapAllocator_IMovementPlannerAgent

// @f4 0x14253d640  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementPlannerArbiter {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementPlannerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPlannerArbiter

// @f4 0x14253d690  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementPlannerArbiter {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPlannerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPlannerArbiter

// @f4 0x14253d6e0  bspathfinding/MovementArbiter.h:157
namespace ns_AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPlannerArbiter;
extern void* AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementArbiter(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementArbiter(void* subobject, void* manager, CreatorObject** owner);
void MovementArbiter_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPlannerArbiter;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementArbiter(object);
    BSTScatterTableBase_SetAtImpl_MovementArbiter(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_vftable;
    MovementArbiter_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_ctor

// @f4 0x14253d750  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14253d770  bscore/BSTArray.inl:56
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;

struct BSTSmallArray {
    uint32_t capacity;
    uint32_t pad04;
    uint8_t unk08[0x78];
    uint32_t size;
    uint32_t pad84;
    void* allocator;
};

extern "C" BSTSmallArray* BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_ctor(BSTSmallArray* self, uint32_t aiReserveSize)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x80);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(reinterpret_cast<uint8_t*>(self) + 0x80, &functor, aiReserveSize, 0xC);
    return self;
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_ctor

// @f4 0x14253d7e0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_MovementPlannerAgentReturnDataSmallDelta {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);
extern void BSTAlignedScrapArrayAllocatorBase_ctor(void*);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedScrapArrayFor80ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTAlignedScrapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0x80);
    return fields;
}
}   // namespace ns_BSTArray_ctor_MovementPlannerAgentReturnDataSmallDelta

// @f4 0x14253d880  bscore/BSTSmallArray.inl:141
namespace ns_BSTSmallArray_VelocitySample_10_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;

struct BSTSmallArray {
    uint32_t capacity;
    uint32_t pad04;
    uint8_t unk08[0x78];
    uint32_t size;
    uint32_t pad84;
    void* allocator;
};

extern "C" BSTSmallArray* BSTSmallArray_VelocitySample_10_ctor(BSTSmallArray* self, uint32_t auiReserveSize)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x80);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(reinterpret_cast<uint8_t*>(self) + 0x80, &functor, auiReserveSize, 0xC);
    return self;
}
}   // namespace ns_BSTSmallArray_VelocitySample_10_ctor

// @f4 0x14253dae0
void VelocityObstacle_Polygon_ctor_2(void* object, const void* source);

// Copies the source into the object: the common part with VelocityObstacle_Polygon_ctor_2, then the 32-bit value at +0xA0; returns the object.
char* VelocityObstacle_ObstaclePolygon_ctor_MovementPlannerArbiter(char* object, const char* source)
{
    VelocityObstacle_Polygon_ctor_2(object, source);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = *reinterpret_cast<const uint32_t*>(source + 0xA0);
    return object;
}

// @f4 0x14253db90  bscore/BSTArray.inl:155
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_dtor {
struct IMovementPlannerAgent;  // IMovementPlannerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementPlannerAgentPtrArray::BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_dtor

// @f4 0x14253dbd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor {
// BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray::BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor

// @f4 0x14253dc10  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MovementPlannerAgentReturnDataSmallDelta {
struct IMovementParameters
{
    virtual void Delete(uint32_t flags);
    volatile long refCount;
    long a;
};

struct Elem
{
    char pad[0x48];
    IMovementParameters* ref;
    char pad2[0x80 - 0x50];
};

void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);
void BSTArrayBase_dtor(void* self);
void BSTAlignedScrapArrayAllocatorBase_dtor(void* self);

struct Container
{
    void* field0;
    Elem* data;
    char pad[0x18 - 0x10];
    uint32_t count;

    void BSTArray_dtor_MovementPlannerAgentReturnDataSmallDelta();
};

void Container::BSTArray_dtor_MovementPlannerAgentReturnDataSmallDelta()
{
    Elem* e = data;
    if (e)
    {
        uint32_t n0 = count;
        if (n0)
        {
            uint64_t n = n0;
            do
            {
                IMovementParameters* r = e->ref;
                if (r)
                {
                    if (_InterlockedDecrement(&r->refCount) == 0)
                        r->Delete(1);
                }
                ++e;
                --n;
            } while (n);
        }
        BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    BSTAlignedScrapArrayAllocatorBase_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MovementPlannerAgentReturnDataSmallDelta

// @f4 0x14253dcd0
namespace ns_BSTSmallArray_VelocitySample_10_dtor {
// BSTSmallArray_VelocitySample_10_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_VelocitySample_10_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray::BSTSmallArray_VelocitySample_10_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_VelocitySample_10_dtor

// @f4 0x14253de00  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_MovementArbitrationScheme_IMovementParameters {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_MovementArbitrationScheme_IMovementParameters(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_MovementArbitrationScheme_IMovementParameters(const SmartPointer& aRhs)
{
    RefCounted* newObject = aRhs.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementArbitrationScheme_IMovementParameters

// @f4 0x14253de40  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_MovementVector {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_MovementVector(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_MovementVector(const SmartPointer& aRhs)
{
    RefCounted* newObject = aRhs.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementVector

// @f4 0x14253de80  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_NiPoint3 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_NiPoint3(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_NiPoint3(const SmartPointer& aRhs)
{
    RefCounted* newObject = aRhs.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_NiPoint3

// @f4 0x14253e08c
namespace ns_MovementPlannerAgent_vector_deleting_dtor {
struct MovementPlannerAgentPrimaryBase {
    virtual ~MovementPlannerAgentPrimaryBase();
    char pad[0x10];
};

struct MovementPlannerAgentSecondaryBase {
    virtual ~MovementPlannerAgentSecondaryBase();
};



template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementPlannerAgent>();
}   // namespace ns_MovementPlannerAgent_vector_deleting_dtor

// @f4 0x14253e098
namespace ns_MovementPlannerArbiter_vector_deleting_dtor {
struct MovementPlannerArbiterPrimaryBase {
    virtual ~MovementPlannerArbiterPrimaryBase();
    char pad[0x10];
};

struct MovementPlannerArbiterSecondaryBase {
    virtual ~MovementPlannerArbiterSecondaryBase();
};

class MovementPlannerArbiter : public MovementPlannerArbiterPrimaryBase, public MovementPlannerArbiterSecondaryBase {
public:
    // src: RTTI 0x14253e098
    virtual ~MovementPlannerArbiter();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementPlannerArbiter>();
}   // namespace ns_MovementPlannerArbiter_vector_deleting_dtor

// @f4 0x14253e0b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e100
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e150
namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPlannerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e1a0

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementPlannerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x14253e1f0
namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_IMovementPlannerAgent {
// The event sink's virtual table.
extern const void* const IMovementAgentDataTracker_vftable_IMovementPlannerAgent[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* IMovementAgentDataTracker_scalar_deleting_dtor_IMovementPlannerAgent(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = IMovementAgentDataTracker_vftable_IMovementPlannerAgent;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_IMovementPlannerAgent

// @f4 0x14253e240
namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_IMovementPlannerAgent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_IMovementPlannerAgent[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_dtor_IMovementPlannerAgent(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_IMovementPlannerAgent;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_IMovementPlannerAgent

// @f4 0x14253e290
namespace ns_VisitReturnData_scalar_deleting_dtor_BSTSmartPointer {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeightedModifierVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* VisitReturnData_scalar_deleting_dtor_BSTSmartPointer(void** self, uint32_t flags) {
    *self = WeightedModifierVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_VisitReturnData_scalar_deleting_dtor_BSTSmartPointer

// @f4 0x14253e2e0
namespace ns_VisitReturnData_scalar_deleting_dtor_MovementVector {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (WeightedModifierVisitor<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* VisitReturnData_scalar_deleting_dtor_MovementVector(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<MovementVector>::VisitReturnData_scalar_deleting_dtor_MovementVector(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_VisitReturnData_scalar_deleting_dtor_MovementVector

// @f4 0x14253e330
namespace ns_VisitReturnData_scalar_deleting_dtor_NiPoint3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (WeightedModifierVisitor<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* VisitReturnData_scalar_deleting_dtor_NiPoint3(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<NiPoint3>::VisitReturnData_scalar_deleting_dtor_NiPoint3(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_VisitReturnData_scalar_deleting_dtor_NiPoint3

// @f4 0x14253e380
namespace ns_WeightedModifierVisitor_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const WeightedModifierVisitor_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* WeightedModifierVisitor_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::WeightedModifierVisitor_scalar_deleting_dtor(uint32_t flags)
{
    vftable = WeightedModifierVisitor_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_WeightedModifierVisitor_scalar_deleting_dtor

// @f4 0x14253e3d0
namespace ns_WeightedModifierVisitor_MovementVector_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (WeightedModifierVisitor<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* WeightedModifierVisitor_MovementVector_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<MovementVector>::WeightedModifierVisitor_MovementVector_scalar_deleting_dtor(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_WeightedModifierVisitor_MovementVector_scalar_deleting_dtor

// @f4 0x14253e420
namespace ns_WeightedModifierVisitor_NiPoint3_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (WeightedModifierVisitor<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* WeightedModifierVisitor_NiPoint3_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<NiPoint3>::WeightedModifierVisitor_NiPoint3_scalar_deleting_dtor(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_WeightedModifierVisitor_NiPoint3_scalar_deleting_dtor

// @f4 0x14253e470
namespace ns_IMovementPlannerSetArbitration_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementPlannerSetArbitration, vtable slot 0 is its scalar deleting destructor)
class IMovementPlannerSetArbitration
{
public:
	virtual ~IMovementPlannerSetArbitration() { IMovementInterface_dtor(this); }

	void* IMovementPlannerSetArbitration_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementPlannerSetArbitration::IMovementPlannerSetArbitration_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementPlannerSetArbitration::~IMovementPlannerSetArbitration();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementPlannerSetArbitration_scalar_deleting_dtor

// @f4 0x14253e4d0
namespace ns_MovementPlannerAgent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementPlannerAgent (src: RTTI)
struct MovementPlannerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPlannerAgent;
};

// src: RTTI vtable ??_7MovementPlannerAgent@@6B@
extern const void* const MovementPlannerAgent_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementPlannerAgent@@6BIMovementPlannerAgent@@@
extern const void* const MovementPlannerAgent_vftable_IMovementPlannerAgent[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementPlannerAgent vtable)
MovementPlannerAgent* MovementPlannerAgent_ScalarDeletingDestructor(MovementPlannerAgent* object, uint32_t flags)
{
    object->vtable = MovementPlannerAgent_vftable_MovementAgent;
    object->vtableIMovementPlannerAgent = MovementPlannerAgent_vftable_IMovementPlannerAgent;
    IPipelineStageInterface_dtor(&object->vtableIMovementPlannerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementPlannerAgent_scalar_deleting_dtor

// @f4 0x14253e550
namespace ns_MovementPlannerAgentReturnDataSmallDelta_scalar_deleting_dtor {
struct MovementPlannerAgentReturnDataSmallDelta;
struct IMovementParameters;

struct MovementPlannerAgentReturnDataSmallDelta
{
    uint8_t pad0[0x48];
    IMovementParameters* spParameters_Value; // +0x48
};

struct IMovementParameters
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MovementPlannerAgentReturnDataSmallDelta_scalar_deleting_dtor(MovementPlannerAgentReturnDataSmallDelta* apArg1, int apArg2)
{
    if (apArg1->spParameters_Value != 0)
    {
        IMovementParameters* value = apArg1->spParameters_Value;
        if (_InterlockedDecrement((long*)&apArg1->spParameters_Value->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace ns_MovementPlannerAgentReturnDataSmallDelta_scalar_deleting_dtor

// @f4 0x14253e5c0
namespace ns_MovementPlannerArbiter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPlannerArbiter_dtor(void*, int);

void* MovementPlannerArbiter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementPlannerArbiter_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementPlannerArbiter_scalar_deleting_dtor

// @f4 0x14253e650  bscore/BSTArray.inl:584
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Add {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of pointers.  src: reasoned name
class EntryArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

uint32_t BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Add(EntryArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    HeapAllocatorFunctor allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != UINT32_MAX)
    {
        void** slot = static_cast<void**>(array->data) + index;
        if (slot)
            *slot = aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Add

// @f4 0x14253e6b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_AddUninitialized {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementPlannerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementPlannerAgent*));
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14253e6f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_AddUninitialized {
// The storage of a small array: elements live in place until they outgrow the in-place buffer.  src: RTTI (functor's
// template argument)
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineData[InlineBytes];
    };
};

// A small array of 12-byte elements with room for ten in place, laid out as the engine's dynamic array.
struct SmallRecordArray : BSTSmallArrayHeapAllocator<120>, BSTArrayBase {
    uint32_t BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_AddUninitialized();
};

// Appends room for one element and returns its index, or -1 when the array could not grow.
uint32_t SmallRecordArray::BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_AddUninitialized()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> > functor(this);
    return AddUninitialized(functor, capacity, 12);
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_AddUninitialized

// @f4 0x14253e730  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MovementPlannerAgentReturnDataSmallDelta {
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedScrapEntryOfSize80(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x18)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementPlannerAgentReturnDataSmallDelta

// @f4 0x14253e770  bscore/BSTObjectArena.h:554
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary380(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x380) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x380);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x14253e7e0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_ObstaclePolygon {
struct Page
{
    unsigned char data[0x1500];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1500 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin_VelocityObstacle(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin_VelocityObstacle(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_ObstaclePolygon

// @f4 0x14253e850  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Clear {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementPlannerAgentPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Clear

// @f4 0x14253e880  bscore/BSTArray.inl:1188
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear {
// BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
};

struct SmallArray {
    void BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray::BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear

// @f4 0x14253e8c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MovementPlannerAgentReturnDataSmallDelta {
struct IMovementParameters
{
    virtual void Delete(uint32_t flags);
    volatile long refCount;
    long a;
};

struct Elem
{
    char pad[0x48];
    IMovementParameters* ref;
    char pad2[0x80 - 0x50];
};

// BSTAlignedScrapArrayAllocatorBase::Deallocate
void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);

// src: PC_PDB_2019 0x14253e8c0
struct Container
{
    void* field0;
    Elem* data;
    char pad[0x18 - 0x10];
    uint32_t count;

    void Clear(bool abFreeMemory);
};

void Container::Clear(bool abFreeMemory)
{
    Elem* e = data;
    if (e)
    {
        uint32_t n0 = count;
        if (n0)
        {
            uint64_t n = n0;
            do
            {
                IMovementParameters* r = e->ref;
                if (r)
                {
                    if (_InterlockedDecrement(&r->refCount) == 0)
                        r->Delete(1);
                }
                ++e;
                --n;
            } while (n);
        }
        if (abFreeMemory)
            BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementPlannerAgentReturnDataSmallDelta

// @f4 0x14253e940  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementPlannerArbiter_MovementArbiter_Create {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementPlannerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementPlannerArbiter_ctor(void* memory);  // MovementPlannerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementPlannerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    if (memory) {
        return MovementPlannerArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementPlannerArbiter_MovementArbiter_Create

// @f4 0x14253e990  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementPlannerArbiter_MovementArbiter_Destroy(void*, MovementArbiter* product)
{
    delete product;
}
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x14253e9b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14253e9c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_DestructItems()
{
}

// @f4 0x14253e9d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_MovementPlannerAgentReturnDataSmallDelta {
class IMovementParameters {
public:
    virtual ~IMovementParameters();
    long uiRefCount;
};

class __declspec(align(16)) MovementPlannerAgentReturnDataSmallDelta {
public:
    ~MovementPlannerAgentReturnDataSmallDelta()
    {
        IMovementParameters* object = movementData;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    unsigned char beforeMovementData[0x48];
    IMovementParameters* movementData;
    unsigned char afterMovementData[0x30];
};

template<unsigned Alignment>
class BSTAlignedScrapArrayAllocator {
public:
    class Allocator {
    public:
        void* scrapHeap;
        void* data;
        unsigned capacity;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef MovementPlannerAgentReturnDataSmallDelta Delta;
template<>
// src: PC_PDB_2019 0x14253e9d0
void BSTArray<Delta, BSTAlignedScrapArrayAllocator<16>::Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    Delta* first = static_cast<Delta*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Delta();
}
}   // namespace ns_BSTArray_DestructItems_MovementPlannerAgentReturnDataSmallDelta

// @f4 0x14253eaa0  bspathfinding/MovementPlannerArbiter.cpp:299
namespace ns_VisitReturnData_GetFirst_BSTSmartPointer {

// The visited container: byte data block at +8, element count at +0x18.
// src: reasoned
struct VisitContainer {
    uint32_t unk00;    // +0x00
    uint32_t unk04;    // +0x04
    char*    data;     // +0x08, raw byte block
    uint32_t unk10;    // +0x10
    uint32_t unk14;    // +0x14
    uint32_t count;    // +0x18
};

// One element of the visited block: dword value at +0, refcounted pointer at +8 (16-byte stride).
// src: reasoned
struct VisitElement {
    uint32_t   value;    // +0x00
    uint32_t   unk04;    // +0x04
    RefObject* object;   // +0x08
};

// The visitor's out value: dword + refcounted pointer.
// src: reasoned
struct VisitOut {
    uint32_t   value;    // +0x00
    uint32_t   unk04;    // +0x04
    RefObject* object;   // +0x08
};

// The VisitReturnData<BSTSmartPointer<...>, Allocator> stand-in; vtable slot 1 is the target.
// src: RTTI (owner name in the pack)
class VisitReturnData {
public:
    virtual void v00();          // slot 0 (not modelled further)
    bool GetFirst(VisitOut* out);

    VisitContainer* container;   // +0x08
    int32_t         field10;     // +0x10, reset before the read
    int32_t         offset;      // +0x14, byte offset into container->data
};

bool VisitReturnData::GetFirst(VisitOut* arRetModifier)
{
    VisitContainer* c = container;
    bool empty = c->count == 0;
    if (!empty) {
        field10 = 0;
        VisitElement* e = (VisitElement*)(c->data + offset);
        arRetModifier->value = e->value;
        RefObject* pNew = e->object;
        RefObject* pOld = arRetModifier->object;
        if (pNew != pOld) {
            if (pNew != nullptr) {
                _InterlockedIncrement(&pNew->refCount);
            }
            arRetModifier->object = pNew;
            if (pOld != nullptr && _InterlockedDecrement(&pOld->refCount) == 0) {
                delete pOld;
            }
        }
    }
    return !empty;
}
}   // namespace ns_VisitReturnData_GetFirst_BSTSmartPointer

// @f4 0x14253eb10  bspathfinding/MovementPlannerArbiter.cpp:299
// src: PC_PDB_2019 0x14253eb10
struct W4Mod
{
    uint32_t f00;   // 0x00
    char     pad[0xc];
    __m128   v10;   // 0x10
    uint32_t f20;   // 0x20
};

struct W4Inner
{
    char     pad0[8];
    uint64_t arrayBase; // 0x08
    char     pad10[8];
    uint32_t flags;     // 0x18
};

struct W4Self
{
    char     pad0[8];
    W4Inner* pInner;  // 0x08
    uint32_t field10; // 0x10
    int32_t  index;   // 0x14
};


bool VisitReturnData_GetFirst_MovementVector(W4Self* self, W4Mod* out) {
    W4Inner* inner = self->pInner;
    bool empty = (inner->flags == 0);
    if (!empty) {
        int64_t idx = self->index;
        self->field10 = 0;
        const W4Mod* src = (const W4Mod*)(inner->arrayBase + idx);
        out->f00 = src->f00;
        out->v10 = src->v10;
        out->f20 = src->f20;
    }
    return !empty;
}

// @f4 0x14253eb50  bspathfinding/MovementPlannerArbiter.cpp:299
namespace ns_VisitReturnData_GetFirst_NiPoint3 {
struct Values
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Source
{
    uint8_t unknown000[8];
    uint8_t* data;
    uint8_t unknown010[8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[8];
    Source* source;
    uint32_t unknown010;
    int32_t index;
};

bool VisitReturnData_GetFirst_NiPoint3(Object* object, Values* arRetModifier)
{
    Source* source = object->source;
    bool empty = (source->count == 0);
    if (!empty)
    {
        int32_t index = object->index;
        object->unknown010 = 0;
        const Values* values = (const Values*)(source->data + index);
        arRetModifier->unknown000 = values->unknown000;
        arRetModifier->unknown004 = values->unknown004;
        arRetModifier->unknown008 = values->unknown008;
        arRetModifier->unknown00c = values->unknown00c;
    }
    return !empty;
}
}   // namespace ns_VisitReturnData_GetFirst_NiPoint3

// @f4 0x14253eb90  bspathfinding/MovementPlannerArbiter.cpp:313
namespace ns_VisitReturnData_GetNext_BSTSmartPointer {
struct IMovementParameters
{
	void** vtable;
	volatile long ref;
};

struct SmartPtr
{
	IMovementParameters* ptr;
	SmartPtr& operator=(const SmartPtr& other)
	{
		IMovementParameters* next = other.ptr;
		IMovementParameters* old = ptr;
		if (next != old)
		{
			if (next)
				_InterlockedIncrement(&next->ref);
			ptr = next;
			if (old)
			{
				if (!_InterlockedDecrement(&old->ref))
				{
					void** vt = old->vtable;
					typedef void (Fn)(IMovementParameters*, unsigned int);
					((Fn*)vt[0])(old, 1);
				}
			}
		}
		return *this;
	}
};

struct DeltaArray
{
	char* f0;
	char* data;
	char* f10;
	unsigned int count;
};

struct Delta
{
	unsigned int weight;
	unsigned int pad;
	SmartPtr value;
};

struct VisitData
{
	void* vptr;
	DeltaArray* arr;
	unsigned int index;
	int deltaOffset;
};

struct WeightedModifier
{
	unsigned int weight;
	unsigned int pad;
	SmartPtr value;
};

// src: PC_PDB_2019 0x14253eb90
bool VisitReturnData_GetNext_BSTSmartPointer(VisitData* self, WeightedModifier* arRetModifier)
{
	++self->index;
	bool b = self->arr->count > self->index;
	if (b)
	{
		Delta* d = (Delta*)(self->arr->data + ((unsigned __int64)self->index << 7) + (unsigned __int64)(__int64)self->deltaOffset);
		arRetModifier->weight = d->weight;
		arRetModifier->value = d->value;
	}
	return b;
}
}   // namespace ns_VisitReturnData_GetNext_BSTSmartPointer

// @f4 0x14253ec00  bspathfinding/MovementPlannerArbiter.cpp:313
namespace ns_VisitReturnData_GetNext_MovementVector {
template <int Alignment>
struct BSTAlignedScrapArrayAllocator
{
    class Allocator
    {
    public:
        void* heap;
        void* data;
        uint32_t capacity;
    };
};

class MovementVector
{
public:
    MovementVector& operator=(const MovementVector& other)
    {
        direction = other.direction;
        speed = other.speed;
        return *this;
    }

    __m128 direction;
    float speed;
};

class IMovementParameters;

template <class T>
struct WeightedValue
{
    float weight;
    T value;
};

struct MovementParametersPointer
{
    IMovementParameters* object;
};

// One modifier's weighted results; the visitors walk one member of each.
__declspec(align(16)) struct MovementModifierData
{
    WeightedValue<MovementVector> vector;
    WeightedValue<NiPoint3> point;
    WeightedValue<MovementParametersPointer> parameters;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

template <class Allocator>
struct MovementModifierArray : Allocator, BSTArrayBase
{
    MovementModifierData* GetData() const { return static_cast<MovementModifierData*>(this->data); }
};

template <class T>
class WeightedModifierVisitor
{
public:
    virtual ~WeightedModifierVisitor();
};

template <class T, class Allocator>
class VisitReturnData : public WeightedModifierVisitor<T>
{
public:
    const MovementModifierArray<Allocator>* array;
    uint32_t index;
    WeightedValue<T> MovementModifierData::*member;

    bool GetNext(WeightedValue<T>& out);
};

// Steps to the next modifier and copies its weighted vector out; false past the end.
template <>
bool VisitReturnData<MovementVector, BSTAlignedScrapArrayAllocator<16>::Allocator>::GetNext(WeightedValue<MovementVector>& arRetModifier)
{
    ++index;
    bool valid = array->size > index;
    if (valid)
        arRetModifier = array->GetData()[index].*member;
    return valid;
}
}   // namespace ns_VisitReturnData_GetNext_MovementVector

// @f4 0x14253ec40  bspathfinding/MovementPlannerArbiter.cpp:313
struct VisitReturnData_GetNext_NiPoint3_Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct VisitReturnData_GetNext_NiPoint3_Outer {
    uint64_t unk00;
    VisitReturnData_GetNext_NiPoint3_Inner* inner;
    uint32_t unk10;
    int32_t unk14;
};

extern "C" bool VisitReturnData_GetNext_NiPoint3(VisitReturnData_GetNext_NiPoint3_Outer* self, uint32_t* out)
{
    ++self->unk10;
    VisitReturnData_GetNext_NiPoint3_Inner* inner = self->inner;
    uint32_t count = self->unk10;
    bool valid = inner->unk18 > count;
    if (valid) {
        uint8_t* base = reinterpret_cast<uint8_t*>(inner->unk08);
        uint64_t offset = static_cast<uint64_t>(count) << 7;
        offset += static_cast<int64_t>(self->unk14);
        uint32_t* src = reinterpret_cast<uint32_t*>(base + offset);
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
    }
    return valid;
}

// @f4 0x14253ec90  bscore/BSTArray.inl:1486
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayForCByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, aiReserveSize, 0xc);
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_InitialReserve

// @f4 0x14253ecd0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_MovementPlannerAgentReturnDataSmallDelta {
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor80ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, aiReserveSize, 0x80);
}
}   // namespace ns_BSTArray_InitialReserve_MovementPlannerAgentReturnDataSmallDelta

// @f4 0x14253ed10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_MoveItems {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementPlannerAgentPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(IMovementPlannerAgent*));
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_MoveItems

// @f4 0x14253ed80  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_IMovementPlannerAgent {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int BSTSingletonImplicit_initBarrier_IMovementPlannerAgent;
extern uint32_t BSTSingletonImplicit_local_static_guard_IMovementPlannerAgent;
extern StaticObject BSTSingletonImplicit_instance_IMovementPlannerAgent;
extern char MovementAgentNullTracker_vftable_IMovementPlannerAgent;
extern void atexit_BSTSingletonImplicit_instance_IMovementPlannerAgent();

void atexit_atonexit(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_QInstance_IMovementPlannerAgent()
{
    int state = BeginInit(&BSTSingletonImplicit_initBarrier_IMovementPlannerAgent);
    if ((BSTSingletonImplicit_local_static_guard_IMovementPlannerAgent & 1) == 0) {
        BSTSingletonImplicit_local_static_guard_IMovementPlannerAgent |= 1;
        BSTSingletonImplicit_instance_IMovementPlannerAgent.vtable = &MovementAgentNullTracker_vftable_IMovementPlannerAgent;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_IMovementPlannerAgent);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IMovementPlannerAgent = 2;
    }
    return &BSTSingletonImplicit_instance_IMovementPlannerAgent;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_IMovementPlannerAgent

// @f4 0x14253eec0  bscore/BSTArray.inl:1146
void BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x14253ef40  bspathfinding/movementagentdatatracker.h:73
namespace ns_MovementAgentNullTracker_TrackAgentData_IMovementPlannerAgent {
struct IMovementPlannerAgent;
class MovementPlannerAgentReturnDataSmallDelta;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData_IMovementPlannerAgent(MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>*)
{
}
}   // namespace ns_MovementAgentNullTracker_TrackAgentData_IMovementPlannerAgent

// @f4 0x14253ef50  bscore/BSTArray.inl:286
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_begin

// @f4 0x14253ef70  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_ObstacleMovingSphere {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary380(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x380) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x380);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_ObstacleMovingSphere

// @f4 0x14253efe0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_ObstaclePolygon {
struct Page
{
    unsigned char data[0x1500];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1500 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin_VelocityObstacle(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin_VelocityObstacle(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_ObstaclePolygon

// @f4 0x142b3cb10  bspathfinding/MovementPlannerArbiter.cpp:75
namespace ns_init_IMovementPlannerAgent_StageString {
class BSFixedString;

extern BSFixedString IMovementPlannerAgent_StageString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementPlannerAgent_StageString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementPlannerAgent_StageString()
{
    BSFixedString_ctor_char(&IMovementPlannerAgent_StageString, "Planner Stage");
    atexit_atonexit(atexit_IMovementPlannerAgent_StageString);
}
}   // namespace ns_init_IMovementPlannerAgent_StageString

// @f4 0x142b3cb40  bspathfinding/MovementPlannerArbiter.cpp:74
namespace ns_init_IMovementPlannerSetArbitration_TypeString {
class BSFixedString;

extern BSFixedString IMovementPlannerSetArbitration_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementPlannerSetArbitration_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementPlannerSetArbitrationFixedString()
{
    BSFixedString_ctor_char(&IMovementPlannerSetArbitration_TypeString, "IMovementPlannerSetArbitration");
    atexit_atonexit(atexit_IMovementPlannerSetArbitration_TypeString);
}
}   // namespace ns_init_IMovementPlannerSetArbitration_TypeString

// @f4 0x142b3cb70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float real_41700000;
extern float DEG_15_MovementPlannerArbiter;

void init_DEG_15_MovementPlannerArbiter()
{
	DEG_15_MovementPlannerArbiter = real_41700000 * DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_15_MovementPlannerArbiter

// @f4 0x142b3cb90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementPlannerArbiter {
extern float DEG_TO_RAD_MovementPlannerArbiter;
extern float DEG_1_MovementPlannerArbiter;

void init_DEG_1_MovementPlannerArbiter()
{
    DEG_1_MovementPlannerArbiter = DEG_TO_RAD_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_1_MovementPlannerArbiter

// @f4 0x142b3cbb0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float real_43b40000;
extern float DEG_360_MovementPlannerArbiter;

void init_DEG_360_MovementPlannerArbiter()
{
	DEG_360_MovementPlannerArbiter = real_43b40000 * DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_360_MovementPlannerArbiter

// @f4 0x142b3cbd0  bscore/bscoremath.h:49
namespace ns_init_DEG_45_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float real_42340000;
extern float DEG_45_MovementPlannerArbiter;

void init_DEG_45_MovementPlannerArbiter()
{
	DEG_45_MovementPlannerArbiter = real_42340000 * DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_45_MovementPlannerArbiter

// @f4 0x142b3cbf0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float real_42b40000;
extern float DEG_90_MovementPlannerArbiter;

void init_DEG_90_MovementPlannerArbiter()
{
	DEG_90_MovementPlannerArbiter = real_42b40000 * DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_90_MovementPlannerArbiter

// @f4 0x142b3cd90  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementPlannerArbiter;
extern float fMaxAngleToConsiderForwardC_MovementPlannerArbiter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerArbiter()
{
    fMaxAngleToConsiderForwardC_MovementPlannerArbiter = DEG_15_MovementPlannerArbiter;
}

// @f4 0x142b3cf00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float fSmallAngleS_MovementPlannerArbiter;

void init_Movement_Constants_fSmallAngleS_MovementPlannerArbiter()
{
    fSmallAngleS_MovementPlannerArbiter = DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementPlannerArbiter

// @f4 0x142b3cf20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float fSmallAngleSpeedS_MovementPlannerArbiter;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerArbiter()
{
    fSmallAngleSpeedS_MovementPlannerArbiter = DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerArbiter

// @f4 0x142c032d0
namespace ns_atexit_IMovementPlannerAgent_StageString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlannerAgent_StageString;
void BSFixedString_dtor(void *object);

void atexit_IMovementPlannerAgent_StageString() { BSFixedString_dtor(&IMovementPlannerAgent_StageString); }
}   // namespace ns_atexit_IMovementPlannerAgent_StageString

// @f4 0x142c032e0
namespace ns_atexit_IMovementPlannerSetArbitration_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlannerSetArbitration_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementPlannerSetArbitration_TypeString() { BSFixedString_dtor(&IMovementPlannerSetArbitration_TypeString); }
}   // namespace ns_atexit_IMovementPlannerSetArbitration_TypeString

// @f4 0x142c032f0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementArbiter_vftable;
extern void* autoRegisterMovementPlannerArbiter;

void atexit_autoRegisterMovementPlannerArbiter()
{
    autoRegisterMovementPlannerArbiter = &IBSTCreator_MovementArbiter_vftable;
}

// @f4 0x142c03400
namespace ns_atexit_BSTSingletonImplicit_instance_IMovementPlannerAgent {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IMovementAgentDataTracker_vftable_IMovementPlannerAgent;
extern void* BSTSingletonImplicit_instance_IMovementPlannerAgent;

void atexit_BSTSingletonImplicit_instance_IMovementPlannerAgent()
{
    BSTSingletonImplicit_instance_IMovementPlannerAgent = &IMovementAgentDataTracker_vftable_IMovementPlannerAgent;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IMovementPlannerAgent

// @f4 0x142c03410
namespace ns_atexit_MovementPlannerArbiter_QClassArbiterType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPlannerArbiter;
void BSFixedString_dtor(void *object);

void atexit_MovementPlannerArbiter_QClassArbiterType_typeString() { BSFixedString_dtor(&typeString_MovementPlannerArbiter); }
}   // namespace ns_atexit_MovementPlannerArbiter_QClassArbiterType_typeString

// Functions of bspathfinding/MovementHandlerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include "shared/ChainTarget.h"
#include "shared/FixedString.h"
#include "shared/MovementArbiter.h"
#include "shared/ScatterEntry.h"
#include "shared/StaticObject.h"
#include "shared/IMovementHandlerAgent.h"
#include "BSTArray_inst.h"
#include "shared/BSTDerivedCreator.h"
#include "MemoryManager.h"
#include "types/MovementHandlerUpdateDataSmallDelta.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "types/ScrapHeap.h"
#include "types/NiNode.h"

// @f4 0x1424e7d30  bspathfinding/MovementHandlerArbiter.cpp:83
namespace ns_MovementHandlerArbiter_ctor {
extern const void* MovementHandlerArbiter_vftable;

class MovementArbiter {
public:
    uint8_t data[0x18];
};

struct MovementHandlerOutputDataSmallDelta;

template <class T, class U>
class IMovementAgentDataTracker;

extern void MovementArbiter_ctor(void* arbiter);
extern void BSTArrayHeapAllocator_ctor(void* allocator);
extern void BSTArrayBase_ctor(void* arrayBase);
extern IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* BSTSingletonImplicit_QInstance_MovementHandlerUpdateDataSmallDelta();
extern IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* BSTSingletonImplicit_QInstance_MovementHandlerOutputDataSmallDelta();

class MovementHandlerArbiter : public MovementArbiter {
public:
    uint8_t State[0x2c];
    uint32_t MyID;
    uint8_t pAgentsA[0x18];
    IMovementControllerRegisterInterface* pRegisterInterface;
    uint8_t spDebugGeometry[8];
    IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* pInDataTracker;
    IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* pOutDataTracker;

    MovementHandlerArbiter();
};

// src: PC_PDB_2019 0x1424e7d30
MovementHandlerArbiter::MovementHandlerArbiter()
{
    void* pAgents = pAgentsA;
    MovementArbiter_ctor(this);
    const void* vtable = &MovementHandlerArbiter_vftable;
    MyID = 0;
    *reinterpret_cast<const void**>(this) = vtable;
    BSTArrayHeapAllocator_ctor(pAgents);
    BSTArrayBase_ctor(static_cast<char*>(pAgents) + 0x10);
    *reinterpret_cast<void**>(static_cast<char*>(pAgents) + 0x18) = nullptr;
    *reinterpret_cast<void**>(static_cast<char*>(pAgents) + 0x20) = nullptr;
    pInDataTracker = BSTSingletonImplicit_QInstance_MovementHandlerUpdateDataSmallDelta();
    pOutDataTracker = BSTSingletonImplicit_QInstance_MovementHandlerOutputDataSmallDelta();
}
}   // namespace ns_MovementHandlerArbiter_ctor

// @f4 0x1424e7da0  bspathfinding/MovementHandlerArbiter.cpp:89
namespace ns_MovementHandlerArbiter_dtor {
struct MovementHandlerArbiter;
struct NiNode;

struct MovementHandlerArbiter
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* pAgentsA_pBuffer; // +0x48
    uint8_t pad50[0x8];
    int pAgentsA_iSize; // +0x58
    uint8_t pad5c[0x4];
    IMovementControllerRegisterInterface* pRegisterInterface; // +0x60
    NiNode* spDebugGeometry; // +0x68
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char MovementHandlerArbiter_vftable[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MovementArbiter_dtor(MovementHandlerArbiter*);

void MovementHandlerArbiter_dtor(MovementHandlerArbiter* apArg1)
{
    apArg1->m0 = MovementHandlerArbiter_vftable;
    if (apArg1->pRegisterInterface != 0)
    {
        apArg1->pRegisterInterface = 0;
    }
    if (apArg1->spDebugGeometry != 0)
    {
        NiNode* value = apArg1->spDebugGeometry;
        long count0 = _InterlockedDecrement((long*)&apArg1->spDebugGeometry->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->pAgentsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->pAgentsA_pBuffer);
        apArg1->pAgentsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->pAgentsA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->pAgentsA_pBuffer);
    MovementArbiter_dtor(apArg1);
}
}   // namespace ns_MovementHandlerArbiter_dtor

// @f4 0x1424e7e20  bspathfinding/MovementHandlerArbiter.cpp:103
namespace ns_MovementHandlerArbiter_GetPipelineStage {
extern char IMovementHandlerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementHandlerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementHandlerArbiter_GetPipelineStage() const
{
    return &IMovementHandlerAgent_StageString;
}
}   // namespace ns_MovementHandlerArbiter_GetPipelineStage

// @f4 0x1424e7e30  bspathfinding/MovementHandlerArbiter.cpp:113
namespace ns_MovementHandlerArbiter_GetArbiterType {
extern int S4_MovementHandlerArbiter;
extern unsigned char typeString_MovementHandlerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerArbiter_QClassArbiterType_typeString();

void* MovementHandlerArbiter_GetArbiterType()
{
    if ((S4_MovementHandlerArbiter & 1) == 0)
    {
        S4_MovementHandlerArbiter = S4_MovementHandlerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerArbiter, "Handler Arbiter");
        atexit_atonexit(atexit_MovementHandlerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementHandlerArbiter;
}
}   // namespace ns_MovementHandlerArbiter_GetArbiterType

// @f4 0x1424e7e90  bspathfinding/MovementHandlerArbiter.cpp:123
namespace ns_MovementHandlerArbiter_QClassArbiterType {
extern int S4_MovementHandlerArbiter;
extern unsigned char typeString_MovementHandlerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerArbiter_QClassArbiterType_typeString();

void* MovementHandlerArbiter_QClassArbiterType()
{
    if ((S4_MovementHandlerArbiter & 1) == 0)
    {
        S4_MovementHandlerArbiter = S4_MovementHandlerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerArbiter, "Handler Arbiter");
        atexit_atonexit(atexit_MovementHandlerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementHandlerArbiter;
}
}   // namespace ns_MovementHandlerArbiter_QClassArbiterType

// @f4 0x1424e7ef0  bspathfinding/MovementHandlerArbiter.cpp:132
namespace ns_MovementHandlerArbiter_GetArbiterSaveType {
class MovementHandlerArbiter;

bool MovementHandlerArbiter_GetArbiterSaveType(const MovementHandlerArbiter*)
{
    return false;
}
}   // namespace ns_MovementHandlerArbiter_GetArbiterSaveType

// @f4 0x1424e7f00  bspathfinding/MovementHandlerArbiter.cpp:140
// Always false (a trivial override).
bool MovementHandlerArbiter_QClassArbiterSaveType()
{
    return false;
}

// @f4 0x1424e7f10  bspathfinding/MovementHandlerArbiter.cpp:148
namespace ns_MovementHandlerArbiter_RegisterWithController {
class IMovementControllerRegisterInterface;
struct MovementHandlerArbiter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pAgentsA_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    void* pRegisterInterface;
};

void MovementHandlerArbiter_RegisterWithController(MovementHandlerArbiter* self, void* arRegisterInterface) {
    self->pRegisterInterface = arRegisterInterface;
}
}   // namespace ns_MovementHandlerArbiter_RegisterWithController

// @f4 0x1424e7f20  bspathfinding/MovementHandlerArbiter.cpp:158
namespace ns_MovementHandlerArbiter_UnregisterWithController {
class IMovementControllerRegisterInterface;
struct MovementHandlerArbiter {
    char m_pad_0x0[0x60];
    IMovementControllerRegisterInterface* pRegisterInterface;
};

void MovementHandlerArbiter_UnregisterWithController(MovementHandlerArbiter* self) { if (self->pRegisterInterface) self->pRegisterInterface = 0; }
}   // namespace ns_MovementHandlerArbiter_UnregisterWithController

// @f4 0x1424e7f40  bspathfinding/MovementHandlerArbiter.cpp:179
namespace ns_MovementHandlerArbiter_Activate {
class MovementHandlerArbiter;

struct IMovementState {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementHandlerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x44.
void MovementHandlerArbiter_Activate(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x44) = (*reinterpret_cast<IMovementState**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementHandlerArbiter_Activate

// @f4 0x1424e7f70  bspathfinding/MovementHandlerArbiter.cpp:200
namespace ns_MovementHandlerArbiter_Init {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct BSScrapArrayAllocator {
    void Deallocate() throw();
    ScrapHeap* heap;
    BSFixedString* data;
    uint32_t capacity;
};

struct NameArray : BSScrapArrayAllocator {
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(NameArray* array, uint32_t count) throw();

struct MovementHandler;
bool FindAgentByType(MovementHandler* handler, const BSFixedString* name) throw();

class BSPathingStreamRead {
public:
    virtual void Read(BSFixedString* name) = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
    virtual void Unk3() = 0;
    virtual void GetCount(uint32_t* count) = 0;
};

template <class T>
inline void Swap(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](uint32_t i) { T* d = (T*)data; return d[i]; }
};

class MovementHandlerArbiter {
public:
    void Init(BSPathingStreamRead& source);

    unsigned char pad00[0x48];
    PtrArray<MovementHandler*> handlers;   // 0x48
};


void MovementHandlerArbiter::Init(BSPathingStreamRead& source)
{
    NameArray agentOrder;
    agentOrder.heap = 0;
    agentOrder.data = 0;
    agentOrder.capacity = 0;
    BSTArrayBase_ctor(&agentOrder.base);

    uint32_t count;
    source.GetCount(&count);
    BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(&agentOrder, count);
    for (uint32_t i = 0; i < count; ++i)
        source.Read(&agentOrder.data[i]);

    for (uint32_t i = 0; i < agentOrder.base.size; ++i) {
        uint32_t found = 0xffffffff;
        uint32_t n = handlers.size;
        BSFixedString* data = agentOrder.data;
        for (uint32_t j = i; j < n && found == 0xffffffff; ++j) {
            if (FindAgentByType(handlers[j], &data[i]))
                found = j;
        }
        if (found != 0xffffffff)
            Swap(handlers[found], handlers[i]);
    }

    if (agentOrder.data) {
        uint32_t size = agentOrder.base.size;
        if (size) {
            BSFixedString* e = agentOrder.data;
            uint64_t n = size;
            do {
                e->~BSFixedString();
                ++e;
            } while (--n);
        }
        agentOrder.Deallocate();
        agentOrder.base.size = 0;
    }
    BSTArrayBase_dtor(&agentOrder.base);
}
}   // namespace ns_MovementHandlerArbiter_Init

// @f4 0x1424e80e0  bspathfinding/MovementHandlerArbiter.cpp:222
namespace ns_MovementHandlerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta {
class MovementHandlerArbiter;

void MovementHandlerArbiter_UpdateSmallDelta_MovementHandlerUpdateDataSmallDelta(MovementHandlerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementHandlerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0x10 and +0xF0) on to MovementHandlerArbiter_UpdateSmallDelta_MovementHandlerUpdateDataSmallDelta.
void MovementHandlerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta(MovementHandlerArbiter* object, char* arUpdateData)
{
    MovementHandlerArbiter_UpdateSmallDelta_MovementHandlerUpdateDataSmallDelta(object, arUpdateData + 0x10, arUpdateData + 0xF0);
}
}   // namespace ns_MovementHandlerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta

// @f4 0x1424e8100  bspathfinding/MovementHandlerArbiter.cpp:231
namespace ns_MovementHandlerArbiter_UpdateLargeDelta_MovementUpdateDataLargeDelta {
class MovementHandlerArbiter;

void MovementHandlerArbiter_UpdateLargeDelta_MovementHandlerUpdateDataLargeDelta(MovementHandlerArbiter* object, void* first, void* second);

// src: RTTI (slot 9 of MovementHandlerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0xC and +0x20) on to MovementHandlerArbiter_UpdateLargeDelta_MovementHandlerUpdateDataLargeDelta.
void MovementHandlerArbiter_UpdateLargeDelta_MovementUpdateDataLargeDelta(MovementHandlerArbiter* object, char* arUpdateData)
{
    MovementHandlerArbiter_UpdateLargeDelta_MovementHandlerUpdateDataLargeDelta(object, arUpdateData + 0xC, arUpdateData + 0x20);
}
}   // namespace ns_MovementHandlerArbiter_UpdateLargeDelta_MovementUpdateDataLargeDelta

// @f4 0x1424e8120  bspathfinding/MovementHandlerArbiter.cpp:307
namespace ns_MovementHandlerArbiter_AddAgent {
class MovementInterfaceType;

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void* UnknownVirtual08();
    virtual void* UnknownVirtual10();
    virtual IMovementHandlerAgent* QueryInterface(const MovementInterfaceType& arType);   // slot 3 (name is a guess)
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount {};

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const MovementInterfaceType& GetAgentInterfaceType() const;   // slot 1 (name is a guess)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Push(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

class MovementHandlerArbiter : public MovementArbiter {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

    uint64_t uiUnknown18;   // 0x18, start of State (meaning unknown)
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint32_t uiUnknown40;
    uint32_t MyID;          // 0x44
    BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator> pAgentsA;   // 0x48
};

// src: PC_PDB_2019 0x1424e8120
bool MovementHandlerArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool bAdded = false;
    if (aspAgent) {
        IMovementHandlerAgent* pHandler = aspAgent->QueryInterface(GetAgentInterfaceType());
        bAdded = pHandler != 0;
        if (bAdded)
            pAgentsA.Push(pHandler);
    }
    return bAdded;
}
}   // namespace ns_MovementHandlerArbiter_AddAgent

// @f4 0x1424e81e0  bspathfinding/MovementHandlerArbiter.cpp:333
namespace ns_MovementHandlerArbiter_RemoveAgent {
struct MovementAgent {
    virtual void V0();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void* GetKey(void* id);
};

struct MovementHandlerArbiter {
    virtual void V0();
    virtual void* GetId();
    uint8_t unk08[0x40];
    void** pAgentsA_pBuffer;
    uint32_t pAgentsA_iAllocSize;
    uint32_t unk54;
    BSTArrayBase base;
};

bool MovementHandlerArbiter_RemoveAgent(MovementHandlerArbiter* obj, MovementAgent** aspAgent) {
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
            if (size == 1) {
                if (obj->pAgentsA_pBuffer) {
                    obj->base.size = 0;
                }
            } else {
                obj->base.MoveItems(obj->pAgentsA_pBuffer, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(void*));
                obj->base.size--;
            }
        }
    }
    return ok;
}
}   // namespace ns_MovementHandlerArbiter_RemoveAgent

// @f4 0x1424e82c0  bspathfinding/MovementHandlerArbiter.cpp:358
namespace ns_MovementHandlerArbiter_RemoveAllAgents {
class MovementHandlerArbiter;

// src: RTTI (slot 17 of MovementHandlerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0x58 when the pointer at +0x48 is set.
void MovementHandlerArbiter_RemoveAllAgents(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x48)) {
        *reinterpret_cast<unsigned int*>(bytes + 0x58) = 0;
    }
}
}   // namespace ns_MovementHandlerArbiter_RemoveAllAgents

// @f4 0x1424e82e0  bspathfinding/MovementHandlerArbiter.cpp:455
class MovementHandlerArbiter;

void MovementHandlerArbiter_SaveGame(MovementHandlerArbiter*)
{
}

// @f4 0x1424e82f0  bspathfinding/MovementHandlerArbiter.cpp:463
namespace ns_MovementHandlerArbiter_LoadGame {
class MovementHandlerArbiter;

void MovementHandlerArbiter_LoadGame(MovementHandlerArbiter*)
{
}
}   // namespace ns_MovementHandlerArbiter_LoadGame

// @f4 0x1424e8300  bspathfinding/MovementHandlerArbiter.cpp:470
namespace ns_MovementHandlerArbiter_SetInDataTracker {
struct MovementHandlerArbiter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pAgentsA_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pRegisterInterface;
    uint64_t spDebugGeometry;
    void* pInDataTracker;
    void SetInDataTracker(void* value);
};

void MovementHandlerArbiter::SetInDataTracker(void* arTracker) {
    pInDataTracker = arTracker;
}
}   // namespace ns_MovementHandlerArbiter_SetInDataTracker

// @f4 0x1424e8310  bspathfinding/MovementHandlerArbiter.cpp:477
namespace ns_MovementHandlerArbiter_SetOutDataTracker {
struct MovementHandlerArbiter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pAgentsA_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pRegisterInterface;
    uint64_t spDebugGeometry;
    uint64_t pInDataTracker;
    void* pOutDataTracker;
    void SetOutDataTracker(void* value);
};

void MovementHandlerArbiter::SetOutDataTracker(void* arTracker) {
    pOutDataTracker = arTracker;
}
}   // namespace ns_MovementHandlerArbiter_SetOutDataTracker

// @f4 0x1424e8320  bspathfinding/MovementHandlerArbiter.cpp:242
namespace ns_MovementHandlerArbiter_UpdateSmallDelta_MovementHandlerUpdateDataSmallDelta {
struct MovementVector
{
	float data[8];
};

struct MovementHandlerUpdateDataSmallDelta
{
	char MovingSphereObstacles[0x40];
	char PolygonObstacles[0x40];
	MovementVector Translation;
	NiPoint3 Angle;
	bool bValidGoalData;
	float fPredictedGoalPathingDistance;
	float fPredictedGoalSpeedAtGoal;
	bool bPredictedGoalSoftGoalRadius;
	bool bValidActionData;
	float fDistanceUntilAction;
	float fRequestedSpeedAtAction;
	float fTimeDelta;
	float fMaxAcceleration;
	float fMaxDeceleration;
	NiPoint3 MaxRotationSpeed;
	float fAngleAcceleration;
};

struct MovementData
{
	NiPoint3 Rotation;
	float pad0c;
	NiPoint3 Translation;
	float pad1c;
	float fSpeed;
	float pad[3];
};

struct MovementHandlerOutputDataSmallDelta : MovementData
{
	float fTimeDelta;
	float pad34[3];
};

struct MovementHandlerAgentUpdateData
{
	MovementHandlerUpdateDataSmallDelta* pUpdateData;
	MovementHandlerOutputDataSmallDelta* pRetData;
};

class IMovementHandlerAgent
{
public:
	virtual ~IMovementHandlerAgent();
	virtual void GetHandlerAgentType();
	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateData& arData) = 0;
};

template <class Agent, class Data>
class IMovementAgentDataTracker
{
public:
	virtual ~IMovementAgentDataTracker();
	virtual void TrackData(Agent* apAgent, Data* apData) = 0;
};

class MovementArbiter
{
public:
	virtual ~MovementArbiter();
	char pad08[0x10];
};

class MovementHandlerArbiter : public MovementArbiter
{
public:
	struct StateData
	{
		float fSpeed;
		float fTranslationY;
		float fAngleZ;
		float fTimeDelta;
		float fOutSpeed;
		NiPoint3 OutTranslation;
		NiPoint3 OutRotation;
	};

	void UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta& arUpdateData, MovementHandlerOutputDataSmallDelta& arRetData);

	StateData State;
	unsigned int MyID;
	struct
	{
		IMovementHandlerAgent** data;
		uint32_t capacity;
		uint32_t pad;
		uint32_t size;
	} pAgentsA;
	IMovementControllerRegisterInterface* pRegisterInterface;
	NiNode* spDebugGeometry;
	IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* pInDataTracker;
	IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* pOutDataTracker;
};

// src: PC_PDB_2019 0x1424e8320
void MovementHandlerArbiter::UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta& arUpdateData, MovementHandlerOutputDataSmallDelta& arRetData)
{
	State.fSpeed = arUpdateData.Translation.data[4];
	State.fTranslationY = arUpdateData.Translation.data[2];
	State.fAngleZ = arUpdateData.Angle.z;
	State.fTimeDelta = arUpdateData.fTimeDelta;

	MovementHandlerAgentUpdateData agentUpdateData;
	agentUpdateData.pUpdateData = &arUpdateData;
	agentUpdateData.pRetData = &arRetData;

	for (uint32_t i = 0; i < pAgentsA.size; ++i)
	{
		pAgentsA.data[i]->UpdateSmallDelta(agentUpdateData);
		pInDataTracker->TrackData(pAgentsA.data[i], agentUpdateData.pUpdateData);
		pOutDataTracker->TrackData(pAgentsA.data[i], agentUpdateData.pRetData);
	}

	State.fOutSpeed = arRetData.fSpeed;
	State.OutTranslation.x = arRetData.Translation.x;
	State.OutTranslation.y = arRetData.Translation.y;
	State.OutTranslation.z = arRetData.Translation.z;
	State.OutRotation.x = arRetData.Rotation.x;
	State.OutRotation.y = arRetData.Rotation.y;
	State.OutRotation.z = arRetData.Rotation.z;
}
}   // namespace ns_MovementHandlerArbiter_UpdateSmallDelta_MovementHandlerUpdateDataSmallDelta

// @f4 0x1424e8400  bspathfinding/MovementHandlerArbiter.cpp:285
namespace ns_MovementHandlerArbiter_UpdateLargeDelta_MovementHandlerUpdateDataLargeDelta {
// Four floats copied one by one (a user copy constructor).
struct MovementVector4
{
    MovementVector4(const MovementVector4& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}

    float x;
    float y;
    float z;
    float w;
};

// Hands the arbiter's movement value to each handler.
struct MovementHandlerVisitor
{
    const MovementVector4* value;
};

class MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgent();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void Visit(MovementHandlerVisitor& visitor);
};

// src: RTTI (MovementHandlerArbiter vtable; this helper is the target of one of its slots)
class MovementHandlerArbiter
{
public:
    void SendToHandlers(const MovementVector4& value);

    void* vtable;                     // +0x00
    char m_pad[0x40];
    BSTArrayHeapAllocator handlers;   // +0x48 (MovementHandlerAgent* items)
    BSTArrayBase handlerCount;        // +0x58
};

// src: reasoned name. Copies the value, then passes it to every movement handler of the arbiter.
void MovementHandlerArbiter::SendToHandlers(const MovementVector4& arUpdateData)
{
    MovementVector4 handlerUpdateData(arUpdateData);
    MovementHandlerVisitor agentUpdateData;
    agentUpdateData.value = &handlerUpdateData;
    for (uint32_t i = 0; i < handlerCount.size; ++i)
    {
        static_cast<MovementHandlerAgent**>(handlers.data)[i]->Visit(agentUpdateData);
    }
}
}   // namespace ns_MovementHandlerArbiter_UpdateLargeDelta_MovementHandlerUpdateDataLargeDelta

// @f4 0x1424e8480  bspathfinding/MovementHandlerArbiter.cpp:42
extern unsigned char MovementHandlerAgent_vftable_IMovementHandlerAgent[];
void MovementAgent_ctor(void* object);

struct MovementHandlerAgent
{
    virtual void unknown000() {}
    uint8_t unknown008[0x10];
    void* unknown018;

    MovementHandlerAgent() {}
};

MovementHandlerAgent* MovementHandlerAgent_ctor(MovementHandlerAgent* object)
{
    MovementAgent_ctor(object);
    object->MovementHandlerAgent::MovementHandlerAgent();
    object->unknown018 = MovementHandlerAgent_vftable_IMovementHandlerAgent;
    return object;
}

// @f4 0x1424e84c0  bspathfinding/MovementHandlerArbiter.cpp:47
namespace ns_MovementHandlerAgent_dtor {
// IMovementHandlerAgent subobject of MovementHandlerAgent: only its vtable is touched here
struct MovementHandlerAgent_IMovementHandlerAgent {
    const void* const* vtable;
};

// MovementHandlerAgent: a MovementAgent (vtable at +0) implementing IMovementHandlerAgent (vtable at +0x18).  src: RTTI
struct MovementHandlerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementHandlerAgent_IMovementHandlerAgent iface;
};

// vtables of MovementHandlerAgent and of its IMovementHandlerAgent subobject (src: RTTI)
extern const void* const MovementHandlerAgent_vftable_MovementAgent[];
extern const void* const MovementHandlerAgent_vftable_IMovementHandlerAgent[];
// IMovementHandlerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementHandlerAgent_IMovementHandlerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementHandlerAgent* agent);

// src: RTTI: destructor of MovementHandlerAgent
void DestroyMovementHandlerAgent(MovementHandlerAgent* agent)
{
    agent->vtable = MovementHandlerAgent_vftable_MovementAgent;
    agent->iface.vtable = MovementHandlerAgent_vftable_IMovementHandlerAgent;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace ns_MovementHandlerAgent_dtor

// @f4 0x1424e8500  bspathfinding/MovementHandlerArbiter.cpp:53
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementHandlerAgent_GetHandlerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}

// @f4 0x1424e8520  bspathfinding/MovementHandlerArbiter.cpp:61
namespace ns_MovementHandlerAgent_GetPipelineStageInterface {
struct IPipelineStageInterface;
class MovementHandlerAgentAnimationDriven;

extern void* IMovementHandlerAgent_StageString;  // the interface id this handler answers to

// src: RTTI (slot 3 of the vtables of MovementHandlerAgentAnimationDriven and other movement handler agents); the
// function's name is not known. Returns the handler's interface at +0x18 when asked for the id IMovementHandlerAgent_StageString.
void* MovementHandlerAgent_GetPipelineStageInterface(MovementHandlerAgentAnimationDriven* object, void* const* arStage)
{
    if (*arStage == IMovementHandlerAgent_StageString && object) {
        return reinterpret_cast<char*>(object) + 0x18;
    }
    return 0;
}
}   // namespace ns_MovementHandlerAgent_GetPipelineStageInterface

// @f4 0x1424e8540  bspathfinding/MovementHandlerArbiter.cpp:192
namespace ns_FindAgentByType {
// Interned engine string (BSFixedString: one pointer into the string pool); equal strings share the pointer.
struct FixedString
{
    const char* data;

    bool operator==(const FixedString& other) const { return data == other.data; }
};

// Object that reports its name through slot 1.
class IMovementHandlerAgent
{
public:
    virtual ~IMovementHandlerAgent();
    virtual const FixedString* GetName();
};

// True when the object exists and carries the given name.
bool FindAgentByType(IMovementHandlerAgent* apAgent, const FixedString* arType)
{
    if (apAgent)
        return *apAgent->GetName() == *arType;
    return false;
}
}   // namespace ns_FindAgentByType

// @f4 0x1424e85a0  bscore/bstarrayalg.h:197
namespace ns_Find_IMovementHandlerAgent_BSFixedString {

template<class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef bool AgentPredicate(IMovementHandlerAgent*, const BSFixedString&);

template<>
// src: PC_PDB_2019 0x1424e85a0
unsigned Find<IMovementHandlerAgent*, AgentPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    unsigned aiStartIndex, AgentPredicate& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        IMovementHandlerAgent* const* entries = static_cast<IMovementHandlerAgent* const*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_IMovementHandlerAgent_BSFixedString

// @f4 0x1424e8630  bscore/bstarrayalg.h:197
namespace ns_Find_IMovementHandlerAgent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_IMovementHandlerAgent(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IMovementHandlerAgent_ArrayEqualFunctor

// @f4 0x1424e8680  bscore/bstarrayalg.h:220
namespace ns_Find_IMovementHandlerAgent_BSTArrayHeapAllocator_IMovementHandlerAgent {
struct IMovementHandlerAgent;  // IMovementHandlerAgent

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(IMovementHandlerAgentPtrArray& arArray, IMovementHandlerAgent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<IMovementHandlerAgent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IMovementHandlerAgent_BSTArrayHeapAllocator_IMovementHandlerAgent

// @f4 0x1424e86e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_MovementArbiter(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_MovementArbiter(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MovementArbiter(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_MovementArbiter(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_MovementArbiter(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter

// @f4 0x1424e8850  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter {
extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_MovementArbiter(void* self);
}

struct EntryOwner
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** aKey, void* aValue, void* arPreviousValue)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_uint64(&slot, *aKey, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(self, self->entryList_318, index, aKey, aValue, arPreviousValue);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_MovementArbiter(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(self, self->entryList_318, index, aKey, aValue, arPreviousValue);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter

// @f4 0x1424e88f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerArbiter {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementHandlerArbiter;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter > {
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
class AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerArbiter

// @f4 0x1424e8940  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerArbiter {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementHandlerArbiter;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerArbiter

// @f4 0x1424e8990  bspathfinding/MovementArbiter.h:157
namespace ns_AutoRegisterMovementArbiterCreator_MovementHandlerArbiter_ctor {

class MovementHandlerArbiter
{
};


template <class Key, class Base, int Size>
class BSTCreateFactoryManager
{
public:
    void* unknown00;
    char factories[0x8];   // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32> ArbiterFactories;

ArbiterFactories* BSTSingletonImplicit_QInstance_MovementArbiter() throw();
void BSTScatterTableBase_SetAtImpl_MovementArbiter(void* factories, const BSFixedString& key, void* const& factory) throw();
void MovementArbiter_RegisterSaveType(bool flag, const BSFixedString& key) throw();

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& key)
    {
        BSTScatterTableBase_SetAtImpl_MovementArbiter(BSTSingletonImplicit_QInstance_MovementArbiter()->factories, key, this);
    }
    virtual ~AutoRegisterFactory();
};

template <class T>
class AutoRegisterMovementArbiterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, MovementArbiter>, ArbiterFactories>
{
public:
    AutoRegisterMovementArbiterCreator(const BSFixedString& key, bool flag);
    virtual ~AutoRegisterMovementArbiterCreator();
};

template <>
AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>::AutoRegisterMovementArbiterCreator(const BSFixedString& key, bool flag)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, ArbiterFactories>(key)
{
    MovementArbiter_RegisterSaveType(flag, key);
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_MovementHandlerArbiter_ctor

// @f4 0x1424e8a00  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424e8a30  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_MovementArbiter {
// BSFixedString constructor from a C string.
void BSFixedString_ctor_2(FixedString* string, const char* text);

// A named value (BSTTuple<BSFixedString, T*>-style).
struct NamedValue {
    FixedString name;  // 00
    void* value;                // 08

    NamedValue* BSTScatterTableDefaultKVStorage_ctor_MovementArbiter(const char* text, void* const& item);
};

// Constructor: the name from `text`, then the value.
NamedValue* NamedValue::BSTScatterTableDefaultKVStorage_ctor_MovementArbiter(const char* aKey, void* const& aValue)
{
    BSFixedString_ctor_2(&name, aKey);
    value = aValue;
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_MovementArbiter

// @f4 0x1424e8a60  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_MovementArbiter(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_MovementArbiter(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x1424e8bb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_dtor {
struct IMovementHandlerAgent;  // IMovementHandlerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementHandlerAgentPtrArray::BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_dtor

// @f4 0x1424e8cd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerArbiter {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerArbiter

// @f4 0x1424e8d20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerArbiter {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerArbiter

// @f4 0x1424e8d70
namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementHandlerArbiter {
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

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementHandlerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementHandlerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementHandlerArbiter

// @f4 0x1424e8dc0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerArbiter {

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
//   BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementHandlerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerArbiter

// @f4 0x1424e8e10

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

// src: RTTI (IBSTCreator<MovementArbiter> vtable slot 0, the scalar deleting destructor)
IBSTCreator<MovementArbiter>* IBSTCreator_MovementArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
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

// @f4 0x1424e8e60
namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_MovementHandlerOutputDataSmallDelta {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_MovementHandlerOutputDataSmallDelta[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* IMovementAgentDataTracker_scalar_deleting_dtor_MovementHandlerOutputDataSmallDelta(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_MovementHandlerOutputDataSmallDelta;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_MovementHandlerOutputDataSmallDelta

// @f4 0x1424e8eb0
namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_MovementHandlerUpdateDataSmallDelta {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_MovementHandlerUpdateDataSmallDelta[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* IMovementAgentDataTracker_scalar_deleting_dtor_MovementHandlerUpdateDataSmallDelta(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_MovementHandlerUpdateDataSmallDelta;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_MovementHandlerUpdateDataSmallDelta

// @f4 0x1424e8f00
namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_MovementHandlerOutputDataSmallDelta {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_MovementHandlerOutputDataSmallDelta[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_dtor_MovementHandlerOutputDataSmallDelta(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_MovementHandlerOutputDataSmallDelta;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_MovementHandlerOutputDataSmallDelta

// @f4 0x1424e8f50
namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_MovementHandlerUpdateDataSmallDelta {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_MovementHandlerUpdateDataSmallDelta[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_dtor_MovementHandlerUpdateDataSmallDelta(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_MovementHandlerUpdateDataSmallDelta;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_MovementHandlerUpdateDataSmallDelta

// @f4 0x1424e8fa0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPipelineStageInterface_dtor(void*, int);

void* IMovementHandlerAgent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IPipelineStageInterface_dtor(apArg1, apArg2);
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

// @f4 0x1424e9000
namespace ns_MovementHandlerAgent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementHandlerAgent (src: RTTI)
struct MovementHandlerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgent@@6B@
extern const void* const MovementHandlerAgent_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgent@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgent_vftable_IMovementHandlerAgent[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgent vtable)
MovementHandlerAgent* MovementHandlerAgent_ScalarDeletingDestructor(MovementHandlerAgent* object, uint32_t flags)
{
    object->vtable = MovementHandlerAgent_vftable_MovementAgent;
    object->vtableIMovementHandlerAgent = MovementHandlerAgent_vftable_IMovementHandlerAgent;
    IPipelineStageInterface_dtor(&object->vtableIMovementHandlerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementHandlerAgent_scalar_deleting_dtor

// @f4 0x1424e9080
namespace ns_MovementHandlerArbiter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerArbiter_dtor(void*, int);

void* MovementHandlerArbiter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementHandlerArbiter_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementHandlerArbiter_scalar_deleting_dtor

// @f4 0x1424e90e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_Add {
struct IMovementHandlerAgent;  // IMovementHandlerAgent

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(IMovementHandlerAgent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t IMovementHandlerAgentPtrArray::Add(IMovementHandlerAgent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(IMovementHandlerAgent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<IMovementHandlerAgent**>(data)[index]) IMovementHandlerAgent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_Add

// @f4 0x1424e9140  bscore/BSTArray.inl:731
namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_AddUninitialized {
struct IMovementHandlerAgent;  // IMovementHandlerAgent

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementHandlerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementHandlerAgent*));
}
}   // namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424e9190  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_Clear {
struct IMovementHandlerAgent;  // IMovementHandlerAgent

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementHandlerAgentPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_Clear

// @f4 0x1424e91c0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_MovementArbiter {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_MovementArbiter(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_MovementArbiter

// @f4 0x1424e9210  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementHandlerArbiter_MovementArbiter_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class MovementHandlerArbiter;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementHandlerArbiter_ctor(void* memory);  // MovementHandlerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementHandlerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    if (memory) {
        return MovementHandlerArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerArbiter_MovementArbiter_Create

// @f4 0x1424e9260  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementHandlerArbiter_MovementArbiter_Destroy(void*, MovementArbiter* product)
{
    delete product;
}
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x1424e9280  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1424e9290  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorMovementArbiterEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorMovementArbiterEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<MovementArbiter>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorMovementArbiterEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorMovementArbiterEntry* GetNewEntry(BSFixedStringIBSTCreatorMovementArbiterEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorMovementArbiterEntry* BSFixedStringIBSTCreatorMovementArbiterEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorMovementArbiterEntry* entries)
{
    BSFixedStringIBSTCreatorMovementArbiterEntry* entry = nullptr;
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

// @f4 0x1424e9330  bscore/BSTArray.inl:1478
namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1424e93a0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_MovementHandlerOutputDataSmallDelta {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int BSTSingletonImplicit_initBarrier_MovementHandlerOutputDataSmallDelta;
extern uint32_t BSTSingletonImplicit_local_static_guard_MovementHandlerOutputDataSmallDelta;
extern StaticObject BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta;
extern char MovementAgentNullTracker_vftable_MovementHandlerOutputDataSmallDelta;
extern void atexit_BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta();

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
StaticObject* BSTSingletonImplicit_QInstance_MovementHandlerOutputDataSmallDelta()
{
    int state = BeginInit(&BSTSingletonImplicit_initBarrier_MovementHandlerOutputDataSmallDelta);
    if ((BSTSingletonImplicit_local_static_guard_MovementHandlerOutputDataSmallDelta & 1) == 0) {
        BSTSingletonImplicit_local_static_guard_MovementHandlerOutputDataSmallDelta |= 1;
        BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta.vtable = &MovementAgentNullTracker_vftable_MovementHandlerOutputDataSmallDelta;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_MovementHandlerOutputDataSmallDelta = 2;
    }
    return &BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta;
}

}   // namespace ns_BSTSingletonImplicit_QInstance_MovementHandlerOutputDataSmallDelta

// @f4 0x1424e9450  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_MovementHandlerUpdateDataSmallDelta {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int BSTSingletonImplicit_initBarrier_MovementHandlerUpdateDataSmallDelta;
extern uint32_t BSTSingletonImplicit_local_static_guard_MovementHandlerUpdateDataSmallDelta;
extern StaticObject BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta;
extern char MovementAgentNullTracker_vftable_MovementHandlerUpdateDataSmallDelta;
extern void atexit_BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta();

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
StaticObject* BSTSingletonImplicit_QInstance_MovementHandlerUpdateDataSmallDelta()
{
    int state = BeginInit(&BSTSingletonImplicit_initBarrier_MovementHandlerUpdateDataSmallDelta);
    if ((BSTSingletonImplicit_local_static_guard_MovementHandlerUpdateDataSmallDelta & 1) == 0) {
        BSTSingletonImplicit_local_static_guard_MovementHandlerUpdateDataSmallDelta |= 1;
        BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta.vtable = &MovementAgentNullTracker_vftable_MovementHandlerUpdateDataSmallDelta;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_MovementHandlerUpdateDataSmallDelta = 2;
    }
    return &BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta;
}

}   // namespace ns_BSTSingletonImplicit_QInstance_MovementHandlerUpdateDataSmallDelta

// @f4 0x1424e9510  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_BSTArray_BSFixedString_BSScrapArrayAllocator_Read {
extern "C" void BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(void* self, uint32_t count);

struct BSPathingStreamRead {
    void** vtable;
};

struct Cls_arg {
    uint8_t unk00[8];
    void** data;
};

extern "C" bool BSPathingStream_Trait_BSTArray_BSFixedString_BSScrapArrayAllocator_Read(BSPathingStreamRead* self, Cls_arg* arRetVal)
{
    uint32_t count;
    reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(self->vtable[4])(self, &count);
    BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(arRetVal, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arRetVal->data;
            void** vtbl = self->vtable;
            reinterpret_cast<void(*)(BSPathingStreamRead*, void**)>(vtbl[0])(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSFixedString_BSScrapArrayAllocator_Read

// @f4 0x1424e9590  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_MovementArbiter {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_MovementArbiter(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_MovementArbiter(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_MovementArbiter(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_MovementArbiter(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_MovementArbiter

// @f4 0x1424e95b0  bscore/BSTScatterTable.h:916
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_MovementArbiter(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x318);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x20;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x318) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter_2(self, *reinterpret_cast<void**>(base + 0x318), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}

// @f4 0x1424e9660  bscore/BSTArray.inl:1040
namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_Remove {
// A BSTArray of 8-byte elements on the heap allocator.
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes count elements at index, keeping the order of the rest
// src: reasoned name (BSTArray RemoveItems pattern)
void BSTPointerArrayRemoveItems(BSTPointerArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t size = array->base.size;
    if (aiHowMany == size) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
        return;
    }
    array->base.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, 8);
    array->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_IMovementHandlerAgent_BSTArrayHeapAllocator_Remove

// @f4 0x1424e96d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_MovementArbiter(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MovementArbiter(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter_2

// @f4 0x1424e9820  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter_2 {
// Engine helpers, bound by address.
extern void BSCRC32_GenerateCRC_uint64(void* result, void* key, bool flag);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void BSTScatterTableBase_Rehash_MovementArbiter(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void BSTScatterTableBase_SetAtImpl_MovementArbiter(Object* self, void** aKey, void* aValue)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC_uint64(&scratch, *aKey, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(self, self->list, value, aKey, aValue, &out))
        BSTScatterTableBase_Rehash_MovementArbiter(self);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter_2

// @f4 0x1424e98b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize {

struct StringArray
{
    void* allocator;
    FixedString* entries;
    uint32_t capacity;
    uint32_t growthCount;
    uint32_t size;
};

bool BSScrapArrayAllocator_Allocate(StringArray* array, uint32_t capacity, uint32_t entrySize);
bool BSScrapArrayAllocator_Reallocate(StringArray* array, uint32_t capacity, uint32_t count,
                  uint32_t start, uint32_t offset, uint32_t entrySize);
void BSTArray_BSFixedString_BSScrapArrayAllocator_ConstructDefaultItems(StringArray* array, uint32_t start, uint32_t count);
void BSTArray_BSFixedString_BSScrapArrayAllocator_DestructItems(StringArray* array, uint32_t start, uint32_t count);
void BSFixedString_dtor(FixedString* entry);

bool BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(StringArray* array, uint32_t aiNewSize)
{
    bool success = true;
    if (!aiNewSize)
    {
        FixedString* entry = array->entries;
        if (entry)
        {
            const uint32_t size = array->size;
            if (size)
            {
                size_t remaining = size;
                do
                {
                    BSFixedString_dtor(entry++);
                } while (--remaining);
            }
            array->size = 0;
        }
    }
    else
    {
        const uint32_t size = array->size;
        if (aiNewSize == size)
        {
            success = aiNewSize == size;
        }
        else if (aiNewSize > array->capacity)
        {
            if (!array->capacity)
                success = BSScrapArrayAllocator_Allocate(array, aiNewSize, sizeof(FixedString));
            else
                success = BSScrapArrayAllocator_Reallocate(array, aiNewSize, size, 0, 0, sizeof(FixedString));
            if (!success)
                goto finished;
            BSTArray_BSFixedString_BSScrapArrayAllocator_ConstructDefaultItems(array, array->size, aiNewSize - array->size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_BSFixedString_BSScrapArrayAllocator_DestructItems(array, aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_BSFixedString_BSScrapArrayAllocator_ConstructDefaultItems(array, size, aiNewSize - size);
        }
    }
    array->size = aiNewSize;
finished:
    return success;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize

// @f4 0x1424e9a00  bspathfinding/movementagentdatatracker.h:73
namespace ns_MovementAgentNullTracker_TrackAgentData_MovementHandlerOutputDataSmallDelta {
struct IMovementHandlerAgent;
struct MovementHandlerOutputDataSmallDelta;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData_MovementHandlerOutputDataSmallDelta(MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>*)
{
}
}   // namespace ns_MovementAgentNullTracker_TrackAgentData_MovementHandlerOutputDataSmallDelta

// @f4 0x1424e9a10  bspathfinding/movementagentdatatracker.h:73
namespace ns_MovementAgentNullTracker_TrackAgentData_MovementHandlerUpdateDataSmallDelta {
struct IMovementHandlerAgent;
struct MovementHandlerUpdateDataSmallDelta;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData_MovementHandlerUpdateDataSmallDelta(MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>*)
{
}
}   // namespace ns_MovementAgentNullTracker_TrackAgentData_MovementHandlerUpdateDataSmallDelta

// @f4 0x142b39590  bspathfinding/MovementHandlerArbiter.cpp:67
namespace ns_init_IMovementHandlerAgent_StageString {
class BSFixedString;

extern BSFixedString IMovementHandlerAgent_StageString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementHandlerAgent_StageString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementHandlerAgent_StageString()
{
    BSFixedString_ctor_char(&IMovementHandlerAgent_StageString, "Handler Stage");
    atexit_atonexit(atexit_IMovementHandlerAgent_StageString);
}
}   // namespace ns_init_IMovementHandlerAgent_StageString

// @f4 0x142b395c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerArbiter {
extern float DEG_1_MovementHandlerArbiter;
extern float real_41700000;
extern float DEG_15_MovementHandlerArbiter;

void init_DEG_15_MovementHandlerArbiter()
{
	DEG_15_MovementHandlerArbiter = real_41700000 * DEG_1_MovementHandlerArbiter;
}
}   // namespace ns_init_DEG_15_MovementHandlerArbiter

// @f4 0x142b395e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementHandlerArbiter {
extern float DEG_TO_RAD_MovementHandlerArbiter;
extern float DEG_1_MovementHandlerArbiter;

void init_DEG_1_MovementHandlerArbiter()
{
    DEG_1_MovementHandlerArbiter = DEG_TO_RAD_MovementHandlerArbiter;
}
}   // namespace ns_init_DEG_1_MovementHandlerArbiter

// @f4 0x142b39600  bscore/bscoremath.h:58
namespace ns_init_DEG_360_MovementHandlerArbiter {
extern float DEG_1_MovementHandlerArbiter;
extern float real_43b40000;
extern float DEG_360_MovementHandlerArbiter;

void init_DEG_360_MovementHandlerArbiter()
{
	DEG_360_MovementHandlerArbiter = real_43b40000 * DEG_1_MovementHandlerArbiter;
}
}   // namespace ns_init_DEG_360_MovementHandlerArbiter

// @f4 0x142b39620  bspathfinding/MovementHandlerArbiter.cpp:73
namespace ns_init_autoRegisterMovementHandlerArbiter {
struct InternedName
{
    const char* text;
};

struct MovementArbiterCreator
{
    const void* const* dispatch;
};

struct MovementFactoryEntry
{
    InternedName name;
    MovementArbiterCreator* creator;
    MovementFactoryEntry* next;
};

struct MovementFactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t nextFree;
    MovementFactoryEntry* chainEnd;
    MovementFactoryEntry inlineEntries[32];
    MovementFactoryEntry* buckets;
};

struct MovementFactoryManager
{
    void* dispatch;
    MovementFactoryTable table;
};

extern uint32_t S4_MovementHandlerArbiter;
extern InternedName typeString_MovementHandlerArbiter;
extern MovementArbiterCreator autoRegisterMovementHandlerArbiter;
extern const void* AutoRegisterFactory_vftable_MovementHandlerArbiter[];
extern const void* AutoRegisterMovementArbiterCreator_MovementHandlerArbiter_vftable[];

void BSFixedString_ctor_char(InternedName* name, const char* text);
void atexit_MovementHandlerArbiter_QClassArbiterType_typeString();
void atexit_autoRegisterMovementHandlerArbiter();
void atexit_atonexit(void (*cleanup)());
MovementFactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(MovementFactoryTable* table, MovementFactoryEntry* buckets, uint32_t hash,
                   const InternedName* name, MovementArbiterCreator* const* creator, bool* inserted);
void BSTScatterTableBase_Rehash_MovementArbiter(MovementFactoryTable* table);
void MovementArbiter_RegisterSaveType(bool clear, const InternedName* name);

inline bool InsertCreator(MovementFactoryTable* table, uint32_t hash, MovementArbiterCreator* const* creator,
                          bool* inserted)
{
    return BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(table, table->buckets, hash, &typeString_MovementHandlerArbiter, creator, inserted);
}

__forceinline void RegisterCreator(MovementArbiterCreator* creator)
{
    MovementFactoryTable* table = &BSTSingletonImplicit_QInstance_MovementArbiter()->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, typeString_MovementHandlerArbiter.text, 0);
    const uint32_t nameHash = hash;
    bool inserted;
    if (!InsertCreator(table, nameHash, &creator, &inserted))
    {
        do
        {
            BSTScatterTableBase_Rehash_MovementArbiter(table);
        } while (!InsertCreator(table, nameHash, &creator, &inserted));
    }
}

void init_autoRegisterMovementHandlerArbiter()
{
    if (!(S4_MovementHandlerArbiter & 1))
    {
        S4_MovementHandlerArbiter |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerArbiter, "Handler Arbiter");
        atexit_atonexit(atexit_MovementHandlerArbiter_QClassArbiterType_typeString);
    }

    autoRegisterMovementHandlerArbiter.dispatch = AutoRegisterFactory_vftable_MovementHandlerArbiter;
    RegisterCreator(&autoRegisterMovementHandlerArbiter);

    autoRegisterMovementHandlerArbiter.dispatch = AutoRegisterMovementArbiterCreator_MovementHandlerArbiter_vftable;
    MovementArbiter_RegisterSaveType(false, &typeString_MovementHandlerArbiter);
    return atexit_atonexit(atexit_autoRegisterMovementHandlerArbiter);
}
}   // namespace ns_init_autoRegisterMovementHandlerArbiter

// @f4 0x142b39740  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerArbiter {
extern float DEG_15_MovementHandlerArbiter;
extern float fMaxAngleToConsiderForwardC_MovementHandlerArbiter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerArbiter()
{
    fMaxAngleToConsiderForwardC_MovementHandlerArbiter = DEG_15_MovementHandlerArbiter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerArbiter

// @f4 0x142b39760  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementHandlerArbiter;
extern float fSmallAngleS_MovementHandlerArbiter;

void init_Movement_Constants_fSmallAngleS_MovementHandlerArbiter()
{
    fSmallAngleS_MovementHandlerArbiter = DEG_1_MovementHandlerArbiter;
}

// @f4 0x142b39780  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerArbiter {
extern float DEG_1_MovementHandlerArbiter;
extern float fSmallAngleSpeedS_MovementHandlerArbiter;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerArbiter()
{
    fSmallAngleSpeedS_MovementHandlerArbiter = DEG_1_MovementHandlerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerArbiter

// @f4 0x142c022a0
namespace ns_atexit_IMovementHandlerAgent_StageString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementHandlerAgent_StageString;
void BSFixedString_dtor(void *object);

void atexit_IMovementHandlerAgent_StageString() { BSFixedString_dtor(&IMovementHandlerAgent_StageString); }
}   // namespace ns_atexit_IMovementHandlerAgent_StageString

// @f4 0x142c022b0
namespace ns_atexit_autoRegisterMovementHandlerArbiter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementArbiter_vftable;
extern void* autoRegisterMovementHandlerArbiter;

void atexit_autoRegisterMovementHandlerArbiter()
{
    autoRegisterMovementHandlerArbiter = &IBSTCreator_MovementArbiter_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerArbiter

// @f4 0x142c022c0
namespace ns_atexit_BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IMovementAgentDataTracker_vftable_MovementHandlerOutputDataSmallDelta;
extern void* BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta;

void atexit_BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta()
{
    BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta = &IMovementAgentDataTracker_vftable_MovementHandlerOutputDataSmallDelta;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MovementHandlerOutputDataSmallDelta

// @f4 0x142c022d0
namespace ns_atexit_BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IMovementAgentDataTracker_vftable_MovementHandlerUpdateDataSmallDelta;
extern void* BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta;

void atexit_BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta()
{
    BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta = &IMovementAgentDataTracker_vftable_MovementHandlerUpdateDataSmallDelta;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MovementHandlerUpdateDataSmallDelta

// @f4 0x142c022e0
namespace ns_atexit_MovementHandlerArbiter_QClassArbiterType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerArbiter;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerArbiter_QClassArbiterType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerArbiter); }
}   // namespace ns_atexit_MovementHandlerArbiter_QClassArbiterType_typeString

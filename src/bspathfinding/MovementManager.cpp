// Functions of bspathfinding/MovementManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x142518550  bspathfinding/MovementManager.cpp:51
namespace ns_MovementManager_ctor {
struct EngineHeap;
extern EngineHeap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(EngineHeap*,unsigned*);
extern void* MemoryManager_Allocate(EngineHeap*,size_t,unsigned,bool);
inline void* movementStorage(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,size,0,false);
}

struct MovementArbitrator {
    virtual ~MovementArbitrator();
    long references;
    MovementArbitrator() : references(0) {}
};
struct MovementArbitrationAverageFloat : MovementArbitrator { virtual ~MovementArbitrationAverageFloat(); };
struct MovementArbitrationMaxWeightPoint : MovementArbitrator { virtual ~MovementArbitrationMaxWeightPoint(); };
struct MovementArbitrationMaxWeightParameters : MovementArbitrator { virtual ~MovementArbitrationMaxWeightParameters(); };
struct IMovementPlayIdleResult {
    virtual ~IMovementPlayIdleResult();
    virtual void release() = 0;
    virtual void retain() = 0;
};
struct NullMovementSelectIdleResult : IMovementPlayIdleResult {
    virtual ~NullMovementSelectIdleResult();
    virtual void release();
    virtual void retain();
};
struct BSPathingSolution { long references; };
struct MovementManager {
    MovementArbitrator* spVectorAdd;
    MovementArbitrator* spFloatAverage;
    MovementArbitrator* spVectorMaxWeight;
    MovementArbitrator* spParametersMaxWeight;
    MovementArbitrator* spMovementBlockedMessage;
    IMovementPlayIdleResult* spNullPlayIdleResult;
    BSPathingSolution* spEmptySolution;
};
extern MovementManager* BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;
extern MovementArbitrator* MovementArbitrationVectorAdd_ctor(void*);
extern MovementArbitrator* MovementMessageBlocked_ctor(void*);
extern BSPathingSolution* BSPathingSolution_ctor(void*);
inline void retainArbitrator(MovementArbitrator*& slot,MovementArbitrator* value) {
    slot=value;
    if(value) _InterlockedIncrement(&value->references);
}

MovementManager* MovementManager_ctor(MovementManager* defaults) {
    BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS=defaults;
    void* block=movementStorage(16);
    retainArbitrator(defaults->spVectorAdd,block ? MovementArbitrationVectorAdd_ctor(block) : 0);
    retainArbitrator(defaults->spFloatAverage,new(movementStorage(sizeof(MovementArbitrationAverageFloat))) MovementArbitrationAverageFloat);
    retainArbitrator(defaults->spVectorMaxWeight,new(movementStorage(sizeof(MovementArbitrationMaxWeightPoint))) MovementArbitrationMaxWeightPoint);
    retainArbitrator(defaults->spParametersMaxWeight,new(movementStorage(sizeof(MovementArbitrationMaxWeightParameters))) MovementArbitrationMaxWeightParameters);
    block=movementStorage(16);
    retainArbitrator(defaults->spMovementBlockedMessage,block ? MovementMessageBlocked_ctor(block) : 0);
    IMovementPlayIdleResult* result=new(movementStorage(sizeof(NullMovementSelectIdleResult))) NullMovementSelectIdleResult;
    defaults->spNullPlayIdleResult=result;
    if(result) result->retain();
    block=movementStorage(176);
    BSPathingSolution* state=block ? BSPathingSolution_ctor(block) : 0;
    defaults->spEmptySolution=state;
    if(state) _InterlockedIncrement(&state->references);
    return defaults;
}
}   // namespace ns_MovementManager_ctor

// @f4 0x1425187d0  bspathfinding/MovementManager.cpp:65
namespace ns_MovementManager_dtor {
struct MovementManager;
struct BSPathingSolution;
class IMovementPlayIdleResult;
class MovementMessageBlocked;
class MovementArbitrationMaxWeightParameters;
class MovementArbitrationMaxWeightPoint;
class MovementArbitrationAverageFloat;
class MovementArbitrationVectorAdd;

struct MovementManager
{
	MovementArbitrationVectorAdd* spVectorAdd;
	MovementArbitrationAverageFloat* spFloatAverage;
	MovementArbitrationMaxWeightPoint* spVectorMaxWeight;
	MovementArbitrationMaxWeightParameters* spParametersMaxWeight;
	MovementMessageBlocked* spMovementBlockedMessage;
	IMovementPlayIdleResult* spNullPlayIdleResult;
	BSPathingSolution* spEmptySolution;
};

struct BSPathingSolution
{
	volatile long u0;
};

class IMovementPlayIdleResult
{

public:
	virtual void V0(unsigned int);
	virtual void OnPlayIdleResult();
	virtual void SelectIdleResultIncRef();
	virtual unsigned int SelectIdleResultDecRef();
};

class MovementMessageBlocked
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class MovementArbitrationMaxWeightParameters
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class MovementArbitrationMaxWeightPoint
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class MovementArbitrationAverageFloat
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class MovementArbitrationVectorAdd
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;
void BSPathingSolution_dtor(BSPathingSolution*);
void MemoryManager_UpdateInitState(void*, void*);

void MovementManager_dtor(MovementManager* apThis)
{
	BSPathingSolution* p302 = apThis->spEmptySolution;
	if (p302)
	{
	if (!_InterlockedDecrement(&p302->u0))
	{
	BSPathingSolution_dtor(p302);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p302, false);
	}
	}
	IMovementPlayIdleResult* p282 = apThis->spNullPlayIdleResult;
	if (p282)
	{
	unsigned int r3 = p282->SelectIdleResultDecRef();
	if (!(unsigned int)r3)
	{
	p282->V0(1);
	}
	}
	MovementMessageBlocked* p202 = apThis->spMovementBlockedMessage;
	if (p202)
	{
	if (!_InterlockedDecrement(&p202->u8))
	{
	p202->V0(1);
	}
	}
	MovementArbitrationMaxWeightParameters* p182 = apThis->spParametersMaxWeight;
	if (p182)
	{
	if (!_InterlockedDecrement(&p182->u8))
	{
	p182->V0(1);
	}
	}
	MovementArbitrationMaxWeightPoint* p102 = apThis->spVectorMaxWeight;
	if (p102)
	{
	if (!_InterlockedDecrement(&p102->u8))
	{
	p102->V0(1);
	}
	}
	MovementArbitrationAverageFloat* v5 = apThis->spFloatAverage;
	if (v5)
	{
	if (!_InterlockedDecrement(&v5->u8))
	{
	v5->V0(1);
	}
	}
	MovementArbitrationVectorAdd* v6 = apThis->spVectorAdd;
	if (v6)
	{
	if (!_InterlockedDecrement(&v6->u8))
	{
	v6->V0(1);
	}
	}
	BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS = 0;
}
}   // namespace ns_MovementManager_dtor

// @f4 0x1425188e0  bssystem/BSTSmartPointer.h:141
extern "C" {
    void BSTSmartPointer_ctor_IMovementPlayIdleResult_BSTSmartPointerIntrusiveRefCount_Callee(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSTSmartPointer_ctor_NullMovementSelectIdleResult(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {

        void** vtable = *(void***)value;
        void (*func)(void*) = (void (*)(void*))vtable[2];
        func(value);
    }
    return self;
}

// @f4 0x142518c70
namespace ns_MovementArbitrationAverage_float_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementArbitrationScheme_float_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementArbitrationAverage_float_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = MovementArbitrationScheme_float_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementArbitrationAverage_float_scalar_deleting_dtor

// @f4 0x142518cc0
namespace ns_MovementArbitrationMaxWeight_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementArbitrationScheme_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementArbitrationMaxWeight_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = MovementArbitrationScheme_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementArbitrationMaxWeight_scalar_deleting_dtor

// @f4 0x142518d10
namespace ns_MovementArbitrationMaxWeight_NiPoint3_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationMaxWeight_NiPoint3_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationMaxWeight_NiPoint3_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbitrationMaxWeight_NiPoint3_scalar_deleting_dtor

// @f4 0x142518d60
namespace ns_MovementArbitrationScheme_float_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const MovementArbitrationScheme_float_vftable[];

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

    EventSink* MovementArbitrationScheme_float_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::MovementArbitrationScheme_float_scalar_deleting_dtor(uint32_t flags)
{
    vftable = MovementArbitrationScheme_float_vftable;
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
}   // namespace ns_MovementArbitrationScheme_float_scalar_deleting_dtor

// @f4 0x142518db0
namespace ns_MovementArbitrationScheme_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementArbitrationScheme_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementArbitrationScheme_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = MovementArbitrationScheme_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementArbitrationScheme_scalar_deleting_dtor

// @f4 0x142518e00
namespace ns_MovementArbitrationScheme_NiPoint3_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationScheme_NiPoint3_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationScheme_NiPoint3_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbitrationScheme_NiPoint3_scalar_deleting_dtor

// @f4 0x142518e50
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementArbitrationScheme_float_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementArbitrationAverageFloat_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = MovementArbitrationScheme_float_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x142518ea0
namespace ns_MovementArbitrationMaxWeightParameters_scalar_deleting_dtor {
struct MovementArbitrationMaxWeightParameters {
    void** vtable;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* MovementArbitrationScheme_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor: resets the vtable to the base scheme and releases the object on request.
MovementArbitrationMaxWeightParameters* MovementArbitrationMaxWeightParameters_scalar_deleting_dtor(MovementArbitrationMaxWeightParameters* object, uint32_t flags)
{
    object->vtable = MovementArbitrationScheme_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementArbitrationMaxWeightParameters_scalar_deleting_dtor

// @f4 0x142518ef0
namespace ns_MovementArbitrationMaxWeightPoint_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationMaxWeightPoint_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationMaxWeightPoint_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbitrationMaxWeightPoint_scalar_deleting_dtor

// @f4 0x142518f40
namespace ns_NullMovementSelectIdleResult_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMovementPlayIdleResult_dtor(void*, int);

void* NullMovementSelectIdleResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMovementPlayIdleResult_dtor(apArg1, apArg2);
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
}   // namespace ns_NullMovementSelectIdleResult_scalar_deleting_dtor

// @f4 0x142518ff0  bssystem/BSTSmartPointer.h:416
struct Self {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Notify();
};

// Calls the object's third virtual function when the object is not null; returns the object.
Self* BSTSmartPointerIntrusiveRefCount_NullMovementSelectIdleResult_Acquire(Self* object)
{
    if (object) {
        object->Notify();
    }
    return object;
}

// @f4 0x142519110  bspathfinding/movementarbitrationmaxweight.h:62
void MovementArbitrationMaxWeight_DoArbitrate(void*, void*, void*);

void MovementArbitrationMaxWeight_Arbitrate(void* apArg1, void* apArg2, void* apArg3)
{
    MovementArbitrationMaxWeight_DoArbitrate(apArg2, apArg3, apArg3);
}

// @f4 0x142519120  bspathfinding/movementarbitrationmaxweight.h:62
namespace ns_MovementArbitrationMaxWeight_NiPoint3_Arbitrate {
void MovementArbitrationMaxWeight_NiPoint3_DoArbitrate(void *first, void *second);

void MovementArbitrationMaxWeight_NiPoint3_Arbitrate(void *, void *arVisitor, void *arRetValue) {
  MovementArbitrationMaxWeight_NiPoint3_DoArbitrate(arVisitor, arRetValue);
}
}   // namespace ns_MovementArbitrationMaxWeight_NiPoint3_Arbitrate

// @f4 0x142519260  bspathfinding/movementarbitrationmaxweight.h:73
namespace ns_MovementArbitrationMaxWeight_NiPoint3_DoArbitrate {
struct Sample
{
    float weight;
    float x;
    float y;
    float z;
};


class Iter
{
public:
    virtual void Dummy00();
    virtual bool First(Sample* out);
    virtual bool Next(Sample* out);

    bool MovementArbitrationMaxWeight_NiPoint3_DoArbitrate(NiPoint3* best);
};

// Finds the sample with the largest weight; returns whether that weight is positive.
bool Iter::MovementArbitrationMaxWeight_NiPoint3_DoArbitrate(NiPoint3* arRetValue)
{
    Sample modifier;
    modifier.weight = 0.0f;
    bool result = false;
    if (First(&modifier)) {
        float bestWeight = modifier.weight;
        arRetValue->x = modifier.x;
        arRetValue->y = modifier.y;
        arRetValue->z = modifier.z;
        while (Next(&modifier)) {
            if (modifier.weight > bestWeight) {
                bestWeight = modifier.weight;
                arRetValue->x = modifier.x;
                arRetValue->y = modifier.y;
                arRetValue->z = modifier.z;
            }
        }
        result = bestWeight > 0.0f;
    }
    return result;
}
}   // namespace ns_MovementArbitrationMaxWeight_NiPoint3_DoArbitrate

// @f4 0x142519340  bspathfinding/MovementManager.cpp:38
class NullMovementSelectIdleResult;

void NullMovementSelectIdleResult_OnPlayIdleResult(NullMovementSelectIdleResult*)
{
}

// @f4 0x142519350  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_MovementArbitrationAverageFloat_Release {
struct MovementArbitrationAverageFloat
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_MovementArbitrationAverageFloat_Release(MovementArbitrationAverageFloat* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_MovementArbitrationAverageFloat_Release

// @f4 0x142519370  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightParameters {
struct MovementArbitrationMaxWeightParameters
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightParameters(MovementArbitrationMaxWeightParameters* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightParameters

// @f4 0x142519390  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightPoint {
struct MovementArbitrationMaxWeightPoint
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightPoint(MovementArbitrationMaxWeightPoint* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightPoint

// @f4 0x1425193b0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_MovementArbitrationVectorAdd_Release {
struct MovementArbitrationVectorAdd
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_MovementArbitrationVectorAdd_Release(MovementArbitrationVectorAdd* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_MovementArbitrationVectorAdd_Release

// @f4 0x1425193d0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_MovementMessageBlocked_Release {
struct MovementMessageBlocked
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_MovementMessageBlocked_Release(MovementMessageBlocked* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_MovementMessageBlocked_Release

// @f4 0x142b3b380  bspathfinding/MovementManager.cpp:31
namespace ns_init_MovementManager_CurrentMovementStateInterfaceName {
class BSFixedString;

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_MovementManager_CurrentMovementStateInterfaceName();

// src: The initializer's string literal supplies the name.
void InitializeCurrentMovementStateFixedString()
{
    BSFixedString_ctor_char(&MovementManager_CurrentMovementStateInterfaceName, "CurrentMovementState");
    atexit_atonexit(atexit_MovementManager_CurrentMovementStateInterfaceName);
}
}   // namespace ns_init_MovementManager_CurrentMovementStateInterfaceName

// @f4 0x142b3b3b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementManager {
extern float DEG_1_MovementManager;
extern float real_41700000;
extern float DEG_15_MovementManager;

void init_DEG_15_MovementManager()
{
	DEG_15_MovementManager = real_41700000 * DEG_1_MovementManager;
}
}   // namespace ns_init_DEG_15_MovementManager

// @f4 0x142b3b3d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementManager {
extern float DEG_TO_RAD_MovementManager;
extern float DEG_1_MovementManager;

void init_DEG_1_MovementManager()
{
    DEG_1_MovementManager = DEG_TO_RAD_MovementManager;
}
}   // namespace ns_init_DEG_1_MovementManager

// @f4 0x142b3b3f0  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementManager;
extern float fMaxAngleToConsiderForwardC_MovementManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementManager()
{
    fMaxAngleToConsiderForwardC_MovementManager = DEG_15_MovementManager;
}

// @f4 0x142b3b410  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementManager {
extern float DEG_1_MovementManager;
extern float fSmallAngleS_MovementManager;

void init_Movement_Constants_fSmallAngleS_MovementManager()
{
    fSmallAngleS_MovementManager = DEG_1_MovementManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementManager

// @f4 0x142b3b430  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementManager {
extern float DEG_1_MovementManager;
extern float fSmallAngleSpeedS_MovementManager;

void init_Movement_Constants_fSmallAngleSpeedS_MovementManager()
{
    fSmallAngleSpeedS_MovementManager = DEG_1_MovementManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementManager

// @f4 0x142c02aa0
namespace ns_atexit_MovementManager_CurrentMovementStateInterfaceName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementManager_CurrentMovementStateInterfaceName;
void BSFixedString_dtor(void *object);

void atexit_MovementManager_CurrentMovementStateInterfaceName() { BSFixedString_dtor(&MovementManager_CurrentMovementStateInterfaceName); }
}   // namespace ns_atexit_MovementManager_CurrentMovementStateInterfaceName

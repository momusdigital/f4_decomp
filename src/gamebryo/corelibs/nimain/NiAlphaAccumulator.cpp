// Functions of gamebryo/corelibs/nimain/NiAlphaAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "shared/DispatchObject.h"

// @f4 0x141bcf860  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:51
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x50];
	unsigned char u50;
	unsigned char u51;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	unsigned char u51;
};

void NiBackToFrontAccumulator_CopyMembers();

void NiAlphaAccumulator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBackToFrontAccumulator_CopyMembers();
	apArg1->u50 = (unsigned char)apThis->u50;
	unsigned char u512 = apThis->u51;
	apArg1->u51 = (unsigned char)u512;
}

// @f4 0x141bcf8a0  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:65
void NiBackToFrontAccumulator_LoadBinary();

void NiAlphaAccumulator_LoadBinary(void)
{
    NiBackToFrontAccumulator_LoadBinary();
    return;
}

// @f4 0x141bcf8b0  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:70
void NiBackToFrontAccumulator_LinkObject();

void NiAlphaAccumulator_LinkObject(void)
{
    NiBackToFrontAccumulator_LinkObject();
    return;
}

// @f4 0x141bcf8c0  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:75
void NiBackToFrontAccumulator_RegisterStreamables();

void NiAlphaAccumulator_RegisterStreamables(void)
{
    NiBackToFrontAccumulator_RegisterStreamables();
    return;
}

// @f4 0x141bcf8d0  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:80
void NiBackToFrontAccumulator_SaveBinary();

void NiAlphaAccumulator_SaveBinary(void)
{
    NiBackToFrontAccumulator_SaveBinary();
    return;
}

// @f4 0x141bcf8e0  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:85
unsigned char NiBackToFrontAccumulator_IsEqual();

bool NiAlphaAccumulator_IsEqual()
{
    unsigned char result = NiBackToFrontAccumulator_IsEqual();
    return result != 0;
}

// @f4 0x141bcf900  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:62
namespace ns_NiAlphaAccumulator_CreateObject {
struct AlphaAccumulatorDispatch;

struct NiAlphaAccumulator {
    const AlphaAccumulatorDispatch* dispatch;
    unsigned char accumulationState[0x48];
    bool observeNoSortHint;
    bool sortByClosestPoint;
    bool interfaceSorting;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const AlphaAccumulatorDispatch NiAlphaAccumulator_vftable;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiBackToFrontAccumulator_ctor(NiAlphaAccumulator* accumulator);

struct AllocationContext {
    int32_t previous;

    void Enter(int32_t tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

inline NiAlphaAccumulator* CreateAccumulator(void* memory)
{
    NiAlphaAccumulator* accumulator = static_cast<NiAlphaAccumulator*>(memory);
    NiBackToFrontAccumulator_ctor(accumulator);
    accumulator->dispatch = &NiAlphaAccumulator_vftable;
    accumulator->observeNoSortHint = true;
    accumulator->sortByClosestPoint = false;
    accumulator->interfaceSorting = false;
    return accumulator;
}

NiAlphaAccumulator* NiAlphaAccumulator_CreateObject()
{
    AllocationContext allocation;
    allocation.Enter(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiAlphaAccumulator), 0, false);
    NiAlphaAccumulator* result = memory ? CreateAccumulator(memory) : 0;
    allocation.Leave();
    return result;
}
}   // namespace ns_NiAlphaAccumulator_CreateObject

// @f4 0x141bcf9c0  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:27
namespace ns_NiAlphaAccumulator_ctor {
// Constructs the base accumulator.  src: reasoned name
extern "C" void* NiBackToFrontAccumulator_ctor(void* aSelf);

// The NiAlphaAccumulator virtual table.  src: symbol map
extern "C" char NiAlphaAccumulator_vftable[];

// The accumulator object.  src: reasoned name
struct NiAlphaAccumulator
{
    void* m_pVtbl;              // 0x00
    char pad008[0x48];
    unsigned char m_bObserveNoSortHint;        // 0x50
    unsigned char m_bSortByClosestPoint;        // 0x51
    unsigned char m_bInterfaceSort;        // 0x52
};

// Constructs the alpha accumulator.  src: reasoned name
NiAlphaAccumulator* NiAlphaAccumulator_ctor(NiAlphaAccumulator* self)
{
    NiBackToFrontAccumulator_ctor(self);
    self->m_pVtbl = NiAlphaAccumulator_vftable;
    self->m_bObserveNoSortHint = 1;
    self->m_bSortByClosestPoint = 0;
    self->m_bInterfaceSort = 0;
    return self;
}
}   // namespace ns_NiAlphaAccumulator_ctor

// @f4 0x141bcfa00  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:30
extern const char NiAlphaAccumulator_vftable[];
void NiBackToFrontAccumulator_dtor(DispatchObject* self);

void NiAlphaAccumulator_dtor(DispatchObject* self)
{
    self->dispatch = NiAlphaAccumulator_vftable;
    NiBackToFrontAccumulator_dtor(self);
}

// @f4 0x141bcfa20  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:33
class NiAlphaAccumulator;

void NiAlphaAccumulator_RegisterObjectArray(NiAlphaAccumulator*)
{
}

// @f4 0x141bcfa30  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:39
class NiAlphaAccumulator;

bool NiAlphaAccumulator_RegisterObject(const NiAlphaAccumulator*)
{
    return false;
}

// @f4 0x141bcfa40  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:62
void NiAlphaAccumulator_CreateObject();

void CreateNS_NiAlphaAccumulator_Create(void)
{
    NiAlphaAccumulator_CreateObject();
    return;
}

// @f4 0x141bcfa50
namespace ns_NiAlphaAccumulator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiBackToFrontAccumulator_dtor(void* object);

// src: RTTI (NiAlphaAccumulator, vtable slot 0 is its scalar deleting destructor)
class NiAlphaAccumulator
{
public:
	virtual ~NiAlphaAccumulator() { NiBackToFrontAccumulator_dtor(this); }

	void* NiAlphaAccumulator_scalar_deleting_dtor(unsigned int flags);
};

void* NiAlphaAccumulator::NiAlphaAccumulator_scalar_deleting_dtor(unsigned int flags)
{
	this->NiAlphaAccumulator::~NiAlphaAccumulator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiAlphaAccumulator_scalar_deleting_dtor

// @f4 0x141bcfab0  gamebryo/corelibs/nimain/NiAlphaAccumulator.h:29
namespace ns_NiAlphaAccumulator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAlphaAccumulator_ms_RTTI;

class NiAlphaAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAlphaAccumulator::GetRTTI() const
{
    return &NiAlphaAccumulator_ms_RTTI;
}
}   // namespace ns_NiAlphaAccumulator_GetRTTI

// @f4 0x141bcfac0  gamebryo/corelibs/nimain/NiAccumulator.h:64
class NiAlphaAccumulator;

void NiAccumulator_StartGroupingAlphas(NiAlphaAccumulator*)
{
}

// @f4 0x141bcfad0  gamebryo/corelibs/nimain/NiAccumulator.h:65
class NiAlphaAccumulator;

void NiAccumulator_StopGroupingAlphas(NiAlphaAccumulator*)
{
}

// @f4 0x142aefd50  gamebryo/corelibs/nimain/NiAlphaAccumulator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAlphaAccumulator_ms_RTTI;
extern TypeInfo NiBackToFrontAccumulator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAlphaAccumulator type by name.  src: STRING "NiAlphaAccumulator"
void init_NiAlphaAccumulator_ms_RTTI()
{
    NiRTTI_ctor(&NiAlphaAccumulator_ms_RTTI, "NiAlphaAccumulator", &NiBackToFrontAccumulator_ms_RTTI);
}

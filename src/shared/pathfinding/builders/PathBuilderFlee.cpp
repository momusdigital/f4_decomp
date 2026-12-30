// Functions of shared/pathfinding/builders/PathBuilderFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/PolymorphicObject.h"
#include "types/PathingRequestFlee.h"

// @f4 0x14079af50  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo(void* a1, float* a2, void* a3);

struct AllocatorFunctor {
    void* vftable;
    void* allocator;
};

uint32_t __fastcall BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(void* rcx, float* aP0, void* aP1) {
    AllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable;
    functor.allocator = rcx;

    uint32_t idx = BSTArrayBase_AddUninitialized((char*)rcx + 0x78, &functor, *(uint32_t*)rcx & 0x7FFFFFFFu, 0x38);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (idx != 0xFFFFFFFFu) {
        float tmp[3];
        tmp[0] = aP0[0];
        tmp[1] = aP0[1];
        tmp[2] = aP0[2];

        char* base = (*(uint32_t*)rcx & 0x80000000u) ? ((char*)rcx + 8) : *(char**)((char*)rcx + 8);
        char* elem = base + (uint64_t)idx * 0x38;
        if (elem) {
            BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo(elem, tmp, aP1);
        }
    }

    return idx;
}
}   // namespace ns_BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo

// @f4 0x14079b010  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo {
// Constructs a run of 0x38-byte elements of a small array (inline or heap storage) in place, each from the same two
// arguments.

struct Element38
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
};

void BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo(Element38* a_element, void* a_first, void* a_second);  // element constructor

struct SmallElementArray
{
	Element38* data() { return (capacity & 0x80000000) ? reinterpret_cast<Element38*>(&heapData) : heapData; }

	void BSTArray_ConstructItems_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(uint32_t a_index, uint32_t a_count, void* a_first, void* a_second);

	uint32_t capacity;     // 00 (top bit: stored inline)
	uint32_t unk04;        // 04
	Element38* heapData;   // 08
};

void SmallElementArray::BSTArray_ConstructItems_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(uint32_t aiStartIndex, uint32_t aiCount, void* aP0, void* aP1)
{
	Element38* element = &data()[aiStartIndex];
	for (uint32_t i = 0; i < aiCount; ++i) {
		if (element)
			BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo(element, aP0, aP1);
		++element;
	}
}
}   // namespace ns_BSTArray_ConstructItems_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo

// @f4 0x14079b090  bspathfinding/BSPathfind.h:553
class PathBuilderFlee
{
public:
    class PathBuilderFleePath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestFlee, PathBuilderFlee::PathBuilderFleePath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestFlee, PathBuilderFlee::PathBuilderFleePath>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x14079b1e0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlee {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlee(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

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
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestFlee

// @f4 0x14079b230  bspathfinding/BSPathingSolution.h:338
extern "C" void BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(void* self, float* value);

extern "C" void BSPathingSolution_AddVirtualPathingNode_NiPoint3(void* self, float* value)
{
    float v[3];
    v[0] = value[0];
    v[1] = value[1];
    v[2] = value[2];
    BSTArray_Add_BSVirtualPathingNode_112_NiPoint3_BSNavmeshInfo(reinterpret_cast<uint8_t*>(self) + 8, v);
}

// @f4 0x14079b270  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlee {
// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	void* vtable;
	long uiRefCount;
};

struct BSPathingRequest : BSIntrusiveRefCounted
{
};

struct PathingRequestFlee : BSPathingRequest
{
};

// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_BSPathingRequest
{
	BSPathingRequest* pPtr;
};

// BSTSmartPointer<PathingRequestFlee,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_PathingRequestFlee
{
	PathingRequestFlee* pPtr;
};

// BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_BSPathingSolution
{
	void* pPtr;
};

struct BSPathingSolution
{
	long uiRefCount;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

unsigned int PathingRequestFlee_GetClassType(); // PathingRequestFlee::GetClassType  // src: PDB 1.10.155
bool PathBuilderFlee_BuildFleePath(BSTSmartPointer_PathingRequestFlee* aspRequest, BSTSmartPointer_BSPathingSolution* aspRetSolution); // PathBuilderFlee::BuildFleePath  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* apManager, void* apMemory, unsigned int abAlignment); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* apManager, unsigned int* apFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void BSPathingSolution_dtor(void* apThis); // BSPathingSolution::~BSPathingSolution  // src: PDB 1.10.155

// AutoRegisterPathBuilderFactory<PathingRequestFlee,PathBuilderFlee::PathBuilderFleePath>::BuildPath  // src: PDB 1.10.155
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlee(void* apThis, BSTSmartPointer_BSPathingRequest* aspRequest, BSTSmartPointer_BSPathingSolution* aspRetSolution)
{
	bool bResult;
	BSPathingRequest* pRequest = aspRequest->pPtr;
	if (pRequest != 0)
	{
		unsigned int uType = ((unsigned int (__fastcall*)(BSPathingRequest*))(*(void***)pRequest)[1])(pRequest);
		if (uType == PathingRequestFlee_GetClassType())
		{
			BSTSmartPointer_PathingRequestFlee spreq;
			PathingRequestFlee* pReq = (PathingRequestFlee*)aspRequest->pPtr;
			spreq.pPtr = pReq;
			if (pReq != 0)
			{
				_InterlockedIncrement(&pReq->uiRefCount);
			}
			bResult = PathBuilderFlee_BuildFleePath(&spreq, aspRetSolution);
			PathingRequestFlee* pLocal = spreq.pPtr;
			if (pLocal != 0)
			{
				if (_InterlockedDecrement(&pLocal->uiRefCount) == 0)
				{
					((void (__fastcall*)(PathingRequestFlee*, __int64))(*(void***)pLocal)[0])(pLocal, 1);
				}
			}
			goto release_solution;
		}
	}
	bResult = false;

release_solution:
	{
		BSPathingSolution* pSolution = (BSPathingSolution*)aspRetSolution->pPtr;
		if (pSolution != 0)
		{
			if (_InterlockedDecrement(&pSolution->uiRefCount) == 0)
			{
				BSPathingSolution_dtor(pSolution);
				if (MemoryManager_Instance_uiinitFence != 2)
				{
					MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
				}
				MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pSolution, 0);
			}
		}
	}
	return bResult;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlee

// @f4 0x142a66840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathBuilderFlee {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathBuilderFlee();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathBuilderFlee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathBuilderFlee);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathBuilderFlee

// @f4 0x142a66850  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathBuilderFlee();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathBuilderFlee()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathBuilderFlee);
}

// @f4 0x142a66860  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathBuilderFlee {
extern float DEG_1_PathBuilderFlee;
extern float DEG_15_PathBuilderFlee;

// Derives one global setting from another at startup.
void init_DEG_15_PathBuilderFlee()
{
    DEG_15_PathBuilderFlee = DEG_1_PathBuilderFlee * 15.0f;
}
}   // namespace ns_init_DEG_15_PathBuilderFlee

// @f4 0x142a66880  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PathBuilderFlee;
extern float DEG_1_PathBuilderFlee;

void init_DEG_1_PathBuilderFlee()
{
    DEG_1_PathBuilderFlee = DEG_TO_RAD_PathBuilderFlee;
}

// @f4 0x142a668a0  shared/pathfinding/builders/PathBuilderFlee.cpp:39
namespace ns_init_PathBuilderFlee_autoRegisterPathBuilderFleePath {
extern char PathBuilderFlee_autoRegisterPathBuilderFleePath;
int PathingRequestFlee_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestFlee(void* apThis, int aiValue);
void atexit_PathBuilderFlee_autoRegisterPathBuilderFleePath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderFlee_autoRegisterPathBuilderFleePath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestFlee(&PathBuilderFlee_autoRegisterPathBuilderFleePath, PathingRequestFlee_GetClassType());
	atexit_atonexit(atexit_PathBuilderFlee_autoRegisterPathBuilderFleePath);
}
}   // namespace ns_init_PathBuilderFlee_autoRegisterPathBuilderFleePath

// @f4 0x142a668d0  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathBuilderFlee;
extern float fMaxAngleToConsiderForwardC_PathBuilderFlee;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderFlee()
{
    fMaxAngleToConsiderForwardC_PathBuilderFlee = DEG_15_PathBuilderFlee;
}

// @f4 0x142a668f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderFlee {
extern float DEG_1_PathBuilderFlee;
extern float fSmallAngleS_PathBuilderFlee;

void init_Movement_Constants_fSmallAngleS_PathBuilderFlee()
{
    fSmallAngleS_PathBuilderFlee = DEG_1_PathBuilderFlee;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderFlee

// @f4 0x142a66910  bspathfinding/MovementDefines.h:208
extern float DEG_1_PathBuilderFlee;
extern float fSmallAngleSpeedS_PathBuilderFlee;

void init_Movement_Constants_fSmallAngleSpeedS_PathBuilderFlee()
{
    fSmallAngleSpeedS_PathBuilderFlee = DEG_1_PathBuilderFlee;
}

// @f4 0x142bbe630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathBuilderFlee {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathBuilderFlee()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathBuilderFlee

// @f4 0x142bbe640
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathBuilderFlee()
{
}

// @f4 0x142bbe650
namespace ns_atexit_PathBuilderFlee_autoRegisterPathBuilderFleePath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderFlee_autoRegisterPathBuilderFleePath;

void atexit_PathBuilderFlee_autoRegisterPathBuilderFleePath()
{
    PathBuilderFlee_autoRegisterPathBuilderFleePath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderFlee_autoRegisterPathBuilderFleePath
